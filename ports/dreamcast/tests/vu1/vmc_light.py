#!/usr/bin/env python3
"""A mesh corpus with lights that differ from mesh to mesh, and constants that change without an init: in.vmc -> out.vmc
 - every mesh: three directional lights, a colour matrix with ambient and alpha of its own (mesh_corpus.py gives all the same light);
   environment programs (61ab6261, 7b747471, 3948d9ad, 45920168): a matrix of its own;
 - behind an environment mesh the same mesh again after nothing but an UNPACK V4-32 x4 to 0x3F0 with another matrix (no MSCAL 0);
 - behind every mesh the same one again after nothing but an UNPACK to 0x1FA with another cull sign (the later batches' VF16).
What a run derives from these qwords (dc_strip.c rows) must follow them.  tests/vu1/stripbench.sh with SBCMP shows it.
    python3 tests/vu1/vmc_light.py build-vu1/meshes/lit_em.vmc build-vu1/meshes/lit_em_ml.vmc"""
import random, struct, sys
b = open(sys.argv[1], 'rb').read(); R = random.Random(5)
mg, ver, nm, ns, om, os_, ost, tot = struct.unpack_from('<4s7I', b, 0)
st = [struct.unpack_from('<4I', b, os_ + 16 * i) for i in range(ns)]; st = [[bytearray(b[o:o + 16 * q]), k, y] for o, q, k, y in st]
F = lambda *x: struct.pack('<%df' % len(x), *x)
strs = b[ost:min(struct.unpack_from('<I', b, os_ + 16 * i)[0] for i in range(ns))]
def put(d, code, data):
    p = d.find(struct.pack('<I', code))
    while p & 3: p = d.find(struct.pack('<I', code), p + 1)
    if p < 0: sys.exit('vmc_light: no UNPACK %08x' % code)
    d[p + 4:p + 4 + len(data)] = data
def env(): return b''.join(F(R.uniform(-.45, .45), R.uniform(-.45, .45), 0, 0) for _ in range(3)) + F(R.uniform(.3, .7), R.uniform(.3, .7), 1, 0)
def lights():
    v = [[R.uniform(-1, 1) for _ in range(3)] for _ in range(3)]; v = [[c / max(sum(x * x for x in w) ** .5, .1) for c in w] for w in v]
    return b''.join(F(v[0][i], v[1][i], v[2][i], 0) for i in range(3)) + F(0, 0, 0, 1)
def colours(): return b''.join(F(*(R.uniform(0, .5) for _ in range(3)), 0) for _ in range(3)) + F(*(R.uniform(.1, .5) for _ in range(3)), R.uniform(.5, 1))
def add(data): st.append([bytearray(data), 2, 0]); return len(st) - 1
BO = struct.pack('<4I', 0x03000200, 0x02000200, 0, 0)              # BASE, OFFSET 0x200: the mesh packets' first batch goes to 512, as after an init
out = []; seen = set(); ne = 0
for i in range(nm):
    m = list(struct.unpack_from('<16I', b, om + 64 * i)); c = m[4]; d = st[c][0]; e = m[6] in (0x61ab6261, 0x7b747471, 0x3948d9ad, 0x45920168)
    if c in seen: sys.exit('vmc_light: two meshes share constants')
    seen.add(c); put(d, 0x6C0403F8, lights()); put(d, 0x6C0403FC, colours())
    if e: put(d, 0x6C0403F0, env())
    out.append(m)
    if e: ne += 1; out.append(m[:4] + [add(struct.pack('<4I', 0x01000404, 0, 0, 0x6C0403F0) + env() + BO)] + m[5:14] + [0, 0])
    p = d.find(struct.pack('<I', 0x6C0201FA)); g = list(struct.unpack_from('<4f', d, p + 4)); g[2] = -g[2] if g[2] else R.choice((-1., 1.))
    out.append(m[:4] + [add(struct.pack('<4I', 0x01000404, 0, 0, 0x6C0101FA) + F(*g) + BO)] + m[5:14] + [0, 0])
om = 32; os_ = om + 64 * len(out); ost = os_ + 16 * len(st); at = ost + len(strs) + 15 & ~15
h = b''; t = b''; p = at
for d, k, y in st: h += struct.pack('<4I', p, len(d) // 16, k, y); t += d; p += len(d)
r = struct.pack('<4s7I', mg, ver, len(out), len(st), om, os_, ost, p) + b''.join(struct.pack('<16I', *m) for m in out) + h + strs
open(sys.argv[2], 'wb').write(r + bytes(at - len(r)) + t)
print('vmc_light: %d meshes -> %d, %d environment matrices alone' % (nm, len(out), ne))
