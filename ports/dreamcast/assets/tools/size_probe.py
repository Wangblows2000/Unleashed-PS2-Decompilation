#!/usr/bin/env python3
"""Measure compression options for the Dreamcast ONEPS2.AFS on a deterministic sample of AFS entries.

usage: size_probe.py ASSETS_DIR [--every N] [--tex svr|dt]
Each sampled entry is rebuilt exactly as build_dc_afs.py does (one. containers, 32-byte aligned leaves), then
compressed with: zlib level 9 raw DEFLATE (current), 7-Zip's DEFLATE encoder (-mx9; same
raw-DEFLATE stream format, so the existing dc_inflate.c decodes it), LZMA (xz -9e raw), zstd -19.
"""
import csv, hashlib, lzma, os, struct, subprocess, sys, tempfile, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import build_dc_afs

def deflate7z(buf, tmp):
    g = subprocess.run(['7z', 'a', '-tgzip', '-mx=9', '-si', '-so', '-an'],
                       input=buf, capture_output=True, check=True).stdout
    # gzip: 10-byte header (no FNAME when -si), raw DEFLATE, 8-byte trailer
    flg = g[3]; o = 10
    if flg & 4: o += 2 + struct.unpack_from('<H', g, o)[0]
    if flg & 8: o = g.index(b'\0', o) + 1
    raw = g[o:-8]
    assert zlib.decompress(raw, -15) == buf
    return raw

def main(a):
    assets = a[0]
    every = int(a[a.index('--every') + 1]) if '--every' in a else 50
    if '--tex' in a: os.environ['DC_AFS_TEX'] = a[a.index('--tex') + 1]
    ex = os.path.join(assets, 'extracted/oneps2'); texdir = os.path.join(assets, 'converted/tex')
    alias = {int(r['to_index']) for r in csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv')))}
    rows = [r for r in csv.DictReader(open(os.path.join(ex, 'afs_entries.csv'))) if int(r['afs_index']) not in alias]
    tot = dict(raw=0, z9=0, d7=0, xz=0, zst=0)
    with tempfile.TemporaryDirectory() as tmp:
        for r in rows[::every]:
            buf = build_dc_afs.rebuild(open(os.path.join(ex, 'raw', r['raw_file']), 'rb').read(), texdir)
            c = zlib.compressobj(9, zlib.DEFLATED, -15); z = c.compress(buf) + c.flush()
            tot['raw'] += len(buf); tot['z9'] += min(len(buf), 16 + len(z))
            tot['d7'] += min(len(buf), 16 + len(deflate7z(buf, tmp)))
            tot['xz'] += min(len(buf), 16 + len(lzma.compress(buf, lzma.FORMAT_RAW, filters=[{'id': lzma.FILTER_LZMA2, 'preset': 9 | lzma.PRESET_EXTREME}])))
            zs = subprocess.run(['zstd', '-19', '-q', '-c'], input=buf, capture_output=True, check=True).stdout
            tot['zst'] += min(len(buf), 16 + len(zs))
    n = len(rows[::every])
    print(f'sample {n} of {len(rows)} stored entries (every {every}), tex={os.environ.get("DC_AFS_TEX", "svr")}')
    for k in ('raw', 'z9', 'd7', 'xz', 'zst'):
        print(f'  {k:4s} {tot[k] / 1e6:9.2f} MB  {100 * tot[k] / tot["z9"]:6.1f}% of zlib-9')

if __name__ == '__main__':
    main(sys.argv[1:])
