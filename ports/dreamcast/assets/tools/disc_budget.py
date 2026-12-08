#!/usr/bin/env python3
"""Disc size inventory by category, in sectors as they occupy track 3 (2048-byte rounding per file).

usage: disc_budget.py DISC_DIR [--boot 1ST_READ.BIN] [--replace REL=PATH]... [--cap BYTES]
Categories: AFS (ONEPS2.AFS), PSDATA, music ADX (ADX >= 32 kHz stereo), stage music AIX, voice/SFX ADX
(mono), movie video (PS2_MOV/*.M1V), movie audio (PS2_MOV/*.ADX), boot (1ST_READ.BIN), other.
--replace substitutes a file (e.g. ONEPS2.AFS=build-assets/stage/disc/ONEPS2_7Z.AFS, or ADX=other tree) to
price a proposed conversion without touching the disc tree. Prints MB (10^6) per category, dev total (no
movies), final total, and the margin to --cap (default 700,000,000 bytes).
"""
import os, struct, sys

SEC = 2048

def cat(rel, path):
    u = rel.upper()
    if u == 'ONEPS2.AFS': return 'AFS (textures, models, stages, scripts; DEFLATE)'
    if u == 'PSDATA.BIN': return 'PSDATA (PS2 data window)'
    if u.startswith('PS2_MOV/'): return 'movie video (MPEG-1)' if u.endswith('.M1V') else 'movie audio (ADX)'
    if u.endswith('.AIX'): return 'stage music AIX'
    if u.endswith('.ADX'):
        b = open(path, 'rb').read(16)
        return 'music ADX' if b[7] >= 2 else 'voice/SFX ADX (mono)'
    return 'other'

def main(a):
    disc = a[0]
    rep = dict(x.split('=', 1) for x in [a[i + 1] for i, v in enumerate(a) if v == '--replace'])
    cap = int(a[a.index('--cap') + 1]) if '--cap' in a else 700_000_000
    tot = {}
    for dp, _, fs in os.walk(disc):
        for f in fs:
            p = os.path.join(dp, f); rel = os.path.relpath(p, disc).replace(os.sep, '/')
            src = rep.get(rel, p)
            for k, v in rep.items():                     # directory replacement: ADX=/other/ADX
                if os.path.isdir(v) and rel.startswith(k + '/'): src = os.path.join(v, rel[len(k) + 1:])
            n = (os.path.getsize(src) + SEC - 1) // SEC * SEC
            c = cat(rel, src); tot[c] = tot.get(c, 0) + n
    if '--boot' in a:
        b = a[a.index('--boot') + 1]; tot['boot 1ST_READ.BIN'] = (os.path.getsize(b) + SEC - 1) // SEC * SEC
    meta = 2 * 1024 * 1024                               # IP.BIN, descriptors, path tables, directories (< 2 MB)
    for k in sorted(tot, key=lambda k: -tot[k]): print(f'{tot[k] / 1e6:9.1f} MB  {k}')
    dev = sum(v for k, v in tot.items() if not k.startswith('movie')) + meta
    fin = sum(tot.values()) + meta
    print(f'{dev / 1e6:9.1f} MB  dev image data (no movies, incl. ~2 MB file-system metadata)')
    print(f'{fin / 1e6:9.1f} MB  final image data (with movies); cap {cap / 1e6:.0f} MB -> margin {(cap - fin) / 1e6:+.1f} MB')

if __name__ == '__main__':
    main(sys.argv[1:])
