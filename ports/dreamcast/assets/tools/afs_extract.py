#!/usr/bin/env python3
"""Deterministic extractor for ONEPS2.AFS (CRI AFS) and nested Sonic Team "one." containers.

AFS layout (validated against ONEPS2.AFS): "AFS\\0", u32 count, count*(u32 off,u32 size),
then (u32 off,u32 size) of a 48-byte/entry name table (all-zero on this disc).
"one." layout: "one.", u32 count, count*64-byte entries {char name[56]; u32 off; u32 size},
offsets relative to the container start. Containers nest.

Usage: afs_extract.py ONEPS2.AFS OUTDIR
Writes OUTDIR/raw/NNNN_<name>         untouched AFS entries
       OUTDIR/unpacked/NNNN_<name>/...  recursive one. contents (originals kept in raw/)
       OUTDIR/afs_entries.csv, OUTDIR/one_tree.csv
"""
import csv, io, os, struct, sys

def put(path, data):
    """write a file whole or not at all, and only when it differs: several build trees share the extracted folder, and one
    may read it while another extracts again"""
    try:
        if os.path.getsize(path) == len(data):
            with open(path, 'rb') as f:
                if f.read() == data: return
    except OSError: pass
    tmp = '%s.%d.tmp' % (path, os.getpid())
    with open(tmp, 'wb') as f: f.write(data)
    os.replace(tmp, path)

def put_csv(path, head, rows):
    g = io.StringIO(newline=''); w = csv.writer(g); w.writerow(head); w.writerows(rows)
    put(path, g.getvalue().encode())

def u32(b, o): return struct.unpack_from('<I', b, o)[0]

def parse_one(buf):
    if buf[:4] != b'one.' or len(buf) < 8: return None
    n = u32(buf, 4)
    if n == 0 or 8 + n * 64 > len(buf): return None
    ents = []
    for i in range(n):
        e = 8 + i * 64
        name = buf[e:e + 56].split(b'\0')[0].decode('ascii', 'replace')
        off, size = u32(buf, e + 56), u32(buf, e + 60)
        if not name or off + size > len(buf): return None
        ents.append((name, off, size))
    return ents

def safe(name): return name.replace('/', '_').replace('\\', '_').replace('..', '_')

def sig(b):
    m = b[:4]
    return m.decode('ascii', 'replace') if all(32 <= c < 127 for c in m) else m.hex()

def walk(buf, path, outdir, rows, depth, afs_idx):
    ents = parse_one(buf)
    if ents is None: return
    os.makedirs(outdir, exist_ok=True)
    for name, off, size in ents:
        sub = buf[off:off + size]
        child = os.path.join(path, name)
        isone = parse_one(sub) is not None
        rows.append([afs_idx, child, depth, off, size, sig(sub), int(isone)])
        if isone:
            walk(sub, child, os.path.join(outdir, safe(name) + '.d'), rows, depth + 1, afs_idx)
        else:
            put(os.path.join(outdir, safe(name)), sub)

def main(afs, out):
    f = open(afs, 'rb')
    hdr = f.read(8)
    assert hdr[:4] == b'AFS\0', 'not an AFS archive'
    n = u32(hdr, 4)
    tab = f.read(8 * (n + 1))
    ents = [struct.unpack_from('<II', tab, i * 8) for i in range(n + 1)]
    fsize = os.path.getsize(afs)
    os.makedirs(os.path.join(out, 'raw'), exist_ok=True)
    arows, orows = [], []
    for i in range(n):
        off, size = ents[i]
        assert off + size <= fsize, f'entry {i} out of range'
        f.seek(off); buf = f.read(size)
        assert len(buf) == size
        ents1 = parse_one(buf)
        name = ents1[0][0] if ents1 and len(ents1) >= 1 else f'entry{i}'
        # AFS has no names; label by first contained file of the root container.
        fname = f'{i:04d}_{safe(name)}'
        put(os.path.join(out, 'raw', fname), buf)
        arows.append([i, off, size, sig(buf), fname, len(ents1) if ents1 else 0])
        if ents1:
            walk(buf, fname, os.path.join(out, 'unpacked', fname), orows, 0, i)
    put_csv(os.path.join(out, 'afs_entries.csv'), ['afs_index', 'offset', 'size', 'signature', 'raw_file', 'one_entries'], arows)
    put_csv(os.path.join(out, 'one_tree.csv'), ['afs_index', 'path', 'depth', 'offset', 'size', 'signature', 'is_container'], orows)
    print(f'AFS entries {n}, nested files {len(orows)}, total entry bytes {sum(e[1] for e in ents[:n])}')

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
