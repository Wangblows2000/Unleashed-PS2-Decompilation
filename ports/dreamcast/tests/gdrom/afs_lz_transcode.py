#!/usr/bin/env python3
"""Transcode a deflate DC ONEPS2.AFS (DCZ1/DCZ2/raw) into the LZ form build_dc_afs.py b190 writes (DCZ3/DCZ4/raw):
same ids, same segment rows (out_off, raw_len), every stream re-encoded with dczcodec.lz_compress (the packer's
encoder, verified by the runtime decoder), the packer's raw-vs-compressed rule per entry.
usage: afs_lz_transcode.py PORT_ROOT REF.AFS OUT.AFS [jobs] [--stats CSV]   (input for make -f tests/gdrom/Makefile hostab;
~8 min with 3 jobs on the laptop: the encoder is ~0.4 MB/s per job)"""
import multiprocessing, os, struct, sys, zlib, collections
PORT = sys.argv[1]
sys.path.insert(0, os.path.join(PORT, 'assets', 'tools'))   # dczcodec of the tree under test
from dczcodec import lz_compress
CHUNK = 65536
SKIP = 0xFFFFFFFF
ref_path, out_path = sys.argv[2], sys.argv[3]
jobs = int(sys.argv[4]) if len(sys.argv) > 4 else 2
stats_csv = sys.argv[sys.argv.index('--stats') + 1] if '--stats' in sys.argv else None
u32 = lambda b, o: struct.unpack_from('<I', b, o)[0]

REF = None
def rd(off, n):
    REF.seek(off); return REF.read(n)

def job_stream(a):            # (src, zl, rl) -> (src, LZ stream of the same raw bytes)
    src, zl, rl = a
    raw = zlib.decompress(rd(src, zl), -15)
    assert len(raw) == rl, (src, len(raw), rl)
    return src, lz_compress(raw)

def job_dcz1(off):
    h = rd(off, 16); raw_len, zs = u32(h, 4), u32(h, 8)
    raw = zlib.decompress(rd(off + 16, zs), -15)
    assert len(raw) == raw_len
    return off, lz_compress(raw), len(raw)

def job_raw(a):               # raw extent: LZ pieces at k * CHUNK (packer: chunked())
    off, size = a
    buf = rd(off, size)
    if size <= CHUNK: return off, [lz_compress(buf)], size
    return off, [lz_compress(buf[x:x + CHUNK]) for x in range(0, size, CHUNK)], size

def init():
    global REF
    REF = open(ref_path, 'rb')

def main():
    init()
    hdr0 = rd(0, 8); n = u32(hdr0, 4)
    tab = [struct.unpack_from('<II', rd(8 + 8 * i, 8)) for i in range(n)]
    ext = sorted({(o, s) for o, s in tab if s})
    first = ext[0][0]
    head = bytearray(rd(0, first))
    kinds, rows_of = {}, {}
    streams = {}                                   # old src -> (zl, rl)
    for off, size in ext:
        t = rd(off, 4)
        if t == b'DCZ1': kinds[off] = 'z1'
        elif t == b'DCZ2':
            h = rd(off, 16); ns, hb = u32(h, 8), u32(h, 12); assert hb == 16 + 16 * ns
            tb = rd(off + 16, 16 * ns)
            rows = [struct.unpack_from('<IIII', tb, 16 * k) for k in range(ns)]
            rows_of[off] = (u32(h, 4), rows); kinds[off] = 'z2'
            for oo, rl, src, zl in rows:
                if src == SKIP: assert zl == 0; continue
                if src in streams: assert streams[src] == (zl, rl), (off, src)
                streams[src] = (zl, rl)
        else: kinds[off] = 'raw'
    # stream -> containing extent
    eoffs = [o for o, _ in ext]; import bisect
    owner = {}
    for src in streams:
        k = bisect.bisect_right(eoffs, src) - 1
        o, s = ext[k]; assert o <= src and src + streams[src][0] <= o + s, src
        owner[src] = o
    foreign = collections.Counter()                # extents whose streams other extents reference
    for off, (raw, rows) in rows_of.items():
        for oo, rl, src, zl in rows:
            if src != SKIP and owner[src] != off: foreign[owner[src]] += 1
    print('extents %d: %s; %d streams' % (len(ext), dict(collections.Counter(kinds.values())), len(streams)), flush=True)
    with multiprocessing.get_context('fork').Pool(jobs, initializer=init) as p:
        lzs = {}
        for i, (src, z) in enumerate(p.imap_unordered(job_stream, [(s, zl, rl) for s, (zl, rl) in sorted(streams.items())], chunksize=16)):
            lzs[src] = z
            if i % 2000 == 0: print('  streams %d/%d' % (i, len(streams)), flush=True)
        z1 = {o: (z, rl) for o, z, rl in p.imap_unordered(job_dcz1, [o for o, _ in ext if kinds[o] == 'z1'], chunksize=8)}
        rw = {o: (zs, s) for o, zs, s in p.imap_unordered(job_raw, [(o, s) for o, s in ext if kinds[o] == 'raw'], chunksize=4)}
    # pass 1: new form + size of every extent, new src of every stream
    pos = first; newpos, form = {}, {}
    newsrc = {}
    cnt = collections.Counter(); byk = collections.Counter(); oldk = collections.Counter()
    sz = dict(ext)
    for off, size in ext:
        k = kinds[off]; oldk[k] += size
        if k == 'z1':
            z, rl = z1[off]
            if 16 + len(z) < rl: form[off] = ('z3', z, rl); ln = 16 + len(z)
            else: form[off] = ('rawd', None, rl); ln = rl       # LZ not smaller: raw (decoded bytes)
        elif k == 'raw':
            zs, s = rw[off]
            if s <= CHUNK:
                if 16 + len(zs[0]) < s: form[off] = ('z3', zs[0], s); ln = 16 + len(zs[0])
                else: form[off] = ('raw', None, s); ln = s
            else:
                tot = 16 + 16 * len(zs) + sum(map(len, zs))
                if tot < s: form[off] = ('z4i', zs, s); ln = tot
                else: form[off] = ('raw', None, s); ln = s
        else:
            raw, rows = rows_of[off]
            own = sorted(src for src in streams if owner[src] == off)
            hb = 16 + 16 * len(rows)
            c = off + hb
            for src in own: assert src == c, (off, src, c); c += streams[src][0]
            assert c <= off + size and off + size - c < 4, (off, c, size)
            pure = (not foreign[off] and all(r[2] != SKIP and owner[r[2]] == off for r in rows)
                    and sorted((r[0], r[1]) for r in rows) == [(x, min(CHUNK, raw - x)) for x in range(0, raw, CHUNK)]
                    and len(own) == len(rows))
            tot = hb + sum(len(lzs[s]) for s in own)
            if pure and tot >= raw: form[off] = ('rawd2', None, raw); ln = raw
            else:
                cur = pos + hb
                for s in own: newsrc[s] = cur; cur += len(lzs[s])
                form[off] = ('z4', own, raw); ln = tot
        newpos[off] = (pos, ln); cnt[form[off][0]] += 1; byk[form[off][0]] += ln
        pos += ln + (-ln % 2048)
    total = pos
    print('forms', dict(cnt), {k: round(v / 2**20, 1) for k, v in byk.items()}, flush=True)
    # pass 2: write
    init()
    with open(out_path + '.tmp', 'wb') as f:
        for i, (o, s) in enumerate(tab):
            if s: struct.pack_into('<II', head, 8 + 8 * i, *newpos[o])
        f.write(head)
        for off, size in ext:
            p0, ln = newpos[off]; assert f.tell() == p0, (f.tell(), p0)
            k, a, raw = form[off]
            if k == 'z3': d = b'DCZ3' + struct.pack('<III', raw, len(a), 0) + a
            elif k == 'raw': d = rd(off, size)
            elif k == 'rawd':
                h = rd(off, 16); d = zlib.decompress(rd(off + 16, u32(h, 8)), -15)
            elif k == 'rawd2':
                rr, rows = rows_of[off]; b = bytearray(rr)
                for oo, rl, src, zl in rows: b[oo:oo + rl] = zlib.decompress(rd(src, zl), -15)
                d = bytes(b)
            elif k == 'z4i':
                zs = a; hb = 16 + 16 * len(zs); cur = p0 + hb; rows = []
                for j, z in enumerate(zs): rows.append((j * CHUNK, min(CHUNK, raw - j * CHUNK), cur, len(z))); cur += len(z)
                d = b'DCZ4' + struct.pack('<III', raw, len(zs), hb) + b''.join(struct.pack('<IIII', *r) for r in rows) + b''.join(zs)
            else:
                rr, rows = rows_of[off]
                nr = [(oo, rl, SKIP if src == SKIP else newsrc[src], 0 if src == SKIP else len(lzs[src])) for oo, rl, src, zl in rows]
                nr.sort(key=lambda r: (r[2], r[0]))
                d = b'DCZ4' + struct.pack('<III', raw, len(rows), 16 + 16 * len(rows)) + b''.join(struct.pack('<IIII', *r) for r in nr) + b''.join(lzs[s] for s in a)
            assert len(d) == ln, (off, k, len(d), ln)
            f.write(d); f.write(b'\0' * (-len(d) % 2048))
    os.replace(out_path + '.tmp', out_path)
    print('%s: %d ids, %d extents, %.1f MiB (ref %.1f MiB); old forms %s' % (out_path, n, len(ext), total / 2**20,
          os.path.getsize(ref_path) / 2**20, {k: round(v / 2**20, 1) for k, v in oldk.items()}))
    if stats_csv:
        with open(stats_csv, 'w') as g:
            g.write('off,old_kind,old_bytes,new_kind,new_bytes\n')
            for off, size in ext: g.write('%d,%s,%d,%s,%d\n' % (off, kinds[off], size, form[off][0], newpos[off][1]))

if __name__ == '__main__':
    main()
