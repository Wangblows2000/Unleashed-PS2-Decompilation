#!/usr/bin/env python3
"""Sample of real ONEPS2.AFS streams for tests/gdrom/lzbench.c: every K-th raw-DEFLATE stream of a DC AFS (DCZ1
entries and DCZ2 rows, in disc order), each also encoded with the 'DCZ3'/'DCZ4' LZ codec (dczcodec.lz_compress).
Blob: u32 count, then per stream {u32 raw_len, u32 deflate_len, u32 lz_len, u32 crc32(raw)}, then the streams
(deflate then lz, each padded to 4 bytes).  usage: mk_lzbench.py DEFLATE.AFS OUT.bin [count (default 96)]"""
import os, struct, sys, zlib
P = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(P, 'assets', 'tools'))
from dczcodec import lz_compress
u32 = lambda b, o: struct.unpack_from('<I', b, o)[0]
f = open(sys.argv[1], 'rb'); img = f.read()
want = int(sys.argv[3]) if len(sys.argv) > 3 else 96
n = u32(img, 4)
ext = sorted({(u32(img, 8 + 8 * i), u32(img, 12 + 8 * i)) for i in range(n)} - {(0, 0)})
st = set()
for off, size in ext:
    t = img[off:off + 4]
    if t == b'DCZ1': st.add((off + 16, u32(img, off + 8), u32(img, off + 4)))
    elif t == b'DCZ2':
        ns = u32(img, off + 8)
        for k in range(ns):
            oo, rl, src, zl = struct.unpack_from('<IIII', img, off + 16 + 16 * k)
            if src != 0xFFFFFFFF: st.add((src, zl, rl))
st = sorted(st)
step = max(1, len(st) // want)
pick = st[::step][:want]
hdr, body = [], bytearray()
tr = td = tl = 0
for src, zl, rl in pick:
    raw = zlib.decompress(img[src:src + zl], -15); assert len(raw) == rl
    z = lz_compress(raw)
    hdr.append(struct.pack('<IIII', rl, zl, len(z), zlib.crc32(raw)))
    for s in (img[src:src + zl], z): body += s + b'\0' * (-len(s) % 4)
    tr += rl; td += zl; tl += len(z)
open(sys.argv[2], 'wb').write(struct.pack('<I', len(pick)) + b''.join(hdr) + bytes(body))
print('mk_lzbench: %d of %d streams, raw %d, deflate %d (%.3f), lz %d (%.3f)' % (len(pick), len(st), tr, td, td / tr, tl, tl / tr))
