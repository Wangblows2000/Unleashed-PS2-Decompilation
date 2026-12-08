#!/usr/bin/env python3
"""Scale a raw yuv420p stream (stdin -> stdout) with Lanczos per plane.
usage: yuv_scale.py IN_W IN_H OUT_W OUT_H [--pvr-levels]   (used because the minimal ffmpeg build's swscale is broken)
--pvr-levels: map BT.601 limited-range YUV to the range the PowerVR2 YUV422 texture conversion expects (it uses Y
as is and R = Y + 11/8 V', G = Y - 11/32 U' - 11/16 V', B = Y + 55/32 U'), so the Dreamcast shows BT.601 colours:
Y = (Y - 16) * 255/219, U' = 1.1735 (U - 128), V' = 1.161 (V - 128). Measured: docs/MOVIE.md (41-44 dB vs 25-27 dB)."""
import sys
import numpy as np
from PIL import Image
iw, ih, ow, oh = map(int, sys.argv[1:5])
pvr = '--pvr-levels' in sys.argv[5:]
LY = np.clip(np.round((np.arange(256) - 16) * 255 / 219), 0, 255).astype(np.uint8)
LU = np.clip(np.round(128 + (np.arange(256) - 128) * 1.1735), 0, 255).astype(np.uint8)
LV = np.clip(np.round(128 + (np.arange(256) - 128) * 1.161), 0, 255).astype(np.uint8)
fs = iw * ih * 3 // 2
src, dst = sys.stdin.buffer, sys.stdout.buffer
def sc(p, w, h, W, H):
    return np.asarray(Image.fromarray(p.reshape(h, w)).resize((W, H), Image.LANCZOS)).tobytes()
while True:
    d = src.read(fs)
    if len(d) < fs: break
    a = np.frombuffer(d, np.uint8)
    y, u, v = a[:iw * ih], a[iw * ih:iw * ih * 5 // 4], a[iw * ih * 5 // 4:]
    y, u, v = sc(y, iw, ih, ow, oh), sc(u, iw // 2, ih // 2, ow // 2, oh // 2), sc(v, iw // 2, ih // 2, ow // 2, oh // 2)
    if pvr:
        y, u, v = (L[np.frombuffer(p, np.uint8)].tobytes() for L, p in ((LY, y), (LU, u), (LV, v)))
    dst.write(y + u + v)
