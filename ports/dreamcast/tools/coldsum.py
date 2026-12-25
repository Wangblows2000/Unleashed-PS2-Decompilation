#!/usr/bin/env python3
"""coldsum.py COLD.plain COLDSUM.BIN: per 4 KiB part of the .cold image (padded with zeros to whole 64 KiB pages) the checksum
dc_coldsum.h sum_part computes, little-endian u16 each, 16 a page. dc_cold checks every page-in against it (corrupt page = breadcrumb row F)."""
import os, struct, sys
M = 0xFFFFFFFF
def rotl(x, n): return ((x << n) | (x >> (32 - n))) & M
d = open(sys.argv[1], 'rb').read()
out = bytearray()
d = d.ljust((len(d) + 65535) // 65536 * 65536, b'\0')
for o in range(0, len(d), 4096):
    w = struct.unpack('<1024I', d[o:o + 4096])
    a = b = 0
    for i in range(0, 1024, 2):
        a = (rotl(a, 1) + w[i]) & M
        b = rotl(b, 3) ^ w[i + 1]
    a ^= (b * 2654435761) & M
    out += struct.pack('<H', (a ^ a >> 16) & 0xFFFF)
with open(sys.argv[2] + '.tmp', 'wb') as f: f.write(out)
os.replace(sys.argv[2] + '.tmp', sys.argv[2])   # a new file: the old one may be a hard link into another tree's disc
