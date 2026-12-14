// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file usbcon.c
 * The simulator version of the serial console calls usb_serial_ioctl, usb_serial_read_line and usb_serial_write. They work over the pseudo-terminal and the TCP port
 * of src/c47-gtk/hal/tport.c, and the screen rows come from the simulator screen. The byte stream is the same as on the DMCP5 3.58 serial console:
 *   a byte 0x10 + n switches the stream to channel n (0 to 10), and a line ends in '\n';
 *   channel 0 takes the commands V, L, KP, KR and K from the PC, and sends the V answer, the screen rows and the key reports;
 *   channel 1 sends the printf output; channels 2 and 3 are for C47 programs, in both directions; channels 4 to 10 are output only.
 * Screen rows: while SERIO_SEND_LCD is on, the changed rows are sent on channel 0 (US_LCD_CHANNEL) as "L <yy> " followed by the 400 pixels, 7 bits per byte, least
 * significant bit first, top bit set. yy is two lower case hexadecimal digits, ef (239) for the top screen row, and a space follows, as the DMCP5 3.58 firmware
 * sends. Pixel x is in byte 49 - x/8, bit 7 - x%8, and a dark pixel is a 0 bit. usbconPoll() compares the rows every LCD_SCAN_MS and sends a row when it differs
 * from the row last sent for that line. While no PC has the port open, a row is counted as sent. L from the PC marks every row unsent, and every row that is not
 * blank is sent.
 * Keys from the PC: KP presses a key and keeps it down, KR releases it, and K presses it and releases it at the next poll. KPhhhh uses only the first key.
 * B is ignored.
 * Key reports: while SERIO_SEND_KEYS is on, usbconPoll() compares the keys returned by sys_last_scan() with the last report, and sends each change on channel 0 as
 * "K <k1> <k2> <tttttt>": the keys that are down, ff for an empty slot, and the hundredths of a second within the hour of the RTC, all in hexadecimal. A change that
 * starts and ends between two polls is not reported, and there is no poll while the calculator is busy computing.
 * printf: while SERIO_SEND_PRINTF is on, serialConsolePrintf() of serialConsole.c sends printf on channel 1.
 * usb_serial_write waits up to 300 ms for room in the send FIFO.
 * The input FIFOs and the row hashes are allocated on the heap while the port is on, because the port must survive a RESET of the C47 memory pool.
 * usbconPoll() runs in the GTK thread and the other calls run in the calculator thread, so each call locks usbconMutex for its whole run.
 ***********************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "c47.h"                                // src/c47-gtk/hal/tport.c provides the port and the DMCP calls
#include "version.h"
#define LCD_X                     SCREEN_WIDTH
#define LCD_Y                     SCREEN_HEIGHT
#define PROGRAM_NAME              (isR47FAM ? "R47" : "C47")
#define PROGRAM_VERSION           VERSION_SHORT
#define SERCON_PORT_NAME          "Simulator"
#include "c47Extensions/serialConsole.h"
#include "hal/tport.h"

#define NUMBER_OF_INPUT_CHANNELS  4             // Channels 0 to 3; channels 2 and 3 are for C47 programs
#define NUMBER_OF_OUTPUT_CHANNELS 11            // Channels 0 to 10
#define WRITE_WAIT_MS             300
#define KEY_RELEASE               0
#define ROW_BYTES                 (LCD_X / 8)   // 50 bytes per row before packing
#define PACKED_ROW_BYTES          58            // 400 bits, 7 bits per byte
#define LCD_SCAN_MS               50

typedef struct {
  uint8_t  data[USIN_CHAN_SIZE];
  uint16_t length;                              // Bytes in data: the complete lines and the partial line
  uint16_t partialLength;                       // Bytes of the partial line
  uint8_t  lines;                               // Complete lines in data
  uint8_t  dropping;                            // Set while bytes are dropped until the next '\n'
  uint16_t lineLength[USIN_MAX_READLINES];      // Length of each complete line, its final '\n' or 0x0f included
  uint8_t  lineOverflow[USIN_MAX_READLINES];    // Set when the line was cut by an overflow
} inputFifo_t;

typedef struct {
  inputFifo_t fifo[NUMBER_OF_INPUT_CHANNELS];
  uint32_t    rowHash[LCD_Y];                   // FNV-1a hash of the 50 bytes of the row last sent, per wire row
  uint8_t     rowSent[(LCD_Y + 7) / 8];         // One bit per wire row: set when the row was sent, or counted as sent
} consoleState_t;

static consoleState_t *console;                 // Allocated while the port is on, NULL otherwise
static int             portEnabled, sendPrintf, sendLcd, sendKeys;
static uint8_t         inputChannel;
static int             scanRow = -1;            // Next screen row to compare, -1 between two scans
static uint32_t        lastScanStart;
static int             releasePending;          // Set after K: the release goes to the key buffer at the next poll, so the key report of this poll shows the press
static GRecMutex       usbconMutex;             // Locked by usb_serial_write, usb_serial_read_line, usb_serial_ioctl and usbconPoll
static int             reportedKey1 = -1, reportedKey2 = -1;  // Keys of the last key report, -1 before the first report


static void wireRow(int wire, uint8_t *row) {   // Wire row 0 is the bottom screen row
  memset(row, 0xFF, ROW_BYTES);
  for(int x = 0; x < LCD_X; x++) {
    if(lcd_buffer_pixel_on((uint32_t)x, (uint32_t)(LCD_Y - 1 - wire))) {
      row[ROW_BYTES - 1 - (x >> 3)] &= (uint8_t)~(0x80u >> (x & 7));
    }
  }
}


static int putOnChannel(uint8_t channel, const void *data, int length, int wait) {
  uint32_t start = sys_current_ms();
  uint8_t id = (uint8_t)(US_CHAN0_CHAR + channel);

  while(tport_tx_room() < length + 1) {
    if(!wait || !tport_connected() || sys_current_ms() - start > WRITE_WAIT_MS) {
      return 0;
    }
    tport_task();
  }
  tport_tx(&id, 1);
  tport_tx(data, length);
  return 1;
}


static void serialWrite(uint8_t chan_nr, const char *buf, int len) {
  if(!portEnabled || chan_nr >= NUMBER_OF_OUTPUT_CHANNELS || len <= 0 || !tport_connected()) {
    return;
  }
  putOnChannel(chan_nr, buf, len > 255 ? 255 : len, 1);  // At most 255 bytes are sent per call
}


static void inputByte(inputFifo_t *fifo, uint8_t byte) {
  if(fifo->dropping) {
    if(byte == US_LINEEND_CHAR) {
      fifo->dropping = 0;
    }
    return;
  }
  if(fifo->partialLength == 0 && (fifo->lines >= USIN_MAX_READLINES || fifo->length >= USIN_CHAN_SIZE)) {
    if(byte != US_LINEEND_CHAR) {
      fifo->dropping = 1;                       // No room for another line, so the line is lost
    }
    return;
  }
  if(byte == US_LINEEND_CHAR || fifo->length >= USIN_CHAN_SIZE - 1) {
    uint8_t overflow = (byte != US_LINEEND_CHAR); // Only one byte left: the line ends in 0x0f
    fifo->data[fifo->length++] = overflow ? US_OVERFLOW_CHAR : US_LINEEND_CHAR;
    fifo->lineLength[fifo->lines] = (uint16_t)(fifo->partialLength + 1);
    fifo->lineOverflow[fifo->lines++] = overflow;
    fifo->partialLength = 0;
    fifo->dropping = overflow;
    return;
  }
  fifo->data[fifo->length++] = byte;
  fifo->partialLength++;
}


static int serialReadLine(uint8_t chan_nr, uint8_t *buf, int buflen, uint8_t *is_overflow) {
  if(!portEnabled || chan_nr >= NUMBER_OF_INPUT_CHANNELS) {
    return 0;
  }
  inputFifo_t *fifo = &console->fifo[chan_nr];
  if(!fifo->lines) {
    return 0;
  }
  int n = fifo->lineLength[0];
  if(buf) {
    if(n > buflen) {
      return -1;                                // The line stays in the FIFO until a call with buf = NULL discards it
    }
    memcpy(buf, fifo->data, (size_t)n);
    buf[n] = 0;                                 // The caller's buffer has buflen + 1 bytes
    if(is_overflow) {
      *is_overflow = fifo->lineOverflow[0];
    }
  }
  memmove(fifo->data, fifo->data + n, (size_t)(fifo->length - n));
  fifo->length = (uint16_t)(fifo->length - n);
  fifo->lines--;
  memmove(fifo->lineLength, fifo->lineLength + 1, fifo->lines * sizeof(fifo->lineLength[0]));
  memmove(fifo->lineOverflow, fifo->lineOverflow + 1, fifo->lines);
  return n;
}


static void portOn(void) {
  if(portEnabled) {
    return;
  }
  console = calloc(1, sizeof(consoleState_t));
  if(!console) {
    return;
  }
  if(tport_start() != 0) {
    free(console);
    console = NULL;
    return;
  }
  portEnabled = 1;
  inputChannel = 0;
  scanRow = -1;
  reportedKey1 = -1;
  reportedKey2 = -1;
}


static void portOff(void) {
  if(!portEnabled) {
    return;
  }
  tport_stop();
  free(console);
  console = NULL;
  portEnabled = 0;
  scanRow = -1;
}


static int serialIoctl(int op, int val) {
  int isRead = (val == SER_IOCTL_READ);
  int *setting;

  switch(op) {
    case SERIO_IS_ENABLED: {
      if(!isRead) {
        if(val) {
          portOn();
        }
        else {
          portOff();
        }
      }
      return portEnabled;
    }
    case SERIO_IS_ACTIVE: {
      return portEnabled && tport_mounted();
    }
    case SERIO_IS_CONNECTED: {
      return portEnabled && tport_connected();
    }
    case SERIO_LINE_READY: {
      return (portEnabled && val >= 0 && val < NUMBER_OF_INPUT_CHANNELS) ? console->fifo[val].lines : 0;
    }
    case SERIO_LINE_LENGTH: {
      return (portEnabled && val >= 0 && val < NUMBER_OF_INPUT_CHANNELS && console->fifo[val].lines) ? console->fifo[val].lineLength[0] : 0;
    }
    case SERIO_SEND_PRINTF: {
      setting = &sendPrintf;
      break;
    }
    case SERIO_SEND_LCD: {
      setting = &sendLcd;
      break;
    }
    case SERIO_SEND_KEYS: {
      setting = &sendKeys;
      break;
    }
    case SERIO_SEND_IR: {
      return 0;                                 // In the simulator the IR printer bytes go to the UDP port only
    }
    default: {
      return SER_IOCTL_INVALID;
    }
  }
  if(!isRead) {
    *setting = (val ? 1 : 0);
  }
  return *setting;
}


static uint32_t rowChecksum(const uint8_t *row) {
  uint32_t hash = 2166136261u;

  for(int i = 0; i < ROW_BYTES; i++) {
    hash ^= row[i];
    hash *= 16777619u;
  }
  return hash;
}


static void sendLcdRows(void) {                 // Sends the changed rows, top screen row first, while the send FIFO has room
  static const char hexDigit[] = "0123456789abcdef";
  int connected = tport_connected();

  for(; scanRow >= 0 && scanRow < LCD_Y; scanRow++) {
    int wire = LCD_Y - 1 - scanRow;
    uint8_t row[ROW_BYTES];
    wireRow(wire, row);
    uint32_t hash = rowChecksum(row);
    int wasSent = (console->rowSent[wire >> 3] >> (wire & 7)) & 1;
    if(wasSent && hash == console->rowHash[wire]) {
      continue;
    }
    int blank = 1;
    for(int i = 0; i < ROW_BYTES && blank; i++) {
      blank = (row[i] == 0xFF);
    }
    if(connected && (wasSent || !blank)) {      // After L, blank rows are not sent
      uint8_t line[5 + PACKED_ROW_BYTES + 1];
      uint32_t accumulator = 0;
      int n = 0, bits = 0;
      line[n++] = 'L';
      line[n++] = ' ';
      line[n++] = (uint8_t)hexDigit[wire >> 4];
      line[n++] = (uint8_t)hexDigit[wire & 15];
      line[n++] = ' ';
      for(int i = 0; i < ROW_BYTES; i++) {
        accumulator |= (uint32_t)row[i] << bits;
        for(bits += 8; bits >= 7; bits -= 7) {
          line[n++] = (uint8_t)(0x80 | (accumulator & 0x7F));
          accumulator >>= 7;
        }
      }
      if(bits) {
        line[n++] = (uint8_t)(0x80 | (accumulator & 0x7F));
      }
      line[n++] = US_LINEEND_CHAR;
      if(!putOnChannel(US_LCD_CHANNEL, line, n, 0)) {
        return;                                 // The send FIFO is full: the scan continues at the next poll
      }
    }
    console->rowHash[wire] = hash;
    console->rowSent[wire >> 3] |= (uint8_t)(1u << (wire & 7));
  }
  scanRow = -1;
}


static int hexValue(const char *s, int *digits) {
  int value = 0, n = 0;

  for(;; s++, n++) {
    int d;
    if(*s >= '0' && *s <= '9') {
      d = *s - '0';
    }
    else if(*s >= 'a' && *s <= 'f') {
      d = *s - 'a' + 10;
    }
    else if(*s >= 'A' && *s <= 'F') {
      d = *s - 'A' + 10;
    }
    else {
      break;
    }
    value = value * 16 + d;
  }
  *digits = n;
  return value;
}


static void channel0Command(const char *s) {
  if(!strcmp(s, "V")) {
    char answer[96];
    int n = snprintf(answer, sizeof(answer), "V|HW %s|VER %s|%s|IFC -|SN -\n", PROGRAM_NAME, PROGRAM_VERSION, SERCON_PORT_NAME);
    if(n > (int)sizeof(answer) - 1) {
      n = (int)sizeof(answer) - 1;
      answer[n - 1] = '\n';
    }
    putOnChannel(0, answer, n, 1);
  }
  else if(!strcmp(s, "L")) {                    // Resend the whole screen: every row is marked unsent, and a scan starts now
    memset(console->rowSent, 0, sizeof(console->rowSent));
    scanRow = 0;
  }
  else if(s[0] == 'K' && s[1] == 'R') {
    key_push(KEY_RELEASE);
  }
  else if(s[0] == 'K') {                        // KPhh and KPhhhh press a key and keep it down, K hh presses and releases it
    int hold = (s[1] == 'P'), digits;
    const char *p = s + 1 + hold;
    while(*p == ' ') {
      p++;
    }
    int value = hexValue(p, &digits);
    int key = (digits > 2) ? (value & 0xFF) : value; // KPhhhh: the first key is in the low byte
    if(digits == 0 || key <= 0) {
      return;
    }
    key_push(key);
    releasePending = !hold;
  }
}


static void sendKeyReport(void) {
  int k1 = -1, k2 = -1;
  sys_last_scan(&k1, &k2);                      // Keys down at the last keyboard scan; a code below 1 means an empty slot
  int key1 = (k1 > 0) ? (k1 & 0xFF) : 0xFF, key2 = (k2 > 0) ? (k2 & 0xFF) : 0xFF;
  char line[20];

  if(key1 == reportedKey1 && key2 == reportedKey2) {
    return;
  }
  GDateTime *now = g_date_time_new_now_local();
  uint32_t centiseconds = ((uint32_t)g_date_time_get_minute(now) * 60u + (uint32_t)g_date_time_get_second(now)) * 100u + (uint32_t)(g_date_time_get_microsecond(now) / 10000);
  g_date_time_unref(now);
  int n = snprintf(line, sizeof(line), "K %02x %02x %06lx\n", (unsigned)key1, (unsigned)key2, (unsigned long)centiseconds);
  if(putOnChannel(0, line, n, 0)) {
    reportedKey1 = key1;
    reportedKey2 = key2;
  }
}


static void pollPort(void) {
  uint8_t received[64];
  char line[USIN_CHAN_SIZE + 1];
  uint8_t overflow;
  int n;

  if(!portEnabled) {
    return;
  }
  if(releasePending) {
    releasePending = 0;
    key_push(KEY_RELEASE);
  }
  tport_task();
  while((n = tport_rx(received, sizeof(received))) > 0) {
    for(int i = 0; i < n; i++) {
      if(received[i] >= US_CHAN0_CHAR && received[i] < US_CHAN0_CHAR + NUMBER_OF_OUTPUT_CHANNELS) {
        inputChannel = (uint8_t)(received[i] - US_CHAN0_CHAR);
      }
      else if(inputChannel < NUMBER_OF_INPUT_CHANNELS) { // Channels 4 to 10 have no input FIFO
        inputByte(&console->fifo[inputChannel], received[i]);
      }
    }
  }
  while((n = serialReadLine(0, (uint8_t *)line, USIN_CHAN_SIZE, &overflow)) != 0) {
    if(n < 0) {
      serialReadLine(0, NULL, USIN_CHAN_SIZE, NULL);
      continue;
    }
    if(overflow || line[n - 1] != US_LINEEND_CHAR) {
      continue;
    }
    line[n - 1] = 0;
    channel0Command(line);
  }
  while(serialReadLine(1, NULL, USIN_CHAN_SIZE, NULL) != 0) { // Channel 1 is the DMCP5 system input, not used in the simulator
  }
  if(sendKeys && tport_connected()) {
    sendKeyReport();
  }
  if(sendLcd) {
    if(scanRow < 0 && sys_current_ms() - lastScanStart >= LCD_SCAN_MS) {
      scanRow = 0;
      lastScanStart = sys_current_ms();
    }
    if(scanRow >= 0) {
      sendLcdRows();
    }
  }
}


void usb_serial_write(uint8_t chan_nr, const char *buf, int len) {
  g_rec_mutex_lock(&usbconMutex);
  serialWrite(chan_nr, buf, len);
  g_rec_mutex_unlock(&usbconMutex);
}


int usb_serial_read_line(uint8_t chan_nr, uint8_t *buf, int buflen, uint8_t *is_overflow) {
  g_rec_mutex_lock(&usbconMutex);
  int n = serialReadLine(chan_nr, buf, buflen, is_overflow);
  g_rec_mutex_unlock(&usbconMutex);
  return n;
}


int usb_serial_ioctl(int op, int val) {
  g_rec_mutex_lock(&usbconMutex);
  int result = serialIoctl(op, val);
  g_rec_mutex_unlock(&usbconMutex);
  return result;
}


void usbconPoll(void) {
  g_rec_mutex_lock(&usbconMutex);
  pollPort();
  g_rec_mutex_unlock(&usbconMutex);
}
