// SPDX-License-Identifier: GPL-3.0-only
// SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors

/********************************************//**
 * \file serialConsole.h
 ***********************************************/
#if !defined(SERIALCONSOLE_H)
  #define SERIALCONSOLE_H

  #include <stdarg.h>
  #include <stdbool.h>
  #include <stdint.h>

  // S.MOD: the streams of the serial console, one bit per stream
  #define USBMOD_LCD          1          // The screen rows, on channel 0 (SERIO_SEND_LCD)
  #define USBMOD_KEYS         2          // The key reports, on channel 0 (SERIO_SEND_KEYS)
  #define USBMOD_PRINTF       4          // The printf output, on channel 1 (SERIO_SEND_PRINTF)
  #define USBMOD_IR           8          // A copy of the bytes sent to the IR printer, as "IR" lines on channel SERCON_IR_CHANNEL
  #define USBMOD_DEFAULT      (USBMOD_LCD + USBMOD_KEYS)
  #define USBMOD_MAX          15

  #define SERCON_IR_CHANNEL   10         // Output channel for the IR printer copy. It is reserved for this, so S.SEND only uses channels 2 to 9
  #define SERCON_BYTES_CHAR   0x02       // First byte of a line of bytes (S.SEND_b, S.RCV), before the hexadecimal digits; S.SEND removes it from a string
  #define SERCON_TYPED_CHAR   0x03       // First byte of a line with a value in the state file format (S.SEND, S.RCV); S.SEND removes it from a string
  #define SERCON_LINE_WAIT_MS 2000       // How long S.RCV waits for each following line of a value, or of bytes after a header, before it shows an I/O error
  #define SERCON_LINE_DROPPED (-2)       // Returned by takeLine() when a line was dropped: longer than the input FIFO, or cut by an overflow
  #define SERCON_JOIN_MAX     1600       // Maximum size of a long line joined from its parts after a #L header: the UTF-8 of the longest string register
  #define SERCON_JOIN_PARTS_MAX 16       // Maximum number of parts of a long line
  #define SERCON_HEADER_MAX   4095       // Largest byte count in a header of bytes: the bytes go into a 1 by n vector, and matrixColumns is a 12-bit field
  #define SERCON_LINE_BYTES   126        // Program bytes per line of S.SEND_p: SERCON_BYTES_CHAR, 252 digits and '\n' make 254 bytes, inside the 256-byte input FIFO
  #define SERCON_REQUEST_CHAR 0x05       // First byte of a request from the PC, and of its answer
  #define SERCON_REQUEST_CHANNEL 3       // Channel for the requests and their answers; S.RCV and S.RCV_p also take lines from it
  #define SERCON_HELD_LINES   4          // How many non-request lines of SERCON_REQUEST_CHANNEL are kept for S.RCV and S.RCV_p while later requests are answered
  #define SERCON_REQUEST_POLL_MS 50      // While S.CON is set, the cable is in and a host has the port open, the wait for a key ends at least this often, to answer requests
  #define SERCON_IDLE_POLL_MS 1000       // While S.CON is set and the cable is in, but no host has the port open, the wait for a key ends this often, to find a host
  #define SERCON_T47_FILE_MAX 64         // Maximum length of the file name that the T47 request I gives to the next file function, its final 0 included

  // The DMCP5 build defines SERCON_DMCP5: S.CON and S.MOD switch the serial console of the DMCP5 firmware, version 3.58 or newer, and dmcp.h declares the calls and
  // the names below. The simulator build defines SERCON_SIM: src/c47/c47Extensions/usbcon.c provides the same calls, over the pseudo-terminal and the TCP port of
  // src/c47-gtk/hal/tport.c.
  #if defined(OPTION_SERCON) && ((defined(DMCP_BUILD) && defined(SERCON_DMCP5)) || (defined(PC_BUILD) && defined(SERCON_SIM)))
    #define SERIAL_CONSOLE_AVAILABLE

    #define US_PRINTF_CHANNEL   1          // Channel for the printf output
    #define SERCON_WRITE_MAX    128        // Maximum number of bytes given to one usb_serial_write
    #define SERCON_KEY_REDRAW   77         // Key code the DMCP5 firmware puts in the key buffer when the PC sends L on channel 0

    #if defined(PC_BUILD)
      // The serial console names and values, as in dmcp.h of DMCP5 3.58
      #define US_CHAN0_CHAR       0x10       // A byte 0x10 + n switches the stream to channel n, up to 0x1a
      #define US_LINEEND_CHAR     '\n'
      #define US_OVERFLOW_CHAR    0x0f
      #define USIN_CHAN_SIZE      256        // Bytes buffered per input channel
      #define USIN_MAX_READLINES  16         // Lines buffered per input channel
      #define SER_IOCTL_READ      ((int)(1 << 31))
      #define SER_IOCTL_INVALID   ((int)(1 << 31))
      #define SERIO_IS_ENABLED    0x01
      #define SERIO_IS_ACTIVE     0x02
      #define SERIO_IS_CONNECTED  0x03
      #define SERIO_LINE_READY    0x08
      #define SERIO_LINE_LENGTH   0x09
      #define SERIO_SEND_PRINTF   0x10
      #define SERIO_SEND_LCD      0x11
      #define SERIO_SEND_KEYS     0x12
      #define SERIO_SEND_IR       0x13
      #define US_LCD_CHANNEL      0          // Channel for the screen rows

      int  usb_serial_read_line(uint8_t chan_nr, uint8_t *buf, int buflen, uint8_t *is_overflow);
      void usb_serial_write    (uint8_t chan_nr, const char *buf, int len);
      int  usb_serial_ioctl    (int op, int val);

      void usbconPoll          (void);

      // The GTK timer of src/c47-gtk/hal/tport.c that polls the port
      #define SERCON_TIMER_MS 20                 // Period of serconTimer(), in milliseconds
      gboolean serconTimer    (gpointer unusedData);
    #else // !PC_BUILD
      #define usbconPoll()                       // Nothing to do: the DMCP5 firmware runs the port
    #endif // PC_BUILD
  #endif // defined(OPTION_SERCON) && ((defined(DMCP_BUILD) && defined(SERCON_DMCP5)) || (defined(PC_BUILD) && defined(SERCON_SIM)))

  void serialConsoleApply   (void);
  void serialConsoleReadDmcp(void);
  void serialConsoleCableIn (void);

  #if defined(SERIAL_CONSOLE_AVAILABLE)
    /********************************************//**
     * \brief Returns whether the serial console is on
     *
     * \return int 1 while the port is on, 0 otherwise
     ***********************************************/
    int  serialConsoleIsOn  (void);
  #else // !SERIAL_CONSOLE_AVAILABLE
    #define serialConsoleIsOn() 0                // No serial console in this build, so the callers take their usual path
  #endif // SERIAL_CONSOLE_AVAILABLE
  void serialConsolePrintf  (const char *format, va_list arguments);

  /********************************************//**
   * \brief Sends X on a serial console channel: a string as one line of text, any other value in the state file format
   *
   * A value is one line: SERCON_TYPED_CHAR, the state file type tag, a space and the value, as registerToTypedLine() returns them. A real or complex matrix is
   * followed by one line per element, row by row.
   *
   * \param[in] channel uint16_t 2 to 9. Channels 2 and 3 work in both directions, channels 4 to 9 are output only, and channel 10 is for the IR printer copy
   * \return void
   ***********************************************/
  void fnUsbSend            (uint16_t channel);

  /********************************************//**
   * \brief Takes the oldest line waiting on a serial console channel and puts it in X; the first byte of the line gives its kind
   *
   * - SERCON_BYTES_CHAR: bytes as pairs of hexadecimal digits, up to 126 per line, into a 1 by n real vector. A line with SERCON_BYTES_CHAR, "#" and a number from 1
   * to SERCON_HEADER_MAX is a header: the bytes then come on the following lines, each one after an OK.
   * - SERCON_TYPED_CHAR: a value in the format of S.SEND; for a matrix, its element lines follow, each one after an OK.
   * - Any other first byte: the line is taken as a string.
   * The OK is the line SERCON_TYPED_CHAR "OK", sent on the same channel after each line; the next line is then awaited for up to SERCON_LINE_WAIT_MS. The stack is
   * lifted only when the whole value has arrived. A line that is refused, such as the header of a program meant for S.RCV_p, is answered with SERCON_TYPED_CHAR
   * "ERR" and a reason in place of the OK, so the PC stops sending. Every line gets exactly one answer, OK or ERR, a text line too, so the PC can count how many of
   * its lines are still waiting.
   * A line longer than the FIFO is sent in parts: a header with SERCON_TYPED_CHAR, "#L" and the number of parts (2 to SERCON_JOIN_PARTS_MAX), then each part as
   * SERCON_TYPED_CHAR and the next bytes of the line, each after an OK. The parts are joined, up to SERCON_JOIN_MAX bytes, and taken as one line.
   *
   * \param[in] channel uint16_t 2 or 3, the input channels for programs
   * \return void
   ***********************************************/
  void fnUsbReceive         (uint16_t channel);

  /********************************************//**
   * \brief Sends the bytes of X as one line on a serial console channel: SERCON_BYTES_CHAR, then two lower case hexadecimal digits per byte
   *
   * A short integer gives the bytes of its word size, most significant byte first. A long integer or a real from 0 to 255 gives one byte. A real matrix gives one
   * byte per element, row by row; each element must be an integer from 0 to 255.
   *
   * \param[in] channel uint16_t 2 to 9, as S.SEND
   * \return void
   ***********************************************/
  void fnUsbSendBytes       (uint16_t channel);

  /********************************************//**
   * \brief Sends the program of the global label named in X, in the same bytes that WRITEP writes. The first line is the header: SERCON_BYTES_CHAR, "#P", the byte
   * count, a space and the program file version. Then come the program bytes, as lines of SERCON_BYTES_CHAR and up to SERCON_LINE_BYTES bytes in pairs of
   * hexadecimal digits.
   *
   * \param[in] channel uint16_t 2 to 9, as S.SEND
   * \return void
   ***********************************************/
  void fnUsbSendProgram     (uint16_t channel);

  /********************************************//**
   * \brief Loads a program sent by S.SEND_p: the oldest line waiting on the channel is its header, and the byte lines follow, each one after an OK
   *
   * The bytes go straight into the free program memory after the last program, so there is no second copy in RAM, and the program is loaded with the same checks as
   * READP. A wrong header or line, a line that does not arrive within SERCON_LINE_WAIT_MS, or a refusal by the READP checks shows an error and leaves program memory
   * unchanged. The PC is then answered with SERCON_TYPED_CHAR "ERR" and a reason in place of an OK. A line that is not a program header, such as a value meant for
   * S.RCV, is removed from the channel.
   *
   * \param[in] channel uint16_t 2 or 3, as S.RCV
   * \return void
   ***********************************************/
  void fnUsbReceiveProgram  (uint16_t channel);

  /********************************************//**
   * \brief Sets S.MOD, the streams of the serial console, from a register, and switches the streams accordingly
   *
   * The register must contain 0 to USBMOD_MAX, a sum of USBMOD_LCD, USBMOD_KEYS, USBMOD_PRINTF and USBMOD_IR. Any other value shows Out of range and leaves S.MOD
   * unchanged. The streams are shown in front of X, for example IR0 PRT0 KEY1 LCD1 for S.MOD 3.
   *
   * \param[in] regist uint16_t REGISTER_X
   * \return void
   ***********************************************/
  void fnUsbMode            (uint16_t regist);

  /********************************************//**
   * \brief S.MOD#: puts S.MOD, the streams of the serial console, in X as a binary short integer
   *
   * A word size below 4 bits, or below 5 bits in a signed mode, shows Word size too small and leaves the stack unchanged. The streams are shown in front of X, for
   * example IR0 PRT0 KEY1 LCD1 for S.MOD 3.
   *
   * \param[in] unusedButMandatoryParameter uint16_t
   * \return void
   ***********************************************/
  void fnGetUsbMode         (uint16_t unusedButMandatoryParameter);

  /********************************************//**
   * \brief Switches one stream of S.MOD on or off, and switches the streams accordingly. These are the check boxes →LCD, →KEY, →PRT and →IR of the USB menu.
   *
   * The streams are shown on the X line in place of X, for example IR0 PRT0 KEY1 LCD1 for S.MOD 3.
   *
   * \param[in] bit uint16_t USBMOD_LCD, USBMOD_KEYS, USBMOD_PRINTF or USBMOD_IR
   * \return void
   ***********************************************/
  void fnUsbModeBit         (uint16_t bit);

  /********************************************//**
   * \brief Copies one byte sent to the IR printer to the serial console, while bit 8 of S.MOD is set
   *
   * The bytes are collected and sent on channel SERCON_IR_CHANNEL as a line "IR " followed by their hexadecimal digits. A line is sent at each printer line feed
   * ('\n' or 0x04), and after every IR_LINE_BYTES bytes.
   *
   * \param[in] byte uint8_t
   * \return void
   ***********************************************/
  void serialConsoleIrByte  (uint8_t byte);

  /********************************************//**
   * \brief Returns the longest wait for a key, in ms, while requests from the PC are answered, and 0 while they are not
   *
   * S.CON set and the USB cable in (SERIO_IS_ACTIVE): SERCON_REQUEST_POLL_MS when a host has the port open (SERIO_IS_CONNECTED), otherwise SERCON_IDLE_POLL_MS, so
   * that the first request of a host is answered within SERCON_IDLE_POLL_MS. The wait for a key then ends at least that often, and serialConsoleRequestPoll() runs.
   * Neither wait restarts the auto-off time: an idle calculator powers off with the cable in.
   *
   * \return uint32_t
   ***********************************************/
  uint32_t serialConsoleRequestWake(void);

  /********************************************//**
   * \brief Takes the requests V, X and M waiting on SERCON_REQUEST_CHANNEL, runs them, and answers each one on the same channel
   *
   * It is called from program_main() while the calculator waits for a key, never while a program runs. A line that is not a request is kept for S.RCV and S.RCV_p,
   * up to SERCON_HELD_LINES lines, and the requests after it are still answered. When SERCON_HELD_LINES lines are kept, no request is taken until S.RCV or S.RCV_p
   * takes one of them, or S.CON is cleared.
   *
   * \return void
   ***********************************************/
  void serialConsoleRequestPoll(void);

#endif // !SERIALCONSOLE_H
