#!/usr/bin/env python3
"""Exact size of the compact-layout GDI that `make dist` would write, without writing it (read only).

usage: dist_size.py DISC_DIR BOOT_BIN [--overlay REL=DIR]... [--cap BYTES]
Runs tools/make_gdi.py's own scan + ISO9660 layout (Iso.build, --layout compact) on DISC_DIR plus BOOT_BIN (an
objcopied 1ST_READ.BIN, e.g. build/gdi/1ST_READ.BIN copied out), then sums the three track files the way
tools/validate_gdi.py does (track01 low-density ISO + track02 302 audio sectors + track03 up to the end of
1ST_READ.BIN). --overlay as in disc_budget.py: DIR's files go under REL, a <NAME>.AST replaces <NAME>.ADX/.AIX of
the same stem, names make_gdi refuses (sidecar .csv logs) are skipped. Prints the image size and the margin to --cap
(default 700,000,000 bytes, the distributable target).
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', '..', 'tools')]
import make_gdi as mg
from disc_budget import iso_name

def main(a):
    disc, boot = a[0], a[1]
    cap = int(a[a.index('--cap') + 1]) if '--cap' in a else 700_000_000
    tree, files = mg.scan(disc, set())
    for k, v in [a[i + 1].split('=', 1) for i, x in enumerate(a) if x == '--overlay']:
        key = tuple(k.strip('/').split('/'))
        for dp, _, fs in os.walk(v):
            rel = os.path.relpath(dp, v); d = key + (() if rel == '.' else tuple(rel.split(os.sep)))
            for f in sorted(fs):
                if not iso_name(f): continue
                stem, ext = os.path.splitext(f)
                gone = [d + (stem + e,) for e in ('.ADX', '.AIX')] if ext.upper() == '.AST' else []
                for g in gone + [d + (f,)]:
                    if g in files: del files[g]; tree[d][1].remove(g[-1])
                for j in range(1, len(d) + 1):
                    if d[:j] not in tree: tree[d[:j]] = ([], []); tree[d[:j - 1]][0].append(d[j - 1])
                tree[d][1].append(f); files[d + (f,)] = os.path.join(dp, f)
    for t in tree.values(): t[0].sort(); t[1].sort()
    tree[()][1].append(mg.BOOT)
    order = sorted(files, key=lambda p: (p[-1] in mg.TAIL and len(p) == 1,
                                         mg.TAIL.index(p[-1]) if len(p) == 1 and p[-1] in mg.TAIL else 0, p))
    bsize = os.path.getsize(boot)
    iso = mg.Iso(mg.GD_START, '20261207')
    meta, ext, vol, data_end = iso.build(tree, [(p, os.path.getsize(files[p])) for p in order], 'UNLEASHED_DC',
                                         mg.iptoc(b'\0' * 32768), {(mg.BOOT,): (bsize, 'next')}, None)
    low = mg.Iso(0, '20261207')
    _, _, lvol, _ = low.build({(): ([], ['README.TXT'])}, [(('README.TXT',), 44)], 'UNLEASHED_DC')
    t1, t2, t3 = max(lvol, 300) * mg.SEC, 2352 * 302, vol * mg.SEC
    total = t1 + t2 + t3
    meta_b = (data_end * mg.SEC) - sum(mg.nsec(os.path.getsize(files[p])) * mg.SEC for p in order)
    print(f'{len(files)} files + 1ST_READ.BIN {bsize} bytes; file-system metadata and system area {meta_b / 1e6:.2f} MB')
    print(f'image {total} bytes ({total / 1e6:.1f} MB): track01 {t1}, track02 {t2}, track03 {t3}; '
          f'cap {cap} -> margin {cap - total:+d} bytes ({(cap - total) / 1e6:+.1f} MB)')
    return 0 if total <= cap else 1

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
