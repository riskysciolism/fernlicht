#!/usr/bin/env python3
"""Turns the raw RGB output of the light bake into a PNG. Standard library only.

usage: pack.py <light.rgb> <width> <light.png>
"""
import struct
import sys
import zlib

source, width, target = sys.argv[1], int(sys.argv[2]), sys.argv[3]
raw = open(source, "rb").read()
stride = width * 3
height, rest = divmod(len(raw), stride)
if rest:
    sys.exit(f"{source}: size does not fit a width of {width}")

rows = bytearray()
for y in range(height):
    row = raw[y * stride : (y + 1) * stride]
    left = bytes(3) + row[:-3]
    rows.append(1)  # PNG filter "sub"
    rows += bytes((a - b) & 255 for a, b in zip(row, left))


def chunk(kind, body):
    return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))


with open(target, "wb") as f:
    f.write(b"\x89PNG\r\n\x1a\n")
    f.write(chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)))
    f.write(chunk(b"IDAT", zlib.compress(bytes(rows), 9)))
    f.write(chunk(b"IEND", b""))
print(f"{target}: {width} x {height}")
