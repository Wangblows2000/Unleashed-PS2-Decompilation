#!/usr/bin/env python3
"""Measure the quality and size of the VQ (.DT) texture conversion against the original SVR textures.

usage: tex_probe.py ASSETS_DIR OUT.csv [--every N] [--jobs N]
Takes every Nth unique texture of converted/textures.csv (sorted by sha1: deterministic), converts it again with
exactly the convert_textures.py arguments plus a pvrtex --preview (the decoded result of the encoding), checks
that the .DT is byte-identical to converted/tex/<sha1>.dt (encoder determinism), and computes PSNR (RGB, and
alpha where the texture has alpha) between the SVR decode and the preview. Sizes: SVR bytes, DT bytes, and the
PAL4/PAL8 size the runtime path (src/pvr: T4/T8 -> PVR PAL4/PAL8) would occupy in VRAM.
"""
import csv, os, subprocess, sys, tempfile
from multiprocessing import Pool
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import svr
from PIL import Image

PVRTEX = os.path.expanduser('~/src/pvrtex/pvrtex')

def psnr(a, b):
    m = np.mean((a.astype(np.float64) - b.astype(np.float64)) ** 2)
    return 99.0 if m == 0 else 10 * np.log10(255 * 255 / m)

def one(job):
    h, src, dt = job
    try:
        im = svr.decode(src).convert('RGBA'); w, hh = im.size
        with tempfile.TemporaryDirectory() as t:
            png = os.path.join(t, 'i.png'); im.save(png)
            args = [PVRTEX, '-i', png, '-o', os.path.join(t, 'o.dt'), '-f', 'AUTO', '-p', os.path.join(t, 'p.png')]
            if w * hh >= 32 * 32: args += ['-c', 'small']
            if w < 8 or hh < 8 or (w & (w - 1)) or (hh & (hh - 1)): args += ['-r', 'NEAR']
            r = subprocess.run(args, capture_output=True, text=True)
            if r.returncode: return [h, 'error', w, hh]
            same = open(os.path.join(t, 'o.dt'), 'rb').read() == open(dt, 'rb').read() if os.path.exists(dt) else ''
            pv = Image.open(os.path.join(t, 'p.png')).convert('RGBA')
            if pv.size != im.size: pv = pv.resize(im.size, Image.NEAREST)
            a, b = np.asarray(im), np.asarray(pv)
            has_alpha = bool((a[..., 3] < 255).any())
            fmt = [l for l in r.stdout.splitlines() + r.stderr.splitlines() if 'ormat' in l][:1]
            return [h, 'ok', w, hh, '%.2f' % psnr(a[..., :3], b[..., :3]), '%.2f' % psnr(a[..., 3], b[..., 3]) if has_alpha else '',
                    os.path.getsize(src), os.path.getsize(dt) if os.path.exists(dt) else '', same, svr_bpp(src), (fmt[0].strip() if fmt else '')]
    except Exception as e:
        return [h, 'error ' + repr(e)[:80]]

def svr_bpp(p):
    pf, df, w, h, o, ln = svr.header(open(p, 'rb').read())
    return {0x60: 'direct', 0x66: 4, 0x68: 4, 0x6A: 8, 0x6C: 8}.get(df, hex(df))

def main(a):
    assets, out = a[0], a[1]
    every = int(a[a.index('--every') + 1]) if '--every' in a else 50
    jobs = int(a[a.index('--jobs') + 1]) if '--jobs' in a else 2
    rows = sorted(csv.DictReader(open(os.path.join(assets, 'converted/textures.csv'))), key=lambda r: r['sha1'])
    src_root = os.path.join(assets, 'extracted/oneps2/unpacked')
    todo = [(r['sha1'], os.path.join(src_root, r['example_source']), os.path.join(assets, 'converted/tex', r['sha1'] + '.dt'))
            for r in rows[::every] if r['status'] != 'error']
    with Pool(jobs) as p, open(out, 'w', newline='') as g:
        w = csv.writer(g)
        w.writerow(['sha1', 'status', 'w', 'h', 'psnr_rgb', 'psnr_alpha', 'svr_bytes', 'dt_bytes', 'dt_identical', 'svr_bpp', 'pvrtex_format'])
        res = list(p.imap(one, todo, chunksize=4)); w.writerows(res)
    ok = [r for r in res if r[1] == 'ok']
    rgb = np.array([float(r[4]) for r in ok]); al = np.array([float(r[5]) for r in ok if r[5]])
    print(f'textures sampled {len(todo)}, ok {len(ok)}, DT identical {sum(1 for r in ok if r[8] is True)}/{len(ok)}')
    print(f'PSNR RGB: median {np.median(rgb):.1f} dB, p10 {np.percentile(rgb, 10):.1f}, p1 {np.percentile(rgb, 1):.1f}, min {rgb.min():.1f}')
    if len(al): print(f'PSNR alpha ({len(al)} with alpha): median {np.median(al):.1f} dB, p10 {np.percentile(al, 10):.1f}, min {al.min():.1f}')
    print(f'bytes: svr {sum(r[6] for r in ok)/1e6:.2f} MB, dt {sum(int(r[7]) for r in ok if r[7] != "")/1e6:.2f} MB')

if __name__ == '__main__':
    main(sys.argv[1:])
