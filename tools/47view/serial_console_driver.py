#!/usr/bin/env python3
# Drives the R47/C47 USB serial console from the PC, using only the Python standard library.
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
