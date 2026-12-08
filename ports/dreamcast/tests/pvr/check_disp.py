#!/usr/bin/env python3
"""Checks for tests/pvr/pvrtest_disp.c (present on a same-FBP DISPFB rewrite).
usage: check_disp.py RUN_DIR   (serial.txt + last.png of tools/run_flycast.sh); exit 1 on any failure."""
import re, sys
from PIL import Image

d = sys.argv[1]
ser = open(d + '/serial.txt', errors='replace').read()
fr = [(int(a), int(b), int(c)) for a, b, c in re.findall(r'PVRDISP: frame (\d+) scenes (\d+) pvr frames (\d+)', ser)]
ok = True
def check(cond, msg):
    global ok
    print(('PASS ' if cond else 'FAIL ') + msg); ok &= bool(cond)
check(len(fr) == 60 and 'PVRDISP: done' in ser, '60 frames ran (%d)' % len(fr))
check(all(s >= 1 for _, s, _ in fr), 'every frame submitted a scene (min %d)' % min((s for _, s, _ in fr), default=0))
check(fr and fr[-1][2] >= 50, 'on-screen renders completed: %d of 60' % (fr[-1][2] if fr else 0))
im = Image.open(d + '/last.png').convert('RGB'); w, h = im.size
L, R = im.getpixel((w // 4, h // 2)), im.getpixel((3 * w // 4, h // 2))
check(L[1] > 150 and L[0] < 60 and L[2] < 60, 'left half green (offscreen copy) %s' % (L,))
check(R[2] > 150 and R[0] < 60 and R[1] < 60, 'right half blue (offscreen copy) %s' % (R,))
sys.exit(0 if ok else 1)
