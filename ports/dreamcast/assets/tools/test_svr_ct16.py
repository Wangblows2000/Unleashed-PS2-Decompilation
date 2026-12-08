#!/usr/bin/env python3
"""Regression test for svr.py 16-bit (pf 8, GS PSMCT16) decoding against the PVR stream's pvrtex.py reader.

usage: test_svr_ct16.py ASSETS [--n 3] [--old OLD_SVR_PY]
Picks the first N unpacked SVRs (svr_index.tsv order) of each affected kind: direct CT16 >= 64x64 (stored as CT32,
GS memory order), direct CT16 < 64x64, and 4/8-bit indexed with a CT16 palette. Decodes each with svr.decode and
with pvrtex (svr_transfers -> view_native / clut_entries, untwiddled), and compares every texel. Direct CT16 is
compared at the native 5-bit + 1-bit precision, indexed at 8 bits. --old FILE also decodes with a previous
svr.py to show that the test catches the 2026-12-08 bug (red/blue swap, CT32 storage ignored). Exit 1 on mismatch.
"""
import importlib.util, os, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(HERE, 'pvrtex'))
import svr, pvrtex

def ref_rgba(b):
    """pvrtex reading of level 0 as RGBA8 (raster order)."""
    pf, df, w, h, o, ln = svr.header(b)
    xf = pvrtex.svr_transfers(b)
    clut = [x for x in xf if x[0] == 'clut']
    lev = [x for x in xf if x[5] is not None][0]
    role, raw, dpsm, rrw, rrh, (psm, tw, th) = lev
    fmt, kind, nat = pvrtex.view_native(raw, dpsm, rrw, rrh, psm, w, h)
    if fmt is None: raise ValueError(kind)
    t = pvrtex.twid(w, h)
    if fmt in (pvrtex.F_PAL8, pvrtex.F_PAL4):
        a = np.frombuffer(nat, np.uint8)
        idx = a if fmt == pvrtex.F_PAL8 else np.stack([a & 15, a >> 4], 1).ravel()
        n = 256 if fmt == pvrtex.F_PAL8 else 16
        pal = np.frombuffer(pvrtex.clut_entries(clut[0][1], clut[0][2], n), '<u4').astype(np.uint32)
        c = pal[idx[t]]
        return np.stack([(c >> 16) & 255, (c >> 8) & 255, c & 255, c >> 24], 1).astype(np.uint8).reshape(h, w, 4), 8
    v = np.frombuffer(nat, '<u2').astype(np.uint32)[t]             # ARGB1555 raster
    return np.stack([(v >> 10) & 31, (v >> 5) & 31, v & 31, (v >> 15) * 255], 1).astype(np.uint8).reshape(h, w, 4), 5

def cmp(img, ref, bits):
    a = np.asarray(img.convert('RGBA'))
    if bits == 5: a = np.concatenate([a[..., :3] >> 3, a[..., 3:]], 2)
    return int((a != ref).any(axis=2).sum())

def main(a):
    assets = a[0]; n = int(a[a.index('--n') + 1]) if '--n' in a else 3
    old = None
    if '--old' in a:
        spec = importlib.util.spec_from_file_location('svr_old', a[a.index('--old') + 1]); old = importlib.util.module_from_spec(spec); spec.loader.exec_module(old)
    root = os.path.join(assets, 'extracted/oneps2/unpacked')
    picked = {'ct16_big': [], 'ct16_small': [], 'pal16': []}
    for line in open(os.path.join(assets, 'converted/svr_index.tsv')).read().splitlines()[1:]:
        p = os.path.join(root, line.split('\t')[1]); b = open(p, 'rb').read(64)
        try: pf, df, w, h, o, ln = svr.header(b)
        except AssertionError: continue
        if pf != 8: continue
        k = ('ct16_big' if w >= 64 and h >= 64 else 'ct16_small') if df in (0x60, 0x61) else 'pal16'
        if len(picked[k]) < n: picked[k].append(p)
        if all(len(v) >= n for v in picked.values()): break
    bad = 0
    for k, ps in picked.items():
        for p in ps:
            ref, bits = ref_rgba(open(p, 'rb').read())
            d = cmp(svr.decode(p), ref, bits)
            line = '%-10s %s %dx%d: svr.py vs pvrtex %d texels differ' % (k, os.path.basename(p), ref.shape[1], ref.shape[0], d)
            if old: line += ', old svr.py %d' % cmp(old.decode(p), ref, bits)
            print(line); bad += d != 0
    print('test_svr_ct16: %s (%d files)' % ('FAIL' if bad else 'PASS', sum(len(v) for v in picked.values())))
    return 1 if bad else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
