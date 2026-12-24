#!/usr/bin/env python3
"""coldsum.py COLD.plain COLDSUM.BIN: per 64 KiB page of the .cold image (last page zero-padded) the checksum dc_cold.c
sum64k computes, little-endian u32 each. dc_cold checks every page-in against it (corrupt page = breadcrumb row F)."""
import os, struct, sys
M = 0xFFFFFFFF
def rotl(x, n): return ((x << n) | (x >> (32 - n))) & M
d = open(sys.argv[1], 'rb').read()
out = bytearray()
for o in range(0, len(d), 65536):
    p = d[o:o + 65536].ljust(65536, b'\0')
    w = struct.unpack('<16384I', p)
    a = b = 0
    for i in range(0, 16384, 2):
        a = (rotl(a, 1) + w[i]) & M
        b = rotl(b, 3) ^ w[i + 1]
    out += struct.pack('<I', a ^ ((b * 2654435761) & M))
with open(sys.argv[2] + '.tmp', 'wb') as f: f.write(out)
os.replace(sys.argv[2] + '.tmp', sys.argv[2])   # a new file: the old one may be a hard link into another tree's disc
