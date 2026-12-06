#!/usr/bin/env python3
"""Scale a raw yuv420p stream (stdin -> stdout) with Lanczos per plane.
usage: yuv_scale.py IN_W IN_H OUT_W OUT_H   (used because the minimal ffmpeg build's swscale is broken)"""
import sys
import numpy as np
from PIL import Image
iw, ih, ow, oh = map(int, sys.argv[1:5])
fs = iw * ih * 3 // 2
src, dst = sys.stdin.buffer, sys.stdout.buffer
def sc(p, w, h, W, H):
    return np.asarray(Image.fromarray(p.reshape(h, w)).resize((W, H), Image.LANCZOS)).tobytes()
while True:
    d = src.read(fs)
    if len(d) < fs: break
    a = np.frombuffer(d, np.uint8)
    y, u, v = a[:iw * ih], a[iw * ih:iw * ih * 5 // 4], a[iw * ih * 5 // 4:]
    dst.write(sc(y, iw, ih, ow, oh) + sc(u, iw // 2, ih // 2, ow // 2, oh // 2) + sc(v, iw // 2, ih // 2, ow // 2, oh // 2))
