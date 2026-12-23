#!/usr/bin/env python3
"""Several mesh corpora in one, equal streams once: vmc_cat.py OUT.vmc IN.vmc...   (one emulator run of tests/vu1/stripbench.sh for all of them)"""
import struct, sys
S = []; at = {}; M = []; strs = bytearray(); lst = []
for f in sys.argv[2:]:
    b = open(f, 'rb').read(); mg, ver, nm, ns, om, os_, ost, tot = struct.unpack_from('<4s7I', b, 0)
    st = [struct.unpack_from('<4I', b, os_ + 16 * i) for i in range(ns)]; to = []
    for o, q, k, y in st:
        e = (b[o:o + 16 * q], k, y)
        if e not in at: at[e] = len(S); S.append(e)
        to.append(at[e])
    base = len(strs); strs += b[ost:min(s[0] for s in st)]; lst.append('%s %d..' % (f.split('/')[-1][:-4], len(M)))
    for i in range(nm):
        m = list(struct.unpack_from('<16I', b, om + 64 * i)); m[0] += base; m[1] += base; m[11] += base; m[2:6] = [to[x] for x in m[2:6]]; M.append(m)
om = 32; os_ = om + 64 * len(M); ost = os_ + 16 * len(S); p = at0 = ost + len(strs) + 15 & ~15; h = b''
for d, k, y in S: h += struct.pack('<4I', p, len(d) // 16, k, y); p += len(d)
r = struct.pack('<4s7I', b'VMC1', 1, len(M), len(S), om, os_, ost, p) + b''.join(struct.pack('<16I', *m) for m in M) + h + bytes(strs)
open(sys.argv[1], 'wb').write(r + bytes(at0 - len(r)) + b''.join(d for d, k, y in S))
print('vmc_cat: %d meshes, %d streams, %d bytes: %s' % (len(M), len(S), p, ', '.join(lst)))
