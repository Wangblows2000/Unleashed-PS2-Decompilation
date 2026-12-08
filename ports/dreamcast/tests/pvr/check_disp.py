#!/usr/bin/env python3
"""Checks for tests/pvr/pvrtest_disp.c (present on a same-FBP DISPFB rewrite).
usage: check_disp.py RUN_DIR   (serial.txt + last.png of tools/run_flycast.sh); exit 1 on any failure."""
import re, sys
from PIL import Image

d = sys.argv[1]
ser = open(d + '/serial.txt', errors='replace').read()
fr = [tuple(int(x) for x in m) for m in
      re.findall(r'PVRDISP: frame (\d+) scenes (\d+) rtt (\d+) bgcopy (\d+) flat (\d+) clear-only (\d+) pvr frames (\d+)', ser)]
N = 100
ok = True
def check(cond, msg):
    global ok
    print(('PASS ' if cond else 'FAIL ') + msg); ok &= bool(cond)
check(len(fr) == N and 'PVRDISP: done' in ser, '%d frames ran (%d)' % (N, len(fr)))
check(all(f[1] >= 1 for f in fr), 'every frame submitted a scene (min %d)' % min((f[1] for f in fr), default=0))
check(fr and fr[-1][6] >= N - 10, 'on-screen renders completed: %d of %d' % (fr[-1][6] if fr else 0, N))
# game pattern (frames 62..89): content scene captured once, the clear for the next frame not rendered, no capture copy
g = [f for f in fr if 62 <= f[0] < 90]
check(g and all(f[2] == 1 and f[3] == 0 and f[4] == 1 and f[5] == 1 for f in g),
      'clear-only scenes not rendered: rtt/bgcopy/flat/clear-only per frame %s (want 1/0/1/1)' % sorted({f[2:6] for f in g}))
# frames 92..99: the small target is captured as its flat colour when sampled
g = [f for f in fr if 92 <= f[0] < 100]
check(g and all(f[2] == 2 and f[3] == 0 for f in g), 'flat target sampled: rtt/bgcopy per frame %s (want 2/0)' % sorted({f[2:4] for f in g}))
im = Image.open(d + '/last.png').convert('RGB'); w, h = im.size
T = im.getpixel((w // 2, 100 * h // 448 // 2))
L, R = im.getpixel((w // 4, 3 * h // 4)), im.getpixel((3 * w // 4, 3 * h // 4))
check(T[0] > 150 and T[1] > 150 and T[2] < 60, 'top band yellow (flat target sampled) %s' % (T,))
check(L[1] > 150 and L[0] < 60 and L[2] < 60, 'left half green (offscreen copy) %s' % (L,))
check(R[0] > 150 and R[1] < 60 and R[2] < 60, 'right half red (previous frame\'s clear, flat) %s' % (R,))
sys.exit(0 if ok else 1)
