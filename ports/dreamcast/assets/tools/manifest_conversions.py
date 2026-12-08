#!/usr/bin/env python3
"""Fill manifest.csv conversion_status / dc_destination from what the build pipeline actually produced.

usage: manifest_conversions.py ASSETS_DIR [--afs DISC_AFS] [--audio-csv CSV] [--movies-csv CSV] [--coverage CSV]
- afs rows: destination 'ONEPS2.AFS id N' with how it is stored, read back from the built AFS table: 'stored DCZ1
  (n -> m bytes)' / 'stored DCZ2 leaf-shared (n bytes, k segments, extent m bytes)' (--leaf-share) / 'stored raw', 'language alias of id X' (afs_langremap.csv), 'duplicate alias of id X' (same
  extent as a lower stored id: build_dc_afs.py --dedupe).
- disc rows (PS2ROOT/ADX, PS2_MOV): action and destination from converted/audio.csv and converted/movies.csv.
- afs_one rows (nested leaves): 'in container' unless the leaf class has a converter in afs_coverage.csv.
Rewrites manifest.csv atomically; other columns are untouched (build_manifest.py owns them).
"""
import csv, os, struct, sys

def main(a):
    assets = a[0]
    opt = lambda k, d: a[a.index(k) + 1] if k in a else d
    afs = opt('--afs', os.path.join(assets, 'converted/disc/ONEPS2.AFS'))
    audio = opt('--audio-csv', os.path.join(assets, 'converted/audio.csv'))
    movies = opt('--movies-csv', os.path.join(assets, 'converted/movies.csv'))
    coverage = opt('--coverage', os.path.join(assets, 'converted/afs_coverage.csv'))
    lang = {int(r['to_index']): int(r['from_index']) for r in csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv')))}
    tab = []
    with open(afs, 'rb') as f:
        n = struct.unpack('<I', f.read(8)[4:])[0]
        tab = [struct.unpack('<II', f.read(8)) for _ in range(n)]
        first = {}
        for i, e in enumerate(tab):          # extent owner: lowest id that is not a language alias
            if i not in lang: first.setdefault(e, i)
        heads = {}
        for e, i in first.items():
            f.seek(e[0]); h = f.read(16)
            if h[:4] == b'DCZ1': heads[e] = 'stored DCZ1 (%d -> %d bytes)' % (struct.unpack_from('<I', h, 4)[0], e[1])
            elif h[:4] == b'DCZ2': heads[e] = 'stored DCZ2 leaf-shared (%d bytes, %d segments, extent %d bytes)' % (
                struct.unpack_from('<I', h, 4)[0], struct.unpack_from('<I', h, 8)[0], e[1])
            else: heads[e] = 'stored raw (%d bytes)' % e[1]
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
    classes = {}
    if os.path.exists(coverage):
        classes = {r['leaf_ext']: r['converter'] for r in csv.DictReader(open(coverage)) if r['converter']}
    mp = os.path.join(assets, 'manifest.csv')
    rows = list(csv.reader(open(mp, newline='')))
    hdr = rows[0]; ci, di, si, ix, op = (hdr.index(k) for k in ('conversion_status', 'dc_destination', 'source', 'afs_index', 'original_path'))
    counts = {}
    for r in rows[1:]:
        if r[si] == 'afs':
            r[ci] = afs_status(int(r[ix])); r[di] = 'ONEPS2.AFS id %s' % r[ix]
        elif r[si] == 'disc' and r[op] in conv:
            r[ci], r[di] = conv[r[op]]
        elif r[si] == 'afs_one':
            ext = os.path.splitext(r[op].lower())[1] or '(none)'
            r[ci] = ('converted by ' + classes[ext]) if ext in classes else 'unchanged leaf (rebuilt container)'
            r[di] = 'ONEPS2.AFS id %s' % r[ix]
        counts[r[si] + ': ' + r[ci].split(' (')[0].split(' of id')[0]] = counts.get(r[si] + ': ' + r[ci].split(' (')[0].split(' of id')[0], 0) + 1
    with open(mp + '.tmp', 'w', newline='') as g: csv.writer(g).writerows(rows)
    os.replace(mp + '.tmp', mp)
    for k in sorted(counts): print('%7d  %s' % (counts[k], k))

if __name__ == '__main__':
    main(sys.argv[1:])
