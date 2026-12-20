#!/usr/bin/env python3
"""Fill manifest.csv conversion_status / dc_destination from what the build pipeline actually produced.

usage: manifest_conversions.py ASSETS_DIR [--afs DISC_AFS] [--audio-csv CSV] [--movies-csv CSV] [--coverage CSV]
- afs rows: destination 'ONEPS2.AFS id N' with how it is stored, read back from the built AFS table: 'stored DCZ1
  (n -> m bytes)' / 'stored DCZ2 leaf-shared (n bytes, k segments, extent m bytes)' (--leaf-share) / 'stored raw', 'language alias of id X' (afs_langremap.csv), 'duplicate alias of id X' (same
  extent as a lower stored id: build_dc_afs.py --dedupe).
- disc rows (PS2ROOT/ADX, PS2_MOV): action and destination from converted/audio.csv and converted/movies.csv.
- afs_one rows (nested leaves): 'in container' unless the leaf class has a converter in afs_coverage.csv.
- afs rows, RAM columns (added if missing): ram_ps2_bytes / ram_dc_bytes = the buffer the game allocates to load the id:
  ADXF_GetFsizeSct x 2048, i.e. the size rounded up to whole sectors. DC = the inflated entry the DC ADXF layer reports
  (DCZ1 / DCZ2 raw size, or the stored size), through the alias for aliased ids. PS2 = the original entry whose content
  the DC id carries: for a language group (afs_langremap.csv) the English (lang 1) original, which is what the PS2 game
  loads in English; otherwise the id's own original. The difference is then the conversions alone (PVN1 textures,
  button prompts), not the language choice.
Rewrites manifest.csv atomically; other columns are untouched (build_manifest.py owns them).
"""
import csv, hashlib, os, struct, sys

def main(a):
    assets = a[0]
    opt = lambda k, d: a[a.index(k) + 1] if k in a else d
    afs = opt('--afs', os.path.join(assets, 'converted/disc/ONEPS2.AFS'))
    audio = opt('--audio-csv', os.path.join(assets, 'converted/audio.csv'))
    movies = opt('--movies-csv', os.path.join(assets, 'converted/movies.csv'))
    coverage = opt('--coverage', os.path.join(assets, 'converted/afs_coverage.csv'))
    aica = opt('--aica-csv', os.path.join(assets, 'converted/aica/aica_manifest.csv'))
    leaf_cache = opt('--leaf-cache', os.path.join(assets, 'converted/leaf_cache'))
    lrows = list(csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv'))))
    lang = {int(r['to_index']): int(r['from_index']) for r in lrows}
    english = {int(r['from_index']): int(r['to_index']) for r in lrows if r['lang_code'] == '1'}
    content_id = lambda i: english.get(lang.get(i, i), lang.get(i, i))   # original whose data the DC id carries
    tab = []
    with open(afs, 'rb') as f:
        n = struct.unpack('<I', f.read(8)[4:])[0]
        tab = [struct.unpack('<II', f.read(8)) for _ in range(n)]
        first = {}
        for i, e in enumerate(tab):          # extent owner: lowest id that is not a language alias
            if i not in lang: first.setdefault(e, i)
        heads = {}; inflated = {}
        for e, i in first.items():
            f.seek(e[0]); h = f.read(16)
            if h[:4] in (b'DCZ1', b'DCZ3'): heads[e] = 'stored %s (%%d -> %%d bytes)' % h[:4].decode() % (struct.unpack_from('<I', h, 4)[0], e[1])
            elif h[:4] in (b'DCZ2', b'DCZ4'): heads[e] = 'stored %s leaf-shared (%%d bytes, %%d segments, extent %%d bytes)' % h[:4].decode() % (
                struct.unpack_from('<I', h, 4)[0], struct.unpack_from('<I', h, 8)[0], e[1])
            else: heads[e] = 'stored raw (%d bytes)' % e[1]
            inflated[e] = struct.unpack_from('<I', h, 4)[0] if h[:4] in (b'DCZ1', b'DCZ2', b'DCZ3', b'DCZ4') else e[1]
    SECT = lambda n: (n + 2047) // 2048 * 2048   # ADXF_GetFsizeSct x 2048: what the game allocates to load a file
    def afs_status(i):
        if i in lang: return 'language alias of id %d' % lang[i]
        j = first[tab[i]]
        return heads[tab[i]] if j == i else 'duplicate alias of id %d' % j
    conv = {}
    for path in (audio, movies):
        if os.path.exists(path):
            for r in csv.DictReader(open(path)):
                if 'action' in r: conv[r['source']] = (r['action'] + ' (%s -> %s bytes)' % (r['src_bytes'], r['dst_bytes']), r['dest'])
                else: conv[r['source']] = ('demux+transcode (video %s, audio %s bytes)' % (r['video_bytes'], r['audio_bytes']), r['video'] + ';' + r['audio'])
    aica_leaf = {}
    if os.path.exists(aica):                 # AICA stage (src/aica/tools/aica_convert.py): disc ADX/AIX -> AST1, SE banks
        for r in csv.DictReader(open(aica)):
            md = dict(x.split('=', 1) for x in r['metadata'].split() if '=' in x)
            if r['source'] == 'disc':
                size = ' (%s -> %s bytes)' % (md['orig_bytes'], md['bytes']) if 'bytes' in md and 'orig_bytes' in md else ''
                dest = os.path.normpath(os.path.join('converted/aica', r['converted_path']))
                st = ('%s%s' % (r['conversion'], size)) if r['status'] == 'ok' else '%s: %s' % (r['conversion'], r['status'])
                if r['original_path'] in conv and r['format'] == 'sofdec_sfd_audio':   # SFD: video from movies.csv + AST audio
                    v_st, v_dest = conv[r['original_path']]
                    conv[r['original_path']] = ('%s; audio %s' % (v_st, st), v_dest.split(';')[0] + ';' + dest)
                else: conv[r['original_path']] = (st, dest)
            elif r['source'] == 'afs_one':
                aica_leaf[r['original_path']] = r['conversion'] + ('' if r['status'] == 'ok' else ': ' + r['status'])
    classes = {}
    if os.path.exists(coverage):
        classes = {r['leaf_ext']: r['converter'] for r in csv.DictReader(open(coverage)) if r['converter']}
    mp = os.path.join(assets, 'manifest.csv')
    rows = list(csv.reader(open(mp, newline='')))
    hdr = rows[0]; ci, di, si, ix, op, xi = (hdr.index(k) for k in ('conversion_status', 'dc_destination', 'source', 'afs_index',
                                                                      'original_path', 'extracted_path'))
    for k in ('ram_ps2_bytes', 'ram_dc_bytes'):
        if k not in hdr:
            hdr.append(k)
            for r in rows[1:]: r.append('')
    rp, rd, sz = hdr.index('ram_ps2_bytes'), hdr.index('ram_dc_bytes'), hdr.index('size')
    osize = {int(r[ix]): int(r[sz]) for r in rows[1:] if r[si] == 'afs'}
    ram = []
    counts = {}
    leaf_memo = {}
    def leaf_status(r, ext):
        """per leaf: what the build's converter did with these bytes (its leaf cache, keyed on the original's sha1)"""
        tag = classes[ext]; path = os.path.join(assets, r[xi])
        if path not in leaf_memo:
            try: k = hashlib.sha1(open(path, 'rb').read()).hexdigest()
            except OSError: leaf_memo[path] = 'converter %s: extracted leaf missing' % tag; return leaf_memo[path]
            cp = os.path.join(leaf_cache, tag, k[:2], k)
            if not os.path.exists(cp): leaf_memo[path] = 'converter %s: no leaf-cache entry' % tag
            elif open(cp, 'rb').read(4) == b'KEEP' and os.path.getsize(cp) == 4:
                leaf_memo[path] = 'unchanged leaf (kept by %s)' % tag
            else: leaf_memo[path] = 'converted by %s (%d -> %d bytes)' % (tag, os.path.getsize(path), os.path.getsize(cp))
        st = leaf_memo[path]
        if st.startswith('converted') and r[op] in aica_leaf: st += '; ' + aica_leaf[r[op]]
        return st
    for r in rows[1:]:
        r[rp] = r[rd] = ''
        if r[si] == 'afs':
            r[ci] = afs_status(int(r[ix])); r[di] = 'ONEPS2.AFS id %s' % r[ix]
            r[rp], r[rd] = str(SECT(osize[content_id(int(r[ix]))])), str(SECT(inflated[tab[int(r[ix])]]))
            ram.append((int(r[rd]) - int(r[rp]), int(r[ix]), r[op], int(r[rp]), int(r[rd])))
        elif r[si] == 'disc' and r[op] in conv:
            r[ci], r[di] = conv[r[op]]
        elif r[si] == 'afs_one':
            ext = os.path.splitext(r[op].lower())[1] or '(none)'; i = int(r[ix])
            if content_id(i) != i: r[ci] = 'not on DC: id %d carries the leaves of id %d (English)' % (i, content_id(i))
            else: r[ci] = leaf_status(r, ext) if ext in classes else 'unchanged leaf (rebuilt container)'
            r[di] = 'ONEPS2.AFS id %s' % r[ix]
        key = r[si] + ': ' + ('not on DC (language group)' if r[ci].startswith('not on DC') else r[ci].split(' (')[0].split(' of id')[0])
        counts[key] = counts.get(key, 0) + 1
    with open(mp + '.tmp', 'w', newline='') as g: csv.writer(g).writerows(rows)
    os.replace(mp + '.tmp', mp)
    for k in sorted(counts): print('%7d  %s' % (counts[k], k))
    if ram:
        p, d = sum(x[3] for x in ram), sum(x[4] for x in ram)
        print('RAM (load buffer, sector-rounded), all %d ids: PS2 %.1f MB, DC %.1f MB (%+.1f MB); %d ids larger on DC, %d smaller'
              % (len(ram), p / 1e6, d / 1e6, (d - p) / 1e6, sum(x[0] > 0 for x in ram), sum(x[0] < 0 for x in ram)))
        for x in sorted(ram, reverse=True)[:10]:
            print('  %+9d  id %4d  %-40s PS2 %8d  DC %8d' % (x[0], x[1], x[2][:40], x[3], x[4]))

if __name__ == '__main__':
    main(sys.argv[1:])
