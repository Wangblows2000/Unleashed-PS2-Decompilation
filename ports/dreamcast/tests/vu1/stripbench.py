#!/usr/bin/env python3
"""stripbench.py DIR [NV]: cycles per vertex by function of tests/vu1/stripbench.sh's run (NV: default the corpus' vertices)"""
import re, subprocess, sys, bisect
o = sys.argv[1]; m = re.search(r'STRIPBENCH: meshes (\d+) vertices (\d+) strips (\d+) entries (\d+)', open(o + '/serial.txt', errors='replace').read() + open(o + '/stdout.txt', errors='replace').read())
nv = float(sys.argv[2]) if len(sys.argv) > 2 else float(m.group(4))
P = []; upd = 1
for l in open(o + '/cachesim_0.txt'):
    t = l.split()
    if t[0] == 'H': upd = int(t[2])
    if t[0] == 'P': v = list(map(int, t[2:])); v += [0] * (12 - len(v)); P.append((int(t[1], 16) & 0x1fffffff, v))
S = sorted((int(p[0], 16) & 0x1fffffff, p[2].lstrip('_')) for p in (l.split() for l in subprocess.run(['sh-elf-nm', o + '/t.elf'], capture_output=True, text=True).stdout.splitlines()) if len(p) == 3 and p[1] in 'tT')
upd = dict((a, v[0]) for a, v in P)[dict((n, a) for a, n in S)['vmc_kick']] / float(m.group(1))   # rounds (the first one from the mark on)
A = [a for a, _ in S]; R = {}
for a, v in P:
    i = bisect.bisect_right(A, a) - 1; r = R.setdefault(S[i][1] if i >= 0 else '?', [0] * 5)
    for k, j in enumerate((0, 7, 8, 9, 11)): r[k] += v[j]
T = [sum(r[i] for r in R.values()) / upd / nv for i in range(5)]
print('entries %d rounds %.2f; per entry: instr issue I-miss D-miss latency = cycles' % (nv, upd))
for n, r in sorted(R.items(), key=lambda x: -sum(x[1][1:]))[:24]:
    x = [q / upd / nv for q in r]; print('  %-26s %6.1f %6.1f %5.1f %5.1f %5.1f = %6.1f' % (n, *x, sum(x[1:])))
print('  %-26s %6.1f %6.1f %5.1f %5.1f %5.1f = %6.1f' % ('total', *T, sum(T[1:])))
