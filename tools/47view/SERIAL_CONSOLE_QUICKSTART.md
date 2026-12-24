# USB serial console quickstart: driving the calculator from a computer

The R47/C47 USB serial console (merge request 2055) lets a computer read the calculator screen, press its keys, and exchange values, bytes and programs with it over the USB cable. This document covers connecting and testing it with the standard Python library and nothing else.

---

## Driving a real calculator from Safari on macOS

Safari cannot open the USB port. Two small servers on the Mac make the page work, and both stay running while you use it: the bridge joins the USB port to a WebSocket that Safari can use, and a web server gives Safari the page and its key font. Both need the stock macOS Python only, no pyserial and no Tk.

Run both Terminal commands below from the repository root.

1. On the calculator, switch S.CON on and set S.MOD to 3 (section 2). Plug the USB cable in.
2. In one Terminal window, start the bridge:

```bash
python3 tools/47view/serial_ws_bridge.py
```

   It prints the port it found and ws://localhost:4048. Leave it running.
3. In a second Terminal window, from the repository root, start the web server:

```bash
python3 -m http.server 8000
```

   Leave it running. It serves the folder the Terminal is in. Start it in the repository root, because 47view.html loads its key font by a path that climbs to that root; from any other folder the key labels come out wrong.
4. In Safari open:

```text
http://localhost:8000/tools/47view/47view.html
```

5. Click the Simulator button. The calculator screen appears, the key labels are correct, and the keyboard works.

If the log shows [open] then [closed] again and again, read the bridge's Terminal window: it prints the reason, such as the cable out or S.CON clear. The USB port takes one program at a time, so close any other serial tool first. If the bridge cannot find the port, add the device after the command, for example `serial_ws_bridge.py /dev/cu.usbmodemXXXX`.

## Sending and receiving values and programs

What this is for: S.SEND and S.RCV copy one value between the calculator and the computer over the USB cable, so you do not type it on the other side. You read a calculator result on the computer, or put a number from the computer onto the calculator. The same two keys also copy whole programs and data sets, which is the main use: back a program up to the computer, or load one in.

- S.SEND copies X out to the computer. The result appears in the log in 47view.html; copy it from there.
- S.RCV copies a value from the computer into X. You type the number in the box marked "a line, then Enter" at the bottom of 47view.html, and it lands in X.

A channel is a numbered line the value or program travels on, the same number set at both ends. The examples use channel 2.

Example, read a calculator result on the computer:

1. Work the value out, so X is 888.
2. On the calculator press S.SEND, then 2.
3. 888 appears in the log in 47view.html, on the channel 2 line.

Example, put a value on the calculator from the computer:

1. In the send row along the bottom of 47view.html set the channel to 2, click Value, type 888 in the box marked "a line, then Enter", and press Enter.
2. On the calculator press S.RCV, then 2, within two seconds.
3. X becomes 888.

S.RCV fails with an I/O error when the computer has not sent first. S.RCV takes a value already waiting on the channel, so the computer sends before the calculator receives. S.SEND then S.RCV on the calculator alone sends nothing to itself.

Out of range comes from mixing two numbers, a stream sum and a channel. A stream is one kind of traffic MODE (S.MOD) switches on: screen 1, keys 2, printf 4, IR 8. MODE takes their sum, 0 to 15, default 3. The channel after S.SEND or S.RCV is 2 to 9 for S.SEND, 2 or 3 for S.RCV.

Example, send a whole program from the computer to the calculator:

1. In the send row along the bottom of 47view.html set the channel to 2.
2. Click Send file, at the top of 47view.html, and choose a .p47 program file.
3. On the calculator press S.RCVp, then 2.
4. The program loads, as READP loads it.

Full detail, with programs and bytes, is in sections 8, 9 and 10.

---

## Overview

A computer drives the calculator over the USB cable and reads back what it does: it reads the screen, presses any key, and exchanges values, raw bytes and whole programs.

- The serial console is part of the calculator firmware. The computer talks to it over a serial port that appears when the cable is connected.
- You need a USB cable and Python 3 from a default install. There is no pyserial, no GUI and no build step.
- On the calculator, switch S.CON on and set S.MOD to 3 before driving it. S.CON turns the console on; S.MOD 3 opens the screen and the keyboard to the host. Section 2 gives the keystrokes.
- Read the screen the calculator returns rather than relying on what was sent. Every result in this document was read back from the calculator.

A first contact takes three lines of Python:

```python
import glob, os
fd = os.open(sorted(glob.glob('/dev/cu.usbmodem*'))[0], os.O_RDWR | os.O_NONBLOCK)
os.write(fd, b'\x10V\n')
```

The calculator answers with its identity line, for example `V|HW R47|VER f591b513|DMCP5 3.58|IFC 03.18|SN X0B06P0MH70P`, or `V|HW C47|…` on a C47. Once that line comes back, the link works.

### A first exchange: 1 + 2

The host presses keys on channel 0 and reads the result back. To compute 1 + 2 you press 1, ENTER, 2 and +. Each key is a press line and a release line, with the channel-0 switch byte `0x10` in front:

```text
\x10KP1d\n   press 1        (key code 29)
\x10KR\n     release
\x10KP0d\n   press ENTER    (key code 13)
\x10KR\n     release
\x10KP1e\n   press 2        (key code 30)
\x10KR\n     release
\x10KP25\n   press +        (key code 37)
\x10KR\n     release
```

The screen then shows 3 in X. To read that result as a value, run S.SEND on channel 2 (section 8). The calculator sends one value line back:

```text
\x03LonI 3
```

The tag is `LonI` because the sum of two integers is a long integer. The host has sent four keypresses and read back the single value 3.

## Revision history

| Rev | Firmware | By | Change |
|---|---|---|---|
| 0 | f591b5132 | JM | Basic write-up and protocol reverse engineering |
| 1 | c5a668dc3 | VV | →LCD, →KEY, →PRT and →IR; the ERR answer of S.RCV and S.RCVp; a line over 256 bytes is reported; 47view.html |
| 2 | usb-host-requests | VV | Every line S.RCV takes is answered; a long line in parts after `#L` |
| 3 | Unleash_usb | VV | USB menu of review 3: S.CON SEND RCV SEND_p RCV_p SEND_b, f row MODE# MODE and the streams; S.MOD from X and S.MOD#; host requests V, X and M |
| 4 | Unleash_usb | VV | USB menu of 8dabd6371: f row MODE#, g row MODE and the streams |
| 5 | Unleash_usb | VV | The C47 beside the R47: key codes, the shift key f/g, the I/O menu and the worked examples |
| 6 | Unleash_usb | JM | serial_ws_bridge.py and macOS steps: a real calculator from Safari over a WebSocket, Web Serial being Chromium only; send and receive steps |
| 7 | Unleash_usb | VV | Section 3 in layers: channels, DMCP bytes, protocol bytes, user data, the answers and the bytes allowed; S.MOD check boxes →IR →PRT →KEY →LCD, S.MOD# a binary short integer, the S.MOD text on the X line |
| 8 | c47view-functions | VV | The function list of 47view: every item with a catalogue name, run by the request X with a parameter |
| 9 | Unleash_usb | VV | Table 3.6 measured again on the C47, firmware `0194da87`, in a separate column |
| 10 | Unleash_usb | VV | The first bytes named: bytes mark, value mark, request mark; one value and its OK and ERR in hexadecimal (3.5) |
| 11 | Unleash_usb | VV | c47view renamed 47view, as it serves the C47 and the R47 alike: the folder `tools/47view`, `47view.py`, `47view.html` and `47view-functions.js` |

## Printing

To produce a PDF, run the repository's Markdown-to-PDF tool on this file, from the repository root. The PDF lands next to this file.

```bash
sh tools/md-to-pdf/build-pdf-example-file.sh tools/47view/SERIAL_CONSOLE_QUICKSTART.md
```

---

## Contents

1. What the serial console is
2. Switching it on, and finding the port
3. The wire protocol
4. Connecting and the identity check
5. Reading the screen
6. Pressing keys, and the key-code table
7. Reaching the USB menu
8. Sending a value out with S.SEND
9. Receiving a value with S.RCV
10. Bytes and programs
11. A complete host driver
12. A worked test session
13. Worked example: a loan payment with TVM
14. Worked example: the prime factors of 100!
15. Reference tables
16. What is proven here
17. Protocol details reverse engineered
18. Running a function or opening a menu by name

---

## 1. What the serial console is

The serial console is a two-way text channel between the calculator and a host, carried over the USB cable. The host sends short commands and the calculator answers on the same wire. The firmware splits the wire into numbered channels, one per stream, so the screen, the key reports, the printed output and the value transfers do not collide.

For a window on the calculator, `tools/47view/47view.py` shows the screen and the keyboard and logs every channel; `tools/47view/47view.html` is the same in a web browser, with Web Serial in Chrome or Edge and nothing to install.

It is a different mechanism from the `t47`/`c47` simulator command line. The console drives a real calculator, or a DMCP5 simulator build, over the port; the simulator command line drives a local build through files on the computer.

- The console is present only in a build that compiles `OPTION_SERCON`: the DMCP5 firmware 3.58 or newer on the hardware, and the `SERCON_SIM` simulator build on a computer.
- The host needs no driver software beyond a serial port and Python's standard library.
- The host presses keys and reads results. It sets nothing on the calculator that a keypress could not.

## 2. Switching it on, and finding the port

Two calculator settings open the console, both in the USB menu. Section 7 gives the keystrokes to reach that menu.

- S.CON switches the console on. With it off, the calculator answers the identity request on connection but streams no screen and takes no injected key.
- S.MOD selects which streams the calculator sends. Its value is the sum of the streams switched on: infrared printer copy 8, printed output 4, key reports 2, screen 1. The default is 3, screen plus keys, which is what screen reading and key injection need. The check boxes →IR, →PRT, →KEY and →LCD of the USB menu switch one stream each, in that order from the left, so the four boxes read as the binary digits of S.MOD.

Switch S.CON on and set S.MOD to 3 before driving the calculator.

The port appears when the cable is connected: `/dev/cu.usbmodem*` on macOS, `/dev/ttyACM*` on Linux, a `COM` port on Windows. The examples here take the macOS name; change the one glob for another host.

## 3. The wire protocol

Four layers share the one USB byte stream. Each layer uses only bytes the layers below it leave free, so they are described from the bottom up: the channels (3.1), the bytes DMCP keeps for itself (3.2), the bytes of the C47/R47 protocol (3.3), and the user data (3.4). Section 3.5 lists the answers to a line the host sends, and 3.6 the bytes allowed in user data.

### 3.1 The channels

A byte `0x10 + n` switches the stream to channel `n`, for `n` from 0 to 10. Every byte after it belongs to channel `n` until the next such byte, in both directions. A line ends with `\n` (`0x0A`).

| Channel | From the host | To the host |
|---|---|---|
| 0 | the DMCP commands V, L, KP, KR (3.2) | the identity, the screen rows with S.MOD 1, the key reports with S.MOD 2 |
| 1 | not used | the printed output, with S.MOD 4 |
| 2 | lines for S.RCV and S.RCVp | lines of S.SEND, S.SENDb, S.SENDp; the answers to the host lines (3.5) |
| 3 | as channel 2, and the host requests V, X and M (section 18) | as channel 2, and the answers to the requests |
| 4 to 9 | dropped | lines of S.SEND, S.SENDb, S.SENDp |
| 10 | dropped | the infrared printer copy, with S.MOD 8 |

Each of the input channels 2 and 3 buffers 256 bytes and up to 16 lines.

### 3.2 The bytes DMCP keeps

DMCP, the calculator system, does the channel switching and serves channel 0 itself. These bytes are never user data, on any channel:

| Byte | Meaning to DMCP |
|---|---|
| `0x10` to `0x1A` | the channel switch of 3.1 |
| `0x0A` | the end of a line |
| `0x0F` | the mark DMCP puts at the end of a line cut by an overflow of the input buffer |

The DMCP commands on channel 0 are single letters, each written with the channel-0 switch byte in front:

```text
\x10V\n        request the identity
\x10L\n        request the screen
\x10KP1d\n     press the key of code 0x1d
\x10KR\n       release the key
```

The calculator answers `V\|...` to V, the 240 screen rows as `L ..` lines to L, and a key report then the redrawn screen to a keypress.

### 3.3 The bytes of the C47/R47 protocol

On channels 2 and 3 the first byte of a line states what the line is. These first bytes are the C47/R47 protocol; DMCP delivers them unchanged.

| First byte | Name | Line | Direction |
|---|---|---|---|
| `0x02` | the bytes mark | bytes: pairs of lower case hexadecimal digits, one pair a byte; `0x02 #` and a count is a header of bytes, `0x02 #P` a header of a program | both |
| `0x03` | the value mark | a value: a type tag, a space and the value, in the form of the state file, such as `0x03 LonI 42`; or an element of a matrix after its header line; or the answer `OK` or `ERR` (3.5) | both |
| `0x03 #L` | the value mark | the header of a long line sent in parts (section 17) | host to calculator |
| `0x05` | the request mark | a host request and its answer, on channel 3 only (section 18) | both |
| any other | | a line of text, a string | both |

A mark is a control byte, not a letter, so it is not printed. DMCP leaves these bytes free (3.2), and S.SEND removes `0x02` and `0x03` from the text of a string (3.6), so a line of text from the calculator never begins as a line of bytes or of a value. The first byte alone gives the kind of a line, and the text after it gives its content. `0x02` was taken first, for lines of bytes; `0x03`, the next byte, is for values and for the answers to them (3.5); `0x05` is for requests. Their ASCII names, STX, ETX and ENQ, play no part in the protocol.

The type tags are `Real`, `Time`, `Date`, `LonI`, `Stri`, `ShoI`, `Cplx`, `Rema`, `Cxma`.

### 3.4 User data

User data is the text of a string, after S.SEND or for S.RCV. A string goes as its UTF-8 bytes, one line, with no first byte of 3.3. A value of any other type goes as a value line, whose text after the type tag is ASCII and needs no care.

### 3.5 The answers to a line from the host

S.RCV and S.RCVp answer every line they take, on the channel of that line, before the host writes the next one:

| Answer | Meaning |
|---|---|
| `0x03 OK` | the line is taken; the host writes the next line of the transfer, if there is one |
| `0x03 ERR` and a reason | the line is refused, such as `0x03 ERR not a value`; the transfer ends |

An answer is a value line whose text is `OK` or `ERR`: it begins with the value mark `0x03`, as every value line does. One value and its answer, then a refused line and its answer, on channel 2, in hexadecimal, measured on the simulator over TCP port 4047:

| Direction | Bytes | Line |
|---|---|---|
| host to calculator | `12 03 52 65 61 6c 20 31 32 2e 35 0a` | channel 2, value mark, `Real 12.5`, end of line |
| calculator to host | `12 03 4f 4b 0a` | channel 2, value mark, `OK`, end of line |
| host to calculator | `12 03 46 6f 6f 20 31 0a` | channel 2, value mark, `Foo 1`, end of line |
| calculator to host | `12 03 45 52 52 20 6e 6f 74 20 61 20 76 61 6c 75 65 0a` | channel 2, value mark, `ERR not a value`, end of line |

S.SEND 2 of the 12.5 taken gives back `12 03 52 65 61 6c 20 31 32 2e 35 0a`, the same bytes as the line of the host. A host distinguishes an answer from a value line by the text after `0x03`: `OK` and `ERR` are never type tags, and an element line of a matrix comes only after the header line of its matrix. An answer also comes only after a line the host wrote on that channel, one answer a line, so the lines a host wrote, less the answers it has read, are the answers still to come.

A host request on channel 3 is answered with `0x05`, the number of the request, then `OK`, `NOMENU` or `ERR` and a reason (section 18).

### 3.6 The bytes allowed in user data

From the host to the calculator, in a line of text for S.RCV on channel 2 or 3:

| Bytes | In a line of text | Measured on the simulator | Measured on the C47, firmware `0194da87` |
|---|---|---|---|
| `0x10` to `0x1A` | forbidden: it switches the channel, the bytes after it go to that channel, and the part before it is joined to the next line on the channel it was sent on | `ab`, `0x14`, `cd` then `xy`: S.RCV reports an I/O error, the next S.RCV takes `abxy` | the same: error 17, then `abxy` |
| `0x0A` | forbidden inside: it ends the line | | every line of the test ends with it |
| `0x0F` | forbidden: DMCP marks an overflow with it | | `ab`, `0x0F`, `cd`: S.RCV answers OK, S.SEND gives `abcd`; whether X keeps the `0x0F` is not measured, since S.SEND removes it |
| `0x00` | ends the text: the bytes after it are not taken | `ab`, `0x00`, `cd` gives `ab` | the same |
| `0x0D` | taken off when it comes directly before the `\n` | `ab`, `0x0D` gives `ab` | the same |
| `0x02`, `0x03` as the first byte | the bytes mark or the value mark (3.3): the line is bytes or a value, not text; the answers `OK` and `ERR` begin with the value mark as well (3.5) | `0x03`, `Real 12.5` gives `0x03 OK`, and S.SEND sends `0x03 Real 12.5`; `0x03`, `Foo 1` gives `0x03 ERR not a value` (3.5) | `0x03`, `Real 12.5` comes back as a value line `Real 12.5`; `0x03`, `Foo 1` gives `0x03 ERR not a value` |
| `0x05` as the first byte, on channel 3 | the line is a host request (section 18) | on channel 2 it is text: `0x05`, `x` is sent back as `0x05`, `x` | the same on channel 2; on channel 3 each request of the test is answered |
| a byte that is no part of a UTF-8 character | not taken as text | `a`, `0xFF`, `b` gives `a?` | the same |
| every other byte | allowed, as UTF-8 text: letters, digits, tab, `0x7F`, and a character outside ASCII, such as pi, `0xCF 0x80` | `a`, tab, `b`, `0x7F`, `c` and `0xCF 0x80`, `=3` come back unchanged | the same |

A line, `\n` included, takes at most 256 bytes; a longer one is dropped and goes in parts after `0x03 #L` (section 17). Measured on the C47: a line of 300 bytes gives `0x03 ERR a line longer than 256 bytes was dropped`, and `#L` with 600 and 1001 digits comes back byte for byte.

From the calculator to the host, S.SEND removes `\n`, `0x02`, `0x03` and `0x0F` to `0x1A` from the text of a string, wherever they are in it, so a line of text never begins as a line of bytes or of a value. Measured on the simulator and on the C47: a string `a`, `0x03`, `b` is sent as `ab`, and `a`, `0x02`, `b` as `ab`.

## 4. Connecting and the identity check

Open the port read-write and non-blocking, and request the identity. The answer confirms the firmware and the model.

```python
import glob, os, time, select

port = sorted(glob.glob('/dev/cu.usbmodem*'))[0]
fd = os.open(port, os.O_RDWR | os.O_NONBLOCK)

def read_for(seconds):
    buf = b''
    end = time.time() + seconds
    while time.time() < end:
        r, _, _ = select.select([fd], [], [], 0.02)
        if r:
            chunk = os.read(fd, 16384)
            if chunk:
                buf += chunk
    return buf

os.write(fd, b'\x10V\n')
print(read_for(0.5))
```

The identity line names the hardware, the firmware revision, the DMCP version and the serial number, separated by `|`. The calculator returns it whether S.CON is on or off, so it confirms the cable and the port before anything else.

## 5. Reading the screen

The screen is 400 pixels wide and 240 high. The host writes `L` on channel 0 and the calculator returns the rows.

- Each row arrives as a line `L `, two hexadecimal digits of the row number, a space, and 58 bytes with the top bit set.
- The 58 bytes pack 50 row bytes of 7 bits each, least significant bit first. A set bit is a light pixel, a clear bit a dark one.
- The row number counts from the bottom. Screen row `y` is `239 - wire`.
- A static screen returns only the rows that changed since the last request. A keypress redraws the whole screen, so a full frame follows any key.

Two short functions decode a row. The first fills a 240 by 400 pixel grid, light 255 and dark 0:

```python
WIDTH, HEIGHT, ROW_BYTES, PACKED = 400, 240, 50, 58

def unpack_row(packed):
    row, acc, bits = bytearray(), 0, 0
    for byte in packed:
        acc |= (byte & 0x7F) << bits
        bits += 7
        while bits >= 8 and len(row) < ROW_BYTES:
            row.append(acc & 0xFF)
            acc >>= 8
            bits -= 8
    return bytes(row)

def split_line(line):
    for i, byte in enumerate(line):
        if byte & 0x80:
            return line[:i], line[i:]
    return line, b''
```

Section 11 assembles these into a PNG. Request `L` right after a keypress, so a full frame is on the wire.

## 6. Pressing keys, and the key-code table

A key is a press then a release, both on channel 0:

```text
\x10KP%02x\n   press the key of the given code
\x10KR\n       release it
```

Leave a short gap between the press and the release, and another before reading the result, so the firmware services the key and redraws. About 0.1 s and 0.25 s are enough.

Each key has a numeric code, the position of the key on the keyboard counted from 1, the same on the R47 and the C47: its position in the `R47_KEYS` and `C47_KEYS` tables of `tools/47view/47view.py`. The two models print different functions on the same key. The R47 has f and g as two separate keys, codes 11 and 12; the C47 has one shift key f/g, code 28, which gives f when pressed once and g when pressed twice.

| Code | R47 key | R47 f-shift | R47 g-shift | C47 key | C47 f-shift | C47 g-shift |
|---|---|---|---|---|---|---|
| 3 | 1/x | x! | .ms | √x | x² | .ms |
| 6 | LN | eˣ | # | XEQ | alpha | GTO |
| 11 | f |  |  | COS | ACOS | →R |
| 12 | g |  |  | TAN | ATAN | →P |
| 13 | ENTER | COMPLEX | CPX | ENTER | COMPLEX | CPX |
| 17 | backspace | UNDO | CLR | backspace | UNDO | CLR |
| 18 | XEQ | alpha | GTO | up arrow | BST | REGS |
| 19 | 7 | SIN | ASIN | 7 | EQN | HOME |
| 20 | 8 | COS | ACOS | 8 | ADV | FIN |
| 21 | 9 | TAN | ATAN | 9 | MATX | X.FN |
| 23 | up arrow | BST | REGS | down arrow | SST | FLGS |
| 24 | 4 | BASE | BITS | 4 | BASE | BITS |
| 25 | 5 | INTS | REAL | 5 | CONV | CLK |
| 26 | 6 | MATX | X.FN | 6 | FLAG | REAL |
| 27 | times | EQN | ADV | times | PROB | INTS |
| 28 | down arrow | SST | FLGS | f/g |  |  |
| 29 | 1 | PREF | KEYS | 1 | ASN | KEYS |
| 30 | 2 | CONV | CLK | 2 | USER | alpha.FN |
| 31 | 3 | FLAG | alpha.FN | 3 | P.FN | LOOP |
| 32 | minus | PROB | FIN | minus | PRINT | I/O |
| 33 | EXIT | OFF | INFO | EXIT | OFF | SNAP |
| 34 | 0 | VIEW | I/O | 0 | VIEW | STOPW |
| 35 | dot | SHOW | a b/c | dot | SHOW | INFO |
| 36 | R/S | PRGM | P.FN | R/S | PRGM | TEST |
| 37 | plus | CAT | CNST | plus | CAT | CNST |
| 38 to 43 | F1 to F6 | middle row | top row | F1 to F6 | middle row | top row |

A soft menu shows three rows at once. An unshifted softkey selects the bottom row, f with a softkey the middle row, and g with a softkey the top row. This comes from `determineFunctionKeyItem_C47` in `src/c47/keyboard.c`.

A shift applies to the one key after it. To open the I/O menu on the R47, press g then 0: write the g code then the 0 code:

```text
\x10KP0c\n     g      (code 12)
\x10KR\n
\x10KP22\n     0      (code 34, g-shift is I/O)
\x10KR\n
```

On the C47, I/O is the g-shift of minus: press f/g twice, then minus.

```text
\x10KP1c\n     f/g    (code 28, f)
\x10KR\n
\x10KP1c\n     f/g    (code 28, now g)
\x10KR\n
\x10KP20\n     minus  (code 32, g-shift is I/O)
\x10KR\n
```

## 7. Reaching the USB menu

The USB functions sit in a soft menu reached from the I/O menu. Open the I/O menu, with g then 0 on the R47 (codes 12, 34) or g then minus on the C47 (codes 28, 28, 32), then press f then F6 to open the USB menu (codes 11, 43 on the R47, 28, 43 on the C47), where USB is the sixth entry of the I/O middle row. The I/O menu and the USB menu are the same on both models.

The USB menu offers the console functions on its softkeys:

| Softkey | Row | Function |
|---|---|---|
| F1 | bottom | S.CON, the console on/off |
| F2 | bottom | S.SEND, send a value |
| F3 | bottom | S.RCV, receive a value |
| F4 | bottom | S.SENDp, send a program |
| F5 | bottom | S.RCVp, receive a program |
| F6 | bottom | S.SENDb, send bytes |
| F1 | f-shift | S.MOD#, the stream selector returned to X as a binary short integer |
| F1 | g-shift | S.MOD, the stream selector, set from X |
| F2 | g-shift | T47, the requests of `t47 --remote` answered, with S.CON set |
| F3 to F6 | g-shift | →IR, →PRT, →KEY, →LCD, the S.MOD check boxes, 8, 4, 2 and 1 |

S.SEND and S.RCV take a channel number: press the function softkey, then a digit key for the channel, 2 to 9 for S.SEND and 2 or 3 for S.RCV.

S.MOD takes the stream value from X, 0 to 15, a long integer, a short integer or a real: key 3, then MODE (g F1). A value over 15 or below 0 gives Out of range and leaves S.MOD unchanged. S.MOD# (MODE#, f F1) returns the value to X as a binary short integer, 11 in base 2 for 3; a word size below 4 bits, or below 5 bits in a signed mode, gives Word size is too small. S.MOD, S.MOD# and each check box display the streams on the X line, as `IR0 PRT0 KEY1 LCD1` for 3, in the manner of RM and RM#.

## 8. Sending a value out with S.SEND

S.SEND sends X to the host on a channel. Press S.SEND (F2 in the USB menu), then the channel digit. A string is sent as plain text; any other value is sent as a value line of `0x03`, the type tag, a space and the value. The tag reports the register type: a real is `Real`, a long integer is `LonI`, a complex is `Cplx`, a matrix is `Rema` or `Cxma`.

With X containing the long integer 42, pressing S.SEND then 2 sends `\x03LonI 42` on channel 2.

## 9. Receiving a value with S.RCV

S.RCV takes a value from the host into X, on channel 2 or 3. The host writes a value line on the channel: the channel switch byte, `0x03`, the type tag, a space, the value, and `\n`. Press S.RCV (F3 in the USB menu), then the channel digit. S.RCV takes the oldest line waiting on that channel into X, restores the type the tag names, and sends `\x03OK` back on the same channel (3.5). When it refuses the line it sends `\x03ERR` and a reason instead, such as `ERR a program: run S.RCVp`, and the host stops sending.

Send `LonI 987` and X contains the long integer 987; send `Real 12.5` and X contains the real 12.5.

Watch the timing:

- The channel is a queue. S.RCV takes the oldest line still waiting, not the newest. Three values written and then three S.RCV runs return the three in the order they were written. S.RCV answers every line it takes once, `OK` or `ERR`, a line of text too, so the host keeps in step by counting: the lines it wrote less the answers it read are the lines still waiting. 47view shows that count beside its send line.
- S.RCV waits two seconds for a line that is not yet there (`SERCON_LINE_WAIT_MS`). Write the value before pressing S.RCV, or press S.RCV and write the value within two seconds.

## 10. Bytes and programs

The console transfers raw bytes and whole programs as well as single values, on the same channels and the `0x02` bytes line.

- S.SENDb sends the bytes of X as one `0x02` line of hexadecimal pairs, on a channel 2 to 9.
- S.RCV also takes a `0x02` bytes line into X as a 1 by n real vector, one element a byte. A line `0x02 #` and a count from 1 to 4095 is a header: the bytes follow on the next lines, each one after an OK.
- S.SENDp sends the program of the global label named in X, as WRITEP writes it: a header line `0x02 #P`, the byte count and the program file version, then the program bytes as `0x02` lines of up to 126 bytes each.
- S.RCVp loads a program from a header of S.SENDp and the byte lines after it, each one after an OK, as READP loads it.

Each line after a header is taken only once the calculator sends its OK, so the host writes the next line when the OK arrives and waits up to two seconds for it. An `ERR` line in place of the OK ends the transfer: S.RCV refuses a program header, S.RCVp any line that is not one, and both refuse bytes that do not match their header.

## 11. A complete host driver

This driver uses the standard library only. It opens the port, presses keys, writes the screen to a PNG, and sends and receives values. It is saved beside this note as `serial_console_driver.py`; run it with `python3`.

```python
#!/usr/bin/env python3
# Drive the R47/C47 USB serial console from the host, standard library only.
import glob, os, time, select, struct, zlib

WIDTH, HEIGHT, ROW_BYTES, PACKED = 400, 240, 50, 58

port = sorted(glob.glob('/dev/cu.usbmodem*'))[0]
fd = os.open(port, os.O_RDWR | os.O_NONBLOCK)

def read_for(seconds):
    buf = b''
    end = time.time() + seconds
    while time.time() < end:
        r, _, _ = select.select([fd], [], [], 0.02)
        if r:
            chunk = os.read(fd, 16384)
            if chunk:
                buf += chunk
    return buf

def press(code):
    os.write(fd, b'\x10KP%02x\n' % code)
    read_for(0.12)
    os.write(fd, b'\x10KR\n')
    read_for(0.28)

def send_value(channel, tag_value):
    os.write(fd, bytes([0x10 + channel, 0x03]) + tag_value.encode('latin1') + b'\n')

def split_line(line):
    for i, byte in enumerate(line):
        if byte & 0x80:
            return line[:i], line[i:]
    return line, b''

def unpack_row(packed):
    row, acc, bits = bytearray(), 0, 0
    for byte in packed:
        acc |= (byte & 0x7F) << bits
        bits += 7
        while bits >= 8 and len(row) < ROW_BYTES:
            row.append(acc & 0xFF)
            acc >>= 8
            bits -= 8
    return bytes(row)

def screen_png(path):
    os.write(fd, b'\x10L\n')
    buf = read_for(1.6)
    pix = [[255] * WIDTH for _ in range(HEIGHT)]
    channel, line = 0, bytearray()
    for byte in buf:
        if 0x10 <= byte < 0x1B:
            channel = byte - 0x10
        elif byte == 0x0A:
            if channel == 0:
                text, binary = split_line(bytes(line))
                t = text.rstrip(b' ')
                if len(t) == 4 and t[:2] == b'L ' and len(binary) == PACKED:
                    try:
                        wire = int(t[2:4].decode('ascii'), 16)
                    except ValueError:
                        wire = None
                    if wire is not None and 0 <= HEIGHT - 1 - wire < HEIGHT:
                        y = HEIGHT - 1 - wire
                        row = unpack_row(binary)
                        for x in range(WIDTH):
                            lit = (row[ROW_BYTES - 1 - x // 8] >> (7 - x % 8)) & 1
                            pix[y][x] = 255 if lit else 0
            line = bytearray()
        else:
            line.append(byte)
    scale = 2
    raw = bytearray()
    for y in range(HEIGHT * scale):
        raw.append(0)
        srow = pix[y // scale]
        for x in range(WIDTH * scale):
            raw.append(srow[x // scale])
    def chunk(tag, data):
        c = struct.pack('>I', len(data)) + tag + data
        return c + struct.pack('>I', zlib.crc32(tag + data) & 0xffffffff)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n'
                + chunk(b'IHDR', struct.pack('>IIBBBBB', WIDTH * scale, HEIGHT * scale, 8, 0, 0, 0, 0))
                + chunk(b'IDAT', zlib.compress(bytes(raw), 9)) + chunk(b'IEND', b''))

os.write(fd, b'\x10V\n')
print('identity:', read_for(0.5).decode('latin1').strip())
```

The key codes for the functions in the script are: f 11 and g 12 on the R47, f 28 and g 28 twice on the C47; on both, EXIT 33, the digit 0 is 34, the digit 2 is 30, and the softkeys S.SEND and S.RCV are 39 and 40.

## 12. A worked test session

This path tests the whole console from the host. Each step is read off the screen before the next.

1. Confirm the link. Run the driver of section 11. The identity line names the model and firmware.
2. Set the calculator. Switch S.CON on and set S.MOD 3 from the USB menu of section 7: key 3, then MODE.
3. Read the screen. Call `screen_png('s.png')` and look at the file. A full frame of the stack is in it.
4. Press keys. Press 4 then 2 to enter 42, then call `screen_png` again. The entry line shows 42.
5. Open the USB menu from the host: on the R47 press g (12), 0 (34), then f (11), F6 (43); on the C47 press f/g twice (28, 28), minus (32), then f/g (28), F6 (43).
6. Send X out. Press S.SEND (39), then 2. Read channel 2: the value line names the type and value of X.
7. Receive a value. Call `send_value(2, 'LonI 987')`, press S.RCV (40), then 2. Read channel 2 for the OK, then read the screen: X contains 987.
8. Confirm the round trip. Press S.SEND (39), then 2, and read channel 2: the value is 987 with its type.

Every value in that session is read back from the calculator, from the screen or from the channel.

## 13. Worked example: a loan payment with TVM

This example finds the monthly payment on a loan and checks it two ways, against the loan formula and by solving the present value back. It drives the TVM menu over the console, with the calculator doing the arithmetic.

The loan is 100 000 borrowed over 360 months at 6 per cent a year, with the payment at the end of each period. The TVM menu takes five variables, n, I/a, PV, PMT and FV, with the periods per year pp/a and the compounding per year cp/a both 12 and the mode END. Enter n, I/a and PV, leave FV at zero, and solve PMT. A TVM variable key solves only when it directly follows another variable key; after a plain result it stores the displayed value instead. PMT is therefore pressed straight after storing PV, and the reverse check presses PV straight after PMT.

The steps, each key a press and release on channel 0:

| Step | Keys | R47 codes | C47 codes |
|---|---|---|---|
| Open the FIN menu | g, minus on the R47; g, 8 on the C47 | 12, 32 | 28, 28, 20 |
| Open the TVM menu | g, F6 | 12, 43 | 28, 28, 43 |
| Clear the TVM variables | CLRTVM | 43 | 43 |
| Store n = 360 | 3, 6, 0, n | 31, 26, 34, 38 | 31, 26, 34, 38 |
| Store I/a = 6 | 6, I/a | 26, 39 | 26, 39 |
| Store PV = 100000 | 1, 0, 0, 0, 0, 0, PV | 29, 34, 34, 34, 34, 34, 40 | 29, 34, 34, 34, 34, 34, 40 |
| Solve PMT | PMT | 41 | 41 |

To read the full result, open the USB menu as in section 7 and run S.SEND on channel 2:

| Sent on channel 2 | Received on channel 2 |
|---|---|
| S.SEND, then 2 (softkey F2 then digit 2) | `\x03Real -599.5505251527523945914612436844759` |

The screen shows `PMT = Payment = -599.550 525 153`, and the variable line shows n 360, I/a 6, PV 100000, i% 0.5. The payment is -599.55 to two places; the sign is negative because the payment is cash out.

Both the formula and a reverse solve confirm it:

- The loan formula is PMT = -PV i / (1 - (1 + i)^-N), with the monthly rate i = 0.005 and N = 360. Computed independently to fifty digits it is -599.55052515275239459146124368447591503..., equal to the calculator to all 34 digits.
- Solving PV back from n, I/a, PMT and FV returns 100 000 exactly. Press PV straight after the PMT solve, so it solves rather than stores; the screen shows `PV = Present Value = 100 000`.

## 14. Worked example: the prime factors of 100!

This example factorizes a large number and then rebuilds it, so both directions are checked on the calculator. FACTORS returns the prime factorization of a long integer as a 2 by k matrix, the top row the primes and the bottom row the exponents. M.FACT is its inverse: given that matrix, it returns the number. 100! is a 158-digit long integer, and FACTORS divides it by each small prime in turn.

Enter 100, take its factorial, open the X.FN menu, then press FACTORS. The run takes a few seconds while it trial-divides by the primes up to 97.

| Step | Keys | R47 codes | C47 codes |
|---|---|---|---|
| Enter 100 | 1, 0, 0 | 29, 34, 34 | 29, 34, 34 |
| Take the factorial | f, 1/x (x!) on the R47; f, times (PROB), then x! (F5) on the C47 | 11, 3 | 28, 27, 42 |
| Open the X.FN menu | g, 6 on the R47; g, 9 on the C47 | 12, 26 | 28, 28, 21 |
| Factorize | FACTORS (bottom row F3) | 40 | 40 |

The factorial is 100! = 9.332 621 544 394 42×10^157, shown with the integer tag. FACTORS returns a 2 by 25 matrix. Opening the USB menu as in section 7 and running S.SEND on channel 2 sends it back as a header line and then 50 element lines, 25 primes followed by 25 exponents:

| Sent on channel 2 | Received on channel 2 |
|---|---|
| S.SEND, then 2 | `\x03Rema 2 25`, then `2 3 5 7 11 ... 97`, then `97 48 24 16 9 ... 1` |

The matrix in full:

```text
primes      2  3  5  7 11 13 17 19 23 29 31 37 41 43 47 53 59 61 67 71 73 79 83 89 97
exponents  97 48 24 16  9  7  5  5  4  3  3  2  2  2  2  1  1  1  1  1  1  1  1  1  1
```

Each column is a prime and its exponent. Written as prime×exponent, the 25 columns are:

2×97 + 3×48 + 5×24 + 7×16 + 11×9 + 13×7 + 17×5 + 19×5 + 23×4 + 29×3 + 31×3 + 37×2 + 41×2 + 43×2 + 47×2 + 53×1 + 59×1 + 61×1 + 67×1 + 71×1 + 73×1 + 79×1 + 83×1 + 89×1 + 97×1

The product of these prime powers is 100!, checked against an independent computation of the factorial.

To rebuild the number from the matrix, press M.FACT, the inverse of FACTORS, on the middle row of the X.FN menu:

| Step | Keys | R47 codes | C47 codes |
|---|---|---|---|
| Rebuild the number | M.FACT (middle row F3) | 11, 40 | 28, 40 |
| Read it out | S.SEND, then 2 | 39, 30 | 39, 30 |

M.FACT returns the long integer, read over channel 2 as `\x03LonI 9332621544394415268169923885626670049071596826438162146859296389521759999322991560894146397615651828625369792082722375825118521091686400000...000`, the 158 digits of 100! and equal to the independent factorial.

## 15. Reference tables

Channels:

| Channel | Direction | Content |
|---|---|---|
| 0 | both | identity, screen rows, key reports; the host V, L, KP, KR commands |
| 1 | out | printed output, with S.MOD 4 |
| 2, 3 | both | S.SEND and S.RCV values, bytes and programs; host requests V, X and M on 3 |
| 4 to 9 | out | S.SEND values and bytes; a line the host sends is dropped |
| 10 | out | infrared printer copy, with S.MOD 8 |

S.MOD streams, in the order of their check boxes:

| Check box | Value | Stream |
|---|---|---|
| →IR | 8 | the printer copy on channel 10 |
| →PRT | 4 | the printed output on channel 1 |
| →KEY | 2 | the key reports on channel 0 |
| →LCD | 1 | the LCD rows on channel 0 |

The default is 3 and the maximum is 15.

Bytes DMCP keeps, on every channel (3.2):

| Byte | Meaning |
|---|---|
| `0x10` + n | switch to channel n, n from 0 to 10 |
| `0x0A` | end of a line |
| `0x0F` | end of a line cut by an overflow |

Line first bytes on channels 2 and 3, the C47/R47 protocol (3.3 and 3.5):

| First byte | Line kind |
|---|---|
| `0x02` | the bytes mark: bytes, as hexadecimal pairs |
| `0x03` | the value mark: type tag, space, value; a matrix element; or the answer `OK` or `ERR` and a reason |
| `0x05` | the request mark: a host request or its answer, channel 3 |
| any other | text, a string |

On channel 0 a line `L ` is one screen row.

Value type tags, from the state file: `Real`, `Time`, `Date`, `LonI`, `Stri`, `ShoI`, `Cplx`, `Rema`, `Cxma`.

## 16. What is proven here

The protocol and the constants come from the firmware and from the viewer `tools/47view/47view.py`. The behaviour below was exercised on an R47 while this document was written. The C47 key codes of sections 6, 7, 13 and 14 were run on the C47 simulator and gave the same results.

- The identity request, over the cable.
- The screen stream, decoded to a picture.
- Key injection, with the screen changing in step.
- The 1 + 2 exchange of the overview, returning `LonI 3`.
- Reaching the USB menu, the FIN menu and the TVM menu from the host by key code.
- S.SEND of a value, read on the host.
- S.RCV of a value, with X changing on the screen and its type kept, for a real and for a long integer.
- The TVM loan: PMT solved to -599.5505251527523945914612436844759, matching the loan formula to 34 digits, and PV solved back to 100 000.
- FACTORS of 100!, read as the full 2 by 25 matrix, and M.FACT rebuilding 100! from it, equal to the independent factorial.

The bytes allowed in user data, table 3.6, were measured on the C47 simulator over TCP port 4047, which emulates the channels of DMCP, and again on a C47 with DMCP5 3.58 and firmware `0194da87` over USB. On the calculator no key was pressed for the test: S.CON was set by hand, and every other step came from the PC, by lines of text and values on channel 2 and the request X on channel 3.

The bytes transfers, the program transfers, the printed-output stream and the infrared copy are documented from the firmware header `src/c47/c47Extensions/serialConsole.h` and from `47view.py`, and were not exercised in these runs.

## 17. Protocol details reverse engineered

Before this document the wire format existed only as the header comment of `tools/47view/47view.py`. The details below were worked out by reading that viewer and the firmware and confirming each on an R47, so a host author has them in one place.

- A key code is the position of the key on the keyboard, counted from 1, the same on the R47 and the C47 (`R47_KEYS` and `C47_KEYS` in `47view.py`). The R47 has f and g as separate keys, codes 11 and 12; the C47 has one key f/g, code 28, pressed once for f and twice for g.
- A soft menu shows three rows at once. An unshifted softkey selects the bottom row, f with a softkey the middle row, and g with a softkey the top row (`src/c47/keyboard.c`, `determineFunctionKeyItem_C47`).
- S.SEND and S.RCV take the channel number as a digit key pressed after the softkey, 2 to 9 for S.SEND and 2 or 3 for S.RCV.
- A screen row arrives as `L `, two hexadecimal digits of the row number, a space, and 58 bytes with the top bit set. The 58 bytes pack 50 row bytes of 7 bits each, least significant bit first, and a set bit is a light pixel. The row number counts from the bottom, so screen row y is 239 minus it.
- The `L` request makes the firmware give the running program the key code 77 (`SERCON_KEY_REDRAW`), which forces a redraw.
- Channels 2 and 3 are a per-channel input queue of 256 bytes and up to 16 lines. S.RCV takes the oldest line waiting. A line longer than 256 bytes, or cut by an overflow, is dropped: S.RCV and S.RCVp show "Invalid or corrupted data" and answer `0x03 ERR a line longer than 256 bytes was dropped` (`takeLine` in `src/c47/c47Extensions/serialConsole.c`). A longer line goes in parts: a line `0x03 #L` and the count of parts, 2 to 16, then each part as `0x03` and the next bytes of the line, each part after an OK. The calculator joins the parts, up to 1600 bytes, and takes them as the line would come whole, so a long integer of 1001 digits or a long string can be received.
- S.RCV answers each line it takes with `0x03 OK` on the same channel, and waits up to two seconds (`SERCON_LINE_WAIT_MS`) for the next line of a matrix, a block of bytes or a program. A refused line is answered `0x03 ERR` and a reason in place of the OK.
- A TVM variable key solves only when it directly follows another variable key. Pressed after a plain result it stores the displayed value instead. The loan example presses PMT straight after PV, and PV straight after PMT, for this reason.

## 18. Running a function or opening a menu by name

While S.CON is set and the cable is in, the host can run any catalogue function and open any menu by its name, without key codes. A request is one line on channel 3, and the calculator answers it with one line on channel 3:

```text
\x13\x05<n> <verb> <arguments>\n      the request: channel 3, 0x05, a number the host chooses, the verb
\x05<n> <answer>                     the answer: 0x05, the same number, then OK, NOMENU or ERR and a reason
```

| Verb | Arguments | Answer |
|---|---|---|
| V | none | `OK C47` or `OK R47`, the firmware version and the item count |
| X | name, k, parameter | runs the k-th catalogue item of that name, k from 1: `OK` and the error code, 0 for none |
| M | name | opens the menu of that catalogue or softkey name, or MyMenu: `OK`, or `NOMENU` |

- A name goes as hexadecimal digits, two per byte of the calculator character encoding, so `S.MOD` is `532e4d4f44`. No byte of a name can then end or switch the line.
- The parameter of X is `-` for the parameter given in the item table, a register number such as `2` for the channel of S.SEND, `@` and a variable name in hexadecimal digits, `&` and a name for a variable created when it is not there, or `#` and a label name.
- A request that is not understood is answered `ERR` and the reason, such as `ERR no item of that name`.
- The calculator takes the requests while it waits for a key, and not while a program runs: at least every 50 ms (`SERCON_REQUEST_POLL_MS`) while a host has the port open, and every 1 s (`SERCON_IDLE_POLL_MS`) before that, so the first request is answered within 1 s. Each answered request restarts the auto-off time, as a key does.
- Channel 3 also takes the lines of S.RCV and S.RCVp. A line that is not a request is kept for them, up to four lines, and the requests after it are answered; with four lines kept the requests wait until S.RCV or S.RCVp takes one or S.CON is switched off. A host that sends both uses channel 2 for S.RCV.

Setting the streams to 3 and reading them back, with no key code:

```python
def request(fd, number, text):
    os.write(fd, b'\x13\x05%d %s\n' % (number, text.encode()))

hexname = lambda name: name.encode().hex()
request(fd, 1, 'X %s 1 -' % hexname('S.MOD#'))   # X now contains S.MOD, 11 binary; answer \x051 OK 0
request(fd, 2, 'X %s 1 2' % hexname('S.SEND'))   # S.SEND 2: \x03ShoI +0x3 2 on channel 2; answer \x052 OK 0
request(fd, 3, 'M %s' % hexname('USB'))          # the USB menu opens; answer \x053 OK
```

Measured against the simulator with S.CON set: V answered `OK C47 e9a9eeee-mod 3536`; S.MOD# then S.SEND 2 sent `\x03ShoI +0x3 2` on channel 2, a short integer 3 in base 2; M of an unknown name answered `NOMENU`. A value line `\x03LonI 42` sent before a V request was kept: V was answered only after S.RCV 3, pressed by keys, took 42 and sent its OK.

### The requests of t47 --remote

With the system flag T47 set as well as S.CON, channel 3 takes a further set of requests, the ones the `t47 --remote` host tool sends. They set and return the stack and the registers, press keys, run a program and give the screen, so a script on the computer drives the calculator over the cable without a key code. Each is one line on channel 3 and is answered there, as V, X and M are.

| Verb | Arguments | Answer |
|---|---|---|
| P | a label name | XEQ of the global label: OK and the error code, or NOLABEL |
| N | the keys | number entry of the digits, the point, E, and C for CHS: OK |
| R | a register | OK and the count of value lines, then the value as those lines |
| S | a register and a value | stores the value: OK |
| F | a flag, and 0 or 1 | gives or sets a system flag: OK and 0 or 1 |
| T | none | OK, the calculator mode, the run state and the last error code |
| G | none | loads a program from the S.SENDp header and byte lines that follow |
| D | none | the screen as SNAP takes it, then the stack from X down |
| K | a key | a key pressed and released, F1 to F6, f, g or 00 to 36: OK and the error code |
| H | a key, the milliseconds, and 0 or 1 | a key held for the milliseconds given |
| Q | none | X as the display shows it, in hexadecimal digits |
| Z | none | RESET, which keeps S.CON and T47 so the link stays |
| I | a file name | the name the next file function takes in place of its chooser |

A register of R and S is a register number, @ and a named variable, or & and a variable created when it is not there. A name goes as hexadecimal digits, as it does for X and M.

A value too long for one request line, such as a long integer of hundreds of digits, follows the S request as the parts of a long line after an #L header, each part after an OK, joined up to 1600 bytes, the way S.RCV takes a long line in section 17.

Storing a long integer of 300 digits into X, the value sent as two parts on channel 3:

```text
\x13\x059 S X #L 2        the request: store X, the value in 2 parts
\x13\x03OK                the header taken
\x13\x03LonI 1234…        part 1: the type tag and the first bytes of the value
\x13\x03OK                part 1 taken
\x13\x03…7890             part 2: the last part
\x059 OK                  the request answered, the value stored in X
```

The header and every part but the last are answered with the value mark and OK on channel 3. The last part is answered by the request mark and OK, which is the answer to the request itself.

### The function list of 47view

The Functions button of 47view.py and 47view.html opens a list of every item of the calculator with a catalogue name, 2712 in this build, with a search of the names and a parameter box. Run, Enter or a double click sends the request X of the selected item, with its catalogue name in the hexadecimal digits of the calculator's encoding and its occurrence k, so a name that two items share, such as π, runs the item chosen. The parameter box takes what X takes: `-`, a number such as `2` for the channel of S.SEND, `=0` or `=1`, or `@`, `&` or `#` and a name; the line under the list states the TAM argument and its range for the selected item. An item that is not coded in this build is hidden while Coded items only is set, and answered `ERR the item is not in this build` when run.

The list is the file `tools/47view/47view-functions.js`, written by `tools/47view/make_function_list.py` from `src/c47/items.c`; run the script again after a change to the item table. On opening, the window sends V, and the item count of the answer is compared with the one of the list: a different count is reported in the log, since the list then belongs to another build and an item number may run another function.

Measured against the simulator: V answered 3536 items, the count of the list; S.MOD# and S.SEND with the parameter 2 from the list sent `\x03ShoI +0x3 2` on channel 2; the second π, k 2, ran and left π in X; an item not coded answered `ERR the item is not in this build`. Each of the 2712 names converted back by `calculatorName()` of 47view.py gives the digits of the list, and the 1086 names of `t47 --dslcommands` equal the names of the list item by item.
