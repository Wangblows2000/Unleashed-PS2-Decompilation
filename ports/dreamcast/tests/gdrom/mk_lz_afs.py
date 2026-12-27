#!/usr/bin/env python3
"""Synthetic ONEPS2.AFS for tests/gdrom/host_lzafs.c: every stored form build_dc_afs.py writes with the LZ codec
('DCZ3', 'DCZ4' inline, 'DCZ4' with a shared unit owned by the entry / owned by another entry, SKIP segment, raw),
built with build_dc_afs's own functions, plus ref_<id>.bin (the logical bytes). No game data.
usage: mk_lz_afs.py OUT_DIR"""
import io, os, random, struct, sys
P = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(P, 'assets', 'tools'))
import build_dc_afs as B
from dczcodec import lz_decompress
out = sys.argv[1]; os.makedirs(out, exist_ok=True)
rnd = random.Random(1234)
def data(n, kind):
    if kind == 0: return bytes(rnd.randrange(256) for _ in range(n))                     # incompressible
    if kind == 1:                                                                         # words: short matches
        w = [bytes(rnd.randrange(97, 123) for _ in range(rnd.randrange(2, 9))) for _ in range(200)]
        b = bytearray()
        while len(b) < n: b += rnd.choice(w)
        return bytes(b[:n])
    if kind == 2: return (bytes(rnd.randrange(4) for _ in range(997)) * (n // 997 + 1))[:n]   # long matches, offset 997
    b = bytearray()                                                                       # runs (offset 1) + noise
    while len(b) < n: b += bytes([rnd.randrange(256)]) * rnd.randrange(1, 600) + bytes(rnd.randrange(256) for _ in range(rnd.randrange(0, 40)))
    return bytes(b[:n])
unit = data(90000, 1)                                  # shared unit: two streams (64 KiB + rest), cut at unit offsets
e4 = data(70000, 3) + unit + data(10000, 2) + bytes(10000) + data(20001, 1)   # skip range = the zeros
e5 = data(1000, 1) + unit + data(66000, 3)
ents = [data(5000, 1), data(65536, 3), data(300000, 2) + data(40000, 1), data(40000, 0), e4, e5, data(17, 3), data(131072, 1)]
n = len(ents); pos = B.data_start(n)
table, body, where = [], bytearray(), {}
def put(d):
    table.append((pos + len(body), len(d))); body.extend(d + b'\0' * (-len(d) % 2048))
for i, buf in enumerate(ents):
    open(os.path.join(out, 'ref_%d.bin' % i), 'wb').write(buf)
    if i not in (4, 5):
        d = B.chunked(buf, None)
        put(d if isinstance(d, bytes) else B.dcz2_inline(pos + len(body), len(buf), d)); continue
    uo = 70000 if i == 4 else 1000
    segs = B.segments(buf, [(uo, len(unit))], {uo} if i == 4 else set(), [(170000, 10000)] if i == 4 else [], None)
    hb = 16 + 16 * len(segs); cur = pos + len(body) + hb; rows, streams = [], []
    for oo, ln, z in segs:
        if isinstance(z, bytes): rows.append((oo, ln, cur, len(z))); streams.append(z); cur += len(z)
    for oo, ln, z in segs:
        if isinstance(z, tuple) and z[1] is not None: where[oo - z[0]] = (cur, len(z[1])); streams.append(z[1]); cur += len(z[1])
    for oo, ln, z in segs:
        if isinstance(z, str): rows.append((oo, ln, B.SKIP_SRC, 0))
        elif isinstance(z, tuple): rows.append((oo, ln) + where[oo - z[0]])
    rows.sort(key=lambda r: (r[2], r[0]))
    assert sum(r[1] for r in rows) == len(buf)
    put(B.TAG2 + struct.pack('<III', len(buf), len(segs), hb) + b''.join(struct.pack('<IIII', *r) for r in rows) + b''.join(streams))
f = io.BytesIO(); B.write_table(f, table, {t: len(e) for t, e in zip(table, ents)})
img = bytearray(f.getvalue()); assert len(img) <= pos
img += b'\0' * (pos - len(img)) + body
tags = [bytes(img[o:o + 4]) for o, _ in table]
assert tags[0] == tags[1] == b'DCZ3' and tags[2] == tags[4] == tags[5] == tags[7] == b'DCZ4' and tags[3][:3] != b'DCZ', tags
assert lz_decompress(bytes(img[table[0][0] + 16:table[0][0] + table[0][1]]), 5000) == ents[0]
open(os.path.join(out, 'ONEPS2.AFS'), 'wb').write(img)
open(os.path.join(out, 'PLAIN.AFS'), 'wb').write(img.replace(b'USZ1', b'\0' * 4, 1))   # an archive from before the size list
print('mk_lz_afs: %d entries, %d bytes, tags %s' % (n, len(img), b' '.join(t if t[:3] == b'DCZ' else b'raw' for t in tags).decode()))
