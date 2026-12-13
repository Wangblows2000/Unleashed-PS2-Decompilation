#!/usr/bin/env python3
"""vflicker.py RUN_DIR [--prefix f_] : vertical-offset check of consecutive movie captures (tests/movie/vflicker_180.pad).
Per PNG: the picture's top/bottom rows (rows with any pixel above THR; the letterbox bars are black) and the vertical
shift against the previous capture that best matches the row-mean profiles (search +-160 rows). A frame drawn with an
offset shows a top edge away from the run's usual one and/or a non-zero best shift that reverts on the next capture.
Prints one line per outlier and a summary; exit 1 when an outlier was found."""
import glob, os, sys
import numpy as np
from PIL import Image

THR, MAXS = 24, 160
run = sys.argv[1]
pre = sys.argv[sys.argv.index('--prefix') + 1] if '--prefix' in sys.argv else 'f_'
files = sorted(glob.glob(os.path.join(run, pre + '*.png')))
if not files: sys.exit('no %s*.png in %s' % (pre, run))
rows, edges = [], []
for f in files:
    a = np.asarray(Image.open(f).convert('L'), dtype=np.float32)
    lit = np.nonzero(a.max(axis=1) > THR)[0]
    edges.append((int(lit[0]), int(lit[-1])) if len(lit) else (-1, -1))
    rows.append(a.mean(axis=1))
def shift(p, q):   # best s with q[y] ~ p[y + s] (s < 0: q is p moved down; s > 0: q moved up)
    best, bs = None, 0
    n = len(p)
    for s in range(-MAXS, MAXS + 1):
        a, b = (p[s:], q[:n - s]) if s >= 0 else (p[:n + s], q[-s:])
        d = float(np.mean(np.abs(a - b)))
        if best is None or d < best: best, bs = d, s
    return bs, best
tops = [e[0] for e in edges if e[0] >= 0]
med_top = int(np.median(tops)) if tops else -1
bots = [e[1] for e in edges if e[1] >= 0]
med_bot = int(np.median(bots)) if bots else -1
bad = 0
for i, f in enumerate(files):
    s, d = shift(rows[i - 1], rows[i]) if i else (0, 0.0)
    t, b = edges[i]
    off = (t >= 0 and abs(t - med_top) > 4) or (b >= 0 and abs(b - med_bot) > 4)
    if off or abs(s) > 2:
        bad += 1
        print('%s: top %d bottom %d (median %d %d), shift vs previous %+d rows (mad %.1f)' %
              (os.path.basename(f), t, b, med_top, med_bot, s, d))
print('vflicker: %d captures, picture rows median %d..%d, %d outliers' % (len(files), med_top, med_bot, bad))
sys.exit(1 if bad else 0)
