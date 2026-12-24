#!/usr/bin/env python3
"""Texture diet host check (assets/tools/pvrtex/pvrtex.py DIET / path_class), on real SVRs of the inventory.

usage (port root): python3 -B tests/pvr/test_diet.py ASSETS [--per N] [--sheet OUT.png]
  ASSETS: assets dir with manifest.csv, extracted/ and converted/pvrtex/svr_sha1.tsv (the main checkout's).
Picks N SVRs (default 6, deterministic: lowest sha1) per (class, source format) and converts each with the diet and
without it (DIET = {}), then checks, per SVR:
  - game-visible identity unchanged: every record's transfer key (hash, byte count), kind, PSM and TW/TH, the src
    offsets and the stub span equal the full-size leaf (the game uploads and draws exactly as before);
  - 'ui' / 'btn' records never reduced; other classes reduced exactly by diet_shift (fmt & FMT_NS), each side >= 8,
    unless the full-size VQ form is smaller (T8 64x64: 1.5 KiB VQ vs 2 KiB at 32x32 16-bit);
  - the reduced texels match the box-filtered full-size decode (PSNR >= 18 dB on premultiplied RGBA; VQ and 4-bit
    palettes included; cut-outs, whose mask is not a box average, by the next rule), and binary alpha stays binary;
  - a cut-out keeps its pattern (agreement of the masks beyond chance >= CUT_KEEP, or <= CUT_AREA of it differs); it may be
    reduced less than diet_shift for that. The known nets and grilles (CUTS) are always among the SVRs;
  - the leaf does not grow.
--sheet: full | reduced (nearest-upscaled) pairs of the first SVR of each group, for a visual check.
Exit 1 on any failure."""
import collections, csv, hashlib, os, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(ROOT, 'assets', 'tools', 'pvrtex'))
sys.path.insert(1, os.path.join(ROOT, 'assets', 'tools'))
import pvrtex as P, pvn_decode as D  # noqa: E402

CUTS = ('sea_na_net00.svr', 'eu_na_metalcap00.svr', 'eu_na_metalcap01.svr', 'chn_na_fenece02.svr', 'eu_yy_saku01.svr')   # nets, grilles, fences

def pattern(f, r):
    '''(agreement of the two alpha masks beyond chance, share of the texture where they differ)'''
    h, w = f.shape; m, n = (P._pass_mask(x.astype(np.float64), 2 * w, 2 * h) for x in (f, r))
    p, q, same = m.mean(), n.mean(), (m == n).mean(); c = p * q + (1 - p) * (1 - q); return (same - c) / max(1 - c, 1e-9), 1 - same

def fmt_name(df, pf):
    return 'T4' if df in (0x66, 0x67, 0x68, 0x69) else 'T8' if df in (0x6A, 0x6B, 0x6C, 0x6D) else 'CT32' if pf == 9 else 'CT16'

def premul(img):
    f = img.astype(np.float64); f[..., :3] *= f[..., 3:] / 255.0; return f

def main(a):
    assets = a[0]; per = int(a[a.index('--per') + 1]) if '--per' in a else 6
    work = os.path.join(ROOT, 'build-tex', 'diet'); os.makedirs(work, exist_ok=True); P._hashlib(work)
    vq = os.path.join(work, 'vq')
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(assets, 'converted', 'pvrtex', 'svr_sha1.tsv')).read().splitlines()[1:]]
    rank, cls, path = {'ui': 2, 'chr': 1, 'world': 0}, {}, {}
    for p, s in rows:
        c = P.path_class(p)
        if rank[c] >= rank[cls.get(s, 'world')]: cls[s] = c
        path.setdefault(s, p)
    groups = collections.defaultdict(list)
    for s in sorted(path):
        try:
            with open(os.path.join(assets, path[s]), 'rb') as f: pf, df, w, h, o, ln = P.svr.header(f.read(256))
        except Exception: continue
        g = (cls[s], fmt_name(df, pf), 'big' if max(w, h) >= 128 else 'small')
        if len(groups[g]) < per or (g[0] != 'ui' and os.path.basename(path[s]) in CUTS): groups[g].append(s)
    diet, fails, sheet, nred, seen = dict(P.DIET), 0, [], 0, []
    for g in sorted(groups):
        for k, s in enumerate(groups[g]):
            b = open(os.path.join(assets, path[s]), 'rb').read(); c = g[0]
            P.DIET = {}; full = P.leaf_svr(b, vq, c)
            P.DIET = diet; red = P.leaf_svr(b, vq, c)
            o = P.svr.header(b)[4]
            fi, fr, fsid, fok = D.decode_at(full, o); ri, rr, rsid, rok = D.decode_at(red, o)
            f_src, r_src = D.block(full, o)[2], D.block(red, o)[2]
            err = []
            if not (fok and rok): err.append('stub check')
            if D.stub_at(full, o)[2] != D.stub_at(red, o)[2] or f_src != r_src: err.append('span / src offsets differ')
            if [x[:4] + (x[8],) for x in fr] != [x[:4] + (x[8],) for x in rr]: err.append('record identity / view differs')
            if len(red) > len(full): err.append('leaf grew %d -> %d' % (len(full), len(red)))
            tex = [(x, y) for x, y in zip(fr, rr) if x[0] == P.K_TEX]
            for x, y in tex:
                tw, th = 1 << y[2], 1 << y[3]
                ns = P.ns_of(y[5]); want = P.diet_shift(c, tw, th) if c not in ('ui', 'btn') else (0, 0)
                if y[1] == 0x13 and not y[4] & P.FL_BAKED: want = (0, 0)       # PAL8 never reduced
                if ns == (0, 0) and y[5] & P.F_VQ: want = (0, 0)               # full-size VQ smaller than the reduced form
                fa = fi[..., 3]; cut = ((fa > 0) & (fa < 255)).mean() <= P.CUT_STRAY and (fa < 128).any()
                if cut and want != (0, 0):                                     # a cut-out may be reduced less, down to where its pattern stays
                    k, d = pattern(fa, ri[..., 3]); seen.append((k, d, os.path.basename(path[s]), ns))
                    if ns != (0, 0) and k < P.CUT_KEEP - .02 and d > P.CUT_AREA + .005: err.append('pattern lost: agreement %.2f, differs on %.0f%%' % (k, 100 * d))
                    if ns[0] <= want[0] and ns[1] <= want[1]: want = ns
                if ns == tuple(min(x, 2) for x in want) and y[5] & P.F_VQ: want = ns   # 1/4 as VQ smaller than 1/8 (diet_direct)
                if ns != want: err.append('shift %s want %s (%dx%d)' % (ns, want, tw, th))
                if (tw >> ns[0]) < 8 or (th >> ns[1]) < 8: err.append('side < 8')
            if any(P.ns_of(y[5]) != (0, 0) for x, y in tex):
                nred += 1; su, sv = P.ns_of(tex[0][1][5])
                hh, ww = fi.shape[:2]
                box = premul(fi).reshape(hh >> sv, 1 << sv, ww >> su, 1 << su, 4).mean((1, 3))
                mse = ((box - premul(ri)) ** 2).mean(); psnr = 10 * np.log10(255.0 ** 2 / max(mse, 1e-9))
                if psnr < 18 and not cut: err.append('PSNR %.1f dB vs box-filtered full' % psnr)
                fa = fi[..., 3]
                if ((fa == 0) | (fa == 255)).all() and not ((ri[..., 3] == 0) | (ri[..., 3] == 255)).all(): err.append('binary alpha lost')
            else: psnr = None
            if k == 0 and fi is not None: sheet.append((g, fi, ri))
            fails += bool(err)
            print('%s %-5s %-4s %-5s %s %-60s %5d -> %5d B%s%s' % ('FAIL' if err else 'PASS', g[0], g[1], g[2], s[:8],
                  path[s].split('/', 3)[-1][-60:], len(full), len(red), '' if psnr is None else '  %.1f dB' % psnr,
                  ('  ' + '; '.join(err)) if err else ''))
    for k, d, n, ns in sorted(seen)[:8]: print('  cut-out %-28s shift %s agreement %.2f differs %.0f%%' % (n, ns, k, 100 * d))
    print('test_diet.py: %d SVRs, %d reduced, %d failure(s)' % (sum(map(len, groups.values())), nred, fails))
    if '--sheet' in a:
        from PIL import Image
        cell = 256; im = Image.new('RGBA', (cell * 2, cell * len(sheet)), (40, 40, 40, 255))
        for i, (g, fi, ri) in enumerate(sheet):
            for j, x in enumerate((fi, ri)):
                t = Image.fromarray(x, 'RGBA').resize((cell, cell), Image.NEAREST); im.paste(t, (j * cell, i * cell))
        im.save(a[a.index('--sheet') + 1])
    return 1 if fails else 0

if __name__ == '__main__':
    if len(sys.argv) < 2: sys.exit(__doc__)
    sys.exit(main(sys.argv[1:]))
