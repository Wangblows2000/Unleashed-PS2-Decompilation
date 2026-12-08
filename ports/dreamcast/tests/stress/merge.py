"""Stress blob -> per scene, consecutive strips of one mesh (same GS state) whose first two vertices repeat the previous
strip's last two: how many strip starts could continue the previous PVR strip (saves 2 TA vertices + 1 strip header
each). Host only.

usage: python3 -B tests/stress/merge.py build-pvr/stress/scenes.bin"""
import struct, sys, collections
import numpy as np
b = open(sys.argv[1], 'rb').read()
_, ver, nsc, ntex, nme, nba, nv, sc, tx, me, ba, ve, le, lsz, vm, nvm = struct.unpack_from('<4s15I', b, 0)
V = np.frombuffer(b, dtype=[('p', '<f4', 5), ('c', '<u4')], count=nv, offset=ve)
ME = [struct.unpack_from('<iIIIII4f', b, me + i * 40) for i in range(nme)]
BA = [struct.unpack_from('<III', b, ba + i * 12) for i in range(nba)]
key = lambda i: (V['p'][i].tobytes(), int(V['c'][i]))
for s in range(nsc):
    name, m0, nm = struct.unpack_from('<24s2I', b, sc + s * 76); name = name.split(b'\0')[0].decode()
    st = collections.Counter(); verts = strips = 0
    for k in range(m0, m0 + nm):
        ti, tr, test, alpha, b0, nb = ME[k][:6]
        prev = None
        for j in range(b0, b0 + nb):
            v0, cnt, prim = BA[j]; verts += cnt; strips += 1
            if prev is not None and cnt >= 3:
                p0, pc = prev
                a2, a1 = key(p0 + pc - 2), key(p0 + pc - 1); q0, q1 = key(v0), key(v0 + 1)
                if (q0, q1) == (a2, a1): st['same order (parity %s)' % ('even' if pc % 2 == 0 else 'odd')] += 1
                elif (q0, q1) == (a1, a2): st['swapped'] += 1
                elif q0 == a1: st['1 shared'] += 1
                else: st['none'] += 1
            prev = (v0, cnt)
    print('%s: %d verts %d strips | strip starts after a strip of the same mesh: %s' % (name, verts, strips, dict(st)))
