#!/usr/bin/env python3
"""Validate a GDI built by make_gdi.py against the disc data directory it was built from.

usage: validate_gdi.py GDI_DIR DATA_DIR [--exclude REL]... [--overlay DIR]... [--full] [--cap BYTES]
Checks: .gdi track table (3 tracks, LBAs/types as make_gdi.py writes them), track files present with whole
sectors, total image <= cap (default 1 GiB dev cap; distributable: --cap 700000000), IP.BIN 'SEGA SEGAKATANA'
header and the track-3 start FAD in its track table, ISO9660 PVD + terminator, every directory record inside the
track and the volume, no two file extents overlapping, every file of DATA_DIR (minus --exclude subtrees) present
in the track-3 file system with identical size and identical content: first and last 64 KiB by default (wrong extent, truncated or
partial copy), whole files with --full. --overlay DIR (repeatable): the trees make_gdi.py --overlay merged; their files
are expected on the disc as well (and count as known files). 1ST_READ.BIN is compared in full against GDI_DIR/1ST_READ.BIN when make_gdi.py left it there.
Reports the used extent (data actually on the disc) separately from the nominal track size ('end' layout pads
track 3 to the whole high-density area). Exit status 1 on any failure."""
import hashlib, os, struct, sys

GD_START = 45000
SEC = 2048

def fail(msg):
    print('validate_gdi: FAIL', msg); sys.exit(1)

def main(a):
    gdi_dir, data_dir = a[0], a[1]
    excludes = {a[i + 1].strip('/').upper() for i, x in enumerate(a) if x == '--exclude'}
    full = '--full' in a
    cap = int(a[a.index('--cap') + 1]) if '--cap' in a else 1 << 30
    lines = open(os.path.join(gdi_dir, 'disc.gdi')).read().split('\n')
    n = int(lines[0])
    if n != 3: fail(f'{n} tracks, expected 3')
    tr = [l.split() for l in lines[1:1 + n]]
    total = 0
    for t in tr:
        num, lba, typ, ssz, fn = int(t[0]), int(t[1]), int(t[2]), int(t[3]), t[4]
        p = os.path.join(gdi_dir, fn)
        if not os.path.exists(p): fail(f'missing track file {fn}')
        sz = os.path.getsize(p); total += sz
        if sz % ssz: fail(f'{fn} size {sz} not a multiple of {ssz}')
    if int(tr[2][1]) != GD_START: fail(f'track 3 LBA {tr[2][1]} != {GD_START}')
    if total > cap: fail(f'image {total} bytes exceeds cap {cap}')
    t3p = os.path.join(gdi_dir, tr[2][4]); t3len = os.path.getsize(t3p) // SEC
    t3 = open(t3p, 'rb')
    ip = t3.read(0x200)
    if not ip.startswith(b'SEGA SEGAKATANA'): fail('track 3 has no IP.BIN header')
    if ip[0x104:0x108] != struct.pack('<I', GD_START + 150)[:3] + b'\x41': fail('IP.BIN track table does not start track 3')
    def sector(lba):   # absolute LBA -> bytes (track 3 starts at GD_START, 2048-byte sectors)
        if not GD_START <= lba < GD_START + t3len: fail(f'LBA {lba} outside track 3')
        t3.seek((lba - GD_START) * SEC); return t3.read(SEC)
    pvd = sector(GD_START + 16)
    if pvd[1:6] != b'CD001' or pvd[0] != 1: fail('no ISO9660 PVD at track 3 sector 16')
    vol = struct.unpack_from('<I', pvd, 80)[0]
    if vol > t3len: fail(f'volume space {vol} sectors > track 3 file {t3len} sectors')
    if sector(GD_START + 17)[:6] != b'\xffCD001' and sector(GD_START + 18)[:6] != b'\xffCD001':
        fail('no volume descriptor set terminator')
    files, extents = {}, []
    def walk(lba, size, prefix):
        extents.append((lba, lba + (size + SEC - 1) // SEC, prefix or '/'))
        data = b''.join(sector(lba + k) for k in range((size + SEC - 1) // SEC))
        o = 0
        while o < len(data):
            ln = data[o]
            if ln == 0: o = (o // SEC + 1) * SEC; continue
            if o // SEC != (o + ln - 1) // SEC: fail(f'directory record crosses a sector in {prefix or "/"}')
            ext, = struct.unpack_from('<I', data, o + 2); fsz, = struct.unpack_from('<I', data, o + 10)
            flags = data[o + 25]; nl = data[o + 32]; name = data[o + 33:o + 33 + nl]
            if name not in (b'\0', b'\1'):
                nm = name.decode('ascii', 'replace').split(';')[0].rstrip('.')
                if flags & 2: walk(ext, fsz, prefix + nm + '/')
                else:
                    files[(prefix + nm).upper()] = (ext, fsz)
                    if fsz: extents.append((ext, ext + (fsz + SEC - 1) // SEC, prefix + nm))
            o += ln
    root = pvd[156:156 + 34]
    walk(struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0], '')
    extents.sort()
    for (a0, a1, an), (b0, b1, bn) in zip(extents, extents[1:]):
        if b0 < a1: fail(f'extents overlap: {an} [{a0},{a1}) and {bn} [{b0},{b1})')
    used = extents[0][0] - GD_START + sum(e1 - e0 for e0, e1, _ in extents)   # system area/descriptors/path tables + extents
    if extents[-1][1] > GD_START + vol: fail(f'{extents[-1][2]} ends past the volume space')
    if '1ST_READ.BIN' not in files: fail('1ST_READ.BIN missing')
    M = 1 << 20
    def same(p, ext, sz, spans):
        with open(p, 'rb') as f:
            for off, ln in spans:
                f.seek(off); t3.seek((ext - GD_START) * SEC + off)
                while ln > 0:
                    k = min(ln, 8 * M)
                    if hashlib.sha1(f.read(k)).digest() != hashlib.sha1(t3.read(k)).digest(): return off
                    off += k; ln -= k
        return None
    K = 64 << 10
    def spans(sz):   # default: first + last 64 KiB (catches wrong extents and truncated/partial copies; seek-bound on HDD)
        if full or sz <= 2 * K: return [(0, sz)]
        return [(0, K), (sz - K, K)]
    checked = nbytes = 0
    roots = [(data_dir, excludes)] + [(a[i + 1], set()) for i, x in enumerate(a) if x == '--overlay']   # make_gdi.py --overlay
    expect = set()
    for root, exc in roots:
      for dp, dn, fns in os.walk(root):
        rd = os.path.relpath(dp, root).replace(os.sep, '/')
        dn[:] = [d for d in dn if (d if rd == '.' else rd + '/' + d).upper() not in exc]
        for fn in fns:
            p = os.path.join(dp, fn); rel = os.path.relpath(p, root).replace(os.sep, '/').upper()
            if rel in exc: continue
            expect.add(rel)
            if rel not in files: fail(f'{rel} not on disc')
            ext, fsz = files[rel]; sz = os.path.getsize(p)
            if fsz != sz: fail(f'{rel} size {fsz} on disc != {sz}')
            bad = same(p, ext, sz, spans(sz))
            if bad is not None: fail(f'{rel} content differs at {bad}')
            checked += 1; nbytes += sz
    boot = os.path.join(gdi_dir, '1ST_READ.BIN')
    if os.path.exists(boot):
        ext, fsz = files['1ST_READ.BIN']
        if fsz != os.path.getsize(boot) or same(boot, ext, fsz, [(0, fsz)]) is not None: fail('1ST_READ.BIN differs from GDI_DIR/1ST_READ.BIN')
    extra = set(files) - {'1ST_READ.BIN'} - expect
    if extra: fail(f'{len(extra)} files on disc not in DATA_DIR, e.g. {sorted(extra)[0]}')
    print(f'validate_gdi: OK {checked} data files ({nbytes / 1e6:.1f} MB, {"full" if full else "sampled"} compare) + 1ST_READ.BIN '
          f'({files["1ST_READ.BIN"][1]} bytes); used {used} sectors = {used * SEC / 1e6:.1f} MB; '
          f'image files {total / (1 << 20):.1f} MiB of {cap / (1 << 20):.0f} MiB cap')

if __name__ == '__main__': main(sys.argv[1:])
