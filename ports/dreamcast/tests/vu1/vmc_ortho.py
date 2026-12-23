#!/usr/bin/env python3
"""A mesh corpus drawn with an orthographic projection (w = 1 on every vertex, near limit 0.99999, as the night stages' radar map): in.vmc -> out.vmc
The size on the screen is the one at the model's origin; the depth is in Z alone.
    python3 tests/vu1/vmc_ortho.py build-vu1/meshes/corpus.vmc build-vu1/meshes/corpus_or.vmc"""
import struct, sys
b = bytearray(open(sys.argv[1], 'rb').read())
mg, ver, nm, ns, om, os_, ost, tot = struct.unpack_from('<4s7I', b, 0); n = 0; seen = set()
for i in range(nm):
    m = struct.unpack_from('<16I', b, om + 64 * i); o, q = struct.unpack_from('<2I', b, os_ + 16 * m[4])
    if m[4] in seen: continue
    seen.add(m[4]); p = o + 4 * m[14]; f = list(struct.unpack_from('<16f', b, p)); w = f[15]
    if not w > 0.01: sys.exit('vmc_ortho: mesh %d: the origin is behind the camera' % i)
    for j in range(4):
        for k in range(3): f[4 * j + k] /= w * (100 if k == 2 and j < 3 else 1)
        f[4 * j + 3] = float(j == 3)
    struct.pack_into('<16f', b, p, *f)
    g = b.find(struct.pack('<I', 0x6C0201FA), o, o + 16 * q)
    if g >= 0: struct.pack_into('<I', b, g + 4 + 12, 0x3F7FFFAE); n += 1
open(sys.argv[2], 'wb').write(b); print('vmc_ortho: %d meshes, %d guard bands' % (nm, n))
