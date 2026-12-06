#!/usr/bin/env python3
"""Pack files into a CRI AFS archive, preserving file ids (index = id).

usage: afs_pack.py OUT.AFS SRC_DIR [--count N] [--only i,j,...] [--deflate]
--deflate stores entries as DCZ1 raw-deflate streams when smaller (see build_dc_afs.py).
SRC_DIR holds files named NNNN_<anything> (as afs_extract.py writes raw/). Missing ids (or ids excluded by
--only) become zero-length entries so every original id keeps its index. Data is 2048-byte aligned; the
trailing name-table pointer is written as (0,0) like an archive without names.
"""
import os, struct, sys, zlib

def main(a):
    out, src = a[0], a[1]
    files = {}
    for n in os.listdir(src):
        if len(n) > 5 and n[:4].isdigit() and n[4] == '_': files[int(n[:4])] = os.path.join(src, n)
    count = int(a[a.index('--count') + 1]) if '--count' in a else (max(files) + 1)
    only = set(int(x) for x in a[a.index('--only') + 1].split(',')) if '--only' in a else None
    hdr = 8 + 8 * (count + 1)
    pos = (hdr + 2047) & ~2047
    ents = []
    with open(out, 'wb') as f:
        f.write(b'\0' * pos)
        for i in range(count):
            p = files.get(i)
            if p is None or (only is not None and i not in only):
                ents.append((pos, 0)); continue
            d = open(p, 'rb').read()
            if '--deflate' in a:
                c = zlib.compressobj(9, zlib.DEFLATED, -15); z = c.compress(d) + c.flush()
                if 16 + len(z) < len(d): d = b'DCZ1' + struct.pack('<III', len(d), len(z), 0) + z
            f.write(d); f.write(b'\0' * (-len(d) % 2048))
            ents.append((pos, len(d))); pos += len(d) + (-len(d) % 2048)
        f.seek(0)
        f.write(b'AFS\0' + struct.pack('<I', count))
        for o, s in ents: f.write(struct.pack('<II', o, s))
        f.write(struct.pack('<II', 0, 0))
    print('%s: %d ids, %d stored, %.1f MB' % (out, count, sum(1 for e in ents if e[1]), pos / 1e6))

if __name__ == '__main__':
    main(sys.argv[1:])
