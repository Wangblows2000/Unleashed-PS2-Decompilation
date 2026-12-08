#!/usr/bin/env python3
"""Compare emulator snapshots of tests/movie (movie drawn 2x at (0,64)-(640,416)) with the reference decode.
usage: check_png.py ref.yuv W H png [png ...]  -> per png: best-matching reference frame and RGB PSNR
(reference converted with BT.601 limited-range YUV->RGB, the PVR's YUV422 texture conversion; box-downscaled 2x)."""
import sys, numpy as np
from PIL import Image
ref, W, H = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
fs = W * H * 3 // 2
R = np.memmap(ref, np.uint8, 'r'); n = len(R) // fs
def rgb(k):
    f = np.asarray(R[k * fs:(k + 1) * fs]).astype(np.float32)
    y = f[:W * H].reshape(H, W); u = f[W * H:W * H * 5 // 4].reshape(H // 2, W // 2); v = f[W * H * 5 // 4:].reshape(H // 2, W // 2)
    u = u.repeat(2, 0).repeat(2, 1) - 128; v = v.repeat(2, 0).repeat(2, 1) - 128; y = (y - 16) * 1.164
    return np.clip(np.stack([y + 1.596 * v, y - 0.392 * u - 0.813 * v, y + 2.017 * u], -1), 0, 255)
small = np.stack([rgb(k)[::4, ::4].mean(-1) for k in range(n)])   # coarse index for the search
worst = 99.0
for p in sys.argv[4:]:
    im = np.asarray(Image.open(p).convert('RGB')).astype(np.float32)[64:64 + 2 * H, :2 * W]
    im = im.reshape(H, 2, W, 2, 3).mean((1, 3))
    g = im[::4, ::4].mean(-1)
    k0 = int(((small - g) ** 2).mean((1, 2)).argmin())
    best = max(((10 * np.log10(255 ** 2 / max(((rgb(k)[1:-1, 1:-1] - im[1:-1, 1:-1]) ** 2).mean(), 1e-6)), k)
                for k in range(max(0, k0 - 2), min(n, k0 + 3))))
    print(f'{p}: frame {best[1]} RGB PSNR {best[0]:.2f} dB (mean luma {im.mean():.1f})')
    worst = min(worst, best[0])
sys.exit(0 if worst >= 28 else 1)
