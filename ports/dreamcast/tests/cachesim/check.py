#!/usr/bin/env python3
"""Compare the counts of tests/cachesim/ctest.S with the values computed by hand (see the comments there)."""
import subprocess, sys
o = sys.argv[1]
sym = {l.split()[2]: int(l.split()[0], 16) for l in subprocess.run(['sh-elf-nm', o + '/ctest.elf'], capture_output=True, text=True).stdout.splitlines()}
P, U, I = {}, {}, {}
for l in open(o + '/cachesim_0.txt'):
    t = l.split()
    if t[0] == 'P': P[int(t[1], 16)] = list(map(int, t[2:]))
    elif t[0] == 'U': U[int(t[1], 16)] = (int(t[2], 16), int(t[3]))
    elif t[0] == 'I': I[(int(t[1], 16), int(t[2], 16))] = int(t[3])
    elif t[0] == 'H': print(l.strip())
bad = 0
def chk(name, got, want, tol):      # tol: the window opens and closes inside a pass
    global bad
    ok = abs(got - want) <= tol; bad += not ok
    print('%-34s got %.4f want %.4f %s' % (name, got, want, 'ok' if ok else 'FAIL'))
fa, fb, pb, pc, pd, pe = (P[sym[s]] for s in ('_fa', '_fb', '_pB', '_pC', '_pD', '_pE'))
chk('A I-miss per call _fa', fa[1] / fa[0], 1, 0); chk('A I-miss per call _fb', fb[1] / fb[0], 1, 0)
chk('A pair _fa evicts _fb / calls', I[(sym['_fa'], sym['_fb'])] / fa[0], 1, 0.001)
chk('B read misses per read', pb[2] / pb[0], 1, 0.0)
chk('C read misses per read', pc[2] / pc[0], 0.1, 0.005)
chk('D write misses per write', pd[3] / pd[0], (10240 - 256) / 10240, 0.003)
chk('D write-backs per write', pd[4] / pd[0], (10240 - 512) / 10240, 0.005)
n = P[sym['_pB'] + 2][0]        # dt after each read
chk('B exec', pb[0] / n, 1, 0.001)
chk('E area', U[sym['_pE']][0], 1 << 1, 0); chk('E uncached reads', U[sym['_pE']][1] / pe[0], 1, 0)
chk('B stall per miss (seq. row hits)', pb[9] / pb[2], 17, 2)      # bus-bound: 18 cycles a line - ~2 issue, + 5 % dirty victims of D
sys.exit(bad != 0)
