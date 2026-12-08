#!/usr/bin/env python3
"""Compare vu1diff -t reference trace (R lines) with a VU1C_TRACE translation trace (C lines) from one stderr file.
   trcmp.py <trace file> <chunk base addr>[,<id>=<base>...]   -> first divergence (pc or VI) with context."""
import sys
lines = open(sys.argv[1]).read().split('\n')
bases = {}
dflt = 0
for t in sys.argv[2].split(','):
    if '=' in t: k, v = t.split('='); bases[k] = int(v, 0)
    else: dflt = int(t, 0)
R = []; C = []
for l in lines:
    f = l.split()
    if not f: continue
    if f[0] == 'R': R.append((int(f[1]), tuple(f[3:18]), l))
    elif f[0] == 'C': C.append((bases.get(f[1], dflt) + int(f[2]), tuple(f[4:19]), l))
print('R %d C %d' % (len(R), len(C)))
for k in range(min(len(R), len(C))):
    if R[k][0] != C[k][0] or R[k][1] != C[k][1]:
        print('first divergence at step %d' % k)
        for j in range(max(0, k - 6), min(k + 4, len(R), len(C))): print('  ', R[j][2][:150], '\n    ', C[j][2][:150])
        break
else: print('no divergence in common prefix')
