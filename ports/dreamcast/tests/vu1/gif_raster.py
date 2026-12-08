#!/usr/bin/env python3
"""Host rasteriser for the VU1 GIF output of the real-mesh corpus (meshrun -g gif.bin).  TEST ONLY.

Draws what the translated VU1 programs XGKICKed (PACKED tags, ST/RGBAQ/XYZF2 + A+D PRIM), one PNG per corpus model:
Gouraud colour, Z test GEQUAL (GS ZTE as the game sets it), no texture, ADC (XYZF2 bit 111) = vertex without kick.
Screen = GS window coordinates minus the XYOFFSET (2048 - W/2, 2048 - H/2) the viewer uses.

  gif_raster.py build-vu1/meshes/corpus.json build-vu1/meshes/gif.bin OUTDIR [--wire]
"""
import argparse, json, os, struct
import numpy as np
from PIL import Image

W, H = 640, 448


def packets(blob):
    o = 0
    while o + 8 <= len(blob):
        mesh, qwc = struct.unpack_from('<2I', blob, o); o += 8
        yield mesh, blob[o:o + 16 * qwc]; o += 16 * qwc


def prims(data):
    """-> list of (prim, [(x, y, z, r, g, b, adc)]) per GIF tag."""
    out = []; o = 0; prim = 0
    while o + 16 <= len(data):
        lo, hi = struct.unpack_from('<2Q', data, o); o += 16
        nloop = lo & 0x7FFF; eop = (lo >> 15) & 1; pre = (lo >> 46) & 1; flg = (lo >> 58) & 3; nreg = (lo >> 60) or 16
        if pre: prim = (lo >> 47) & 0x7FF
        regs = [(hi >> (4 * i)) & 15 for i in range(nreg)]
        if flg != 0:                                         # REGLIST / IMAGE: skip (not used by the mesh programs)
            n = nloop * nreg if flg == 1 else nloop
            o += (n * 8 + 15) // 16 * 16 if flg == 1 else 16 * nloop
            if eop: break
            continue
        vs = []; rgb = (128, 128, 128)
        for _ in range(nloop):
            for r in regs:
                w = struct.unpack_from('<4I', data, o); o += 16
                if r == 1: rgb = (w[0] & 255, w[1] & 255, w[2] & 255)
                elif r == 4 or r == 5:
                    adc = (w[3] >> 15) & 1
                    vs.append(((w[0] & 0xFFFF) / 16.0, (w[1] & 0xFFFF) / 16.0, (w[2] >> 4) if r == 4 else w[2], *rgb, adc))
                elif r == 14:                               # A+D
                    a = struct.unpack_from('<QQ', data, o - 16)
                    if (a[1] & 0xFF) == 0: prim = a[0] & 0x7FF
        if vs: out.append((prim, vs))
        if eop: break
    return out


def tris(prim, vs):
    t = prim & 7; q = []
    for k, v in enumerate(vs):
        q.append(v)
        if t == 3:                                          # list
            if len(q) == 3:
                if not v[6]: yield q[0], q[1], q[2]
                q = []
        elif t in (4, 5):                                   # strip / fan
            if len(q) > 3: q = [q[0], q[-2], q[-1]] if t == 5 else q[-3:]
            if len(q) == 3 and not v[6]: yield tuple(q)


def raster(img, zb, a, b, c, ox, oy, wire):
    P = np.array([[a[0] - ox, a[1] - oy], [b[0] - ox, b[1] - oy], [c[0] - ox, c[1] - oy]])
    x0, y0 = np.floor(P.min(0)).astype(int); x1, y1 = np.ceil(P.max(0)).astype(int)
    x0 = max(x0, 0); y0 = max(y0, 0); x1 = min(x1, W - 1); y1 = min(y1, H - 1)
    if x0 > x1 or y0 > y1: return 0
    den = (P[1, 1] - P[2, 1]) * (P[0, 0] - P[2, 0]) + (P[2, 0] - P[1, 0]) * (P[0, 1] - P[2, 1])
    if abs(den) < 1e-9: return 0
    xs, ys = np.meshgrid(np.arange(x0, x1 + 1) + 0.5, np.arange(y0, y1 + 1) + 0.5)
    l0 = ((P[1, 1] - P[2, 1]) * (xs - P[2, 0]) + (P[2, 0] - P[1, 0]) * (ys - P[2, 1])) / den
    l1 = ((P[2, 1] - P[0, 1]) * (xs - P[2, 0]) + (P[0, 0] - P[2, 0]) * (ys - P[2, 1])) / den
    l2 = 1 - l0 - l1
    ins = (l0 >= 0) & (l1 >= 0) & (l2 >= 0)
    if wire: ins &= (np.minimum(np.minimum(l0, l1), l2) < 0.06)
    if not ins.any(): return 0
    z = l0 * a[2] + l1 * b[2] + l2 * c[2]
    zr = zb[y0:y1 + 1, x0:x1 + 1]
    m = ins & (z >= zr)
    col = np.stack([l0 * a[k] + l1 * b[k] + l2 * c[k] for k in (3, 4, 5)], -1)
    col = np.clip(col * 2, 0, 255)                          # GS: 0x80 = 1.0
    zr[m] = z[m]; img[y0:y1 + 1, x0:x1 + 1][m] = col[m]
    return int(m.sum())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('json'); ap.add_argument('gif'); ap.add_argument('out')
    ap.add_argument('--wire', action='store_true')
    a = ap.parse_args()
    meshes = json.load(open(a.json))['meshes']
    os.makedirs(a.out, exist_ok=True)
    per = {}
    for mi, d in packets(open(a.gif, 'rb').read()):
        per.setdefault(meshes[mi]['model'], []).append((mi, d))
    ox, oy = 2048 - W / 2, 2048 - H / 2
    for model, lst in per.items():
        img = np.full((H, W, 3), 32, np.float64); zb = np.full((H, W), -1.0)
        nt = npx = 0; ms = set()
        for mi, d in lst:
            ms.add(mi)
            for prim, vs in prims(d):
                for t in tris(prim, vs):
                    nt += 1; npx += raster(img, zb, *t, ox, oy, a.wire)
        name = os.path.splitext(os.path.basename(model))[0]
        fn = os.path.join(a.out, name + ('_wire' if a.wire else '') + '.png')
        Image.fromarray(img.astype(np.uint8)).save(fn)
        print('%-24s meshes %3d triangles %6d pixels %7d -> %s' % (name, len(ms), nt, npx, fn))


if __name__ == '__main__':
    main()
