#!/usr/bin/env python3
"""Converted-asset sanity check (tools/gates.sh tier 0, before any emulator run; seconds, host only).

usage: check_assets.py [ASSETS_DIR]   (default assets/ of this checkout)
Catches a build whose AFS converters silently did nothing (2026-12-13 Deck: Python 3.14 forkserver pool workers lost
the --plugin converters: 0 of 173,036 leaves converted, PS2-format textures, empty SEBANK.BIN, AFS 204.6 MB instead of
116.5 MB, yet validate_gdi and the boot pads passed):
  converted/afs_coverage.csv  every leaf class with a converter converted > 0 leaves; the classes that must be
                              converted (.svr .nep .dat .fco) have a converter, .svr and .nep all of their leaves;
                              conversion shrinks the data (bytes_out < 90 % of bytes_in over all classes)
  converted/disc/SEBANK.BIN   'DCSP' v1 pack with >= 1 bank, every bank non-empty and inside the file
Exit 0 = sane, 1 = broken (one ASSETS FAIL line per problem), 2 = files missing."""
import csv, os, struct, sys

REQUIRED = ('.svr', '.nep', '.dat', '.fco')   # classes the build converts (textures, SE banks, UI layouts)
FULL = ('.svr', '.nep')                       # every leaf of these is converted


def main(argv):
    a = argv[0] if argv else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'assets')
    cov, seb = os.path.join(a, 'converted', 'afs_coverage.csv'), os.path.join(a, 'converted', 'disc', 'SEBANK.BIN')
    for p in (cov, seb):
        if not os.path.exists(p): print('ASSETS FAIL: missing %s' % p); return 2
    bad = []
    rows = {r['leaf_ext']: r for r in csv.DictReader(open(cov))}
    for ext, r in sorted(rows.items()):
        if r['converter'] and int(r['converted']) == 0:
            bad.append('%s: converter %s converted 0 of %s leaves' % (ext, r['converter'], r['leaves']))
    for ext in REQUIRED:
        r = rows.get(ext)
        if r is None: bad.append('%s: no row in afs_coverage.csv' % ext); continue
        if not r['converter']:
            bad.append('%s: no converter ran (%s of %s leaves converted)' % (ext, r['converted'], r['leaves']))
        elif int(r['converted']) == 0: pass                       # reported above
        elif ext in FULL and int(r['converted']) != int(r['leaves']):
            bad.append('%s: only %s of %s leaves converted' % (ext, r['converted'], r['leaves']))
    bi = sum(int(r['bytes_in']) for r in rows.values()); bo = sum(int(r['bytes_out']) for r in rows.values())
    if not bi or bo >= 0.9 * bi: bad.append('conversion does not shrink the AFS data: %d -> %d bytes' % (bi, bo))
    d = open(seb, 'rb').read()
    n = 0
    if len(d) < 16 or d[:4] != b'DCSP' or struct.unpack_from('<I', d, 4)[0] != 1:
        bad.append('SEBANK.BIN: %d bytes, no DCSP v1 header' % len(d))
    else:
        n, hb = struct.unpack_from('<II', d, 8)
        if n == 0 or hb != 16 + 32 * n or len(d) < hb: bad.append('SEBANK.BIN: %d banks, header %d bytes, file %d' % (n, hb, len(d)))
        else:
            for i in range(n):
                off, ln = struct.unpack_from('<II', d, 16 + 32 * i + 16)
                if ln == 0 or off < hb or off + ln > len(d):
                    bad.append('SEBANK.BIN bank %d: off %d len %d (file %d)' % (i, off, ln, len(d))); break
    for b in bad: print('ASSETS FAIL: ' + b)
    conv = sum(int(r['converted']) for r in rows.values()); leaves = sum(int(r['leaves']) for r in rows.values())
    print('assets: %s - %d of %d AFS leaves converted, %d -> %d bytes, SEBANK.BIN %d banks %d bytes' % (
        'BROKEN' if bad else 'ok', conv, leaves, bi, bo, n, len(d)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
