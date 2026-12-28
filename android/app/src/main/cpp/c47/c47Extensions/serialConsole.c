// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file serialConsole.c
 * The C47 side of the USB serial console.
 * FLAG_SERCON (S.CON) switches the console on and off through SERIO_IS_ENABLED. On the calculator the console is part of the DMCP5 firmware, version 3.58 or newer.
 * In the simulator it is emulated by src/c47/c47Extensions/usbcon.c, which uses the pseudo-terminal and the TCP port of src/c47-gtk/hal/tport.c.
 * S.MOD selects what is streamed to the PC, one bit per stream:
 *   1 (USBMOD_LCD): the screen rows, on channel 0
 *   2 (USBMOD_KEYS): the key reports, on channel 0
 *   4 (USBMOD_PRINTF): the printf output, on channel 1
 *   8 (USBMOD_IR): a copy of the bytes sent to the IR printer, on channel 10 (SERCON_IR_CHANNEL)
 * The default of S.MOD is 3, the screen and the keys.
 * DMCP5 3.58 does not support SERIO_SEND_IR (it returns SER_IOCTL_INVALID), so serialConsoleIrByte() makes the copy of the printer bytes.
 * The PC sends the commands V, L and K on channel 0. The firmware handles them, and usbcon.c does so in the simulator.
 * S.SEND sends lines on channels 2 to 9, and S.RCV takes lines from channel 2 or 3; text is sent as UTF-8.
 * The PC can also send the requests V, X and M on channel 3. serialConsoleRequestPoll() answers them on the same channel.
 ***********************************************/

#include "c47.h"
#include "version.h"

#if defined(SERIAL_CONSOLE_AVAILABLE)
  #define PRINTF_BYTES      128                  // The longest printf line sent on channel 1, its final '\n' included
  #define IR_LINE_BYTES     60                   // Printer bytes per "IR" line: "IR ", 120 hexadecimal digits and '\n' make 124 bytes, one usb_serial_write

  static uint8_t irBytes[IR_LINE_BYTES];         // Printer bytes collected for the next "IR" line
  static uint8_t irByteCount;
#endif // SERIAL_CONSOLE_AVAILABLE


/********************************************//**
 * \brief Copies FLAG_SERCON to SERIO_IS_ENABLED, and the bits of S.MOD to SERIO_SEND_LCD, SERIO_SEND_KEYS and SERIO_SEND_PRINTF
 *
 * \return void
 ***********************************************/
void serialConsoleApply(void) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    usb_serial_ioctl(SERIO_IS_ENABLED, getSystemFlag(FLAG_SERCON) ? 1 : 0);
    usb_serial_ioctl(SERIO_SEND_LCD, (usbMode & USBMOD_LCD) ? 1 : 0);
    usb_serial_ioctl(SERIO_SEND_KEYS, (usbMode & USBMOD_KEYS) ? 1 : 0);
    usb_serial_ioctl(SERIO_SEND_PRINTF, (usbMode & USBMOD_PRINTF) ? 1 : 0);
  #endif // SERIAL_CONSOLE_AVAILABLE
}


/********************************************//**
 * \brief Switches the console off and on again when the USB cable is plugged in while FLAG_SERCON is set
 *
 * On a DM42n with DMCP5 3.58, a console switched on without a cable does not create the port when the cable is plugged in later. Switching the console off and on
 * again creates it.
 * checkBattery() calls this function when the power changes from battery to USB.
 *
 * \return void
 ***********************************************/
void serialConsoleCableIn(void) {
  #if defined(SERIAL_CONSOLE_AVAILABLE) && defined(DMCP_BUILD)
    if(getSystemFlag(FLAG_SERCON)) {
      usb_serial_ioctl(SERIO_IS_ENABLED, 0);
      usb_serial_ioctl(SERIO_IS_ENABLED, 1);
    }
  #endif // SERIAL_CONSOLE_AVAILABLE && DMCP_BUILD
}


/********************************************//**
 * \brief Copies the printf switch and the console switch of the firmware back into S.MOD and FLAG_SERCON after the DMCP menu, which can change both
 *
 * A value is used only when usb_serial_ioctl() returns 0 or 1.
 *
 * \return void
 ***********************************************/
void serialConsoleReadDmcp(void) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    int sendPrintf = usb_serial_ioctl(SERIO_SEND_PRINTF, SER_IOCTL_READ);
    int enabled = usb_serial_ioctl(SERIO_IS_ENABLED, SER_IOCTL_READ);

    if(sendPrintf == 0 || sendPrintf == 1) {
      usbMode = (uint8_t)((usbMode & ~USBMOD_PRINTF) | (sendPrintf ? USBMOD_PRINTF : 0));
    }
    if(enabled == 1) {
      setSystemFlag(FLAG_SERCON);
    }
    else if(enabled == 0) {
      clearSystemFlag(FLAG_SERCON);
    }
  #endif // SERIAL_CONSOLE_AVAILABLE
}


void fnUsbMode(uint16_t regist) {
  uint32_t value;
  if(getRegisterAsUint32Param(regist, &value) && value <= USBMOD_MAX) {
    usbMode = (uint8_t)value;
    serialConsoleApply();
    temporaryInformation = TI_USB_MODE;
  }
  else if(lastErrorCode == ERROR_NONE) {
    displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
  }
}


void fnGetUsbMode(uint16_t unusedButMandatoryParameter) {
  uint32_t numberOfBits = 4 + (shortIntegerMode != SIM_UNSIGN);                 // One bit per stream, and one more for the sign bit in a signed mode

  if(numberOfBits > shortIntegerWordSize) {
    displayCalcErrorMessage(ERROR_WORD_SIZE_TOO_SMALL, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      sprintf(errorMessage, "S.MOD# takes %u bits, the word size is %u", (unsigned)numberOfBits, (unsigned)shortIntegerWordSize);
      moreInfoOnError("In function fnGetUsbMode:", errorMessage, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return;
  }
  liftStack();
  convertUInt64ToShortIntegerRegister(0, usbMode, 2, REGISTER_X);
  setSystemFlag(FLAG_ASLIFT);
  temporaryInformation = TI_USB_MODE;
}


void fnUsbModeBit(uint16_t bit) {
  usbMode ^= (uint8_t)bit;
  serialConsoleApply();
  temporaryInformation = TI_USB_MODE_ONLY;                                      // A check box sets S.MOD directly, X is not used, so X is not shown
}


void serialConsoleIrByte(uint8_t byte) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    static const char hexDigit[] = "0123456789abcdef";

    if(!(usbMode & USBMOD_IR)) {
      return;
    }
    irBytes[irByteCount++] = byte;
    if(irByteCount < IR_LINE_BYTES && byte != '\n' && byte != 0x04) {
      return;
    }
    if(usb_serial_ioctl(SERIO_IS_CONNECTED, SER_IOCTL_READ) == 1) {
      char line[3 + 2 * IR_LINE_BYTES + 1];
      int length = 0;
      line[length++] = 'I';
      line[length++] = 'R';
      line[length++] = ' ';
      for(int i = 0; i < irByteCount; i++) {
        line[length++] = hexDigit[irBytes[i] >> 4];
        line[length++] = hexDigit[irBytes[i] & 15];
      }
      line[length++] = US_LINEEND_CHAR;
      usb_serial_write(SERCON_IR_CHANNEL, line, length);
    }
    irByteCount = 0;
  #endif // SERIAL_CONSOLE_AVAILABLE
}


#if defined(SERIAL_CONSOLE_AVAILABLE)
  int serialConsoleIsOn(void) {
    return usb_serial_ioctl(SERIO_IS_ENABLED, SER_IOCTL_READ) == 1;
  }
#endif // SERIAL_CONSOLE_AVAILABLE


/********************************************//**
 * \brief Sends one printf as a line on channel 1, when SERIO_SEND_PRINTF is on and the PC has the port open
 *
 * The text is cut to PRINTF_BYTES - 2 bytes, and a '\n' is added when the text does not end with one.
 *
 * \param[in] format const char*
 * \param[in] arguments va_list
 * \return void
 ***********************************************/
void serialConsolePrintf(const char *format, va_list arguments) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    if(usb_serial_ioctl(SERIO_SEND_PRINTF, SER_IOCTL_READ) != 1 || usb_serial_ioctl(SERIO_IS_CONNECTED, SER_IOCTL_READ) != 1) {
      return;
    }
    char text[PRINTF_BYTES];
    int length = vsnprintf(text, PRINTF_BYTES - 1, format, arguments);
    if(length <= 0) {
      return;
    }
    if(length > PRINTF_BYTES - 2) {
      length = PRINTF_BYTES - 2;
    }
    if(text[length - 1] != US_LINEEND_CHAR) {
      text[length++] = US_LINEEND_CHAR;
    }
    usb_serial_write(US_PRINTF_CHANNEL, text, length);
  #endif // SERIAL_CONSOLE_AVAILABLE
}


#if defined(SERIAL_CONSOLE_AVAILABLE)
  /********************************************//**
   * \brief Shows or hides the serial I/O annunciator and redraws the status bar, as setPrinterSBI() does for the printer annunciator
   *
   * \param[in] status bool_t true shows the annunciator, false hides it
   * \return void
   ***********************************************/
  static void setSerialIOSBI(bool_t status) {
    serialIOIconEnabled = status;
    setSystemFlagChanged(SETTING_SIOICON);
    refreshStatusBar();
  }
#endif // SERIAL_CONSOLE_AVAILABLE




#if defined(SERIAL_CONSOLE_AVAILABLE)
  /********************************************//**
   * \brief Returns true when the serial console is on, and shows an I/O error when it is off
   *
   * \param[in] function const char* The first line of the error detail
   * \return bool_t true when the console is on
   ***********************************************/
  static bool_t serialConsoleEnabled(const char *function) {
    if(usb_serial_ioctl(SERIO_IS_ENABLED, SER_IOCTL_READ) == 1) {
      return true;
    }
    displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError(function, "the serial console is off.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    return false;
  }


  /********************************************//**
   * \brief Shows the I/O error of a receive when no line is waiting
   *
   * \param[in] function const char* The first line of the error detail
   * \return void
   ***********************************************/
  static void noLineWaiting(const char *function) {
    displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError(function, "no line is waiting on the serial console.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }


  static uint8_t heldLine[SERCON_HELD_LINES][USIN_CHAN_SIZE + 1];  // Lines of SERCON_REQUEST_CHANNEL that are not requests, kept for S.RCV and S.RCV_p
  static int32_t heldLength[SERCON_HELD_LINES];  // Length of each kept line, or SERCON_LINE_DROPPED
  static uint8_t heldFirst = 0;                  // Index of the oldest kept line
  static uint8_t heldCount = 0;                  // Number of kept lines, 0 to SERCON_HELD_LINES
  #if defined(OPTION_T47REMOTE)
    static bool_t heldSkip = false;              // Set while a T47 request S or G takes its lines directly: takeLine() then takes them from the input FIFO and leaves the kept lines
  #endif // OPTION_T47REMOTE


  /********************************************//**
   * \brief Takes the oldest complete line from the input FIFO of a channel, and removes its '\n' and a '\r' before it
   *
   * A line longer than the FIFO, or cut by an overflow, is dropped, and the caller reports it.
   *
   * \param[in] channel uint16_t 2 or 3
   * \param[out] line uint8_t* USIN_CHAN_SIZE + 1 bytes, the line ending in a 0 byte
   * \return int32_t The length of the line, -1 when no complete line is waiting, or SERCON_LINE_DROPPED when the line was dropped
   ***********************************************/
  static int32_t readFifoLine(uint16_t channel, uint8_t *line) {
    for(int i = 0; i < USIN_MAX_READLINES; i++) {
      uint8_t overflow = 0;
      if(usb_serial_ioctl(SERIO_LINE_READY, channel) <= 0) {
        break;
      }
      int n = usb_serial_read_line((uint8_t)channel, line, USIN_CHAN_SIZE, &overflow);
      if(n == 0) {
        break;
      }
      if(n < 0) {
        usb_serial_read_line((uint8_t)channel, NULL, USIN_CHAN_SIZE, NULL);  // The line is longer than the FIFO and is discarded
        return SERCON_LINE_DROPPED;
      }
      if(overflow || line[n - 1] != US_LINEEND_CHAR) {
        return SERCON_LINE_DROPPED;                                        // The line was cut by an overflow
      }
      line[--n] = 0;
      if(n > 0 && line[n - 1] == '\r') {
        line[--n] = 0;
      }
      return n;
    }
    return -1;
  }


  /********************************************//**
   * \brief Returns the oldest complete line waiting on an input channel, without its '\n' and a '\r' before it
   *
   * On SERCON_REQUEST_CHANNEL the lines kept by serialConsoleRequestPoll() come first, oldest first, and then the lines of the input FIFO.
   *
   * \param[in] channel uint16_t 2 or 3
   * \param[out] line uint8_t* USIN_CHAN_SIZE + 1 bytes, the line ending in a 0 byte
   * \return int32_t The length of the line, -1 when no complete line is waiting, or SERCON_LINE_DROPPED when the line was dropped
   ***********************************************/
  static int32_t takeLine(uint16_t channel, uint8_t *line) {
    #if defined(OPTION_T47REMOTE)
      bool_t keptFirst = !heldSkip;
    #else // !OPTION_T47REMOTE
      bool_t keptFirst = true;
    #endif // OPTION_T47REMOTE
    if(channel == SERCON_REQUEST_CHANNEL && heldCount > 0 && keptFirst) {
      int32_t length = heldLength[heldFirst];
      if(length >= 0) {
        xcopy(line, heldLine[heldFirst], length + 1);
      }
      heldFirst = (heldFirst + 1) % SERCON_HELD_LINES;
      heldCount--;
      return length;
    }
    return readFifoLine(channel, line);
  }


  /********************************************//**
   * \brief Returns the value of a hexadecimal digit
   *
   * \param[in] digit uint8_t
   * \return int32_t 0 to 15, or -1 when the byte is not a hexadecimal digit
   ***********************************************/
  static int32_t hexValue(uint8_t digit) {
    if(digit >= '0' && digit <= '9') {
      return digit - '0';
    }
    if(digit >= 'a' && digit <= 'f') {
      return digit - 'a' + 10;
    }
    if(digit >= 'A' && digit <= 'F') {
      return digit - 'A' + 10;
    }
    return -1;
  }


  /********************************************//**
   * \brief Converts a real to a byte
   *
   * \param[in] value const real34_t*
   * \return int32_t 0 to 255, or -1 when the value is not an integer from 0 to 255
   ***********************************************/
  static int32_t real34ToByte(const real34_t *value) {
    if(real34IsSpecial(value) || !real34IsAnInteger(value) || (real34IsNegative(value) && !real34IsZero(value))) {
      return -1;
    }
    real34_t limit;
    int32ToReal34(255, &limit);
    if(real34CompareGreaterThan(value, &limit)) {
      return -1;
    }
    return (int32_t)real34ToUInt32(value);
  }


  /********************************************//**
   * \brief Adds one byte, as two hexadecimal digits, to a line of S.SEND_b, and sends the part of the line built so far when the buffer is full
   *
   * \param[in] channel uint16_t
   * \param[in,out] part uint8_t* SERCON_WRITE_MAX bytes
   * \param[in,out] length int32_t* The number of bytes in part
   * \param[in] byte uint8_t
   * \return void
   ***********************************************/
  static void appendHexByte(uint16_t channel, uint8_t *part, int32_t *length, uint8_t byte) {
    static const char hexDigit[] = "0123456789abcdef";
    if(*length > SERCON_WRITE_MAX - 2) {
      usb_serial_write((uint8_t)channel, (const char *)part, *length);
      usbconPoll();
      *length = 0;
    }
    part[(*length)++] = hexDigit[byte >> 4];
    part[(*length)++] = hexDigit[byte & 0x0f];
  }
#endif // SERIAL_CONSOLE_AVAILABLE


#if defined(SERIAL_CONSOLE_AVAILABLE)
  /********************************************//**
   * \brief Converts received UTF-8 text to a C47 string and puts it in X, after lifting the stack
   *
   * \param[in] utf8 const uint8_t* The received text, ending in a 0 byte
   * \param[in] text char* Buffer for the C47 string, TMP_STR_LENGTH - (USIN_CHAN_SIZE + 1) bytes
   * \return bool_t false when the text is too long for a string register; the error is then shown
   ***********************************************/
  static bool_t receivedTextToX(const uint8_t *utf8, char *text) {
    utf8ToStringWithLength(utf8, text, TMP_STR_LENGTH - (USIN_CHAN_SIZE + 1));
    int32_t length = stringByteLength(text);
    if(length >= MAX_STRING_BYTE_LENGTH) {
      displayCalcErrorMessage(ERROR_STRING_WOULD_BE_TOO_LONG, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbReceive:", "the text is longer than a string register takes.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return false;
    }
    liftStack();
    reallocateRegister(REGISTER_X, dtString, TO_BLOCKS(length + 1), amNone);
    xcopy(REGISTER_STRING_DATA(REGISTER_X), text, length + 1);
    return true;
  }
#endif // SERIAL_CONSOLE_AVAILABLE



void fnUsbSendBytes(uint16_t channel) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    uint32_t dataType = getRegisterDataType(REGISTER_X);
    int32_t byteCount = 0;
    int32_t singleByte = -1;

    switch(dataType) {
      case dtShortInteger: {
        byteCount = (shortIntegerWordSize + 7) / 8;
        break;
      }
      case dtLongInteger: {
        longInteger_t value;
        convertLongIntegerRegisterToLongInteger(REGISTER_X, value);
        if(!longIntegerIsNegative(value) && longIntegerCompareUInt(value, 255) <= 0) {
          longIntegerToUInt32(value, singleByte);
        }
        longIntegerFree(value);
        byteCount = 1;
        break;
      }
      case dtReal34: {
        singleByte = real34ToByte(REGISTER_REAL34_DATA(REGISTER_X));
        byteCount = 1;
        break;
      }
      case dtReal34Matrix: {
        real34Matrix_t matrix;
        linkToRealMatrixRegister(REGISTER_X, &matrix);
        byteCount = matrix.header.matrixRows * matrix.header.matrixColumns;
        for(int32_t i = 0; i < byteCount; i++) {
          if(real34ToByte(&matrix.matrixElements[i]) < 0) {
            singleByte = -2;
            break;
          }
        }
        break;
      }
      default: {
        displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          moreInfoOnError("In function fnUsbSendBytes:", "X is not a short integer, a long integer, a real or a real matrix.", NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        return;
      }
    }

    if((dataType == dtLongInteger || dataType == dtReal34) ? singleByte < 0 : singleByte == -2) {
      displayCalcErrorMessage(ERROR_OUT_OF_RANGE, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbSendBytes:", "a byte is an integer from 0 to 255.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }

    usbconPoll();
    if(usb_serial_ioctl(SERIO_IS_ACTIVE, SER_IOCTL_READ) <= 0 || usb_serial_ioctl(SERIO_IS_CONNECTED, SER_IOCTL_READ) <= 0) {
      displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbSendBytes:", "the serial console is off, or no host has the port open.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }

    // The line is sent in parts of at most SERCON_WRITE_MAX bytes, one usb_serial_write per part
    uint8_t part[SERCON_WRITE_MAX];
    int32_t length = 0;
    part[length++] = SERCON_BYTES_CHAR;
    setSerialIOSBI(true);
    if(dataType == dtShortInteger) {
      uint64_t value = *(REGISTER_SHORT_INTEGER_DATA(REGISTER_X)) & shortIntegerMask;
      for(int32_t i = byteCount - 1; i >= 0; i--) {
        appendHexByte(channel, part, &length, (uint8_t)(value >> (8 * i)));
      }
    }
    else if(dataType == dtReal34Matrix) {
      real34Matrix_t matrix;
      linkToRealMatrixRegister(REGISTER_X, &matrix);
      for(int32_t i = 0; i < byteCount; i++) {
        appendHexByte(channel, part, &length, (uint8_t)real34ToByte(&matrix.matrixElements[i]));
      }
    }
    else {
      appendHexByte(channel, part, &length, (uint8_t)singleByte);
    }
    if(length == SERCON_WRITE_MAX) {
      usb_serial_write((uint8_t)channel, (const char *)part, length);
      usbconPoll();
      length = 0;
    }
    part[length++] = US_LINEEND_CHAR;
    usb_serial_write((uint8_t)channel, (const char *)part, length);
    usbconPoll();
    setSerialIOSBI(false);
  #else // !SERIAL_CONSOLE_AVAILABLE
    displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function fnUsbSendBytes:", "this build has no serial console.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  #endif // SERIAL_CONSOLE_AVAILABLE
}




#if defined(SERIAL_CONSOLE_AVAILABLE)
  /********************************************//**
   * \brief Adds one byte to a line, and sends the part of the line built so far when the buffer is full
   *
   * Some bytes would end the line or switch the channel on the wire: '\n', 0x0f (US_OVERFLOW_CHAR) and the channel bytes 0x10 to 0x1a. These bytes are left out.
   *
   * \param[in] channel uint16_t
   * \param[in,out] part uint8_t* SERCON_WRITE_MAX bytes
   * \param[in,out] length int32_t* The number of bytes in part
   * \param[in] byte uint8_t
   * \return void
   ***********************************************/
  static void appendLineByte(uint16_t channel, uint8_t *part, int32_t *length, uint8_t byte) {
    if(byte == US_LINEEND_CHAR || (byte >= US_OVERFLOW_CHAR && byte <= US_CHAN0_CHAR + 10)) {
      return;
    }
    if(*length == SERCON_WRITE_MAX) {
      usb_serial_write((uint8_t)channel, (const char *)part, *length);
      usbconPoll();
      *length = 0;
    }
    part[(*length)++] = byte;
  }


  /********************************************//**
   * \brief Sends one line of a value: SERCON_TYPED_CHAR, the type tag and a space when there is a tag, then the text and '\n'
   *
   * \param[in] channel uint16_t
   * \param[in] type const char* The type tag, or NULL for a line with one matrix element
   * \param[in] text const char*
   * \return void
   ***********************************************/
  static void sendTypedLine(uint16_t channel, const char *type, const char *text) {
    uint8_t part[SERCON_WRITE_MAX];
    int32_t length = 0;

    part[length++] = SERCON_TYPED_CHAR;
    if(type != NULL) {
      for(; *type != 0; type++) {
        appendLineByte(channel, part, &length, (uint8_t)*type);
      }
      appendLineByte(channel, part, &length, ' ');
    }
    for(; *text != 0; text++) {
      appendLineByte(channel, part, &length, (uint8_t)*text);
    }
    if(length == SERCON_WRITE_MAX) {
      usb_serial_write((uint8_t)channel, (const char *)part, length);
      usbconPoll();
      length = 0;
    }
    part[length++] = US_LINEEND_CHAR;
    usb_serial_write((uint8_t)channel, (const char *)part, length);
    usbconPoll();
  }


  /********************************************//**
   * \brief Waits up to SERCON_LINE_WAIT_MS for a complete line on an input channel, and returns it
   *
   * \param[in] channel uint16_t 2 or 3
   * \param[out] line uint8_t* USIN_CHAN_SIZE + 1 bytes
   * \return int32_t The length of the line, or -1 when no line arrived in time
   ***********************************************/
  static int32_t waitLine(uint16_t channel, uint8_t *line) {
    uint32_t start = getUptimeMs();
    int32_t length;

    while((length = takeLine(channel, line)) == -1) {
      if(getUptimeMs() - start > SERCON_LINE_WAIT_MS) {
        return -1;
      }
      #if defined(DMCP_BUILD)
        sys_delay(1);
      #endif // DMCP_BUILD
      usbconPoll();
    }
    return length;
  }


  /********************************************//**
   * \brief Returns the text of a line after its SERCON_TYPED_CHAR, when the line starts with one
   *
   * \param[in] line uint8_t*
   * \return char*
   ***********************************************/
  static char *typedLineText(uint8_t *line) {
    return (char *)(line[0] == SERCON_TYPED_CHAR ? line + 1 : line);
  }


  /********************************************//**
   * \brief Sends the line SERCON_TYPED_CHAR "ERR" and the reason in place of an OK; the PC then stops sending and shows the reason
   *
   * \param[in] channel uint16_t
   * \param[in] reason const char*
   * \return void
   ***********************************************/
  static void refuseLine(uint16_t channel, const char *reason) {
    sendTypedLine(channel, "ERR", reason);
  }


  /********************************************//**
   * \brief Reports a missing line on the calculator and to the PC: a line dropped because it was longer than the FIFO, or a line that did not arrive in time
   *
   * \param[in] channel uint16_t
   * \param[in] length int32_t SERCON_LINE_DROPPED, or -1 for a line that did not arrive in time
   * \param[in] function const char* The first line of the error detail
   * \param[in] late const char* The error detail for a line that did not arrive in time
   * \return void
   ***********************************************/
  static void lineMissing(uint16_t channel, int32_t length, const char *function, const char *late) {
    if(length == SERCON_LINE_DROPPED) {
      displayCalcErrorMessage(ERROR_INVALID_CORRUPTED_DATA, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError(function, "a line longer than the 256 byte input FIFO was dropped.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      refuseLine(channel, "a line longer than 256 bytes was dropped");
      return;
    }
    displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError(function, late, NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
    refuseLine(channel, "a line did not come in time");
  }
#endif // SERIAL_CONSOLE_AVAILABLE


#if defined(SERIAL_CONSOLE_AVAILABLE)
  /********************************************//**
   * \brief Sends X in the format of the state file: one line with SERCON_TYPED_CHAR, the type tag and the value, and for a matrix one more line per element
   *
   * \param[in] channel uint16_t
   * \return void
   ***********************************************/
  static void sendValue(uint16_t channel) {
    uint32_t dataType = getRegisterDataType(REGISTER_X);

    if(dataType != dtReal34 && dataType != dtComplex34 && dataType != dtLongInteger && dataType != dtShortInteger && dataType != dtTime && dataType != dtDate
       && dataType != dtReal34Matrix && dataType != dtComplex34Matrix
       #if defined(OPTION_UNIT_ALGEBRA)
         && dataType != dtUnitReal34
       #endif // OPTION_UNIT_ALGEBRA
      ) {
      displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbSend:", "X is not a value of the stack in the state file.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }

    const char *value;
    const char *type = registerToTypedLine(REGISTER_X, &value);
    sendTypedLine(channel, type, value);
    if(dataType == dtReal34Matrix || dataType == dtComplex34Matrix) {
      char element[100];
      uint32_t elements = (uint32_t)REGISTER_MATRIX_HEADER(REGISTER_X)->matrixRows * REGISTER_MATRIX_HEADER(REGISTER_X)->matrixColumns;
      for(uint32_t i = 0; i < elements; i++) {
        matrixElementToTypedLine(REGISTER_X, i, element);
        sendTypedLine(channel, NULL, element);
      }
    }
  }


  /********************************************//**
   * \brief Converts the hexadecimal digits of a line of bytes into bytes, two digits per byte; spaces between the digits are ignored
   *
   * \param[in] digits const uint8_t*
   * \param[in] length int32_t
   * \param[out] bytes uint8_t* Buffer for length / 2 bytes
   * \return int32_t The number of bytes, or -1 when a character is not a hexadecimal digit or the number of digits is odd
   ***********************************************/
  static int32_t hexToBytes(const uint8_t *digits, int32_t length, uint8_t *bytes) {
    int32_t byteCount = 0;
    int32_t high = -1;

    for(int32_t i = 0; i < length; i++) {
      if(digits[i] == ' ') {
        continue;
      }
      int32_t digit = hexValue(digits[i]);
      if(digit < 0) {
        return -1;
      }
      if(high < 0) {
        high = digit;
      }
      else {
        bytes[byteCount++] = (uint8_t)((high << 4) | digit);
        high = -1;
      }
    }
    return high < 0 ? byteCount : -1;
  }


  /********************************************//**
   * \brief Lifts the stack and moves TEMP_REGISTER_1 to X by exchanging the register headers, as fnSwapXY() does for X and Y. A matrix is not copied, so it takes
   * RAM only once.
   *
   * \return void
   ***********************************************/
  static void tempRegisterToX(void) {
    liftStack();
    registerHeader_t received = globalRegister[TEMP_REGISTER_1];
    globalRegister[TEMP_REGISTER_1] = globalRegister[REGISTER_X];
    globalRegister[REGISTER_X] = received;
    reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
  }


  /********************************************//**
   * \brief Shows the error for a line of bytes that is not made of pairs of hexadecimal digits, or that does not have the number of bytes given in its header
   *
   * \return void
   ***********************************************/
  static void badBytes(void) {
    displayCalcErrorMessage(ERROR_INVALID_CORRUPTED_DATA, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function fnUsbReceive:", "the line is not bytes as pairs of hexadecimal digits, or not the bytes its header announced.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }


  /********************************************//**
   * \brief Puts the bytes of a line, after its SERCON_BYTES_CHAR, in X as a 1 by n real vector
   *
   * A line with "#" and a number from 1 to SERCON_HEADER_MAX is a header: the bytes then come on the following lines, up to 126 bytes per line. After the header and
   * after each line, the function sends SERCON_TYPED_CHAR "OK" on the channel and waits up to SERCON_LINE_WAIT_MS for the next line.
   *
   * \param[in] channel uint16_t
   * \param[in,out] line uint8_t* The line after SERCON_BYTES_CHAR, in tmpString; also the buffer for the following lines
   * \param[in] length int32_t
   * \return void
   ***********************************************/
  static void receiveBytes(uint16_t channel, uint8_t *line, int32_t length) {
    uint8_t *bytes = (uint8_t *)tmpString + USIN_CHAN_SIZE + 1;
    real34Matrix_t vector;

    if(length > 1 && line[0] == '#') {
      uint32_t count = 0;
      for(int32_t i = 1; i < length; i++) {
        if(line[i] < '0' || line[i] > '9' || count > SERCON_HEADER_MAX) {
          count = 0;
          break;
        }
        count = 10 * count + (line[i] - '0');
      }
      if(count == 0 || count > SERCON_HEADER_MAX) {
        if(line[1] == 'P') {
          displayCalcErrorMessage(ERROR_INVALID_CORRUPTED_DATA, ERR_REGISTER_LINE);
          #if (EXTRA_INFO_ON_CALC_ERROR == 1)
            moreInfoOnError("In function fnUsbReceive:", "the line is the header of a program: S.RCVp takes a program.", NULL, NULL);
          #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
          refuseLine(channel, "a program: run S.RCVp");
          return;
        }
        badBytes();
        refuseLine(channel, "not a header of bytes");
        return;
      }
      if(!initMatrixRegister(TEMP_REGISTER_1, 1, (uint16_t)count, false)) {
        reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
        displayCalcErrorMessage(ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          moreInfoOnError("In function fnUsbReceive:", "not enough memory for the vector.", NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        refuseLine(channel, "not enough memory");
        return;
      }
      sendTypedLine(channel, NULL, "OK");
      for(uint32_t received = 0; received < count; ) {
        int32_t lineLength = waitLine(channel, line);
        if(lineLength < 0) {
          reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
          lineMissing(channel, lineLength, "In function fnUsbReceive:", "a line of bytes did not come in time.");
          return;
        }
        int32_t skip = (lineLength > 0 && line[0] == SERCON_BYTES_CHAR) ? 1 : 0;
        int32_t byteCount = hexToBytes(line + skip, lineLength - skip, bytes);
        if(byteCount <= 0 || received + byteCount > count) {
          reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
          badBytes();
          refuseLine(channel, "not the bytes of the header");
          return;
        }
        linkToRealMatrixRegister(TEMP_REGISTER_1, &vector);
        for(int32_t i = 0; i < byteCount; i++) {
          uInt32ToReal34(bytes[i], &vector.matrixElements[received + i]);
        }
        received += byteCount;
        sendTypedLine(channel, NULL, "OK");
      }
      tempRegisterToX();
      return;
    }

    int32_t byteCount = hexToBytes(line, length, bytes);
    if(byteCount <= 0) {
      badBytes();
      refuseLine(channel, "not bytes as hexadecimal digits");
      return;
    }
    liftStack();
    if(!initMatrixRegister(REGISTER_X, 1, (uint16_t)byteCount, false)) {
      displayCalcErrorMessage(ERROR_NOT_ENOUGH_MEMORY_FOR_NEW_MATRIX, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbReceive:", "not enough memory for the vector.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      refuseLine(channel, "not enough memory");
      return;
    }
    linkToRealMatrixRegister(REGISTER_X, &vector);
    for(int32_t i = 0; i < byteCount; i++) {
      uInt32ToReal34(bytes[i], &vector.matrixElements[i]);
    }
    sendTypedLine(channel, NULL, "OK");
  }


  /********************************************//**
   * \brief Puts in X a value sent in the format of the state file: the line after its SERCON_TYPED_CHAR, and for a matrix the element lines that follow
   *
   * After each line the function sends SERCON_TYPED_CHAR "OK" on the channel, and for a matrix it waits up to SERCON_LINE_WAIT_MS for each element line. The value
   * is built in TEMP_REGISTER_1 and moved to X only when it is complete.
   *
   * \param[in] channel uint16_t
   * \param[in,out] line uint8_t* The first line, in tmpString; also the buffer for the element lines
   * \return void
   ***********************************************/
  static void receiveValue(uint16_t channel, uint8_t *line) {
    uint32_t elements = 0;

    if(!typedLineToRegister(TEMP_REGISTER_1, typedLineText(line), &elements)) {
      reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
      if(lastErrorCode == ERROR_NONE) {
        displayCalcErrorMessage(ERROR_INVALID_CORRUPTED_DATA, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          moreInfoOnError("In function fnUsbReceive:", "the line is not a type tag of the state file and its value.", NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      }
      refuseLine(channel, "not a value");
      return;
    }
    sendTypedLine(channel, NULL, "OK");
    for(uint32_t i = 0; i < elements; i++) {
      int32_t lineLength = waitLine(channel, line);
      if(lineLength < 0) {
        reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
        lineMissing(channel, lineLength, "In function fnUsbReceive:", "a matrix element line did not come in time.");
        return;
      }
      typedLineToMatrixElement(TEMP_REGISTER_1, i, typedLineText(line));
      sendTypedLine(channel, NULL, "OK");
    }
    tempRegisterToX();
  }
#endif // SERIAL_CONSOLE_AVAILABLE


void fnUsbSend(uint16_t channel) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    usbconPoll();
    if(usb_serial_ioctl(SERIO_IS_ACTIVE, SER_IOCTL_READ) <= 0 || usb_serial_ioctl(SERIO_IS_CONNECTED, SER_IOCTL_READ) <= 0) {
      displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbSend:", "the serial console is off, or no host has the port open.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }

    if(getRegisterDataType(REGISTER_X) != dtString) {
      setSerialIOSBI(true);
      sendValue(channel);
      setSerialIOSBI(false);
      return;
    }

    // The UTF-8 bytes of a string of MAX_STRING_BYTE_LENGTH bytes fit in tmpString. Some bytes would end the line or switch the channel on the wire: '\n', 0x0f
    // (US_OVERFLOW_CHAR) and the channel bytes 0x10 to 0x1a. They are removed before the final '\n' is added.
    // SERCON_BYTES_CHAR and SERCON_TYPED_CHAR are removed too, so that a line of text never starts like a line of bytes or a line with a value.
    uint8_t *line = (uint8_t *)tmpString;
    int32_t length = 0;
    stringToUtf8(REGISTER_STRING_DATA(REGISTER_X), line);
    for(int32_t i = 0; line[i] != 0; i++) {
      if(line[i] != US_LINEEND_CHAR && line[i] != SERCON_BYTES_CHAR && line[i] != SERCON_TYPED_CHAR && (line[i] < US_OVERFLOW_CHAR || line[i] > US_CHAN0_CHAR + 10)) {
        line[length++] = line[i];
      }
    }
    line[length++] = US_LINEEND_CHAR;

    setSerialIOSBI(true);
    for(int32_t sent = 0; sent < length; sent += SERCON_WRITE_MAX) {
      usb_serial_write((uint8_t)channel, (const char *)line + sent, min(length - sent, SERCON_WRITE_MAX));
      usbconPoll();
    }
    setSerialIOSBI(false);
  #else // !SERIAL_CONSOLE_AVAILABLE
    displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function fnUsbSend:", "this build has no serial console.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  #endif // SERIAL_CONSOLE_AVAILABLE
}


#if defined(SERIAL_CONSOLE_AVAILABLE)
  /********************************************//**
   * \brief Joins the parts of a long line that follow its header, SERCON_TYPED_CHAR "#L" and the number of parts
   *
   * Each part is a line with SERCON_TYPED_CHAR and up to the FIFO size minus 2 bytes of the long line. Joined together, the parts give the line as if it had been
   * sent in one piece. The header and every part except the last are answered with OK. The last part is answered by the function that uses the joined line.
   *
   * \param[in] channel uint16_t
   * \param[in,out] line uint8_t* The header, in tmpString; also the buffer for the parts
   * \param[in] length int32_t The length of the header
   * \param[out] joinedLength int32_t*
   * \return uint8_t* The joined line, ending in a 0 byte, in SERCON_JOIN_MAX + 1 bytes of C47 memory that the caller frees; NULL when an error was shown
   ***********************************************/
  static uint8_t *joinLine(uint16_t channel, uint8_t *line, int32_t length, int32_t *joinedLength) {
    int32_t parts = 0;
    int32_t position = 4;
    while(position < length && line[position] >= '0' && line[position] <= '9' && parts <= SERCON_JOIN_PARTS_MAX) {
      parts = 10 * parts + (line[position++] - '0');
    }
    if(line[3] != ' ' || position != length || parts < 2 || parts > SERCON_JOIN_PARTS_MAX) {
      displayCalcErrorMessage(ERROR_INVALID_CORRUPTED_DATA, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbReceive:", "the line is not a header #L of a long line and its count of parts.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      refuseLine(channel, "not a header of a long line");
      return NULL;
    }
    uint8_t *joined = allocC47Blocks(TO_BLOCKS(SERCON_JOIN_MAX + 1));
    if(joined == NULL) {
      displayCalcErrorMessage(ERROR_RAM_FULL, ERR_REGISTER_LINE);
      refuseLine(channel, "not enough memory");
      return NULL;
    }
    sendTypedLine(channel, NULL, "OK");
    int32_t total = 0;
    for(int32_t part = 0; part < parts; part++) {
      int32_t partLength = waitLine(channel, line);
      if(partLength < 0) {
        freeC47Blocks(joined, TO_BLOCKS(SERCON_JOIN_MAX + 1));
        lineMissing(channel, partLength, "In function fnUsbReceive:", "a part of a long line did not come in time.");
        return NULL;
      }
      if(partLength == 0 || line[0] != SERCON_TYPED_CHAR || total + partLength - 1 > SERCON_JOIN_MAX) {
        freeC47Blocks(joined, TO_BLOCKS(SERCON_JOIN_MAX + 1));
        displayCalcErrorMessage(ERROR_INVALID_CORRUPTED_DATA, ERR_REGISTER_LINE);
        #if (EXTRA_INFO_ON_CALC_ERROR == 1)
          moreInfoOnError("In function fnUsbReceive:", "a part of a long line is not a line of 0x03, or the parts are longer than 1600 bytes.", NULL, NULL);
        #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
        refuseLine(channel, "not a part of a long line, or longer than 1600 bytes");
        return NULL;
      }
      xcopy(joined + total, line + 1, partLength - 1);
      total += partLength - 1;
      if(part < parts - 1) {
        sendTypedLine(channel, NULL, "OK");
      }
    }
    joined[total] = 0;
    *joinedLength = total;
    return joined;
  }
#endif // SERIAL_CONSOLE_AVAILABLE



void fnUsbReceive(uint16_t channel) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    usbconPoll();
    if(!serialConsoleEnabled("In function fnUsbReceive:")) {
      return;
    }

    // The first USIN_CHAN_SIZE + 1 bytes of tmpString take each received line; the bytes of a line of bytes, or the C47 string, go after them
    uint8_t *line = (uint8_t *)tmpString;
    setSerialIOSBI(true);
    int32_t length = takeLine(channel, line);
    if(length == SERCON_LINE_DROPPED) {
      lineMissing(channel, length, "In function fnUsbReceive:", NULL);
      setSerialIOSBI(false);
      return;
    }
    if(length < 0) {
      setSerialIOSBI(false);
      noLineWaiting("In function fnUsbReceive:");
      return;
    }
    uint8_t *joined = NULL;                    // A long line, joined from its parts, in C47 memory
    if(length > 2 && line[0] == SERCON_TYPED_CHAR && line[1] == '#' && line[2] == 'L') {
      joined = joinLine(channel, line, length, &length);
      if(joined == NULL) {
        setSerialIOSBI(false);
        return;
      }
      line = joined;
    }
    if(length > 0 && line[0] == SERCON_BYTES_CHAR) {
      receiveBytes(channel, line + 1, length - 1);
    }
    else if(length > 0 && line[0] == SERCON_TYPED_CHAR) {
      receiveValue(channel, line);
    }
    else if(receivedTextToX(line, tmpString + USIN_CHAN_SIZE + 1)) {
      sendTypedLine(channel, NULL, "OK");
    }
    else {
      refuseLine(channel, "the text is longer than a string register takes");
    }
    if(joined != NULL) {
      freeC47Blocks(joined, TO_BLOCKS(SERCON_JOIN_MAX + 1));
    }
    setSerialIOSBI(false);
  #else // !SERIAL_CONSOLE_AVAILABLE
    displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function fnUsbReceive:", "this build has no serial console.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  #endif // SERIAL_CONSOLE_AVAILABLE
}



#if defined(SERIAL_CONSOLE_AVAILABLE)
  /********************************************//**
   * \brief Shows the error for a line that is not a header of S.SEND_p
   *
   * \return void
   ***********************************************/
  static void badProgramHeader(void) {
    displayCalcErrorMessage(ERROR_INVALID_CORRUPTED_DATA, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function fnUsbReceiveProgram:", "the line is not a program header: #P, a byte count from 1 to 65535, a space and a version.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  }


  /********************************************//**
   * \brief Returns the decimal number at *position in a line, and moves *position past it
   *
   * \param[in] line const uint8_t*
   * \param[in,out] position int32_t*
   * \param[in] length int32_t
   * \return int32_t The number, or -1 when there is no digit there or the number is over 65535
   ***********************************************/
  static int32_t lineNumber(const uint8_t *line, int32_t *position, int32_t length) {
    int32_t number = -1;
    while(*position < length && line[*position] >= '0' && line[*position] <= '9') {
      number = (number < 0 ? 0 : 10 * number) + (line[(*position)++] - '0');
      if(number > UINT16_MAX) {
        return -1;
      }
    }
    return number;
  }
#endif // SERIAL_CONSOLE_AVAILABLE



void fnUsbSendProgram(uint16_t channel) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    if(getRegisterDataType(REGISTER_X) != dtString) {
      displayCalcErrorMessage(ERROR_INVALID_DATA_TYPE_FOR_OP, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbSendProgram:", "X is not the name of a program as a string.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }
    calcRegister_t label = findNamedLabel(REGISTER_STRING_DATA(REGISTER_X), GLOBAL_LABELS);
    if(label == INVALID_VARIABLE) {
      displayCalcErrorMessage(ERROR_LABEL_NOT_FOUND, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbSendProgram:", "no global label has the name in X.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }

    usbconPoll();
    if(usb_serial_ioctl(SERIO_IS_ACTIVE, SER_IOCTL_READ) <= 0 || usb_serial_ioctl(SERIO_IS_CONNECTED, SER_IOCTL_READ) <= 0) {
      displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
      #if (EXTRA_INFO_ON_CALC_ERROR == 1)
        moreInfoOnError("In function fnUsbSendProgram:", "the serial console is off, or no host has the port open.", NULL, NULL);
      #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
      return;
    }

    const uint8_t *program;
    uint32_t version;
    uint32_t byteCount = programBytesOfLabel((uint16_t)label, &program, &version);
    if(byteCount == 0) {
      return;
    }

    // Each line is sent in parts of at most SERCON_WRITE_MAX bytes, one usb_serial_write per part
    uint8_t part[SERCON_WRITE_MAX];
    int32_t length = sprintf((char *)part, "%c#P%" PRIu32 " %" PRIu32 "\n", SERCON_BYTES_CHAR, byteCount, version);
    setSerialIOSBI(true);
    usb_serial_write((uint8_t)channel, (const char *)part, length);
    usbconPoll();
    length = 0;
    for(uint32_t i = 0; i < byteCount; i++) {
      if(i % SERCON_LINE_BYTES == 0) {
        part[length++] = SERCON_BYTES_CHAR;
      }
      appendHexByte(channel, part, &length, program[i]);
      if(i % SERCON_LINE_BYTES == SERCON_LINE_BYTES - 1 || i == byteCount - 1) {
        if(length == SERCON_WRITE_MAX) {
          usb_serial_write((uint8_t)channel, (const char *)part, length);
          usbconPoll();
          length = 0;
        }
        part[length++] = US_LINEEND_CHAR;
        usb_serial_write((uint8_t)channel, (const char *)part, length);
        usbconPoll();
        length = 0;
      }
    }
    setSerialIOSBI(false);
  #else // !SERIAL_CONSOLE_AVAILABLE
    displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function fnUsbSendProgram:", "this build has no serial console.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  #endif // SERIAL_CONSOLE_AVAILABLE
}



void fnUsbReceiveProgram(uint16_t channel) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    usbconPoll();
    if(!serialConsoleEnabled("In function fnUsbReceiveProgram:")) {
      return;
    }

    // The first USIN_CHAN_SIZE + 1 bytes of tmpString take each received line; the bytes of the line go after them
    uint8_t *line = (uint8_t *)tmpString;
    uint8_t *bytes = (uint8_t *)tmpString + USIN_CHAN_SIZE + 1;
    setSerialIOSBI(true);
    int32_t length = takeLine(channel, line);
    if(length == SERCON_LINE_DROPPED) {
      lineMissing(channel, length, "In function fnUsbReceiveProgram:", NULL);
      setSerialIOSBI(false);
      return;
    }
    if(length < 0) {
      setSerialIOSBI(false);
      noLineWaiting("In function fnUsbReceiveProgram:");
      return;
    }

    int32_t position = 3;
    int32_t byteCount = -1;
    int32_t version = -1;
    if(length > 3 && line[0] == SERCON_BYTES_CHAR && line[1] == '#' && line[2] == 'P') {
      byteCount = lineNumber(line, &position, length);
      if(position < length && line[position] == ' ') {
        position++;
        version = lineNumber(line, &position, length);
      }
    }
    if(byteCount <= 0 || version < 0 || position != length) {
      badProgramHeader();
      refuseLine(channel, "not a program: run S.RCV");
      setSerialIOSBI(false);
      return;
    }

    uint8_t *program = reserveProgramBytes((uint32_t)byteCount); // Free program memory after the last program, so there is no second copy in RAM
    if(program == NULL) {
      refuseLine(channel, "not enough program memory");
      setSerialIOSBI(false);
      return;
    }
    sendTypedLine(channel, NULL, "OK");
    for(int32_t received = 0; received < byteCount; ) {
      int32_t lineLength = waitLine(channel, line);
      if(lineLength < 0) {
        releaseProgramBytes();
        lineMissing(channel, lineLength, "In function fnUsbReceiveProgram:", "a line of the program did not come in time.");
        setSerialIOSBI(false);
        return;
      }
      int32_t skip = (lineLength > 0 && line[0] == SERCON_BYTES_CHAR) ? 1 : 0;
      int32_t lineBytes = hexToBytes(line + skip, lineLength - skip, bytes);
      if(lineBytes <= 0 || received + lineBytes > byteCount) {
        releaseProgramBytes();
        badBytes();
        refuseLine(channel, "not the bytes of the header");
        setSerialIOSBI(false);
        return;
      }
      xcopy(program + received, bytes, lineBytes);
      received += lineBytes;
      sendTypedLine(channel, NULL, "OK");
    }
    if(loadProgramBytes(program, (uint32_t)byteCount, (uint32_t)version)) {
      trimProgramBytes();                  // Gives back the unused part of the reserved memory, so the free memory is the same as after READP
    }
    else {
      releaseProgramBytes();
      refuseLine(channel, "the program is not loaded");
    }
    setSerialIOSBI(false);
  #else // !SERIAL_CONSOLE_AVAILABLE
    displayCalcErrorMessage(ERROR_IO, ERR_REGISTER_LINE);
    #if (EXTRA_INFO_ON_CALC_ERROR == 1)
      moreInfoOnError("In function fnUsbReceiveProgram:", "this build has no serial console.", NULL, NULL);
    #endif // (EXTRA_INFO_ON_CALC_ERROR == 1)
  #endif // SERIAL_CONSOLE_AVAILABLE
}


#if defined(SERIAL_CONSOLE_AVAILABLE)
  // Host requests. While S.CON is set, the PC can send requests on SERCON_REQUEST_CHANNEL, one per line, and each request gets one answer line on the same channel:
  //   SERCON_REQUEST_CHAR <n> <verb> <arguments>   and the answer   SERCON_REQUEST_CHAR <n> <answer>
  // n is a number chosen by the PC; the answer repeats it, so the PC can match each answer to its request. The verbs are:
  //   V                          answer: OK <C47 or R47> <version> <LAST_ITEM>
  //   X <name> <k> <parameter>   runs the k-th item with that catalogue name ("-": the parameter of the item table). Answer: OK <lastErrorCode>
  //   M <name>                   opens the softmenu with that catalogue or softmenu name, or MyMenu. Answer: OK, or NOMENU
  // A name is sent as hexadecimal digits, two per byte of the calculator character encoding, so no byte of the name can end the line or switch the channel.
  // The parameter of X is one of: a register number; @ and the name of a named variable; & and the name of a variable, created when it does not exist; # and the
  // name of a label (a global label with that name, or else the local label A to L or a to l); =0 or =1, the constants 0 and 1 of a comparison.
  // A request that cannot be understood gets ERR and the reason. A line on the channel that is not a request is kept for S.RCV and S.RCV_p, and the requests that
  // come after it wait until one of those functions has taken it.

  static bool_t requestBusy = false;           // True while a request runs, so a poll made during the request does not start another one


  /********************************************//**
   * \brief Sends an answer: SERCON_REQUEST_CHAR, the request number, a space and the text
   *
   * \param[in] number int32_t
   * \param[in] text const char*
   * \return void
   ***********************************************/
  static void requestAnswer(int32_t number, const char *text) {
    uint8_t part[SERCON_WRITE_MAX];
    int32_t length = 0;
    char head[16];

    part[length++] = SERCON_REQUEST_CHAR;
    sprintf(head, "%" PRId32 " ", number);
    for(const char *c = head; *c != 0; c++) {
      appendLineByte(SERCON_REQUEST_CHANNEL, part, &length, (uint8_t)*c);
    }
    for(; *text != 0; text++) {
      appendLineByte(SERCON_REQUEST_CHANNEL, part, &length, (uint8_t)*text);
    }
    if(length == SERCON_WRITE_MAX) {
      usb_serial_write(SERCON_REQUEST_CHANNEL, (const char *)part, length);
      usbconPoll();
      length = 0;
    }
    part[length++] = US_LINEEND_CHAR;
    usb_serial_write(SERCON_REQUEST_CHANNEL, (const char *)part, length);
    usbconPoll();
  }


  /********************************************//**
   * \brief Returns the next word of a request, and moves *text past it and past the spaces that follow
   *
   * \param[in,out] text char**
   * \return char* The word, ended by a 0 byte written over the space after it
   ***********************************************/
  static char *requestWord(char **text) {
    char *word = *text;
    while(**text != 0 && **text != ' ') {
      (*text)++;
    }
    while(**text == ' ') {
      *((*text)++) = 0;
    }
    return word;
  }


  /********************************************//**
   * \brief Converts a name given in hexadecimal digits, two per byte, into bytes in the same buffer
   *
   * \param[in,out] name char*
   * \return bool_t false when the number of digits is odd, a character is not a hexadecimal digit, or the name is longer than 48 bytes
   ***********************************************/
  static bool_t requestHexName(char *name) {
    int32_t length = (int32_t)strlen(name);
    if(length == 0 || length % 2 != 0 || length > 96) {
      return false;
    }
    for(int32_t i = 0; i < length; i += 2) {
      int32_t high = hexValue((uint8_t)name[i]), low = hexValue((uint8_t)name[i + 1]);
      if(high < 0 || low < 0) {
        return false;
      }
      name[i / 2] = (char)(high * 16 + low);
    }
    name[length / 2] = 0;
    return true;
  }


  /********************************************//**
   * \brief Converts a decimal number of a request
   *
   * \param[in] word const char*
   * \return int32_t The number, or -1 when there is no digit, a character is not a digit, or the number is over 65535
   ***********************************************/
  static int32_t requestNumber(const char *word) {
    int32_t position = 0, length = (int32_t)strlen(word);
    int32_t number = lineNumber((const uint8_t *)word, &position, length);
    return position == length ? number : -1;
  }


  /********************************************//**
   * \brief Sends the answer OK with the last error code, as it is after a key press
   *
   * \param[in] number int32_t
   * \return void
   ***********************************************/
  static void requestAnswerError(int32_t number) {
    char text[16];
    sprintf(text, "OK %u", (unsigned)lastErrorCode);
    requestAnswer(number, text);
  }


  /********************************************//**
   * \brief Returns the register of a request: a number, '@' and a variable name, or '&' and the name of a variable that is created when it does not exist
   *
   * \param[in,out] word char* The name is converted in the same buffer
   * \return int32_t The register, or -1
   ***********************************************/
  static int32_t requestRegister(char *word) {
    if(word[0] == '@' || word[0] == '&') {
      if(!requestHexName(word + 1)) {
        return -1;
      }
      calcRegister_t regist = word[0] == '&' ? findOrAllocateNamedVariable(word + 1) : findNamedVariable(word + 1);
      return regist == INVALID_VARIABLE ? -1 : (int32_t)regist;
    }
    return requestNumber(word);
  }


  /********************************************//**
   * \brief Returns the label for a parameter '#' and a name: the global label with that name, or else the local label A to L or a to l
   *
   * \param[in,out] name char* The name in hexadecimal digits, converted in the same buffer
   * \return int32_t The parameter, or -1
   ***********************************************/
  static int32_t requestLabel(char *name) {
    if(!requestHexName(name)) {
      return -1;
    }
    calcRegister_t label = findNamedLabel(name, STRING_LABEL_VARIABLE);
    if(label != INVALID_VARIABLE) {
      return (int32_t)label;
    }
    if(name[1] == 0 && name[0] >= 'A' && name[0] <= 'L') {
      return 100 + (name[0] - 'A');
    }
    if(name[1] == 0 && name[0] >= 'a' && name[0] <= 'l') {
      return FIRST_LC_LOCAL_LABEL + (name[0] - 'a');
    }
    return -1;
  }


  /********************************************//**
   * \brief Runs the request X: the k-th item with a catalogue name, with the parameter given in the item table, a register, a variable, a label or the constant 0 or
   * 1
   *
   * \param[in] number int32_t The number of the request
   * \param[in,out] arguments char* The name in hexadecimal digits, k counted from 1, and the parameter, converted in the same buffer
   * \return void
   ***********************************************/
  static void requestRunItem(int32_t number, char *arguments) {
    char *name = requestWord(&arguments);
    int32_t ordinal = requestNumber(requestWord(&arguments));
    char *parameter = requestWord(&arguments);
    int32_t param = strcmp(parameter, "-") == 0 ? -2 : parameter[0] == '#' ? requestLabel(parameter + 1) : requestRegister(parameter);

    if(strcmp(parameter, "=0") == 0 || strcmp(parameter, "=1") == 0) { // The constant 0 or 1, as used by a comparison
      reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
      if(parameter[1] == '0') {
        real34SetZero(REGISTER_REAL34_DATA(TEMP_REGISTER_1));
      }
      else {
        real34SetOne(REGISTER_REAL34_DATA(TEMP_REGISTER_1));
      }
      param = TEMP_REGISTER_1;
    }

    if(param == -1 && (parameter[0] == '#' || parameter[0] == '@')) {
      requestAnswer(number, parameter[0] == '#' ? "ERR label not found" : "ERR undefined variable");
      return;
    }
    if(!requestHexName(name) || ordinal < 1 || param == -1) {
      requestAnswer(number, "ERR X takes a name in hexadecimal digits, its occurrence from 1, and a parameter, a variable, a label or -");
      return;
    }
    for(int16_t item = 1; item < LAST_ITEM; item++) {
      if(strcmp(indexOfItems[item].itemCatalogName, name) == 0 && --ordinal == 0) {
        if(indexOfItems[item].func == itemToBeCoded) {
          requestAnswer(number, "ERR the item is not in this build");
          return;
        }
        lastErrorCode = ERROR_NONE;            // Clears the error shown, as a key press does
        reallyRunFunction(item, param == -2 ? indexOfItems[item].param : (uint16_t)param);
        refreshScreen(220);
        requestAnswerError(number);
        return;
      }
    }
    requestAnswer(number, "ERR no item of that name");
  }


  /********************************************//**
   * \brief Runs the request M: opens the softmenu with a catalogue or softmenu name, or MyMenu
   *
   * \param[in] number int32_t The number of the request
   * \param[in,out] arguments char* The name in hexadecimal digits, converted in the same buffer
   * \return void
   ***********************************************/
  static void requestMenu(int32_t number, char *arguments) {
    char *name = requestWord(&arguments);

    if(!requestHexName(name)) {
      requestAnswer(number, "ERR M takes a menu name in hexadecimal digits");
      return;
    }
    if(compareString(name, "MyMenu", CMP_NAME) == 0 || compareString(name, "MyM", CMP_NAME) == 0) {
      fnBaseMenu(0);
      refreshScreen(230);
      requestAnswer(number, "OK");
      return;
    }
    for(int32_t i = 0; softmenu[i].menuItem != 0; i++) {
      int16_t menuItem = softmenu[i].menuItem;
      const char *softmenuName = indexOfItems[-menuItem].itemSoftmenuName;
      if(compareString(name, indexOfItems[-menuItem].itemCatalogName, CMP_NAME) == 0 || (softmenuName[0] != 0 && compareString(name, softmenuName, CMP_NAME) == 0)) {
        showSoftmenu(menuItem);
        refreshScreen(231);
        requestAnswer(number, "OK");
        return;
      }
    }
    requestAnswer(number, "NOMENU");
  }


#endif // SERIAL_CONSOLE_AVAILABLE


#if defined(SERIAL_CONSOLE_AVAILABLE) && defined(OPTION_T47REMOTE)
  // The host requests of t47 --remote, taken with V, X and M while the system flag T47 is set as well as S.CON:
  //   P <name>                   XEQ of the global label of that name: OK <lastErrorCode> when the program stops, or NOLABEL
  //   N <keys>                   number entry: the digits, '.', 'E' and 'C' for CHS, as the keys would give them, then the entry closes: OK
  //   R <register>               OK <lines>, then the value as SERCON_TYPED_CHAR lines, the matrix elements after it
  //   S <register> <typed line>  stores a value; for a matrix each element line follows, after the SERCON_TYPED_CHAR OK of the line before: OK
  //   F <flag> [0 or 1]          gives or sets a system flag: OK <0 or 1>
  //   T                          OK <calcMode> <programRunStop> <lastErrorCode>
  //   G                          loads a program: the line after the request is the header of S.SENDp, and S.RCVp takes it and its lines, each
  //                              one after an OK, as from S.RCVp 3: OK <lastErrorCode>
  //   D                          the screen as SNAP takes it: OK 240 <0, or 1 with 8 stack levels>, then the screen rows as SERCON_BYTES_CHAR
  //                              lines, the 50 bytes lcd_line_addr() gives for rows 0 to 239, then the stack from X to T or D: for each register
  //                              a SERCON_TYPED_CHAR line # and its count of lines, and these lines as R sends them
  //   K <key>                    a key pressed and released: F1 to F6, f, g, or the key number 00 to 36: OK <lastErrorCode>, when a program it
  //                              starts stops
  //   H <key> <ms> <0 or 1>      a key held for ms milliseconds, F1 to F6 or 00 to 36: OK <lastErrorCode> 0; with 1 the screen and the stack
  //                              while the key is still down: OK <lastErrorCode> 240 <0 or 1>, and the lines of D after it
  //   Q                          OK and X as the display shows it, in hexadecimal digits; OK alone for an X that is not a real
  //   Z                          RESET, confirmed: doFnReset() keeps S.CON and T47, so the link stays and OK is sent on it
  //   I <name>                   the file name the next file function takes in place of its file chooser, in the folder of that chooser when
  //                              the name has no folder: OK
  // A register of R and S is a number, @ and the name of a named variable, or & and the name of a variable created when it is not there.

  static int32_t t47PendingNumber = -1;        // The request P whose program is running: answered when it stops


  static bool_t t47ProgramRuns(void) {
    return programRunStop == PGM_RUNNING || programRunStop == PGM_PAUSED;
  }


  static void t47RunLabel(int32_t number, char *arguments) {
    char *name = requestWord(&arguments);

    if(!requestHexName(name)) {
      requestAnswer(number, "ERR P takes a label name in hexadecimal digits");
      return;
    }
    calcRegister_t label = findNamedLabel(name, STRING_LABEL_VARIABLE);
    if(label == INVALID_VARIABLE) {
      requestAnswer(number, "NOLABEL");
      return;
    }
    dynamicMenuItem = -1;
    lastErrorCode = ERROR_NONE;
    reallyRunFunction(ITM_XEQ, (uint16_t)label);
    if(t47ProgramRuns()) {
      t47PendingNumber = number;               // The program runs from the main event cycle: serialConsoleRequestPoll() answers when it stops
      return;
    }
    refreshScreen(221);
    requestAnswerError(number);
  }


  static void requestNumberEntry(int32_t number, char *keys) {
    if(temporaryInformation != TI_NO_INFO) {   // As a digit key clears the temporary information
      temporaryInformation = TI_NO_INFO;
      screenUpdatingMode = SCRUPD_AUTO;
    }
    for(const char *key = keys; *key != 0; key++) {
      int16_t item;
      if(*key >= '0' && *key <= '9') {
        item = ITM_0 + (*key - '0');
      }
      else if(*key == '.') {
        item = ITM_PERIOD;
      }
      else if(*key == 'E') {
        item = ITM_EXPONENT;
      }
      else if(*key == 'C') {
        item = ITM_CHS;
      }
      else {
        requestAnswer(number, "ERR N takes the keys 0 to 9, '.', E and C");
        return;
      }
      addItemToNimBuffer(item);
    }
    closeNim();
    refreshScreen(222);
    requestAnswer(number, "OK");
  }


  /********************************************//**
   * \brief The count of lines t47SendValue() sends for a register: the value line, and a line for each element of a matrix
   *
   * \param[in] regist calcRegister_t
   * \return uint32_t
   ***********************************************/
  static uint32_t t47ValueLines(calcRegister_t regist) {
    uint32_t dataType = getRegisterDataType(regist);
    if(dataType == dtReal34Matrix || dataType == dtComplex34Matrix) {
      return 1 + (uint32_t)REGISTER_MATRIX_HEADER(regist)->matrixRows * REGISTER_MATRIX_HEADER(regist)->matrixColumns;
    }
    return 1;
  }


  /********************************************//**
   * \brief Sends a register as S.SEND sends it: the type and value line, then the element lines of a matrix
   *
   * \param[in] regist calcRegister_t
   * \return void
   ***********************************************/
  static void t47SendValue(calcRegister_t regist) {
    const char *value;
    const char *type = registerToTypedLine(regist, &value);
    uint32_t elements = t47ValueLines(regist) - 1;

    sendTypedLine(SERCON_REQUEST_CHANNEL, type, value);
    for(uint32_t i = 0; i < elements; i++) {
      char element[100];
      matrixElementToTypedLine(regist, i, element);
      sendTypedLine(SERCON_REQUEST_CHANNEL, NULL, element);
    }
  }


  /********************************************//**
   * \brief Sends the 240 screen rows, as lcd_line_addr() gives them, each a SERCON_BYTES_CHAR line of 100 hexadecimal digits
   *
   * \return void
   ***********************************************/
  static void t47SendScreen(void) {
    uint8_t part[SERCON_WRITE_MAX];

    for(int32_t row = 0; row < SCREEN_HEIGHT; row++) {
      const uint8_t *bytes = lcd_line_addr(row);
      int32_t length = 0;
      part[length++] = SERCON_BYTES_CHAR;
      for(int32_t i = 0; i < SCREEN_WIDTH / 8; i++) {
        appendHexByte(SERCON_REQUEST_CHANNEL, part, &length, bytes[i]);
      }
      if(length == SERCON_WRITE_MAX) {
        usb_serial_write(SERCON_REQUEST_CHANNEL, (const char *)part, length);
        usbconPoll();
        length = 0;
      }
      part[length++] = US_LINEEND_CHAR;
      usb_serial_write(SERCON_REQUEST_CHANNEL, (const char *)part, length);
      usbconPoll();
    }
  }


  /********************************************//**
   * \brief Sends what SNAP captures: the screen, refreshed first as fnSNAP refreshes it, then the stack from X to T, or to D with 8 levels
   *
   * \param[in] number int32_t The request
   * \param[in] error int32_t The error code for the answer of H, or -1 for the answer of D
   * \return void
   ***********************************************/
  static void t47SendSnap(int32_t number, int32_t error) {
    char text[32], count[16];
    calcRegister_t last = getSystemFlag(FLAG_SSIZE8) ? REGISTER_D : REGISTER_T;

    if(!screenHoldsDrawnPixels) {              // As fnSNAP: a SHOW page is drawn again, any other screen refreshed, a screen a program drew kept
      if(currentMenu() == -MNU_SHOW && temporaryInformation != TI_WHO) {
        recallShowStatus();
        fnC47Show(ITM_NOP);
      }
      else {
        if(temporaryInformation != TI_SHOWNOTHING) {
          screenUpdatingMode = SCRUPD_AUTO;
        }
        refreshScreen(233);
      }
    }
    if(error < 0) {
      sprintf(text, "OK %d %d", SCREEN_HEIGHT, last == REGISTER_D ? 1 : 0);
    }
    else {
      sprintf(text, "OK %" PRId32 " %d %d", error, SCREEN_HEIGHT, last == REGISTER_D ? 1 : 0);
    }
    requestAnswer(number, text);
    t47SendScreen();
    for(calcRegister_t regist = REGISTER_X; regist <= last; regist++) {
      sprintf(count, "#%" PRIu32, t47ValueLines(regist));
      sendTypedLine(SERCON_REQUEST_CHANNEL, NULL, count);
      t47SendValue(regist);
    }
  }


  /********************************************//**
   * \brief The key of a request K or H: "1" to "6" for F1 to F6, or the key number "00" to "36"
   *
   * \param[in] word const char*
   * \param[out] key char* 3 bytes
   * \return int32_t 1 for a function key, 0 for another key, -1 for no key
   ***********************************************/
  static int32_t t47Key(const char *word, char *key) {
    if(word[0] == 'F' && word[1] >= '1' && word[1] <= '6' && word[2] == 0) {
      key[0] = word[1];
      key[1] = 0;
      return 1;
    }
    if(word[0] >= '0' && word[0] <= '3' && word[1] >= '0' && word[1] <= '9' && word[2] == 0 && (word[0] - '0') * 10 + (word[1] - '0') <= 36) {
      key[0] = word[0];
      key[1] = word[1];
      key[2] = 0;
      return 0;
    }
    return -1;
  }


  static void t47Press(int32_t number, char *arguments) {
    static char key[3];                        // The key functions keep a pointer to it
    char *word = requestWord(&arguments);

    if(strcmp(word, "f") == 0 || strcmp(word, "g") == 0) {
      if(word[0] == 'f') {
        shiftF = !shiftF;
        shiftG = shiftG && !shiftF;
      }
      else {
        shiftG = !shiftG;
        shiftF = shiftF && !shiftG;
      }
      refreshScreen(227);
      requestAnswer(number, "OK 0");
      return;
    }
    int32_t fnKey = t47Key(word, key);
    if(fnKey < 0) {
      requestAnswer(number, "ERR K takes F1 to F6, f, g, or a key number 00 to 36");
      return;
    }
    if(strcmp(key, "32") == 0) {
      clearKeyBuffer();                        // Else an R/S that PUTK left in the key buffer starts the program again after this EXIT
    }
    lastErrorCode = ERROR_NONE;
    if(fnKey) {
      btnFnClicked(NULL, key);
    }
    else {
      btnClicked(NULL, key);
    }
    if(t47ProgramRuns()) {
      t47PendingNumber = number;               // R/S or XEQ started a program: serialConsoleRequestPoll() answers when it stops
      return;
    }
    refreshScreen(228);
    requestAnswerError(number);
  }


  static void t47Hold(int32_t number, char *arguments) {
    static char key[3];
    int32_t fnKey = t47Key(requestWord(&arguments), key);
    int32_t ms = requestNumber(requestWord(&arguments));
    char *snap = requestWord(&arguments);
    char text[24];

    if(fnKey < 0 || ms < 0 || (strcmp(snap, "0") != 0 && strcmp(snap, "1") != 0)) {
      requestAnswer(number, "ERR H takes F1 to F6 or a key number 00 to 36, the milliseconds, and 0 or 1");
      return;
    }
    #if defined(PC_BUILD)
      static bool_t timersConfigured = false;
      if(headlessMode && !timersConfigured) {  // A headless simulator never installs the timers of c47-gtk.c, which the long press needs
        fnTimerReset();
        fnTimerConfig(TO_FG_LONG, refreshFn, TO_FG_LONG);
        fnTimerConfig(TO_CL_LONG, refreshFn, TO_CL_LONG);
        fnTimerConfig(TO_FG_TIMR, refreshFn, TO_FG_TIMR);
        fnTimerConfig(TO_FN_LONG, refreshFn, TO_FN_LONG);
        fnTimerConfig(TO_FN_EXEC, execFnTimeout, 0);
        fnTimerConfig(TO_3S_CTFF, shiftCutoff, TO_3S_CTFF);
        fnTimerConfig(TO_CL_DROP, fnTimerDummy1, TO_CL_DROP);
        fnTimerConfig(TO_TIMER_APP, execTimerApp, 0);
        fnTimerConfig(TO_ASM_ACTIVE, refreshFn, TO_ASM_ACTIVE);
        timersConfigured = true;
      }
    #endif // PC_BUILD
    lastErrorCode = ERROR_NONE;
    if(fnKey) {
      btnFnPressed(key);
    }
    else {
      btnPressed(key);
    }
    for(int32_t elapsed = 0; elapsed < ms; elapsed += 5) { // The timers of the long press run here, as the key wait of the main event cycle runs them
      sys_delay(5);
      refreshTimer();
      #if defined(PC_BUILD)
        if(elapsed % SCREEN_REFRESH_PERIOD == 0) {
          refreshLcd();
        }
      #endif // PC_BUILD
      usbconPoll();
    }
    if(snap[0] == '1') {
      t47SendSnap(number, lastErrorCode);
    }
    else {
      sprintf(text, "OK %u 0", (unsigned)lastErrorCode);
      requestAnswer(number, text);
    }
    if(fnKey) {
      btnFnReleased(key);
    }
    else {
      btnReleased(key);
    }
    if(!t47ProgramRuns()) {
      refreshScreen(229);
    }
  }


  static void t47FileName(int32_t number, char *arguments) {
    char *name = requestWord(&arguments);

    if(!requestHexName(name)) {                    // At most 48 bytes, fewer than SERCON_T47_FILE_MAX
      requestAnswer(number, "ERR I takes a file name in hexadecimal digits, of up to 48 bytes");
      return;
    }
    strcpy(_ioFileNameOverride, name);
    requestAnswer(number, "OK");
  }


  static void t47DisplayedX(int32_t number) {
    char text[4 + 2 * DISPLAY_VALUE_LEN];

    strcpy(text, "OK");
    if(getRegisterDataType(REGISTER_X) == dtReal34) { // As disprealx of t47: only a real X fills displayValueX
      uint8_t savedTemporaryInformation = temporaryInformation;
      temporaryInformation = TI_NO_INFO;
      updateDisplayValueX = true;
      displayValueX[0] = 0;
      refreshRegisterLine(REGISTER_X);
      updateDisplayValueX = false;
      temporaryInformation = savedTemporaryInformation;
      char *hex = text + 2;
      *hex++ = ' ';
      for(const char *c = displayValueX; *c != 0 && hex < text + sizeof(text) - 3; c++) {
        hex += sprintf(hex, "%02x", (uint8_t)*c);
      }
      refreshScreen(232);
    }
    requestAnswer(number, text);
  }


  static void t47Recall(int32_t number, char *arguments) {
    char *word = requestWord(&arguments);
    bool_t named = word[0] == '@';
    int32_t regist = requestRegister(word);
    char text[24];

    if(regist < 0 || !regInRange((uint16_t)regist)) {
      requestAnswer(number, named ? "ERR undefined variable" : "ERR no register of that number");
      return;
    }
    sprintf(text, "OK %" PRIu32, t47ValueLines((calcRegister_t)regist));
    requestAnswer(number, text);
    t47SendValue((calcRegister_t)regist);
  }


  static void t47Store(int32_t number, char *arguments, uint8_t *line) {
    char *word = requestWord(&arguments);
    bool_t named = word[0] == '@';
    int32_t regist = requestRegister(word);
    uint32_t elements = 0;
    uint8_t *joined = NULL;                       // A value too long for one request line, joined from the parts after its #L header, in C47 memory
    int32_t joinedLength = 0;

    if(regist < 0 || !regInRange((uint16_t)regist)) {
      requestAnswer(number, named ? "ERR undefined variable" : "ERR no register of that number");
      return;
    }
    if(arguments[0] == '#' && arguments[1] == 'L') {   // The value follows as the parts of a long line, joined as fnUsbReceive joins a long line for S.RCV
      int32_t headerLength = sprintf((char *)line, "%c%s", SERCON_TYPED_CHAR, arguments);
      heldSkip = true;
      joined = joinLine(SERCON_REQUEST_CHANNEL, line, headerLength, &joinedLength);
      heldSkip = false;
      if(joined == NULL) {
        return;
      }
      arguments = (char *)joined;
    }
    if(!typedLineToRegister(TEMP_REGISTER_1, arguments, &elements)) {
      reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
      if(joined != NULL) {
        freeC47Blocks(joined, TO_BLOCKS(SERCON_JOIN_MAX + 1));
      }
      requestAnswer(number, "ERR the value is not a type tag of the state file and its value");
      return;
    }
    for(uint32_t i = 0; i < elements; i++) {
      sendTypedLine(SERCON_REQUEST_CHANNEL, NULL, "OK");
      heldSkip = true;
      int32_t length = waitLine(SERCON_REQUEST_CHANNEL, line);
      heldSkip = false;
      if(length < 0) {
        reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
        if(joined != NULL) {
          freeC47Blocks(joined, TO_BLOCKS(SERCON_JOIN_MAX + 1));
        }
        requestAnswer(number, "ERR a matrix element line did not come in time");
        return;
      }
      typedLineToMatrixElement(TEMP_REGISTER_1, i, typedLineText(line));
    }
    copySourceRegisterToDestRegister(TEMP_REGISTER_1, (calcRegister_t)regist);
    reallocateRegister(TEMP_REGISTER_1, dtReal34, 0, amNone);
    if(joined != NULL) {
      freeC47Blocks(joined, TO_BLOCKS(SERCON_JOIN_MAX + 1));
    }
    refreshScreen(223);
    requestAnswer(number, "OK");
  }


  static void t47Flag(int32_t number, char *arguments) {
    int32_t flag = requestNumber(requestWord(&arguments));
    char *value = requestWord(&arguments);

    if(flag < 0) {
      requestAnswer(number, "ERR no flag of that number");
      return;
    }
    if(strcmp(value, "1") == 0) {
      setSystemFlag((uint16_t)flag);
    }
    else if(strcmp(value, "0") == 0) {
      clearSystemFlag((uint16_t)flag);
    }
    else if(*value != 0) {
      requestAnswer(number, "ERR F takes 0 or 1");
      return;
    }
    refreshScreen(224);
    requestAnswer(number, getSystemFlag((uint16_t)flag) ? "OK 1" : "OK 0");
  }


  /********************************************//**
   * \brief Runs a request of t47 --remote other than V, X and M
   *
   * \param[in] number int32_t The number of the request
   * \param[in] verb char*
   * \param[in,out] text char* The arguments, converted in place
   * \param[in,out] line uint8_t* The request line, for the element lines S stores
   * \return void
   ***********************************************/
  static void t47Request(int32_t number, char *verb, char *text, uint8_t *line) {
    char answer[64];

    if(strcmp(verb, "P") == 0) {
      t47RunLabel(number, text);
    }
    else if(strcmp(verb, "N") == 0) {
      requestNumberEntry(number, requestWord(&text));
    }
    else if(strcmp(verb, "R") == 0) {
      t47Recall(number, text);
    }
    else if(strcmp(verb, "S") == 0) {
      t47Store(number, text, line);
    }
    else if(strcmp(verb, "F") == 0) {
      t47Flag(number, text);
    }
    else if(strcmp(verb, "G") == 0) {
      uint32_t start = getUptimeMs();
      while(usb_serial_ioctl(SERIO_LINE_READY, SERCON_REQUEST_CHANNEL) <= 0 && getUptimeMs() - start <= SERCON_LINE_WAIT_MS) { // The header can come after the request
        #if defined(DMCP_BUILD)
          sys_delay(1);
        #endif // DMCP_BUILD
        usbconPoll();
      }
      lastErrorCode = ERROR_NONE;
      heldSkip = true;
      fnUsbReceiveProgram(SERCON_REQUEST_CHANNEL);
      heldSkip = false;
      refreshScreen(226);
      requestAnswerError(number);
    }
    else if(strcmp(verb, "D") == 0) {
      t47SendSnap(number, -1);
    }
    else if(strcmp(verb, "K") == 0) {
      t47Press(number, text);
    }
    else if(strcmp(verb, "H") == 0) {
      t47Hold(number, text);
    }
    else if(strcmp(verb, "Q") == 0) {
      t47DisplayedX(number);
    }
    else if(strcmp(verb, "I") == 0) {
      t47FileName(number, text);
    }
    else if(strcmp(verb, "T") == 0) {
      sprintf(answer, "OK %u %u %u", (unsigned)calcMode, (unsigned)programRunStop, (unsigned)lastErrorCode);
      requestAnswer(number, answer);
    }
    else if(strcmp(verb, "Z") == 0) {
      doFnReset(CONFIRMED, doNotLoadAutoSav);  // S.CON and T47 are set, so doFnReset() sets them again and the answer goes out on the same link
      requestAnswer(number, "OK");
    }
    else {
      requestAnswer(number, "ERR unknown request");
    }
  }
#endif // SERIAL_CONSOLE_AVAILABLE && OPTION_T47REMOTE


#if defined(SERIAL_CONSOLE_AVAILABLE)
  /********************************************//**
   * \brief Runs one request line: V, X or M, and the requests of t47 --remote while T47 is set
   *
   * \param[in,out] line uint8_t* SERCON_REQUEST_CHAR, the number, the verb and its arguments, converted in the same buffer
   * \return void
   ***********************************************/
  static void hostRequest(uint8_t *line) {
    char *text = (char *)line + 1;
    int32_t number = requestNumber(requestWord(&text));
    char *verb = requestWord(&text);
    char answer[64];

    if(number < 0) {
      return;                                  // Without a request number there is no way to answer
    }
    if(strcmp(verb, "V") == 0) {
      sprintf(answer, "OK %s %s %d", isR47FAM ? "R47" : "C47", VERSION_SHORT, LAST_ITEM);
      requestAnswer(number, answer);
    }
    else if(strcmp(verb, "X") == 0) {
      requestRunItem(number, text);
    }
    else if(strcmp(verb, "M") == 0) {
      requestMenu(number, text);
    }
    #if defined(OPTION_T47REMOTE)
      else if(getSystemFlag(FLAG_T47)) {
        t47Request(number, verb, text, line);
      }
    #endif // OPTION_T47REMOTE
    else {
      requestAnswer(number, "ERR unknown request");
    }
  }
#endif // SERIAL_CONSOLE_AVAILABLE


uint32_t serialConsoleRequestWake(void) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    if(!getSystemFlag(FLAG_SERCON) || usb_serial_ioctl(SERIO_IS_ACTIVE, SER_IOCTL_READ) != 1) {
      return 0;
    }
    return usb_serial_ioctl(SERIO_IS_CONNECTED, SER_IOCTL_READ) == 1 ? SERCON_REQUEST_POLL_MS : SERCON_IDLE_POLL_MS;
  #else // !SERIAL_CONSOLE_AVAILABLE
    return 0;
  #endif // SERIAL_CONSOLE_AVAILABLE
}


void serialConsoleRequestPoll(void) {
  #if defined(SERIAL_CONSOLE_AVAILABLE)
    if(!getSystemFlag(FLAG_SERCON)) {
      heldCount = 0;                           // S.CON is off: the lines kept for S.RCV and S.RCV_p are dropped, and requests are answered again when S.CON is set
    }
    #if defined(OPTION_T47REMOTE)
      if(!requestBusy && t47PendingNumber >= 0) {
        if(!getSystemFlag(FLAG_T47) || !getSystemFlag(FLAG_SERCON)) {
          t47PendingNumber = -1;               // T47 cleared while the program of a request P ran: its answer is not sent later, when T47 is set again
        }
        else if(t47ProgramRuns()) {
          return;                              // No other request while the program of a request P or K runs
        }
        else {
          requestBusy = true;
          refreshScreen(225);
          requestAnswerError(t47PendingNumber);
          t47PendingNumber = -1;
          requestBusy = false;
          return;
        }
      }
    #endif // OPTION_T47REMOTE
    if(requestBusy || heldCount == SERCON_HELD_LINES || programRunStop == PGM_RUNNING || !serialConsoleRequestWake()) {
      return;
    }
    static uint8_t line[USIN_CHAN_SIZE + 1];   // The request; not in tmpString, because findNamedLabel() writes to tmpString while it searches for a label
    int32_t length;
    requestBusy = true;
    while(getSystemFlag(FLAG_SERCON) && heldCount < SERCON_HELD_LINES && (length = readFifoLine(SERCON_REQUEST_CHANNEL, line)) != -1) {
      if(length > 0 && line[0] == SERCON_REQUEST_CHAR) {
        hostRequest(line);
        reset_auto_off();                      // An answered request restarts the auto-off time, as a key does
        #if defined(OPTION_T47REMOTE)
          if(t47PendingNumber >= 0) {
            break;                             // The program of a request P or K runs: the next requests wait for its answer
          }
        #endif // OPTION_T47REMOTE
      }
      else {                                   // A line for S.RCV or S.RCV_p, or a dropped-line report: kept for them, after the lines already kept
        uint8_t slot = (heldFirst + heldCount) % SERCON_HELD_LINES;
        if(length >= 0) {
          xcopy(heldLine[slot], line, length + 1);
        }
        heldLength[slot] = length;
        heldCount++;
      }
    }
    requestBusy = false;
  #endif // SERIAL_CONSOLE_AVAILABLE
}
