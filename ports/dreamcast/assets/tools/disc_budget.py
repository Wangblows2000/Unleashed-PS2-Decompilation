#!/usr/bin/env python3
"""Disc size inventory by category, in sectors as they occupy track 3 (2048-byte rounding per file).

usage: disc_budget.py DISC_DIR [--boot 1ST_READ.BIN] [--replace REL=PATH]... [--overlay REL=DIR]... [--cap BYTES]
Categories: AFS (ONEPS2.AFS), PSDATA, cold code (COLD.BIN), music, stage music, voice/SFX mono, movie video (PS2_MOV/*.M1V),
movie audio (the other PS2_MOV files: <NAME>.AST since the AICA workstream, <NAME>.ADX before), boot (1ST_READ.BIN),
other. Audio is classed by content, not extension: AST1 streams (src/aica/aica_ast.h; the AICA conversion keeps the
original .ADX/.AIX names on disc) are labelled "(AST1)", untouched CRI files "(ADX)" / "(AIX)". Music vs voice/SFX uses the
source channel count (AST1 orig_channels, ADX header byte 7).
--replace substitutes a file (e.g. ONEPS2.AFS=build-assets/stage/disc/ONEPS2_7Z.AFS) or a whole directory (e.g.
PS2_MOV=build-aica/disc/PS2_MOV: that tree's files replace the disc's subtree, names may differ) to price a proposed
conversion without touching the disc tree. --overlay REL=DIR adds DIR's files under REL; each replaces the disc file
of the same name, and a <NAME>.AST its <NAME>.ADX / .AIX source (PS2_MOV=build-aica/disc/PS2_MOV: the .M1V stay);
files whose names tools/make_gdi.py refuses (sidecar logs such as NAME.AST.csv) are left out and counted.
Prints MB (10^6) per category, dev total (no movies), final total, and the margin to --cap (default 700,000,000 bytes).
The exact compact image size (make_gdi's own layout) is assets/tools/dist_size.py.
"""
import os, struct, sys

SEC = 2048

def audio_fmt(path):
    """('AST1', source channels) | ('ADX', channels) | (None, 0) from the file's header."""
    b = open(path, 'rb').read(16)
    if b[:4] == b'AST1' and len(b) >= 12: return 'AST1', struct.unpack_from('<I', b, 8)[0]
    if len(b) >= 8 and b[0] == 0x80 and b[1] == 0x00: return 'ADX', b[7]   # CRI ADX / AIX layer header
    return None, 0

def cat(rel, path):
    u = rel.upper()
    if u == 'ONEPS2.AFS': return 'AFS (textures, models, stages, scripts; compressed)'
    if u == 'PSDATA.BIN': return 'PSDATA (PS2 data window)'
    if u == 'COLD.BIN': return 'cold game code (COLD.BIN, paged by COLD=1)'
    if u.startswith('PS2_MOV/'):
        if u.endswith('.M1V'): return 'movie video (MPEG-1)'
        f, _ = audio_fmt(path)
        return 'movie audio (AST1)' if f == 'AST1' else 'movie audio (ADX)' if f == 'ADX' else 'movie other'
    if u.endswith('.AIX'):
        f, _ = audio_fmt(path)
        return 'stage music (AST1)' if f == 'AST1' else 'stage music (AIX)'
    if u.endswith('.ADX'):
        f, ch = audio_fmt(path)
        role = 'music' if ch >= 2 else 'voice/SFX mono'
        return f'{role} (AST1)' if f == 'AST1' else f'{role} (ADX)' if f == 'ADX' else 'other'
    return 'other'

DCHARS = set(b'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_')   # tools/make_gdi.py check_name
def iso_name(n):
    base, _, ext = n.partition('.')
    return n == n.upper() and base and all(c in DCHARS for c in base.encode()) and all(c in DCHARS for c in ext.encode()) \
        and len(base) + len(ext) <= 30

def main(a):
    disc = a[0]
    rep = dict(x.split('=', 1) for x in [a[i + 1] for i, v in enumerate(a) if v == '--replace'])
    ovl = dict(x.split('=', 1) for x in [a[i + 1] for i, v in enumerate(a) if v == '--overlay'])
    cap = int(a[a.index('--cap') + 1]) if '--cap' in a else 700_000_000
    tot = {}
    dirs = {k.strip('/'): v for k, v in rep.items() if os.path.isdir(v)}   # directory replacement: the whole subtree
    def add(rel, src):
        n = (os.path.getsize(src) + SEC - 1) // SEC * SEC
        c = cat(rel, src); tot[c] = tot.get(c, 0) + n
    over = {}   # overlay: rel -> file; it replaces the disc file of the same name, and an .AST its .ADX/.AIX source
    skipped = []   # names tools/make_gdi.py refuses (e.g. NAME.AST.csv sidecar logs): never on the disc
    for k, v in ovl.items():
        for dp, _, fs in os.walk(v):
            for f in fs:
                p = os.path.join(dp, f); rel = k.strip('/') + '/' + os.path.relpath(p, v).replace(os.sep, '/')
                if iso_name(f): over[rel] = p
                else: skipped.append(rel)
    stems = {os.path.splitext(r)[0].upper() for r in over if r.upper().endswith('.AST')}
    for dp, _, fs in os.walk(disc):
        for f in fs:
            p = os.path.join(dp, f); rel = os.path.relpath(p, disc).replace(os.sep, '/')
            if any(rel.startswith(k + '/') for k in dirs) or rel in over or (os.path.splitext(rel)[1].upper() in ('.ADX', '.AIX')
                                                                                  and os.path.splitext(rel)[0].upper() in stems): continue
            add(rel, rep.get(rel, p))
    for rel, p in over.items(): add(rel, p)
    for k, v in dirs.items():   # e.g. PS2_MOV=build-aica/disc/PS2_MOV (.AST files in place of .ADX)
        for dp, _, fs in os.walk(v):
            for f in fs: p = os.path.join(dp, f); add(k + '/' + os.path.relpath(p, v).replace(os.sep, '/'), p)
    if '--boot' in a:
        b = a[a.index('--boot') + 1]; tot['boot 1ST_READ.BIN'] = (os.path.getsize(b) + SEC - 1) // SEC * SEC
    if skipped: print(f'(overlay: {len(skipped)} files with names make_gdi refuses left out, e.g. {skipped[0]})')
    meta = 64 * SEC + 300 * SEC + 2352 * 302             # track03 system area + ISO metadata (b10: 0.12 MB), track01, track02
    for k in sorted(tot, key=lambda k: -tot[k]): print(f'{tot[k] / 1e6:9.1f} MB  {k}')
    dev = sum(v for k, v in tot.items() if not k.startswith('movie')) + meta
    fin = sum(tot.values()) + meta
    print(f'{dev / 1e6:9.1f} MB  dev image data (no movies, incl. ~1.4 MB metadata + tracks 1-2; exact: dist_size.py)')
    print(f'{fin / 1e6:9.1f} MB  final image data (with movies); cap {cap / 1e6:.0f} MB -> margin {(cap - fin) / 1e6:+.1f} MB')

if __name__ == '__main__':
    main(sys.argv[1:])
