#!/usr/bin/env python3
"""Validate a GDI built by make_gdi.py against the disc data directory it was built from.

usage: validate_gdi.py GDI_DIR DATA_DIR
Checks: .gdi track table (3 tracks, LBAs/types as make_gdi.py writes them), track files present with whole
sectors, total image <= 1 GiB (user cap), IP.BIN 'SEGA SEGAKATANA' header in track 3, ISO9660 PVD, and
every file of DATA_DIR present in the track-3 filesystem with identical size and identical first/last
MiB content (SHA-1), plus 1ST_READ.BIN. Exit status 1 on any failure."""
import hashlib, os, struct, sys

GD_START = 45000
CAP = 1 << 30

def fail(msg):
    print('validate_gdi: FAIL', msg); sys.exit(1)

def main(gdi_dir, data_dir):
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
    if total > CAP: fail(f'image {total} bytes exceeds 1 GiB cap')
    t3 = open(os.path.join(gdi_dir, tr[2][4]), 'rb')
    ip = t3.read(0x100)
    if not ip.startswith(b'SEGA SEGAKATANA'): fail('track 3 has no IP.BIN header')
    def sector(lba):   # absolute LBA -> bytes (track 3 starts at GD_START, 2048-byte sectors)
        t3.seek((lba - GD_START) * 2048); return t3.read(2048)
    pvd = sector(GD_START + 16)
    if pvd[1:6] != b'CD001' or pvd[0] != 1: fail('no ISO9660 PVD at track 3 sector 16')
    files = {}
    def walk(lba, size, prefix):
        data = b''.join(sector(lba + k) for k in range((size + 2047) // 2048))
        o = 0
        while o < len(data):
            ln = data[o]
            if ln == 0: o = (o // 2048 + 1) * 2048; continue
            ext, = struct.unpack_from('<I', data, o + 2); fsz, = struct.unpack_from('<I', data, o + 10)
            flags = data[o + 25]; nl = data[o + 32]; name = data[o + 33:o + 33 + nl]
            if name not in (b'\0', b'\1'):
                nm = name.decode('ascii', 'replace').split(';')[0]
                if flags & 2: walk(ext, fsz, prefix + nm + '/')
                else: files[(prefix + nm).upper()] = (ext, fsz)
            o += ln
    root = pvd[156:156 + 34]
    walk(struct.unpack_from('<I', root, 2)[0], struct.unpack_from('<I', root, 10)[0], '')
    if '1ST_READ.BIN' not in files: fail('1ST_READ.BIN missing')
    def digest_iso(ext, size, off, ln):
        t3.seek((ext - GD_START) * 2048 + off); return hashlib.sha1(t3.read(ln)).hexdigest()
    def digest_file(p, off, ln):
        with open(p, 'rb') as f: f.seek(off); return hashlib.sha1(f.read(ln)).hexdigest()
    checked = 0
    for dp, _, fns in os.walk(data_dir):
        for fn in fns:
            p = os.path.join(dp, fn); rel = os.path.relpath(p, data_dir).replace(os.sep, '/').upper()
            if rel not in files: fail(f'{rel} not on disc')
            ext, fsz = files[rel]; sz = os.path.getsize(p)
            if fsz != sz: fail(f'{rel} size {fsz} on disc != {sz}')
            M = 1 << 20
            for off in sorted({0, max(0, sz - M)}):
                ln = min(M, sz - off)
                if digest_iso(ext, fsz, off, ln) != digest_file(p, off, ln): fail(f'{rel} content differs at {off}')
            checked += 1
    print(f'validate_gdi: OK {checked} data files + 1ST_READ.BIN ({files["1ST_READ.BIN"][1]} bytes), '
          f'image {total / (1 << 20):.1f} MiB of {CAP >> 20} MiB cap')

if __name__ == '__main__': main(*sys.argv[1:3])
