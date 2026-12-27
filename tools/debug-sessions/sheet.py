"""sheet.py <out.png> <columns> <bmp>... : puts 1-bit screen captures of one size on one picture, ink black."""
import struct
import sys
import zlib


def rows(path):
    d = open(path, "rb").read()
    off, w, h = struct.unpack_from("<I", d, 10)[0], *struct.unpack_from("<ii", d, 18)
    if struct.unpack_from("<H", d, 28)[0] != 1:
        sys.exit(path + ": not 1 bit")
    stride = (w + 31) // 32 * 4
    r = [[d[off + y * stride + (x >> 3)] >> (7 - (x & 7)) & 1 for x in range(w)] for y in range(abs(h))]
    if h > 0:
        r.reverse()
    if sum(map(sum, r)) * 2 > w * abs(h):  # the ink is the minority value
        r = [[1 - v for v in line] for line in r]
    return r


out, columns, names = sys.argv[1], int(sys.argv[2]), sys.argv[3:]
pictures = [rows(n) for n in names]
w, h = len(pictures[0][0]), len(pictures[0])
raw = bytearray()
for first in range(0, len(pictures), columns):
    group = pictures[first:first + columns]
    for y in range(h):
        raw.append(0)
        for p in group:
            raw += bytes(0 if v else 255 for v in p[y]) + b"\x80" * 8
        raw += b"\xff" * ((columns - len(group)) * (w + 8))
    for y in range(8):
        raw += b"\0" + b"\x80" * (columns * (w + 8))


def chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))


height = len(raw) // (columns * (w + 8) + 1)
open(out, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", columns * (w + 8), height, 8, 0, 0, 0, 0))
                      + chunk(b"IDAT", zlib.compress(bytes(raw))) + chunk(b"IEND", b""))
print(out)
