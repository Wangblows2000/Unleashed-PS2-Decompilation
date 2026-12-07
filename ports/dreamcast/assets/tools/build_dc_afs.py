#!/usr/bin/env python3
"""Build the Dreamcast ONEPS2.AFS: original ids, one. containers rebuilt with converted leaves.

usage: build_dc_afs.py ASSETS_DIR OUT.AFS
- Every kept AFS entry's one. container is rebuilt recursively with the same entry names and order.
  Leaves are copied unchanged: the ORIGINAL texture code parses the .svr files (sizes, GS upload packets) and
  dc_gs_pvr converts the GS uploads to PVR textures. DC_AFS_TEX=dt replaces *.svr leaves by
  converted/tex/<sha1(svr)>.dt (pvrtex .DT, VQ) - only valid once the SVR loader is hooked to bind .DT data;
  with the original parser it reads VQ bytes as SVR headers (wrong sizes -> heap overrun, 2026-12-07). Entry data is 32-byte aligned inside containers (DMA friendly).
- Language-variant ids (afs_langremap.csv targets: lang 1 = 2nd English set, 3 FR, 4 DE, 5 IT, 6 ES) are
  not stored: their table entries alias the English base entry, so func_000FE1E0 still returns a valid
  id and every console language loads English data.
- Each stored entry is raw-DEFLATE compressed (level 9) when that is smaller: 'DCZ1', u32 raw size,
  u32 compressed size, u32 0, then the stream. src/platform/cri_adxf_dc.c inflates transparently, so the
  game still sees the original container bytes and sizes.
"""
import csv, hashlib, os, struct, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

def u32(b, o): return struct.unpack_from('<I', b, o)[0]

def parse_one(buf):
    if buf[:4] != b'one.' or len(buf) < 8: return None
    n = u32(buf, 4)
    if n == 0 or 8 + n * 64 > len(buf): return None
    ents = []
    for i in range(n):
        e = 8 + i * 64
        raw = buf[e:e + 56]; off, size = u32(buf, e + 56), u32(buf, e + 60)
        if not raw.split(b'\0')[0] or off + size > len(buf): return None
        ents.append((raw, off, size))
    return ents

STATS = {'svr': 0, 'svr_in': 0, 'svr_out': 0, 'missing_dt': 0}

def rebuild(buf, texdir):
    ents = parse_one(buf)
    if ents is None: return buf
    out = []
    for raw, off, size in ents:
        sub = buf[off:off + size]
        name = raw.split(b'\0')[0].decode('ascii', 'replace')
        if parse_one(sub) is not None:
            sub = rebuild(sub, texdir)
        elif name.lower().endswith('.svr') and os.environ.get('DC_AFS_TEX', 'svr') == 'dt':
            dt = os.path.join(texdir, hashlib.sha1(sub).hexdigest() + '.dt')
            STATS['svr'] += 1; STATS['svr_in'] += len(sub)
            if not os.path.exists(dt):   # SVR not on disk in unpacked/ (duplicate names in one container)
                import convert_textures, tempfile
                with tempfile.NamedTemporaryFile(suffix='.svr', delete=False) as t: t.write(sub)
                convert_textures.conv((hashlib.sha1(sub).hexdigest(), t.name, dt)); os.unlink(t.name)
            if os.path.exists(dt): sub = open(dt, 'rb').read()
            else: STATS['missing_dt'] += 1
            STATS['svr_out'] += len(sub)
        out.append((raw, sub))
    hdr = 8 + 64 * len(out)
    pos = (hdr + 31) & ~31
    table, blob = bytearray(b'one.' + struct.pack('<I', len(out))), bytearray()
    for raw, sub in out:
        table += raw + struct.pack('<II', pos + len(blob), len(sub))
        blob += sub + b'\0' * (-len(sub) % 32)
    return bytes(table) + b'\0' * (pos - hdr) + bytes(blob)

def main(assets, out):
    ex = os.path.join(assets, 'extracted/oneps2')
    texdir = os.path.join(assets, 'converted/tex')
    entries = list(csv.DictReader(open(os.path.join(ex, 'afs_entries.csv'))))
    n = len(entries)
    alias = {int(r['to_index']): int(r['from_index']) for r in csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv')))}
    hdr = 8 + 8 * (n + 1); pos = (hdr + 2047) & ~2047
    table = [None] * n
    with open(out, 'wb') as f:
        f.write(b'\0' * pos)
        for r in entries:
            i = int(r['afs_index'])
            if i in alias: continue
            buf = rebuild(open(os.path.join(ex, 'raw', r['raw_file']), 'rb').read(), texdir)
            STATS['raw'] = STATS.get('raw', 0) + len(buf)
            c = zlib.compressobj(9, zlib.DEFLATED, -15); z = c.compress(buf) + c.flush()
            if 16 + len(z) < len(buf): buf = b'DCZ1' + struct.pack('<III', len(buf), len(z), 0) + z
            f.write(buf); f.write(b'\0' * (-len(buf) % 2048))
            table[i] = (pos, len(buf)); pos += len(buf) + (-len(buf) % 2048)
        for i, b in alias.items(): table[i] = table[b]
        assert all(t is not None for t in table)
        f.seek(0); f.write(b'AFS\0' + struct.pack('<I', n))
        for o, s in table: f.write(struct.pack('<II', o, s))
        f.write(struct.pack('<II', 0, 0))
    print(f'{out}: {n} ids, {n - len(alias)} stored, {len(alias)} aliased, {pos/1e6:.1f} MB (uncompressed {STATS.get("raw", 0)/1e6:.1f} MB); '
          f'svr {STATS["svr"]} {STATS["svr_in"]/1e6:.1f} MB -> {STATS["svr_out"]/1e6:.1f} MB, missing dt {STATS["missing_dt"]}')

if __name__ == '__main__':
    main(*sys.argv[1:3])
