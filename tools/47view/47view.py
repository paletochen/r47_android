#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
# SPDX-FileCopyrightText: Copyright The WP43 and C47 Authors
"""47view.py: a PC window for the C47 and R47 serial console (system flag S.CON, setting S.MOD).

It shows the calculator screen with a keyboard below it, like the SwissMicros web monitor, and a log of the lines received on every channel, 0 to 10.
A check box shows or hides each channel, and separate check boxes do the same for the screen rows, the key reports and the keyboard.

Keys: a click on a key of the window sends KP and KR on channel 0, the same key presses as the web monitor sends.

Send line: a typed line goes to channel 2 or 3, where S.RCV 2 or S.RCV 3 takes it. "N:text" sends text on channel N, 0 to 3, as in the web monitor.
With Bytes, the line is typed as hexadecimal digits, two per byte, and is sent as a line of bytes for S.RCV 2 or S.RCV 3.
With Value, the line is a value for S.RCV 2 or S.RCV 3: a real 3.14, an integer 123, a short integer ff#16, a complex number 1-2i, a string "text", or
a matrix [[1, 2], [3, 4]] or [1 2; 3 4]. A date is typed 2026-12-01 and a time 1:02:03. The value is sent in the state file format; a matrix is sent
one element per line, each line after the OK for the previous one.
With Request, the line is a request on channel 3, whichever channel is selected: V; M and a menu name; or X, a catalogue name, the position k counted
from 1, and the parameter. When k and the parameter are not typed, k is 1 and the parameter is -. Examples: M USB, X SIN, X S.SEND 1 2. A name that
contains a space is typed in double quotes. The parameter is a register number, - for the parameter given in the item table, =0 or =1, or @, & or #
followed by a name; names are sent as hexadecimal digits.

Value editor: opens a form for each type: a real with its angle, a long or short integer, a complex number, a string, a date (year, month, day, and
the first day of the Gregorian calendar), a time (hours, minutes, seconds), and a real or complex matrix in a grid, or loaded from or saved to a CSV
file. Load last received fills the form with the last value sent by S.SEND.

Send file: sends a file as bytes, after a header, for S.RCV; X is then a vector of its bytes. A .p47 program file is sent as a program for S.RCVp
instead. Save program writes the last program received from S.SENDp to a .p47 file, in the same format as WRITEP.

Functions: opens a list of every item that has a catalogue name, read from 47view-functions.js next to this file (make_function_list.py writes it from
src/c47/items.c), with a search box and a parameter box. Run sends the request X for the selected item, with its name in hexadecimal digits and its
position k.

Set clock: sets the date and time of the calculator to those of the PC. The time and then the date are sent as values on channel 2. Each value is
followed by the requests X S.RCV 1 2, X SETTIM or X SETDAT, and X DROPx, each one sent after the answer OK 0 to the previous one, so the stack ends as
it was. Any other answer stops the sequence: after an error, undo restores the stack as it was before S.RCV, and no X DROPx is sent.

47view.html, next to this file, is the same window in a web browser, without Python, Tk or GTK. It uses Web Serial for the calculator in Chrome, Edge
or Opera, and the WebSocket ws://localhost:4048 of the simulator in every browser.

    python3 47view.py                      # finds the calculator port by its SwissMicros name or by the USB ID 0483:5740
    python3 47view.py COM3                 # or a given port: COM3 on Windows, /dev/ttyACM0 on Linux, /dev/cu.usbmodem... on macOS
    python3 47view.py /tmp/c47-sercon      # the simulator with S.CON set, on Linux and macOS: its pseudo-terminal (r47-sercon for the R47)
    python3 47view.py socket://localhost:4047  # the simulator with S.CON set, on every system: its TCP port
    python3 47view.py --scale 3            # the screen at 3 times its size (400 x 240 pixels); without --scale, the size follows the key font
    python3 47view.py --capture FILE.bin   # also writes every byte received to FILE.bin
    python3 47view.py --raw                # also shows the screen rows in the log, one short line per row, under the Rows check box
    python3 47view.py --record shots       # each recording goes to a new folder shots/YYYYMMDD-HHMMSS, frame-NNNNN.png, 10 per second; the Record button does the same
                                            # at Stop, if ffmpeg is on the PATH, the folder also gets screen.mp4, made with the command below
    ffmpeg -framerate 10 -i shots/20261205-101500/frame-%05d.png -pix_fmt yuv420p screen.mp4   # a recording as a video
    magick -delay 10 shots/20261205-101500/frame-*.png screen.gif                                # or as an animated GIF
    python3 47view.py --replay FILE.bin    # shows a captured stream, without a port

The key labels need the C47 font of the simulator, res/fonts/C47__StandardFont.ttf, to be installed: on Linux copy it to ~/.local/share/fonts and run
fc-cache; on Windows and macOS open it and choose Install.
It needs Python 3 with tkinter, and pyserial for a port: pip install pyserial, or in the MSYS2 UCRT64 environment pacman -S
mingw-w64-ucrt-x86_64-python-pyserial.
On Linux the user needs access to the port: the group uucp (Arch) or dialout (Debian and Ubuntu).
When the connection is lost, the port is closed. It is opened again when the calculator or the simulator comes back, and V and L are sent again.

Byte stream of the DMCP5 3.58 serial console. S.MOD on the calculator selects the streams: 8 IR printer, 4 printf, 2 keys, 1 screen, in the order of
the check boxes; the default is 3.
  A byte 0x10 + n switches the stream to channel n, and a line ends in LF.
  Channel 0: the answer to V; the screen rows, "L <yy> " and 58 bytes with the top bit set (400 pixels, 7 per byte, least significant bit first); and
  the key reports "K <k1> <k2> <tttttt>". yy is two lower case hexadecimal digits, ef (239) for the top screen row. Pixel x is in byte 49 - x/8, bit 7
  - x%8, and a dark pixel is a 0 bit.
  Channel 1: the printf output.
  Channels 2 and 3: the lines of S.SEND 2 and S.SEND 3, and the lines for S.RCV 2 and S.RCV 3.
  Channels 4 to 9: the lines of S.SEND 4 to S.SEND 9. They are output only: the firmware drops a line sent to the calculator on these channels.
  A line starting with the byte 0x02, on channels 2 to 9: the bytes of S.SENDb, two lower case hexadecimal digits per byte. The log shows them in
  hexadecimal and as text, and Save bytes writes all bytes received this way since the last Clear log to a file.
  A line starting with the byte 0x03, on channels 2 to 9: a value of S.SEND in the state file format, the type tag and the value, such as "Real 3.25",
  "LonI 123", "ShoI +0xff 16", "Cplx 1 -2" or "Stri text". A matrix is "Rema 2 2" or "Cxma 2 2", followed by one line per element, row by row. The log
  shows the value, a matrix one row per line.
  On channels 2 and 3, the line 0x03 "OK" is the answer of S.RCV to each line it takes: a text line, a value line, or a line of bytes after a header
  line 0x02 "#" and the byte count, up to 126 bytes per line. Since every line gets an answer, the window shows next to the send line how many lines
  are still waiting on the calculator.
  A line longer than the 256-byte input FIFO is sent in parts: a line 0x03 "#L" and the number of parts, then each part as 0x03 and the next 200 bytes
  of the line, each after an OK. The calculator joins up to 1600 bytes.
  A line 0x02 "#P", the byte count, a space and the program file version: the header of a program from S.SENDp, or for S.RCVp. The program bytes
  follow as lines of bytes, up to 126 per line. The calculator answers OK after the header and after each line, as for S.RCV.
  A line 0x03 "ERR" and a reason, in place of an OK: S.RCV or S.RCVp refused the line, and the sender stops. S.RCV refuses a program header, and
  S.RCVp refuses any other line.
  A line starting with the byte 0x05, on channel 3: a request from the PC, with a number chosen by the PC, the verb and its arguments. The calculator
  answers with 0x05, the same number, and OK, NOMENU, or ERR and a reason. The log shows each answer next to its request.
  Channel 10, with S.MOD 8: the bytes sent to the IR printer, as "IR " and their hexadecimal digits. 47view.py sends them to the HP82240B printer
  emulator on UDP 127.0.0.1:5025, as the simulator does with its printer bytes, so the emulator can also print from the calculator.
When it opens the port, 47view.py sends V and L on channel 0, and the calculator answers with its name and the screen. The name in the HW field of the
V answer selects the key labels: C47 and R47 each have a set of labels. For another firmware, such as Free42 on a DM42n, the keys show the DMCP key
numbers, or the C47 or R47 labels selected next to the Keyboard check box or with --keyboard.
"""
import argparse
import datetime
import json
import os
import re
import shutil
import subprocess
import queue
import sys
import threading
import time

WIDTH, HEIGHT = 400, 240
ROW_BYTES = WIDTH // 8
PACKED_ROW_BYTES = 58
CHANNEL_BYTE = 0x10
NUMBER_OF_CHANNELS = 11
USB_NAME = 'swissmicros'
STM32_VCP_ID = (0x0483, 0x5740)              # The USB vendor and product ID of the DMCP5 3.58 serial console
SEND_CHANNELS = (2, 3)                       # Input channels of S.RCV
TYPED_CHANNELS = range(4)                    # Input channels for "N:text"; channels 0 and 1 are used by the firmware
FRAME_GAP = 0.08                             # Seconds without a new row after which the screen is taken as one complete frame
RECORD_RATE = 10                             # Pictures per second while recording
BYTES_CHAR = 0x02                            # First byte of a line of bytes (S.SENDb, S.RCV), before the hexadecimal digits
TYPED_CHAR = 0x03                            # First byte of a line with a value in the state file format (S.SEND, S.RCV)
REQUEST_CHAR = 0x05                          # First byte of a request from the PC and of its answer, SERCON_REQUEST_CHAR
REQUEST_CHANNEL = 3                          # Channel for the requests and their answers, SERCON_REQUEST_CHANNEL
NAME_SLOTS = {0x0100: 0x017F, 0x1D00: 0x045A, 0x2200: 0x2C6F}  # Code points whose low byte is 0, and the slots utf8ToString() maps them to
TYPE_TAGS = ('Real', 'Time', 'Date', 'LonI', 'Stri', 'ShoI', 'Cplx', 'Rema', 'Cxma')  # Types S.RCV accepts: the state file types a stack register can contain
LINE_PAYLOAD_MAX = 254                       # Maximum bytes of a line for S.RCV, its first byte included, so that with '\n' it fits in the 256-byte input FIFO
PART_BYTES = 200                             # Bytes of a long line in each part after the #L header
JOIN_MAX = 1600                              # Maximum size of a long line joined by the calculator, SERCON_JOIN_MAX
JOIN_PARTS_MAX = 16                          # Maximum number of parts of a long line, SERCON_JOIN_PARTS_MAX
TYPED_FIRST_WAIT = 120.0                     # Seconds to wait for the OK of the first line, which includes the time to run S.RCV on the calculator
TYPED_NEXT_WAIT = 5.0                        # Seconds to wait for the OK of each following line; S.RCV waits 2 s for the line itself
RECEIVE_BYTES_MAX = 126                      # Bytes per line for S.RCV: 0x02, 252 digits and '\n' make 254 bytes, inside the 256-byte input FIFO
BYTES_BLOCK_MAX = 4095                       # Maximum bytes after a header "#" and the count: the columns of a C47 vector are a 12-bit field
LINES_A_SCREEN = 16                          # Number of key font lines across the screen width, as on the DM42n keyboard; sets the automatic scale
CALCULATOR_PROPORTION = 980 / 526            # Height to width ratio of the screen and keyboard, as in the vertical simulator window, 526 by 980
REOPEN_PERIOD = 1.0                          # Seconds between attempts to open the port again after the connection is lost
CHANNEL_COLOURS = ('#800080', '#606060', '#004080', '#006060', '#805000', '#805000', '#805000', '#805000', '#805000', '#805000', '#805000')

# DMCP key codes from dmcp.h, KEY_SIGMA 1 to KEY_ADD 37 and KEY_F1 38 to KEY_F6 43, in keyboard rows, and the C47 labels of keys 1 to 37
SOFTKEY_ROW = (38, 39, 40, 41, 42, 43)
KEY_ROWS = ((1, 2, 3, 4, 5, 6), (7, 8, 9, 10, 11, 12), (13, 14, 15, 16, 17), (18, 19, 20, 21, 22), (23, 24, 25, 26, 27), (28, 29, 30, 31, 32),
            (33, 34, 35, 36, 37))
# C47 key labels of keys 1 to 37 (primary, f shifted, g shifted and letter): the itemSoftmenuName of kbd_std_C47 in src/c47/assign.c, in UTF-8 as
# returned by stringToUtf8(). Some are glyphs of the C47 font, such as \u221a\u037f for the square root of x, and need C47__StandardFont.
C47_KEYS = (
    ('\u03a3+', '\u2192I', 'a b/c', 'A'),  # 21
    ('1/x', 'y\u02e3', '#', 'B'),  # 22
    ('\u221a\u037f', 'x\u2162', '.ms', 'C'),  # 23
    ('LOG', '10\u02e3', '.d', 'D'),  # 24
    ('LN', '\u2147\u02e3', 'LBL', 'E'),  # 25
    ('XEQ', '\u03b1', 'GTO', 'F'),  # 26
    ('STO', '|x|', '\u2221', 'G'),  # 31
    ('RCL', '%', '\u0394%', 'H'),  # 32
    ('R\u2193', '\u03c0', '\u221c\u0232', 'I'),  # 33
    ('SIN', 'ASIN', '\u2148', 'J'),  # 34
    ('COS', 'ACOS', '\u2192R', 'K'),  # 35
    ('TAN', 'ATAN', '\u2192P', 'L'),  # 36
    ('ENTER', 'COMPLEX', 'CPX', ''),  # 41
    ('x\u21c4y', 'LASTx', 'STK', 'M'),  # 42
    ('CHS', 'MODE', 'TRG', 'N'),  # 43
    ('EEX', 'DISP', 'EXP', 'O'),  # 44
    ('\u2190', '\u238c', 'CLR', ''),  # 45
    ('\u2191', 'BST', 'REGS', ''),  # 51
    ('7', 'EQN', 'HOME', 'P'),  # 52
    ('8', 'ADV', 'FIN', 'Q'),  # 53
    ('9', 'MATX', 'X.FN', 'R'),  # 54
    ('\u00f7', 'STAT', 'PLOT', 'S'),  # 55
    ('\u2193', 'SST', 'FLGS', ''),  # 61
    ('4', 'BASE', 'BITS', 'T'),  # 62
    ('5', 'CONV', 'CLK', 'U'),  # 63
    ('6', 'FLAG', 'REAL', 'V'),  # 64
    ('\u00d7', 'PROB', 'INTS', 'W'),  # 65
    ('f/g', '', '', ''),  # 71
    ('1', 'ASN', 'KEYS', 'X'),  # 72
    ('2', 'USER', '\u03b1.FN', 'Y'),  # 73
    ('3', 'P.FN', 'LOOP', 'Z'),  # 74
    ('-', 'PRINT', 'I/O', '_'),  # 75
    ('EXIT', 'OFF', 'SNAP', ''),  # 81
    ('0', 'VIEW', 'STOPW', ':'),  # 82
    ('.', 'SHOW', 'INFO', ','),  # 83
    ('R/S', 'PRGM', 'TEST', '?'),  # 84
    ('+', 'CAT', 'CNST', ''),  # 85
)
# R47 key labels in the same form, from kbd_std_R47f_g, the R47 layout after a reset. Keys 35 and 36 are f and g.
R47_KEYS = (
    ('x\u2162', '\u2148', '\u2192R', 'A'),  # 21
    ('\u221a\u037f', '\u2148\u229a', '\u2192P', 'B'),  # 22
    ('1/x', 'x!', '.ms', 'C'),  # 23
    ('y\u02e3', '\u221c\u0232', '.d', 'D'),  # 24
    ('LOG', '10\u02e3', '\u2192I', 'E'),  # 25
    ('LN', '\u2147\u02e3', '#', 'F'),  # 26
    ('STO', '|x|', '\u2221', 'G'),  # 31
    ('RCL', '%', '\u0394%', 'H'),  # 32
    ('R\u2193', '\u03c0', 'R\u2191', 'I'),  # 33
    ('DRG', 'USER', 'ASN', 'J'),  # 34
    ('f', '', '', ''),  # 35
    ('g', '', '', ''),  # 36
    ('ENTER', 'COMPLEX', 'CPX', ''),  # 41
    ('x\u21c4y', 'LASTx', 'STK', 'K'),  # 42
    ('CHS', 'DISP', 'TRG', 'L'),  # 43
    ('EEX', 'PFX', 'EXP', 'M'),  # 44
    ('\u2190', '\u238c', 'CLR', ''),  # 45
    ('XEQ', '\u03b1', 'GTO', '_'),  # 51
    ('7', 'SIN', 'ASIN', 'N'),  # 52
    ('8', 'COS', 'ACOS', 'O'),  # 53
    ('9', 'TAN', 'ATAN', 'P'),  # 54
    ('\u00f7', 'STAT', 'PLOT', 'Q'),  # 55
    ('\u2191', 'BST', 'REGS', ''),  # 61
    ('4', 'BASE', 'BITS', 'R'),  # 62
    ('5', 'INTS', 'REAL', 'S'),  # 63
    ('6', 'MATX', 'X.FN', 'T'),  # 64
    ('\u00d7', 'EQN', 'ADV', 'U'),  # 65
    ('\u2193', 'SST', 'FLGS', ''),  # 71
    ('1', 'PREF', 'KEYS', 'V'),  # 72
    ('2', 'CONV', 'CLK', 'W'),  # 73
    ('3', 'FLAG', '\u03b1.FN', 'X'),  # 74
    ('-', 'PROB', 'FIN', 'Y'),  # 75
    ('EXIT', 'OFF', 'INFO', ''),  # 81
    ('0', 'VIEW', 'I/O', 'Z'),  # 82
    ('.', 'SHOW', 'a b/c', ','),  # 83
    ('R/S', 'PRGM', 'P.FN', '?'),  # 84
    ('+', 'CAT', 'CNST', ''),  # 85
)
KEY_LABELS = {'C47': C47_KEYS, 'R47': R47_KEYS}
C47_FONT = 'C47__StandardFont'               # Simulator font res/fonts/C47__StandardFont.ttf, used when it is installed
F_COLOUR, G_COLOUR, LETTER_COLOUR = '#E5AE5A', '#7EB6BA', '#a5a5a5'  # $fGold, $gBlue and $letterGrey of res/c47_pre.css


def unpackRow(packed):
    """Unpacks 58 bytes of 7 bits, least significant bit first, into the 50 bytes of a row."""
    row = bytearray()
    accumulator = 0
    bits = 0
    for byte in packed:
        accumulator |= (byte & 0x7F) << bits
        bits += 7
        while bits >= 8 and len(row) < ROW_BYTES:
            row.append(accumulator & 0xFF)
            accumulator >>= 8
            bits -= 8
    return bytes(row)


def splitLine(line):
    """Splits a line into its ASCII part, up to the first byte with the top bit set, and its binary part from that byte on."""
    for i, byte in enumerate(line):
        if byte & 0x80:
            return line[:i], line[i:]
    return line, b''


def lcdRow(line):
    """Returns the wire row number of a screen row line, or None for any other line. The DMCP5 3.58 firmware sends "L ", two lower case hexadecimal digits
    and a space, then 58 bytes with the top bit set; upper case digits and a missing space are accepted too."""
    text, binary = splitLine(line)
    text = text.rstrip(b' ')
    if len(text) != 4 or text[:2] != b'L ' or len(binary) != PACKED_ROW_BYTES:
        return None
    try:
        return int(text[2:4].decode('ascii'), 16)
    except ValueError:
        return None


class Stream:
    """Splits the received bytes into events: ('row', y, pixels, wire) for a screen row, ('ir', channel, printer bytes), ('bytes', channel, bytes)
    for S.SENDb, ('typed', channel, type tag, value, matrix rows or None) for S.SEND, ('ok', channel) and ('err', channel, reason) for S.RCV,
    ('request', channel, number, answer) for the answer to a request, and ('line', channel, text).

    pixels is a list of 400 values, 1 for a dark pixel. y is the screen row, 0 at the top, and wire is the row number on the wire, 239 at the top.
    """

    def __init__(self):
        self.lock = threading.Lock()
        self.channel = 0
        self.line = bytearray()
        self.matrices = {}                    # Per channel: [type tag, rows, columns, element lines] of an S.SEND matrix that is not complete yet
        self.programs = {}                    # Per channel: [byte count, version, bytes] of an S.SENDp program that is not complete yet

    def feed(self, data):
        with self.lock:
            return self.feedBytes(data)

    def reset(self):
        """Drops the unfinished line of the lost connection, and starts again on channel 0."""
        with self.lock:
            self.channel = 0
            self.line = bytearray()
            self.matrices = {}

    def feedBytes(self, data):
        events = []
        for byte in data:
            if CHANNEL_BYTE <= byte < CHANNEL_BYTE + NUMBER_OF_CHANNELS:
                self.channel = byte - CHANNEL_BYTE
            elif byte == 0x0A:
                events.extend(self.endOfLine(bytes(self.line)))
                self.line = bytearray()
            else:
                self.line.append(byte)
        return events

    def endOfLine(self, line):
        wire = lcdRow(line) if self.channel == 0 else None
        if wire is not None:
            y = HEIGHT - 1 - wire
            if not 0 <= y < HEIGHT:
                return []
            row = unpackRow(splitLine(line)[1])
            pixels = [0 if (row[ROW_BYTES - 1 - x // 8] >> (7 - x % 8)) & 1 else 1 for x in range(WIDTH)]
            return [('row', y, pixels, wire)]
        if line[:1] == bytes([TYPED_CHAR]):
            return self.typedLine(line[1:].decode('utf-8', 'replace'))
        answer = re.fullmatch(rb'\x05(\d+) (.*)', line, re.DOTALL) if self.channel == REQUEST_CHANNEL else None
        if answer:
            return [('request', self.channel, int(answer.group(1)), answer.group(2).decode('utf-8', 'replace'))]
        if line[:1] == bytes([BYTES_CHAR]):
            header = re.fullmatch(rb'#P(\d+) (\d+)', line[1:])
            if header:
                self.programs[self.channel] = [int(header.group(1)), int(header.group(2)), bytearray()]
                return []
            try:
                data = bytes.fromhex(line[1:].decode('ascii'))
            except ValueError:
                data = None
            program = self.programs.get(self.channel)
            if program and data is not None:
                program[2] += data
                if len(program[2]) < program[0]:
                    return []
                del self.programs[self.channel]
                return [('program', self.channel, program[1], bytes(program[2][:program[0]]))]
            if data is not None:
                return [('bytes', self.channel, data)]
        if line.startswith(b'IR '):
            try:
                return [('ir', self.channel, bytes.fromhex(line[3:].decode('ascii')))]
            except ValueError:
                pass
        text = bytes(byte for byte in line if byte < 0x80).decode('utf-8', 'replace') if self.channel <= 1 else line.decode('utf-8', 'replace')
        return [('line', self.channel, text)]

    def typedLine(self, text):
        """Handles a value line of S.SEND, or the OK of S.RCV. A matrix becomes one event when its last element line has arrived, with its rows as lists of
        element texts."""
        if text == 'OK':
            return [('ok', self.channel)]
        if text == 'ERR' or text.startswith('ERR '):
            return [('err', self.channel, text[4:])]
        matrix = self.matrices.get(self.channel)
        if matrix:
            matrix[3].append(text)
            if len(matrix[3]) < matrix[1] * matrix[2]:
                return []
            del self.matrices[self.channel]
            rows = [matrix[3][r * matrix[2]:(r + 1) * matrix[2]] for r in range(matrix[1])]
            return [('typed', self.channel, matrix[0], '%d %d' % (matrix[1], matrix[2]), rows)]
        tag, _, value = text.partition(' ')
        if tag[:4] in ('Rema', 'Cxma'):
            try:
                rows, columns = (int(word) for word in value.split())
            except ValueError:
                rows = columns = 0
            if rows * columns > 0:
                self.matrices[self.channel] = [tag, rows, columns, []]
                return []
        return [('typed', self.channel, tag, value, None)]


NUMBER = r'[+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?'
COMPLEX = re.compile(r'\(?\s*(%s)\s*([+-])\s*(?:i\s*(%s)|(%s)\s*i)\s*\)?$' % (NUMBER, r'(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?',
                                                                       r'(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?'))


def complexParts(text):
    """Returns the real and imaginary parts, as texts, of 1+2i, 1-i2, (3-4i) or -4i, or of a real with imaginary part 0; None when the text is not a complex
    number."""
    text = text.strip()
    if re.fullmatch(NUMBER, text):
        return text, '0'
    found = COMPLEX.match(text)
    if found:
        return found.group(1), found.group(2) + (found.group(3) or found.group(4))
    found = re.fullmatch(r'\(?\s*([+-]?)\s*(?:i\s*((?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)?|((?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)\s*i)\s*\)?', text)
    if found:                                 # An imaginary number: 4i, -4i, i4 or i
        return '0', (found.group(1) or '+') + (found.group(2) or found.group(3) or '1')
    return None


def valueLines(typed):
    """Returns the lines of a value for S.RCV, the first one with the type tag and the value, or an error text.

    Accepted: a real 3.14, an integer 123 (a long integer), a short integer 255#16, a complex number 1-2i, a string "text", a matrix [[1, 2], [3, 4]]
    or [1 2; 3 4], with complex elements written as 1+2i. A line that starts with a state file type tag is sent as typed. Numbers keep their digits as typed."""
    text = typed.strip()
    if text[:4] in TYPE_TAGS and (len(text) == 4 or text[4] in ' :'):
        if text[:4] in ('Rema', 'Cxma'):
            return 'Value: type a matrix as [[1, 2], [3, 4]] or [1 2; 3 4]'
        return [text]
    if len(text) >= 2 and text[0] == '"' and text[-1] == '"':
        return ['Stri ' + text[1:-1]]
    if text.startswith('['):
        inner = text[1:-1].strip() if text.endswith(']') else ''
        rowTexts = re.findall(r'\[([^\[\]]*)\]', inner) if inner.startswith('[') else inner.split(';')
        rows = [[element for element in re.split(r'[,\s]+', row.strip()) if element] for row in rowTexts]
        rows = [row for row in rows if row]
        if not rows or any(len(row) != len(rows[0]) for row in rows):
            return 'Value: a matrix needs rows of the same length, e.g. [[1, 2], [3, 4]] or [1 2; 3 4]'
        parts = [complexParts(element) for row in rows for element in row]
        if None in parts:
            return 'Value: a matrix element is a real such as 2.5 or a complex number such as 1-2i'
        if all(re.fullmatch(NUMBER, element) for row in rows for element in row):
            return ['Rema %d %d' % (len(rows), len(rows[0]))] + [element for row in rows for element in row]
        return ['Cxma %d %d' % (len(rows), len(rows[0]))] + ['%s %s' % part for part in parts]
    if '#' in text:
        number, _, base = text.partition('#')
        try:
            base = int(base)
            value = int(number.strip(), base)
        except ValueError:
            return 'Value: a short integer is the digits of its base, # and the base 2 to 16, e.g. ff#16'
        if not 2 <= base <= 16:
            return 'Value: a short integer is the digits of its base, # and the base 2 to 16, e.g. ff#16'
        return ['ShoI %s0x%x %d' % ('-' if value < 0 else '+', abs(value), base)]
    found = re.fullmatch(r'(-?\d{1,4})-(\d{1,2})-(\d{1,2})', text)
    if found:
        year, month, day = (int(part) for part in found.groups())
        if not 1 <= month <= 12 or not 1 <= day <= 31:
            return 'Value: a date is year-month-day, e.g. 2026-12-01'
        return ['Date ' + dateValue(year, month, day)]
    found = re.fullmatch(r'(\d+):(\d{1,2}):(\d{1,2}(?:\.\d+)?)', text)
    if found:
        return ['Time ' + timeValue(*found.groups())]
    if re.fullmatch(r'[+-]?\d+', text):
        return ['LonI ' + text]
    if re.fullmatch(NUMBER, text):
        return ['Real ' + text]
    parts = complexParts(text)
    if parts:
        return ['Cplx %s %s' % parts]
    return 'Value: type a real 3.14, an integer 123, ff#16, a complex number 1-2i, "text", a date 2026-12-01, a time 1:02:03 or a matrix [[1, 2], [3, 4]]'


# First day of the Gregorian calendar, as a Julian day number; C47 uses the Julian calendar for earlier dates. It is 14 Sep 1752 after a reset.
GREGORIAN_STARTS = (('14 Sep 1752, after a reset', 2361222), ('15 Oct 1582', 2299161), ('1 Jan 1873', 2405160), ('1 Oct 1949', 2433191),
                    ('Gregorian only', 0))
ANGLE_TAGS = (('none', ''), ('DEG', ':DEG'), ('RAD', ':RAD'), ('GRAD', ':GRAD'), ('D.MS', ':DMS'), ('MUL\u03c0', ':MULTPI'))


def wireLines(lines, marker):
    """Returns the lines to send, each without its channel byte and '\n'. A line longer than LINE_PAYLOAD_MAX is sent as a header "#L" with the number
    of parts, then each part as TYPED_CHAR and the next PART_BYTES bytes of the line. marker is the first byte of each line, None for text. Returns a
    string with the error text when the value cannot be sent."""
    wire = []
    for line in lines:
        payload = (b'' if marker is None else bytes([marker])) + line.encode('utf-8')
        if len(payload) <= LINE_PAYLOAD_MAX:
            wire.append(payload)
            continue
        parts = -(-len(payload) // PART_BYTES)
        if len(payload) > JOIN_MAX or parts > JOIN_PARTS_MAX:
            return 'Send: a line of %d bytes is longer than the %d the calculator joins' % (len(payload), JOIN_MAX)
        wire.append(bytes([TYPED_CHAR]) + b'#L %d' % parts)
        wire += [bytes([TYPED_CHAR]) + payload[i:i + PART_BYTES] for i in range(0, len(payload), PART_BYTES)]
    return wire


def calculatorName(text):
    """Converts text to the calculator character encoding, as utf8ToString() does: a code point below 0x80 becomes one byte, any other code point becomes
    0x8000 plus the code point, in two bytes, high byte first. A code point whose low byte is 0 becomes '?', unless NAME_SLOTS maps it to a slot. Returns
    None for a code point above 0xFFFF."""
    name = bytearray()
    for character in text:
        point = NAME_SLOTS.get(ord(character), ord(character))
        if point > 0xFFFF:
            return None
        if point < 0x80:
            name.append(point)
        elif point & 0xFF == 0:
            name += b'?'
        else:
            name += ((point | 0x8000) & 0xFFFF).to_bytes(2, 'big')
    return bytes(name)


def requestParameter(parameter):
    """Converts the parameter of a request X to its form on the line: a register number, - for the parameter given in the item table, =0 or =1, or @, & or #
    followed by a name in hexadecimal digits of calculatorName(). Returns None for any other text."""
    if parameter[:1] in ('@', '&', '#') and len(parameter) > 1 and calculatorName(parameter[1:]):
        return parameter[0] + calculatorName(parameter[1:]).hex()
    if parameter in ('-', '=0', '=1') or parameter.isdigit():
        return parameter
    return None


def requestLine(number, typed):
    """Builds the line of a request from the PC, without its channel byte and '\n': "V", "M name" or "X name k parameter". When k and the parameter are not
    typed, k is 1 and the parameter is "-". Each name is sent in hexadecimal digits of calculatorName(). A word in double quotes is one word, spaces
    included. Returns a string with the error text when the line is wrong."""
    words = [quoted or bare for quoted, bare in re.findall(r'"([^"]*)"|(\S+)', typed)]
    verb = words[0].upper() if words else ''
    usage = 'Request: V, M and a menu name, or X, a catalogue name, k from 1 and a parameter: a register, -, =0, =1, or @, & or # and a name'
    names = [calculatorName(word) for word in words[1:]]
    if verb == 'V' and len(words) == 1:
        arguments = []
    elif verb == 'M' and len(words) == 2 and names[0]:
        arguments = [names[0].hex()]
    elif verb == 'X' and 2 <= len(words) <= 4 and names[0]:
        ordinal = words[2] if len(words) > 2 else '1'
        parameter = words[3] if len(words) > 3 else '-'
        if not ordinal.isdigit() or int(ordinal) < 1 or requestParameter(parameter) is None:
            return usage
        arguments = [names[0].hex(), ordinal, requestParameter(parameter)]
    else:
        return usage
    return bytes([REQUEST_CHAR]) + ' '.join([str(number), verb] + arguments).encode('ascii')


def loadFunctions(path=None):
    """Reads the list in 47view-functions.js next to this file, written by make_function_list.py from src/c47/items.c. Returns the list and None: a dict with
    lastItem and functions, each function a dict with item, name, hex, k, softkey, parameter, min, max, category, ptp and coded. Returns None and the
    reason when the file cannot be read."""
    path = path or os.path.join(os.path.dirname(os.path.abspath(__file__)), '47view-functions.js')
    try:
        with open(path, encoding='utf-8') as source:
            content = source.read()
        return json.loads(content[content.index('=') + 1:].strip().rstrip(';')), None
    except (OSError, ValueError) as error:
        return None, '%s: %s; run python3 tools/47view/make_function_list.py' % (path, error)


def functionParameterHint(function):
    """Describes what the parameter box of the function list accepts for a function: a TAM argument and its range, or - for the parameter given in the item
    table."""
    kind = function['parameter']
    if not kind.startswith('TM_'):
        return "- (the parameter of the item table)"
    if kind == 'TM_VALUE':
        return 'a number %d to %d' % (function['min'], function['max'])
    if kind in ('TM_LABEL', 'TM_LBLONLY', 'TM_SOLVE', 'TM_KEY'):
        return '# and a label name, or a number %d to %d' % (function['min'], function['max'])
    return 'a register number %d to %d, or @ and a variable name' % (function['min'], function['max'])


def programFromP47(content):
    """Reads the program file version and the program bytes of a .p47 file in the WRITEP format: six header lines, then one decimal byte per line."""
    lines = content.decode('ascii', 'replace').split('\n')
    if len(lines) < 6 or lines[0].strip() != 'PROGRAM_FILE_FORMAT' or lines[2].strip() != 'C47_program_file_version' or lines[4].strip() != 'PROGRAM':
        raise ValueError('not a C47 program file')
    count = int(lines[5])
    data = [int(line) for line in lines[6:6 + count]]
    if not 0 < count <= 65535 or len(data) != count or any(not 0 <= byte <= 255 for byte in data):
        raise ValueError('the program bytes are not the count of the file')
    return int(lines[3]), bytes(data)


def programToP47(version, data):
    """Returns the text of a .p47 file for a program, in the WRITEP format."""
    return ('PROGRAM_FILE_FORMAT\n0\nC47_program_file_version\n%d\nPROGRAM\n%d\n' % (version, len(data)) + ''.join('%d\n' % byte for byte in data)).encode('ascii')


def divInt(p, q):
    """Returns p / q rounded toward 0, as divInt() of src/c47/dateTime.c does."""
    return abs(p) // abs(q) * (1 if (p < 0) == (q < 0) else -1)


def julianDayNumber(year, month, day, firstGregorianDay=GREGORIAN_STARTS[0][1]):
    """Returns the Julian day number of a date, with the integer formulas of composeJulianDay() in src/c47/dateTime.c."""
    m1412 = divInt(month - 14, 12)
    jd = divInt((year + 4800 + m1412) * 1461, 4) + divInt((month - 12 * m1412 - 2) * 367, 12) - divInt(divInt(year + 4900 + m1412, 100) * 3, 4) + day - 32075
    if firstGregorianDay > 0 and jd < firstGregorianDay:
        jd = year * 367 - divInt((year + 5001 + divInt(month - 9, 7)) * 7, 4) + divInt(month * 275, 9) + day + 1729777
    return jd


def dateOfJulianDay(jd, firstGregorianDay=GREGORIAN_STARTS[0][1]):
    """Returns year, month and day of a Julian day number: in the Julian calendar before firstGregorianDay, in the Gregorian calendar from that day on."""
    f = jd + 1401
    if firstGregorianDay == 0 or jd >= firstGregorianDay:
        f += (4 * jd + 274277) // 146097 * 3 // 4 - 38
    e = 4 * f + 3
    h = 5 * (e % 1461 // 4) + 2
    day = h % 153 // 5 + 1
    month = (h // 153 + 2) % 12 + 1
    return e // 1461 - 4716 + (14 - month) // 12, month, day


def dateValue(year, month, day, firstGregorianDay=GREGORIAN_STARTS[0][1]):
    """Returns the state file value of a date: seconds, that is the Julian day number times 86400, plus 43200."""
    return str(julianDayNumber(year, month, day, firstGregorianDay) * 86400 + 43200)


def dateText(value, firstGregorianDay=GREGORIAN_STARTS[0][1]):
    """Formats the state file value of a date as 2026-12-01, or returns the value unchanged when it is not a number."""
    from decimal import Decimal, InvalidOperation
    try:
        year, month, day = dateOfJulianDay(int((Decimal(value) - 43200) // 86400), firstGregorianDay)
    except (InvalidOperation, ValueError):
        return value
    return '%04d-%02d-%02d' % (year, month, day)


def timeValue(hours, minutes, seconds):
    """Returns the state file value of a time: seconds, with the digits as typed."""
    from decimal import Decimal
    return format((Decimal(hours) * 3600 + Decimal(minutes) * 60 + Decimal(seconds)).normalize(), 'f')


def timeText(value):
    """Formats the state file value of a time as 1:02:03.25, or returns the value unchanged when it is not a number."""
    from decimal import Decimal, InvalidOperation
    try:
        seconds = Decimal(value)
    except InvalidOperation:
        return value
    sign = '-' if seconds < 0 else ''
    seconds = abs(seconds)
    hours, rest = divmod(seconds, 3600)
    minutes, rest = divmod(rest, 60)
    return '%s%d:%02d:%s%s' % (sign, hours, minutes, '0' if rest < 10 else '', format(rest.normalize(), 'f'))


def findPort():
    """Finds the port of a USB device with the SwissMicros name, or else the only port with the ST virtual COM port ID 0483:5740 of the DMCP5 3.58 serial
    console, which other STM32 devices use too. Returns the port name, None when there is no port, or a list of names when several ports have this ID."""
    from serial.tools import list_ports
    ports = list_ports.comports()
    for port in ports:
        if USB_NAME in ' '.join(str(field) for field in (port.manufacturer, port.product, port.description)).lower():
            return port.device
    candidates = [port.device for port in ports if (port.vid, port.pid) == STM32_VCP_ID]
    if len(candidates) == 1:
        return candidates[0]
    return candidates or None


def openPort(name):
    import serial
    return serial.serial_for_url(name, 115200, timeout=0.1)  # A port name or a URL. Opening a port sets DTR, and then the calculator starts sending


class Link:
    """The port and the thread that receives from it. When the connection is lost, the port is closed at once: a port left open keeps its name, and Linux
    would then give the calculator the next name when it comes back, /dev/ttyACM1 instead of /dev/ttyACM0. The link then tries every REOPEN_PERIOD seconds
    to open the port again: the name given on the command line, or else the port returned by findPort()."""

    def __init__(self, given, port, events, stream, capture, stop):
        self.given = given
        self.port = port
        self.events = events
        self.stream = stream
        self.capture = capture
        self.stop = stop
        self.lock = threading.Lock()
        self.sending = threading.Lock()
        self.cancelled = False
        # Lines sent on channels 2 and 3 that S.RCV has not answered yet, oldest first. S.RCV answers each line exactly once, with OK or with ERR and a
        # reason, so each answer belongs to the oldest entry: {'answer': queue} for a send that waits for the answer, {} for a line sent without waiting.
        self.waiting = {2: [], 3: []}

    def showWaiting(self):
        self.events.put([('waiting', len(self.waiting[2]), len(self.waiting[3]))])

    def forgetWaiting(self):
        """Starts a new connection: nothing is known about the lines of the previous one."""
        with self.lock:
            self.waiting = {2: [], 3: []}
        self.showWaiting()

    def answer(self, channel, answer):
        """Passes the answer of S.RCV, True for OK or the reason of an ERR, to the oldest line waiting on the channel."""
        with self.lock:
            entry = self.waiting[channel].pop(0) if self.waiting.get(channel) else {}
            answers = entry.get('answer')
        self.showWaiting()
        if answers:
            answers.put(answer)
        elif answer is not True:
            self.events.put([('closed', '%2d   ERR %s' % (channel, answer))])

    def sendTyped(self, channel, lines, marker=TYPED_CHAR):
        """Sends lines for S.RCV on channel 2 or 3. A single line is sent at once and counted until the calculator answers it, so several lines can be queued. A
        value with several lines, bytes after a header, or a long line in parts are sent in a separate thread, each line after the OK for the previous one.
        marker is the first byte of each line, None for text."""
        wire = wireLines(lines, marker)
        if isinstance(wire, str):
            self.events.put([('closed', wire)])
            return
        if len(wire) == 1 and not self.sending.locked():
            self.write(bytes([CHANNEL_BYTE + channel]) + wire[0] + b'\n')
            with self.lock:
                self.waiting[channel].append({})
            self.showWaiting()
            return
        if not self.sending.acquire(blocking=False):
            self.events.put([('closed', 'Send: the lines before are still being sent')])
            return

        def send():
            try:
                for number, line in enumerate(wire):
                    self.write(bytes([CHANNEL_BYTE + channel]) + line + b'\n')
                    entry = {'answer': queue.Queue()}
                    with self.lock:
                        self.waiting[channel].append(entry)
                    self.showWaiting()
                    wait = TYPED_FIRST_WAIT if number == 0 else TYPED_NEXT_WAIT
                    try:
                        answer = entry['answer'].get(timeout=wait)
                    except queue.Empty:
                        answer = None
                    with self.lock:
                        entry.pop('answer', None)            # The line is still waiting on the calculator: its answer comes later to this entry
                    if answer is True:
                        continue
                    if answer is False:
                        self.events.put([('closed', 'Send: cancelled at line %d of %d' % (number + 1, len(wire)))])
                    elif answer is None:
                        self.events.put([('closed', 'Send: no OK for line %d in %g s; run S.RCV %d on the calculator' % (number + 1, wait, channel))])
                    else:
                        self.events.put([('closed', 'Send: the calculator refused line %d: %s' % (number + 1, answer))])
                    return
                kind = 'B' if marker == BYTES_CHAR else 'T' if marker == TYPED_CHAR else 'text'
                self.events.put([('snd', '%2d > %s taken by the calculator, %d line%s' % (channel, kind, len(wire), '' if len(wire) == 1 else 's'))])
            finally:
                self.sending.release()
        threading.Thread(target=send, daemon=True).start()

    def cancelSend(self):
        """Ends a send that waits for an OK; the line already sent stays counted until the calculator answers it."""
        with self.lock:
            entries = [entry for channel in (2, 3) for entry in self.waiting[channel] if 'answer' in entry]
        for entry in entries:
            entry['answer'].put(False)

    def write(self, data):
        with self.lock:
            port = self.port
        if port:
            try:
                port.write(data)
            except Exception:  # The connection is lost: the receiving thread closes the port and reports it
                pass

    def lose(self, port, error):
        with self.lock:
            self.port = None
        try:
            port.close()
        except Exception:
            pass
        self.events.put([('closed', '%s; trying to open the port again every %g s' % (error, REOPEN_PERIOD))])

    def reopen(self):
        name = self.given or findPort()
        if not name or isinstance(name, list):
            return
        try:
            port = openPort(name)
        except Exception:  # The calculator is not back yet, or S.CON is still off
            return
        self.stream.reset()
        with self.lock:
            self.port = port
        self.forgetWaiting()
        self.events.put([('open', name)])

    def run(self):
        while not self.stop.is_set():
            port = self.port
            if port is None:
                self.stop.wait(REOPEN_PERIOD)
                self.reopen()
                continue
            try:
                data = port.read(1)              # Returns at the first byte: read(4096) would wait until the timeout after every short line, such as an OK
                if data:
                    data += port.read(port.in_waiting)
            except Exception as error:  # The cable is unplugged, S.CON is cleared, or the simulator has ended
                self.lose(port, error)
                continue
            if data:
                if self.capture:
                    self.capture.write(data)
                    self.capture.flush()
                events = self.stream.feed(data)
                shown = []
                for event in events:
                    if event[0] == 'ok':
                        self.answer(event[1], True)
                    elif event[0] == 'err':
                        self.answer(event[1], event[2] or 'refused')
                    else:
                        shown.append(event)
                self.events.put(shown)


class Window:
    def __init__(self, arguments, port, events, stream):
        import tkinter as tk
        self.tk = tk
        self.stream = stream
        self.serial = port
        self.events = events
        self.scale = arguments.scale or 2
        self.recordFolder = arguments.record
        self.printer = None if arguments.printer == 'none' else (arguments.printer.rsplit(':', 1)[0], int(arguments.printer.rsplit(':', 1)[1]))
        self.printerSocket = None
        self.receivedBytes = bytearray()
        self.lastProgram = None               # (version, bytes) of the last program received from S.SENDp
        self.lastValue = None                 # The last ('typed', ...) event, for Load last received in the value editor
        self.editor = None
        self.functionList = None
        self.requests = {}                    # Request number -> typed line, for each request not answered yet
        self.clockSteps = []                  # Steps of Set clock not sent yet
        self.clockRequest = None              # Number of the Set clock request waiting for its answer
        self.requestNumber = 0
        self.simulator = False
        self.frameNumber = 0
        self.frameTime = None
        self.lastRowTime = 0.0
        self.screenChanged = False
        self.root = tk.Tk()
        self.root.title('C47 serial console')
        import tkinter.font
        self.fontInstalled = C47_FONT in tkinter.font.families(self.root)
        family = C47_FONT if self.fontInstalled else 'TkDefaultFont'
        self.keyFont = (family, 11)
        self.smallFont = (family, 8)
        if not arguments.scale:
            lineHeight = tkinter.font.Font(self.root, font=self.keyFont).metrics('linespace')
            self.scale = max(1, min(4, round(LINES_A_SCREEN * lineHeight / WIDTH)))
        calculator = tk.Frame(self.root, background='#303030')
        calculator.pack(side='left', fill='y', padx=8, pady=8)
        self.image = tk.PhotoImage(width=WIDTH * self.scale, height=HEIGHT * self.scale)
        self.image.put('#c8d0b8', to=(0, 0, WIDTH * self.scale, HEIGHT * self.scale))
        tk.Label(calculator, image=self.image, borderwidth=0).pack(padx=8, pady=8)
        self.keyboard = tk.Frame(calculator, background='#303030')
        self.keyboard.pack(padx=8, pady=(0, 8))
        self.keyLabels = {}
        self.buildKeyboard()
        self.fitKeys()

        side = tk.Frame(self.root)
        side.pack(side='left', fill='both', expand=True, padx=(0, 8), pady=8)
        buttons = tk.Frame(side)
        buttons.pack(fill='x')
        tk.Button(buttons, text='Whole screen', command=self.askScreen).pack(side='left')
        tk.Button(buttons, text='Identify', command=self.askVersion).pack(side='left', padx=4)
        tk.Button(buttons, text='Set clock', command=self.setClock).pack(side='left', padx=(0, 4))
        tk.Button(buttons, text='Save PNG', command=self.savePng).pack(side='left')
        tk.Button(buttons, text='Clear log', command=self.clearLog).pack(side='left', padx=4)
        tk.Button(buttons, text='Save bytes', command=self.saveBytes).pack(side='left', padx=(0, 4))
        tk.Button(buttons, text='Value editor', command=self.openEditor).pack(side='left', padx=(0, 4))
        tk.Button(buttons, text='Functions', command=self.openFunctions).pack(side='left', padx=(0, 4))
        tk.Button(buttons, text='Send file', command=self.sendFile).pack(side='left', padx=(0, 4))
        tk.Button(buttons, text='Cancel send', command=lambda: self.serial.cancelSend()).pack(side='left', padx=(0, 4))
        tk.Button(buttons, text='Save program', command=self.saveProgram).pack(side='left', padx=(0, 4))
        self.recordButton = tk.Button(buttons, text='Record', command=self.toggleRecording)
        self.recordButton.pack(side='left')
        self.status = tk.Label(buttons, text='', anchor='e')
        self.status.pack(side='right')
        shown = tk.Frame(side)
        shown.pack(fill='x', pady=4)
        tk.Label(shown, text='Channels:').pack(side='left')
        self.shown = []
        for channel in range(NUMBER_OF_CHANNELS):
            variable = tk.IntVar(value=1)
            self.shown.append(variable)
            tk.Checkbutton(shown, text=str(channel), variable=variable, command=self.applyFilters).pack(side='left')
        options = tk.Frame(side)
        options.pack(fill='x')
        tk.Label(options, text='Show:').pack(side='left')
        self.showRows = tk.IntVar(value=1 if arguments.raw else 0)
        self.showKeyReports = tk.IntVar(value=1)
        self.showKeyboard = tk.IntVar(value=1)
        tk.Checkbutton(options, text='Rows (channel 0)', variable=self.showRows, command=self.applyFilters).pack(side='left')
        tk.Checkbutton(options, text='Key reports (channel 0)', variable=self.showKeyReports, command=self.applyFilters).pack(side='left')
        tk.Checkbutton(options, text='Keyboard', variable=self.showKeyboard, command=self.applyFilters).pack(side='left')
        # Keyboard choice for another firmware, such as Free42 on a DM42n: shown only when the HW name in the V answer is neither C47 nor R47
        self.keyboardModel = tk.StringVar(value=arguments.keyboard)
        self.keyboardChoice = tk.Frame(options)
        tk.Label(self.keyboardChoice, text='as').pack(side='left')
        tk.OptionMenu(self.keyboardChoice, self.keyboardModel, 'key numbers', 'C47', 'R47',
                      command=lambda _model: self.labelKeys(self.hardware)).pack(side='left')
        self.hardware = ''
        self.labelKeys('')
        self.text = tk.Text(side, height=24, width=72, font='TkFixedFont')
        self.text.pack(fill='both', expand=True)
        for channel in range(NUMBER_OF_CHANNELS):
            self.text.tag_configure('ch%d' % channel, foreground=CHANNEL_COLOURS[channel])
        self.text.tag_configure('snd', foreground='#008000')
        self.text.tag_configure('closed', foreground='#c00000')
        self.text.tag_configure('rows', foreground=CHANNEL_COLOURS[0])
        self.text.tag_configure('keys', foreground='#806000')
        entry = tk.Frame(side)
        entry.pack(fill='x', pady=(4, 0))
        tk.Label(entry, text='Send on channel').pack(side='left')
        self.sendChannel = tk.IntVar(value=SEND_CHANNELS[0])
        for channel in SEND_CHANNELS:
            tk.Radiobutton(entry, text=str(channel), variable=self.sendChannel, value=channel).pack(side='left')
        self.sendMode = tk.StringVar(value='Text')
        for mode in ('Text', 'Bytes', 'Value', 'Request'):
            tk.Radiobutton(entry, text=mode, variable=self.sendMode, value=mode).pack(side='left')
        self.entry = tk.Entry(entry)
        self.entry.pack(side='left', fill='x', expand=True)
        self.entry.bind('<Return>', self.sendLine)
        self.waitingLabel = tk.Label(entry, text='')
        self.waitingLabel.pack(side='left', padx=(4, 0))
        if not self.serial:
            self.entry.configure(state='disabled')
        self.applyFilters()
        if not self.fontInstalled:
            self.log('closed', '[font] %s is not installed: some C47 key labels show other glyphs. Install res/fonts/%s.ttf, the font of the simulator.'
                     % (C47_FONT, C47_FONT))
        if not arguments.scale:
            self.fitScreen()
        if self.recordFolder:
            self.startRecording()
        self.root.after(50, self.pump)

    def fitScreen(self):
        """Reduces the screen scale while the window is taller than the display, before the first row is drawn."""
        self.root.update_idletasks()
        while self.scale > 1 and self.root.winfo_reqheight() > self.root.winfo_screenheight() - 80:
            self.scale -= 1
            self.image.configure(width=WIDTH * self.scale, height=HEIGHT * self.scale)
            self.image.put('#c8d0b8', to=(0, 0, WIDTH * self.scale, HEIGHT * self.scale))
            for column in range(60):
                self.keyboard.grid_columnconfigure(column, minsize=WIDTH * self.scale // 60)
            self.fitKeys()

    def fitKeys(self):
        """Makes the keys taller, inside each key, until the screen and the keyboard together are CALCULATOR_PROPORTION times as high as they are wide. The
        keyboard follows the width of the screen, and the key font alone would give it the same height at every scale."""
        for key, *_ in self.keyLabels.values():
            key.pack_configure(ipady=0)
        self.root.update_idletasks()
        calculator = self.keyboard.master
        missing = CALCULATOR_PROPORTION * calculator.winfo_reqwidth() - calculator.winfo_reqheight()
        rows = 1 + len(KEY_ROWS)
        if missing > 2 * rows:
            for key, *_ in self.keyLabels.values():
                key.pack_configure(ipady=int(missing / rows / 2))
        self.root.update_idletasks()

    def buildKeyboard(self):
        """Lays out one cell per key, in the rows of the DM42n, on a grid of 60 columns: a key in a row of six uses 10 columns, ENTER 20, and a key in a row of
        five 12. A cell shows the f and g labels above the key and the letter below it, as on the C47 keyboard."""
        tk = self.tk
        keyFont = self.keyFont
        smallFont = self.smallFont
        for column in range(60):
            self.keyboard.grid_columnconfigure(column, uniform='key', minsize=WIDTH * self.scale // 60)
        for r, row in enumerate((SOFTKEY_ROW,) + KEY_ROWS):
            column = 0
            for code in row:
                if len(row) == 6:
                    span = 10
                elif code == 13:
                    span = 20
                elif 13 in row:
                    span = 10
                else:
                    span = 12
                cell = tk.Frame(self.keyboard, background='#303030')
                cell.grid(row=r, column=column, columnspan=span, padx=2, pady=1, sticky='ew')
                shifted = tk.Frame(cell, background='#303030')
                shifted.pack(fill='x')
                fLabel = tk.Label(shifted, text='', background='#303030', foreground=F_COLOUR, font=smallFont, padx=0, pady=0)
                fLabel.pack(side='left')
                gLabel = tk.Label(shifted, text='', background='#303030', foreground=G_COLOUR, font=smallFont, padx=0, pady=0)
                gLabel.pack(side='right')
                key = tk.Label(cell, text='', relief='raised', borderwidth=2, background='#505050', foreground='#ffffff', font=keyFont)
                key.pack(fill='x')
                letter = tk.Label(cell, text='', background='#303030', foreground=LETTER_COLOUR, font=smallFont, padx=0, pady=0)
                letter.pack(anchor='e')
                key.bind('<ButtonPress-1>', lambda _event, code=code: self.pressKey(code))
                key.bind('<ButtonRelease-1>', lambda _event: self.releaseKey())
                self.keyLabels[code] = (key, fLabel, gLabel, letter)
                column += span

    def labelKeys(self, name):
        """Uses the C47 labels for HW C47 and the R47 labels for HW R47. For another firmware, the user chooses the labels of a calculator keyboard, or the DMCP
        key numbers, without shifted labels or letters."""
        self.hardware = name
        other = name != '' and name not in KEY_LABELS
        if other:
            self.keyboardChoice.pack(side='left', padx=(4, 0))
        else:
            self.keyboardChoice.pack_forget()
        model = self.keyboardModel.get() if other else name
        for code, (key, fLabel, gLabel, letter) in self.keyLabels.items():
            if code >= SOFTKEY_ROW[0]:
                labels = ('F%d' % (code - SOFTKEY_ROW[0] + 1), '', '', '')
            elif model in KEY_LABELS:
                labels = KEY_LABELS[model][code - 1]
            else:
                labels = ('%02d' % code, '', '', '')
            key.configure(text=labels[0])
            fLabel.configure(text=labels[1])
            gLabel.configure(text=labels[2])
            letter.configure(text=labels[3])

    def openEditor(self):
        if self.editor and self.editor.top.winfo_exists():
            self.editor.top.lift()
            return
        self.editor = ValueEditor(self)

    def openFunctions(self):
        if self.functionList and self.functionList.top.winfo_exists():
            self.functionList.top.lift()
            return
        self.functionList = FunctionList(self)

    def sendItemRequest(self, function, parameter):
        """Sends the request X for one item of the function list: its catalogue name in hexadecimal digits as in the list, its position k, and the parameter. The
        answer comes on REQUEST_CHANNEL, as for a typed request."""
        encoded = requestParameter(parameter)
        if encoded is None:
            self.log('closed', 'Functions: the parameter is a register number, -, =0, =1, or @, & or # and a name')
            return
        self.requestNumber += 1
        typed = 'X %s %d %s' % (function['name'], function['k'], parameter)
        self.requests[self.requestNumber] = typed
        self.log('snd', '%2d > R %d %s' % (REQUEST_CHANNEL, self.requestNumber, typed))
        line = '%d X %s %d %s' % (self.requestNumber, function['hex'], function['k'], encoded)
        self.write(bytes([CHANNEL_BYTE + REQUEST_CHANNEL, REQUEST_CHAR]) + line.encode('ascii') + b'\n')

    def sendBytes(self, channel, data):
        """Sends bytes for S.RCV: up to RECEIVE_BYTES_MAX in one line, or more after a header line "#" and the count, RECEIVE_BYTES_MAX per line, each line after
        the OK for the previous one."""
        if not 0 < len(data) <= BYTES_BLOCK_MAX:
            self.log('closed', 'Bytes: 1 to %d bytes' % BYTES_BLOCK_MAX)
            return
        if not self.serial:
            self.log('closed', 'Bytes: no port')
            return
        if len(data) <= RECEIVE_BYTES_MAX:
            self.log('snd', '%2d > B %d bytes: %s' % (channel, len(data), data.hex(' ')))
            self.serial.sendTyped(channel, [data.hex()], BYTES_CHAR)
            return
        lines = ['#%d' % len(data)] + [data[i:i + RECEIVE_BYTES_MAX].hex() for i in range(0, len(data), RECEIVE_BYTES_MAX)]
        self.log('snd', '%2d > B %d bytes in %d lines after the header %s' % (channel, len(data), len(lines) - 1, lines[0]))
        self.serial.sendTyped(channel, lines, BYTES_CHAR)

    def sendFile(self):
        """Sends a file as bytes for S.RCV on the channel of the send line; X is then a 1 by n vector, one element per byte. A .p47 file is sent as a program for
        S.RCVp."""
        from tkinter import filedialog
        name = filedialog.askopenfilename(parent=self.root)
        if name and name.lower().endswith('.p47'):
            try:
                with open(name, 'rb') as file:
                    version, data = programFromP47(file.read())
            except ValueError as error:
                self.log('closed', 'Program: %s' % error)
                return
            self.sendProgram(self.sendChannel.get(), version, data)
        elif name:
            with open(name, 'rb') as file:
                data = file.read(BYTES_BLOCK_MAX + 1)
            self.sendBytes(self.sendChannel.get(), data)

    def sendProgram(self, channel, version, data):
        """Sends a program for S.RCVp: the header line "#P", the count and the version, then RECEIVE_BYTES_MAX bytes per line, each line after the OK for the
        previous one."""
        if not self.serial:
            self.log('closed', 'Program: no port')
            return
        lines = ['#P%d %d' % (len(data), version)] + [data[i:i + RECEIVE_BYTES_MAX].hex() for i in range(0, len(data), RECEIVE_BYTES_MAX)]
        self.log('snd', '%2d > P %d program bytes in %d lines after the header %s' % (channel, len(data), len(lines) - 1, lines[0]))
        self.serial.sendTyped(channel, lines, BYTES_CHAR)

    def saveProgram(self):
        """Writes the last program received from S.SENDp to a .p47 file, in the WRITEP format."""
        from tkinter import filedialog
        if not self.lastProgram:
            self.log('closed', 'Save program: no program received yet; run S.SENDp on the calculator')
            return
        name = filedialog.asksaveasfilename(defaultextension='.p47', filetypes=[('Program', '*.p47'), ('All files', '*')])
        if name:
            with open(name, 'wb') as file:
                file.write(programToP47(*self.lastProgram))
            self.log('snd', '[saved] a program of %d bytes to %s' % (len(self.lastProgram[1]), name))

    def sendValue(self, channel, lines):
        """Sends the lines of a value for S.RCV, from the send line or the value editor; a line longer than the FIFO is sent in parts."""
        if not self.serial:
            self.log('closed', 'Value: no port')
            return
        self.log('snd', '%2d > T %s%s' % (channel, lines[0], '' if len(lines) == 1 else ', %d element lines' % (len(lines) - 1)))
        self.serial.sendTyped(channel, lines)

    def write(self, data):
        if self.serial:
            self.serial.write(data)  # The Link object, which drops the bytes while the port is closed

    def pressKey(self, code):
        self.write(bytes([CHANNEL_BYTE]) + b'KP%02x\n' % code)

    def releaseKey(self):
        self.write(bytes([CHANNEL_BYTE]) + b'KR\n')

    def askVersion(self):
        self.write(bytes([CHANNEL_BYTE]) + b'V\n')

    def askVersionAndScreen(self):
        self.askVersion()
        self.askScreen()

    def askScreen(self):
        self.write(bytes([CHANNEL_BYTE]) + b'L\n')

    def sendLine(self, _event=None):
        typed = self.entry.get()
        self.entry.delete(0, 'end')
        channel = self.sendChannel.get()
        if len(typed) > 1 and typed[1] == ':' and typed[0].isdigit():
            if int(typed[0]) not in TYPED_CHANNELS:
                self.log('closed', 'channel %s takes no input: the input channels are 0 to 3' % typed[0])
                return
            channel, typed = int(typed[0]), typed[2:]
        if self.sendMode.get() == 'Request':
            self.sendRequest(typed)
            return
        if self.sendMode.get() == 'Value':
            lines = valueLines(typed)
            if isinstance(lines, str):
                self.log('closed', lines)
                return
            self.sendValue(channel, lines)
            return
        if self.sendMode.get() == 'Bytes':
            try:
                data = bytes.fromhex(typed)
            except ValueError:
                self.log('closed', 'Bytes: type pairs of hexadecimal digits, e.g. 48 65 6c 6c 6f')
                return
            self.sendBytes(channel, data)
            return
        self.log('snd', '%2d > %s' % (channel, typed))
        if channel >= 2 and self.serial:
            self.serial.sendTyped(channel, [typed], None)
        else:
            self.write(bytes([CHANNEL_BYTE + channel]) + typed.encode('utf-8') + b'\n')

    def sendRequest(self, typed):
        """Sends a request on REQUEST_CHANNEL. It is not counted with the lines for S.RCV; its answer comes back with the number given here."""
        line = requestLine(self.requestNumber + 1, typed)
        if isinstance(line, str):
            self.log('closed', line)
            return
        self.requestNumber += 1
        self.requests[self.requestNumber] = typed
        self.log('snd', '%2d > R %d %s' % (REQUEST_CHANNEL, self.requestNumber, typed))
        self.write(bytes([CHANNEL_BYTE + REQUEST_CHANNEL]) + line + b'\n')

    def setClock(self):
        """Sets the date and time of the calculator to those of the PC. Each is sent as a value on channel 2, and the requests X S.RCV 1 2, X SETTIM or X SETDAT,
        and X DROPx put it in X, set the clock from it, and drop it. The time is sent first, because it is the one that must be closest to the moment it is
        taken. clockNext() sends each step when the answer to the previous request arrives."""
        if not self.serial:
            self.log('closed', 'Set clock: no port')
            return
        if self.simulator:
            self.log('closed', 'Set clock: the simulator takes the clock of the PC, SETDAT and SETTIM are refused there')
            return
        with self.serial.lock:
            waiting = len(self.serial.waiting[2])
        if waiting or self.serial.sending.locked():
            self.log('closed', 'Set clock: %d line%s on channel 2 not yet taken by S.RCV; take them or Cancel send first' % (waiting, '' if waiting == 1 else 's'))
            return
        self.clockSteps = ['Time', 'X S.RCV 1 2', 'X SETTIM', 'X DROPx', 'Date', 'X S.RCV 1 2', 'X SETDAT', 'X DROPx']
        self.clockNext(None)

    def clockNext(self, answer):
        """Sends the next step of Set clock, given the answer to the previous request, or None for the first step. A value is sent together with the request that
        follows it."""
        if answer is not None and answer != 'OK 0':
            self.clockSteps = []
            self.log('closed', 'Set clock: stopped at the answer %s; undo restores the stack after an error' % answer)
            return
        if not self.clockSteps:
            self.log('snd', '[clock] the date and the time of the calculator are set')
            return
        step = self.clockSteps.pop(0)
        if step in ('Time', 'Date'):
            now = datetime.datetime.now()
            if step == 'Time':
                line = 'Time ' + timeValue(now.hour, now.minute, '%d.%02d' % (now.second, now.microsecond // 10000))
            else:
                line = 'Date ' + dateValue(now.year, now.month, now.day)
            self.sendValue(2, [line])
            step = self.clockSteps.pop(0)
        self.sendRequest(step)
        self.clockRequest = self.requestNumber

    def applyFilters(self):
        """Hides the log lines of the channels that are not ticked; the screen rows and the key reports are channel 0 lines with separate check boxes."""
        for channel in range(NUMBER_OF_CHANNELS):
            self.text.tag_configure('ch%d' % channel, elide=not self.shown[channel].get())
        self.text.tag_configure('rows', elide=not (self.shown[0].get() and self.showRows.get()))
        self.text.tag_configure('keys', elide=not (self.shown[0].get() and self.showKeyReports.get()))
        if self.showKeyboard.get():
            self.keyboard.pack(padx=8, pady=(0, 8))
        else:
            self.keyboard.pack_forget()

    def toggleRecording(self):
        if self.frameTime is None:
            if not self.recordFolder:
                from tkinter import filedialog
                self.recordFolder = filedialog.askdirectory(title='Folder for the recorded screens')
            if self.recordFolder:
                self.startRecording()
        else:
            self.stopRecording()

    def startRecording(self):
        """Writes frame-NNNNN.png RECORD_RATE times a second to a new folder YYYYMMDD-HHMMSS in the record folder: a new picture when a complete screen has
        changed, otherwise a hard link to the previous picture, so the pictures make a video at a fixed rate."""
        stamp = time.strftime('%Y%m%d-%H%M%S')
        self.recordingFolder = os.path.join(self.recordFolder, stamp)
        number = 1
        while os.path.exists(self.recordingFolder):  # A second recording started in the same second
            number += 1
            self.recordingFolder = os.path.join(self.recordFolder, '%s-%d' % (stamp, number))
        os.makedirs(self.recordingFolder)
        self.frameNumber = 0
        self.frameTime = time.monotonic()
        self.recordedScreen = None
        self.newScreen = True
        self.recordButton.configure(text='Stop recording')
        self.recordFrame()

    def recordFrame(self):
        if self.frameTime is None:
            return
        self.frameNumber += 1
        name = os.path.join(self.recordingFolder, 'frame-%05d.png' % self.frameNumber)
        if self.newScreen or self.recordedScreen is None:
            self.image.write(name, format='png')
            self.newScreen = False
        else:
            try:
                os.link(self.recordedScreen, name)
            except OSError:  # A file system without hard links
                shutil.copyfile(self.recordedScreen, name)
        self.recordedScreen = name
        due = self.frameTime + self.frameNumber / RECORD_RATE
        self.root.after(max(1, int((due - time.monotonic()) * 1000)), self.recordFrame)

    def stopRecording(self):
        self.frameTime = None
        self.log('snd', '[record] %d pictures, %.1f s, in %s' % (self.frameNumber, self.frameNumber / RECORD_RATE, self.recordingFolder))
        self.recordButton.configure(text='Record')
        ffmpeg = shutil.which('ffmpeg')
        if ffmpeg:
            threading.Thread(target=self.makeVideo, args=(ffmpeg, self.recordingFolder), daemon=True).start()
        else:
            self.log('snd', '[record] no ffmpeg on the PATH: the pictures are kept, and no video is made')

    def makeVideo(self, ffmpeg, folder):
        """Runs in a separate thread: ffmpeg makes screen.mp4 from the pictures of one recording, at RECORD_RATE pictures a second."""
        video = os.path.join(folder, 'screen.mp4')
        command = [ffmpeg, '-loglevel', 'error', '-y', '-framerate', str(RECORD_RATE), '-i', os.path.join(folder, 'frame-%05d.png'),
                   '-vf', 'pad=ceil(iw/2)*2:ceil(ih/2)*2', '-pix_fmt', 'yuv420p', video]
        try:
            result = subprocess.run(command, capture_output=True, text=True)
            if result.returncode == 0:
                self.events.put([('record', 'video %s' % video)])
            else:
                self.events.put([('closed', 'record: ffmpeg failed: %s' % (result.stderr.strip().splitlines() or ['exit %d' % result.returncode])[-1])])
        except OSError as error:
            self.events.put([('closed', 'record: ffmpeg did not start: %s' % error)])

    def savePng(self):
        from tkinter import filedialog
        name = filedialog.asksaveasfilename(defaultextension='.png', filetypes=[('PNG', '*.png')])
        if name:
            self.image.write(name, format='png')

    def clearLog(self):
        self.text.delete('1.0', 'end')
        self.receivedBytes = bytearray()

    def saveBytes(self):
        """Writes the bytes of all S.SENDb lines received since the last Clear log to a file, in the order received."""
        from tkinter import filedialog
        name = filedialog.asksaveasfilename(defaultextension='.bin', filetypes=[('Bytes', '*.bin'), ('All files', '*')])
        if name:
            with open(name, 'wb') as file:
                file.write(self.receivedBytes)
            self.log('snd', '[saved] %d bytes to %s' % (len(self.receivedBytes), name))

    def log(self, tag, text):
        self.text.insert('end', text + '\n', tag)
        self.text.see('end')

    def pump(self):
        try:
            while True:
                for event in self.events.get_nowait():
                    if event[0] == 'row':
                        self.drawRow(event[1], event[2])
                        self.lastRowTime = time.monotonic()
                        self.screenChanged = True
                        if self.showRows.get():
                            self.log(('ch0', 'rows'), ' 0   L %02x  (%d bytes)' % (event[3], PACKED_ROW_BYTES))
                    elif event[0] == 'typed':
                        self.lastValue = event
                        shown = event[3]
                        if event[2] == 'Date':
                            shown = '%s  (%s)' % (dateText(event[3]), event[3])
                        elif event[2] == 'Time':
                            shown = '%s  (%s)' % (timeText(event[3]), event[3])
                        self.log('ch%d' % event[1], '%2d   T %s %s' % (event[1], event[2], shown))
                        for row in event[4] or []:
                            self.log('ch%d' % event[1], '       [ %s ]' % '   '.join(row))
                    elif event[0] == 'request':
                        typed = self.requests.pop(event[2], None)
                        self.log('ch%d' % event[1], '%2d   R %d %s%s' % (event[1], event[2], event[3], '' if typed is None else '   (%s)' % typed))
                        if event[2] == self.clockRequest:
                            self.clockRequest = None
                            self.clockNext(event[3])
                        if typed == 'V' and self.functionList and self.functionList.top.winfo_exists():
                            self.functionList.checkVersion(event[3])
                    elif event[0] == 'program':
                        self.lastProgram = (event[2], event[3])
                        self.log('ch%d' % event[1], '%2d   P a program of %d bytes, version %d: Save program writes it to a .p47 file' % (event[1], len(event[3]), event[2]))
                    elif event[0] == 'bytes':
                        self.receivedBytes += event[2]
                        shown = ''.join(chr(byte) if 0x20 <= byte < 0x7f else '.' for byte in event[2])
                        self.log('ch%d' % event[1], '%2d   B %d bytes: %s |%s|' % (event[1], len(event[2]), event[2].hex(' '), shown))
                    elif event[0] == 'ir':
                        self.log('ch%d' % event[1], '%2d   IR %d bytes' % (event[1], len(event[2])))
                        self.forwardToPrinter(event[2])
                    elif event[0] == 'line':
                        channel, text = event[1], event[2]
                        if channel == 0 and text.startswith('V|'):
                            fields = dict(field.split(' ', 1) for field in text[2:].split('|') if ' ' in field)
                            self.status.configure(text='  '.join(fields.get(name, '') for name in ('HW', 'VER')))
                            self.labelKeys(fields.get('HW', ''))
                            self.simulator = '|Simulator|' in text
                        tags = ('ch0', 'keys') if channel == 0 and text.startswith('K ') else 'ch%d' % channel
                        self.log(tags, '%2d   %s' % (channel, text))
                    elif event[0] == 'waiting':
                        self.waitingLabel.configure(text='On the calculator: 2: %d 3: %d' % (event[1], event[2]))
                    elif event[0] == 'open':
                        self.log('snd', '[open] %s' % event[1])
                        self.root.after(200, self.askVersionAndScreen)
                    elif event[0] == 'record':
                        self.log('snd', '[record] %s' % event[1])
                    else:
                        self.log(event[0], '[%s] %s' % (event[0], event[1]))
        except queue.Empty:
            pass
        if self.screenChanged and time.monotonic() - self.lastRowTime > FRAME_GAP:
            self.screenChanged = False
            self.newScreen = True
        self.root.after(30, self.pump)

    def forwardToPrinter(self, data):
        """Sends the printer bytes of an IR line to the printer emulator over UDP, one datagram per byte, as the simulator does. Not used for the simulator,
        which sends its printer bytes to the emulator directly."""
        if not self.printer or self.simulator:
            return
        import socket
        if self.printerSocket is None:
            self.printerSocket = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        for byte in data:
            try:
                self.printerSocket.sendto(bytes([byte]), self.printer)
            except OSError:  # No emulator is listening: the bytes are lost, as with an IR printer that is switched off
                return

    def drawRow(self, y, pixels):
        line = ' '.join('#202020' if pixel else '#c8d0b8' for pixel in pixels for _ in range(self.scale))
        rows = ' '.join('{' + line + '}' for _ in range(self.scale))
        self.image.put(rows, to=(0, y * self.scale))


class ValueEditor:
    """A window with a form for each type S.RCV accepts. Send builds the state file lines from the form and sends them, as the send line does. Load last
    received fills the form with the last value of S.SEND, so a value from the calculator can be changed and sent back."""

    TYPES = ('Real', 'Long integer', 'Short integer', 'Complex', 'String', 'Date', 'Time', 'Real matrix', 'Complex matrix')
    GRID_MAX = 12                             # Rows and columns of the matrix grid; a larger matrix must be loaded from a CSV file

    def __init__(self, window):
        import tkinter as tk
        from tkinter import ttk
        self.tk = tk
        self.window = window
        self.top = tk.Toplevel(window.root)
        self.top.title('C47 value editor')
        head = tk.Frame(self.top)
        head.pack(fill='x', padx=8, pady=8)
        tk.Label(head, text='Type').pack(side='left')
        self.type = tk.StringVar(value=self.TYPES[0])
        chooser = ttk.Combobox(head, textvariable=self.type, values=self.TYPES, state='readonly', width=16)
        chooser.pack(side='left', padx=4)
        chooser.bind('<<ComboboxSelected>>', lambda _event: self.showForm())
        tk.Label(head, text='Channel').pack(side='left', padx=(12, 0))
        self.channel = tk.IntVar(value=window.sendChannel.get())
        for channel in SEND_CHANNELS:
            tk.Radiobutton(head, text=str(channel), variable=self.channel, value=channel).pack(side='left')
        self.form = tk.Frame(self.top)
        self.form.pack(fill='both', expand=True, padx=8)
        self.preview = tk.Label(self.top, text='', anchor='w', justify='left', font='TkFixedFont')
        self.preview.pack(fill='x', padx=8, pady=4)
        actions = tk.Frame(self.top)
        actions.pack(fill='x', padx=8, pady=(0, 8))
        tk.Button(actions, text='Send', command=self.send).pack(side='left')
        tk.Button(actions, text='Preview', command=self.showPreview).pack(side='left', padx=4)
        tk.Button(actions, text='Load last received', command=self.loadLast).pack(side='left')
        tk.Button(actions, text='Close', command=self.top.destroy).pack(side='right')
        self.fields = {}
        self.matrix = None                    # The rows of a matrix loaded from a CSV file larger than the grid
        self.showForm()

    def entry(self, row, label, name, value='', width=36):
        tk = self.tk
        tk.Label(self.form, text=label, anchor='w').grid(row=row, column=0, sticky='w', pady=2)
        variable = tk.StringVar(value=value)
        tk.Entry(self.form, textvariable=variable, width=width).grid(row=row, column=1, sticky='we', pady=2)
        self.fields[name] = variable

    def choice(self, row, label, name, options, value):
        from tkinter import ttk
        self.tk.Label(self.form, text=label, anchor='w').grid(row=row, column=0, sticky='w', pady=2)
        variable = self.tk.StringVar(value=value)
        ttk.Combobox(self.form, textvariable=variable, values=options, state='readonly', width=28).grid(row=row, column=1, sticky='w', pady=2)
        self.fields[name] = variable

    def showForm(self, values=None):
        """Builds the form for the chosen type, filled with the given values, if any."""
        import datetime
        tk = self.tk
        values = values or {}
        for child in self.form.winfo_children():
            child.destroy()
        self.fields = {}
        self.matrix = None
        kind = self.type.get()
        if kind == 'Real':
            self.entry(0, 'Value', 'value', values.get('value', '0'))
            self.choice(1, 'Angle', 'angle', [name for name, _ in ANGLE_TAGS], values.get('angle', 'none'))
        elif kind == 'Long integer':
            self.entry(0, 'Value', 'value', values.get('value', '0'))
        elif kind == 'Short integer':
            self.entry(0, 'Digits in the base', 'value', values.get('value', '0'))
            self.entry(1, 'Base, 2 to 16', 'base', values.get('base', '16'), width=4)
        elif kind == 'Complex':
            self.entry(0, 'Real part', 're', values.get('re', '0'))
            self.entry(1, 'Imaginary part', 'im', values.get('im', '0'))
        elif kind == 'String':
            self.entry(0, 'Text', 'value', values.get('value', ''), width=48)
        elif kind == 'Date':
            today = datetime.date.today()
            self.entry(0, 'Year', 'year', values.get('year', str(today.year)), width=6)
            self.entry(1, 'Month', 'month', values.get('month', str(today.month)), width=4)
            self.entry(2, 'Day', 'day', values.get('day', str(today.day)), width=4)
            self.choice(3, 'Gregorian calendar from', 'gregorian', [name for name, _ in GREGORIAN_STARTS],
                        values.get('gregorian', GREGORIAN_STARTS[0][0]))
            tk.Label(self.form, text='As on the calculator after a reset; set it as the calculator is set (JUL/GREG).', anchor='w').grid(
                row=4, column=0, columnspan=2, sticky='w')
        elif kind == 'Time':
            self.entry(0, 'Hours', 'hours', values.get('hours', '0'), width=8)
            self.entry(1, 'Minutes', 'minutes', values.get('minutes', '0'), width=4)
            self.entry(2, 'Seconds', 'seconds', values.get('seconds', '0'), width=12)
        else:
            self.matrixForm(values.get('rows'))
        self.showPreview()

    def matrixForm(self, rows=None):
        """A grid of up to GRID_MAX rows and columns, each cell a real, or for a complex matrix 1+2i. Size rebuilds the grid, and the CSV buttons load and save
        files."""
        tk = self.tk
        size = tk.Frame(self.form)
        size.grid(row=0, column=0, columnspan=2, sticky='w')
        tk.Label(size, text='Rows').pack(side='left')
        self.rowCount = tk.StringVar(value=str(len(rows) if rows else 2))
        tk.Spinbox(size, from_=1, to=self.GRID_MAX, textvariable=self.rowCount, width=4).pack(side='left', padx=(2, 8))
        tk.Label(size, text='Columns').pack(side='left')
        self.columnCount = tk.StringVar(value=str(len(rows[0]) if rows else 2))
        tk.Spinbox(size, from_=1, to=self.GRID_MAX, textvariable=self.columnCount, width=4).pack(side='left', padx=(2, 8))
        tk.Button(size, text='Size', command=lambda: self.makeGrid(self.gridRows())).pack(side='left')
        tk.Button(size, text='Load CSV', command=self.loadCsv).pack(side='left', padx=4)
        tk.Button(size, text='Save CSV', command=self.saveCsv).pack(side='left')
        self.grid = tk.Frame(self.form)
        self.grid.grid(row=1, column=0, columnspan=2, sticky='w', pady=4)
        self.cells = []
        self.makeGrid(rows)

    def makeGrid(self, rows=None):
        tk = self.tk
        for child in self.grid.winfo_children():
            child.destroy()
        self.matrix = None
        if rows and (len(rows) > self.GRID_MAX or len(rows[0]) > self.GRID_MAX):
            self.matrix = rows
            tk.Label(self.grid, text='%d by %d, larger than the grid: Send sends it, Save CSV writes it' % (len(rows), len(rows[0]))).pack()
            self.cells = []
            return
        try:
            rowCount = rows and len(rows) or max(1, min(self.GRID_MAX, int(self.rowCount.get())))
            columnCount = rows and len(rows[0]) or max(1, min(self.GRID_MAX, int(self.columnCount.get())))
        except ValueError:
            rowCount = columnCount = 2
        self.rowCount.set(str(rowCount))
        self.columnCount.set(str(columnCount))
        self.cells = []
        for r in range(rowCount):
            cells = []
            for c in range(columnCount):
                variable = tk.StringVar(value=rows[r][c] if rows and r < len(rows) and c < len(rows[r]) else '0')
                tk.Entry(self.grid, textvariable=variable, width=10).grid(row=r, column=c, padx=1, pady=1)
                cells.append(variable)
            self.cells.append(cells)

    def gridRows(self):
        """Returns the rows of the matrix: from the grid, or from a CSV file larger than the grid. Cells outside a new size are dropped, and new cells are 0."""
        if self.matrix:
            return self.matrix
        try:
            rowCount = max(1, min(self.GRID_MAX, int(self.rowCount.get())))
            columnCount = max(1, min(self.GRID_MAX, int(self.columnCount.get())))
        except ValueError:
            rowCount = columnCount = 2
        rows = [[cell.get().strip() for cell in row] for row in self.cells]
        return [[rows[r][c] if r < len(rows) and c < len(rows[r]) else '0' for c in range(columnCount)] for r in range(rowCount)]

    def loadCsv(self):
        import csv
        from tkinter import filedialog
        name = filedialog.askopenfilename(parent=self.top, filetypes=[('CSV', '*.csv'), ('All files', '*')])
        if not name:
            return
        with open(name, newline='', encoding='utf-8') as file:
            sample = file.read(4096)
            file.seek(0)
            dialect = csv.Sniffer().sniff(sample, delimiters=',;\t ') if sample.strip() else csv.excel
            rows = [[cell.strip() for cell in row if cell.strip()] for row in csv.reader(file, dialect)]
        rows = [row for row in rows if row]
        if not rows or any(len(row) != len(rows[0]) for row in rows):
            self.preview.configure(text='CSV: the rows need the same number of cells')
            return
        self.makeGrid(rows)
        self.showPreview()

    def saveCsv(self):
        import csv
        from tkinter import filedialog
        name = filedialog.asksaveasfilename(parent=self.top, defaultextension='.csv', filetypes=[('CSV', '*.csv')])
        if name:
            with open(name, 'w', newline='', encoding='utf-8') as file:
                csv.writer(file).writerows(self.gridRows())

    def lines(self):
        """Returns the state file lines for the form, or an error text."""
        kind = self.type.get()
        field = {name: variable.get().strip() for name, variable in self.fields.items()}
        if kind == 'Real':
            if not re.fullmatch(NUMBER, field['value']):
                return 'Real: a number such as 3.14 or -1.5e-3'
            return ['Real%s %s' % (dict(ANGLE_TAGS)[field['angle']], field['value'])]
        if kind == 'Long integer':
            if not re.fullmatch(r'[+-]?\d+', field['value']):
                return 'Long integer: digits, with a sign'
            return ['LonI ' + field['value']]
        if kind == 'Short integer':
            return valueLines('%s#%s' % (field['value'], field['base']))
        if kind == 'Complex':
            if not re.fullmatch(NUMBER, field['re']) or not re.fullmatch(NUMBER, field['im']):
                return 'Complex: the real and imaginary parts are numbers'
            return ['Cplx %s %s' % (field['re'], field['im'])]
        if kind == 'String':
            return ['Stri ' + field['value']]
        if kind == 'Date':
            try:
                year, month, day = int(field['year']), int(field['month']), int(field['day'])
            except ValueError:
                return 'Date: the year, month and day are integers'
            if not 1 <= month <= 12 or not 1 <= day <= 31:
                return 'Date: month 1 to 12, day 1 to 31'
            first = dict(GREGORIAN_STARTS)[field['gregorian']]
            if dateOfJulianDay(julianDayNumber(year, month, day, first), first) != (year, month, day):
                return 'Date: %04d-%02d-%02d is no day of this calendar' % (year, month, day)
            return ['Date ' + dateValue(year, month, day, first)]
        if kind == 'Time':
            for name in ('hours', 'minutes', 'seconds'):
                if not re.fullmatch(r'\d+(?:\.\d+)?', field[name]):
                    return 'Time: the hours, minutes and seconds are numbers of no sign'
            return ['Time ' + timeValue(field['hours'], field['minutes'], field['seconds'])]
        rows = self.gridRows()
        text = '[' + '; '.join(' '.join(row) for row in rows) + ']'
        lines = valueLines(text)
        if isinstance(lines, str):
            return lines
        if kind == 'Complex matrix' and lines[0].startswith('Rema'):
            lines = ['Cxma' + lines[0][4:]] + [element + ' 0' for element in lines[1:]]
        if kind == 'Real matrix' and lines[0].startswith('Cxma'):
            return 'Real matrix: an element is complex; choose Complex matrix'
        return lines

    def showPreview(self):
        lines = self.lines()
        if isinstance(lines, str):
            self.preview.configure(text=lines, foreground='#c00000')
        else:
            more = '' if len(lines) == 1 else '\n  and %d element lines: %s%s' % (len(lines) - 1, ', '.join(lines[1:5]), ' ...' if len(lines) > 5 else '')
            self.preview.configure(text='Sends: ' + lines[0] + more, foreground='#006000')

    def send(self):
        lines = self.lines()
        self.showPreview()
        if not isinstance(lines, str):
            self.window.sendValue(self.channel.get(), lines)

    def loadLast(self):
        """Fills the form with the last value received from S.SEND."""
        event = self.window.lastValue
        if not event:
            self.preview.configure(text='No value received yet', foreground='#c00000')
            return
        tag, value, rows = event[2], event[3], event[4]
        base, _, suffix = tag.partition(':')
        if base == 'Real':
            angle = next((name for name, text in ANGLE_TAGS if text == ':' + suffix.rstrip('p')), 'none')
            self.type.set('Real')
            self.showForm({'value': value, 'angle': angle})
        elif base == 'LonI':
            self.type.set('Long integer')
            self.showForm({'value': value})
        elif base == 'ShoI':
            sign, number, base = value[0], value[1:].split()[0], value.split()[-1]
            digits = int(number, 0)
            text = '0'
            if digits:
                text = ''
                while digits:
                    digits, digit = divmod(digits, int(base))
                    text = '0123456789abcdef'[digit] + text
            self.type.set('Short integer')
            self.showForm({'value': ('-' if sign == '-' else '') + text, 'base': base})
        elif base == 'Cplx':
            parts = value.split()
            self.type.set('Complex')
            self.showForm({'re': parts[0], 'im': parts[1] if len(parts) > 1 else '0'})
        elif base == 'Stri':
            self.type.set('String')
            self.showForm({'value': value})
        elif base == 'Date':
            year, month, day = dateText(value).split('-') if not dateText(value).startswith('-') else ('0', '1', '1')
            self.type.set('Date')
            self.showForm({'year': str(int(year)), 'month': str(int(month)), 'day': str(int(day))})
        elif base == 'Time':
            hours, minutes, seconds = timeText(value).lstrip('-').split(':')
            self.type.set('Time')
            self.showForm({'hours': hours, 'minutes': str(int(minutes)), 'seconds': seconds.lstrip('0') or '0'})
        elif base in ('Rema', 'Cxma') and rows:
            if base == 'Cxma':
                rows = [['%s%s%si' % (element.split()[0], '' if element.split()[1].startswith('-') else '+', element.split()[1]) for element in row]
                        for row in rows]
            self.type.set('Real matrix' if base == 'Rema' else 'Complex matrix')
            self.showForm({'rows': rows})


class FunctionList:
    """A window with every item of 47view-functions.js: a search box, the list, and a parameter box. Run, Enter or a double click sends the request X for the
    selected item, so any function of the calculator can be run from the PC, with its answer in the log. When the window opens, the request V returns the
    item count of the calculator, and a count different from the list is reported: the list then comes from another build."""

    def __init__(self, window):
        import tkinter as tk
        self.tk = tk
        self.window = window
        self.data, error = loadFunctions()
        self.top = tk.Toplevel(window.root)
        self.top.title('C47 functions')
        head = tk.Frame(self.top)
        head.pack(fill='x', padx=8, pady=8)
        tk.Label(head, text='Search').pack(side='left')
        self.search = tk.StringVar()
        self.search.trace_add('write', lambda *_unused: self.fill())
        search = tk.Entry(head, textvariable=self.search, width=24)
        search.pack(side='left', padx=4)
        self.codedOnly = tk.IntVar(value=1)
        tk.Checkbutton(head, text='Coded items only', variable=self.codedOnly, command=self.fill).pack(side='left')
        self.count = tk.Label(head, text='', anchor='e')
        self.count.pack(side='right')
        body = tk.Frame(self.top)
        body.pack(fill='both', expand=True, padx=8)
        scroll = tk.Scrollbar(body)
        scroll.pack(side='right', fill='y')
        self.list = tk.Listbox(body, width=72, height=24, font='TkFixedFont', yscrollcommand=scroll.set, exportselection=False)
        self.list.pack(side='left', fill='both', expand=True)
        scroll.configure(command=self.list.yview)
        self.list.bind('<<ListboxSelect>>', lambda _event: self.select())
        self.list.bind('<Double-Button-1>', lambda _event: self.run())
        foot = tk.Frame(self.top)
        foot.pack(fill='x', padx=8, pady=8)
        tk.Label(foot, text='Parameter').pack(side='left')
        self.parameter = tk.Entry(foot, width=16)
        self.parameter.pack(side='left', padx=4)
        self.parameter.insert(0, '-')
        self.parameter.bind('<Return>', lambda _event: self.run())
        tk.Button(foot, text='Run', command=self.run).pack(side='left')
        self.hint = tk.Label(foot, text='', anchor='w')
        self.hint.pack(side='left', padx=8)
        self.shown = []
        if self.data is None:
            self.count.configure(text=error)
            return
        search.bind('<Return>', lambda _event: self.run())
        search.focus_set()
        self.fill()
        if window.serial:
            window.sendRequest('V')

    def fill(self):
        """Lists the items whose catalogue or softkey name contains the search text, ignoring case."""
        if self.data is None:
            return
        wanted = self.search.get().lower()
        self.shown = [function for function in self.data['functions']
                      if (function['coded'] or not self.codedOnly.get()) and (wanted in function['name'].lower() or wanted in function['softkey'].lower())]
        self.list.delete(0, 'end')
        for function in self.shown:
            argument = '%s %d..%d' % (function['parameter'], function['min'], function['max']) if function['parameter'].startswith('TM_') else ''
            self.list.insert('end', '%4d  %-14s %-12s %s%s' % (function['item'], function['name'], function['softkey'],
                                                            'k %d  ' % function['k'] if function['k'] > 1 else '', argument))
        self.count.configure(text='%d of %d items' % (len(self.shown), len(self.data['functions'])))
        if self.shown:
            self.list.selection_set(0)
            self.select()

    def selected(self):
        selection = self.list.curselection()
        return self.shown[selection[0]] if selection else None

    def select(self):
        function = self.selected()
        if function:
            self.hint.configure(text='%s: %s' % (function['name'], functionParameterHint(function)))

    def run(self):
        function = self.selected()
        if function is None:
            return
        if not self.window.serial:
            self.window.log('closed', 'Functions: no port')
            return
        self.window.sendItemRequest(function, self.parameter.get().strip() or '-')

    def checkVersion(self, answer):
        """Compares the item count in the answer to V (OK, the model, the version and LAST_ITEM) with the LAST_ITEM of the list."""
        words = answer.split()
        if self.data is None or len(words) < 4 or words[0] != 'OK' or not words[-1].isdigit():
            return
        if int(words[-1]) != self.data['lastItem']:
            self.window.log('closed', '[functions] the calculator has %s items and the list %d: the list is of another build, and an item may run another function'
                            % (words[-1], self.data['lastItem']))


def main():
    parser = argparse.ArgumentParser(description='The C47 and R47 serial console: screen and keyboard, and the lines of channels 0 to 10.')
    parser.add_argument('port', nargs='?', help='the serial port, or socket://localhost:4047 for the simulator; without it, the port of a SwissMicros USB device')
    parser.add_argument('--scale', type=int, choices=range(1, 5),
                        help='screen pixels a calculator pixel; without it, set from the size of the key font and lowered until the window fits the display')
    parser.add_argument('--keyboard', choices=('C47', 'R47', 'key numbers'), default='key numbers',
                        help='the key labels for a firmware other than C47 and R47, such as Free42 on a DM42n; the window also offers the choice')
    parser.add_argument('--raw', action='store_true', help='also log every screen row on channel 0, one short line a row')
    parser.add_argument('--record', metavar='FOLDER', help='record the screen to a new folder FOLDER/YYYYMMDD-HHMMSS as frame-NNNNN.png, 10 pictures a second, and screen.mp4 at Stop with ffmpeg')
    parser.add_argument('--printer', default='127.0.0.1:5025', metavar='HOST:PORT',
                        help='where the IR printer copy (S.MOD 8) goes, the UDP port of the HP82240B emulator (default 127.0.0.1:5025); none sends it nowhere')
    parser.add_argument('--capture', metavar='FILE', help='also write every byte received to FILE')
    parser.add_argument('--replay', metavar='FILE', help='show a captured stream instead of a port')
    arguments = parser.parse_args()

    events = queue.Queue()
    stream = Stream()
    link = None
    stop = threading.Event()
    if arguments.replay:
        with open(arguments.replay, 'rb') as replay:
            events.put(stream.feed(replay.read()))
    else:
        try:
            import serial
        except ImportError:
            sys.exit('pyserial is missing: pip install pyserial, or in MSYS2 UCRT64 pacman -S mingw-w64-ucrt-x86_64-python-pyserial')
        name = arguments.port or findPort()
        if not name:
            sys.exit('No calculator port found: set S.CON on the calculator, or give the port name.')
        if isinstance(name, list):
            sys.exit('Several ports have the ID of the calculator, give the port name: %s' % ', '.join(name))
        try:
            port = openPort(name)
        except serial.SerialException as error:  # No program is listening on the TCP port, or the port name is wrong or in use
            sys.exit('%s\nSet S.CON on the calculator or the simulator first, then start 47view.py.' % error)
        capture = open(arguments.capture, 'wb') if arguments.capture else None
        link = Link(arguments.port, port, events, stream, capture, stop)
        threading.Thread(target=link.run, daemon=True).start()

    window = Window(arguments, link, events, stream)
    if link:
        time.sleep(0.2)
        window.askVersionAndScreen()
    window.root.mainloop()
    stop.set()


if __name__ == '__main__':
    main()
