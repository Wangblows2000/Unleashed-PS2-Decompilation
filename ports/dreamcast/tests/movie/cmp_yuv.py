#!/usr/bin/env python3
"""Compare two raw yuv420p files frame by frame (streamed, bounded memory): PSNR per plane (min / mean), max abs error.
usage: cmp_yuv.py a.yuv b.yuv W H   -> exit 1 if min luma PSNR < 35 dB or frame counts differ"""
import sys, numpy as np
a, b, W, H = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
fs = W * H * 3 // 2
A = np.memmap(a, np.uint8, 'r'); B = np.memmap(b, np.uint8, 'r')
na, nb = len(A) // fs, len(B) // fs
n = min(na, nb)
def psnr(x, y):
    m = ((x - y) ** 2).mean(axis=1)
    return np.where(m == 0, 99.0, 10 * np.log10(255.0 ** 2 / np.maximum(m, 1e-9)))
py, pc, mx = [], [], 0
for s in range(0, n, 128):
    e = min(n, s + 128)
    x = np.asarray(A[s * fs:e * fs]).reshape(e - s, fs).astype(np.int32)
    y = np.asarray(B[s * fs:e * fs]).reshape(e - s, fs).astype(np.int32)
    py.append(psnr(x[:, :W * H], y[:, :W * H])); pc.append(psnr(x[:, W * H:], y[:, W * H:]))
    mx = max(mx, int(np.abs(x - y).max()))
py = np.concatenate(py); pc = np.concatenate(pc)
print(f'frames {na} vs {nb}; luma PSNR min {py.min():.2f} (frame {int(py.argmin())}) mean {py.mean():.2f}; '
      f'chroma min {pc.min():.2f} mean {pc.mean():.2f}; max abs {mx}')
sys.exit(0 if na == nb and py.min() >= 35 else 1)
