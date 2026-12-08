#!/usr/bin/env python3
"""Host reference view of a stress scene (tests/stress/stress.c walk camera), to check the emulator screenshots.

Untextured z-buffered raster of the same triangles with the same camera: opaque meshes in their vertex colour shaded
by the face normal, transparent meshes (0x102 subobjects) blended 50 % in cyan. It shows where the geometry is, not
how it is textured.
  python3 -B tests/stress/preview.py build-pvr/stress/scenes.bin OUT.png [--scene 0] [--frame 10] [--copies 1]
--frame is the global frame number of stress.c (phase * PHASE_FRAMES + frame in phase); walk angle = frame * 0.01."""
import argparse, math, struct
import numpy as np
from PIL import Image

ap = argparse.ArgumentParser()
ap.add_argument('blob'); ap.add_argument('out')
ap.add_argument('--scene', type=int, default=0); ap.add_argument('--frame', type=int, default=10)
ap.add_argument('--far', type=float, default=0.0, help='draw distance as a fraction of the scene extent (0 = none)')
a = ap.parse_args()

b = open(a.blob, 'rb').read()
_, ver, nsc, ntex, nme, nba, nv, sc, tx, me, ba, ve, le, lsz, vm, nvm = struct.unpack_from('<4s15I', b, 0)
name, m0, nm, t0, nu, nt, c0, c1, c2, r, f0, f1, f2, ext = struct.unpack_from('<24s5I8f', b, sc + a.scene * 76)
V = np.frombuffer(b, dtype=[('p', '<f4', 5), ('c', '<u4')], count=nv, offset=ve)
ME = [struct.unpack_from('<iIIIII4f', b, me + i * 40) for i in range(nme)]
BA = [struct.unpack_from('<III', b, ba + i * 12) for i in range(nba)]

ang = a.frame * 0.01
E = ext
eye = np.array([f0 + E * 0.6 * math.cos(ang), f1 + E * 0.15, f2 + E * 0.6 * math.sin(ang)])
at = np.array([f0 - E * 0.3 * math.cos(ang), f1, f2 - E * 0.3 * math.sin(ang)])
fw = at - eye; fw /= np.linalg.norm(fw)
s = np.array([fw[2], 0, -fw[0]]); s /= np.linalg.norm(s)
u = np.cross(fw, s)
near = E * 0.002 + 0.05
fy = 224.0 / math.tan(math.radians(30))
W, H = 640, 448
zbuf = np.full((H, W), np.inf, np.float32)
img = np.zeros((H, W, 3), np.float32)
light = np.array([0.3, 0.8, 0.5]); light /= np.linalg.norm(light)

def tris_of(tr):
    out = []
    for k in range(ME[0][0] * 0 + m0, m0 + nm):
        ti, t, test, alpha, b0, nb = ME[k][:6]
        if t != tr: continue
        for j in range(b0, b0 + nb):
            v0, cnt, prim = BA[j]
            for i in range(cnt - 2):
                out.append((v0 + i, v0 + i + 1, v0 + i + 2))
    return np.array(out, np.int64).reshape(-1, 3)

def raster(T, transparent):
    P = V['p'][:, :3].astype(np.float64)
    rel = P - eye
    x, y, z = rel @ s, rel @ u, rel @ fw
    sx, sy = 320 + fy * x / np.maximum(z, 1e-9), 224 - fy * y / np.maximum(z, 1e-9)
    col = V['c']
    for t in T:
        if (z[t] < near).any(): continue
        if a.far and (z[t] > a.far * E).all(): continue
        X, Y, Z = sx[t], sy[t], z[t]
        x0, x1 = max(int(X.min()), 0), min(int(X.max()) + 1, W)
        y0, y1 = max(int(Y.min()), 0), min(int(Y.max()) + 1, H)
        if x0 >= x1 or y0 >= y1: continue
        d = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0])
        if abs(d) < 1e-9: continue
        gx, gy = np.meshgrid(np.arange(x0, x1) + 0.5, np.arange(y0, y1) + 0.5)
        w1 = ((gx - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (gy - Y[0])) / d
        w2 = ((X[1] - X[0]) * (gy - Y[0]) - (gx - X[0]) * (Y[1] - Y[0])) / d
        w0 = 1 - w1 - w2
        m = (w0 >= 0) & (w1 >= 0) & (w2 >= 0)
        if not m.any(): continue
        zz = 1.0 / (w0 / Z[0] + w1 / Z[1] + w2 / Z[2])
        zb = zbuf[y0:y1, x0:x1]
        vis = m & (zz < zb)
        if not vis.any(): continue
        n = np.cross(P[t[1]] - P[t[0]], P[t[2]] - P[t[0]]); nn = np.linalg.norm(n)
        sh = 0.35 + 0.65 * abs(n @ light) / nn if nn > 0 else 1.0
        c = np.array([(col[t[0]] >> 16) & 255, (col[t[0]] >> 8) & 255, col[t[0]] & 255], np.float32)[::-1] / 128.0
        rgb = np.clip(c * sh * 200, 0, 255)
        if transparent:
            img[y0:y1, x0:x1][vis] = img[y0:y1, x0:x1][vis] * 0.5 + np.array([40, 200, 200]) * 0.5
        else:
            img[y0:y1, x0:x1][vis] = rgb; zb[vis] = zz[vis]

raster(tris_of(0), False)
raster(tris_of(1), True)
Image.fromarray(img.astype(np.uint8)).resize((640, 480)).save(a.out)
print('eye', eye.round(1), 'at', at.round(1), 'near', round(near, 3))
