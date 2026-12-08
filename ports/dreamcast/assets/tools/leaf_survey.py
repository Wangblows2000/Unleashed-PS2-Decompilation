#!/usr/bin/env python3
"""Survey AFS leaves of the stored (non-language-alias) entries, the set build_dc_afs.py puts on the disc.

usage: leaf_survey.py ASSETS [--ext .sno,.som,...] [--level 6] [--chunks] [--dump DIR N]
Per extension: leaves, raw bytes, zlib bytes (per leaf, --level), bytes in leaves whose content also occurs in another
stored entry (cross-entry duplicates; within one entry counted once), and for NN files (--chunks) bytes per chunk tag
(NSIF/NSOB/NOF0/... and the tail after NEND). --dump writes the first N leaves of each extension to DIR for inspection.
Read only; deterministic.
"""
import csv, hashlib, os, struct, sys, zlib, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build_dc_afs import parse_one

def leaves(buf, path=''):
    ents = parse_one(buf)
    if ents is None: return
    for raw, off, size in ents:
        name = raw.split(b'\0')[0].decode('ascii', 'replace'); sub = buf[off:off + size]
        if parse_one(sub) is not None: yield from leaves(sub, path + name + '/')
        else: yield path + name, sub

def nn_chunks(d):
    o, r = 0, []
    while o + 8 <= len(d):
        tag = d[o:o + 4]; sz = struct.unpack_from('<I', d, o + 4)[0]
        if not tag.isalnum(): break
        r.append((tag.decode(), 8 + sz)); o += 8 + sz
        if tag == b'NEND': break
    r.append(('tail', len(d) - o))
    return r

def main(a):
    assets = a[0]; ex = os.path.join(assets, 'extracted/oneps2')
    exts = set(a[a.index('--ext') + 1].split(',')) if '--ext' in a else None
    level = int(a[a.index('--level') + 1]) if '--level' in a else 6
    dump = (a[a.index('--dump') + 1], int(a[a.index('--dump') + 2])) if '--dump' in a else None
    alias = {int(r['to_index']) for r in csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv')))}
    st = collections.defaultdict(lambda: [0, 0, 0]); owner = {}; dup = collections.Counter(); ch = collections.defaultdict(collections.Counter)
    nd = collections.Counter()
    for r in csv.DictReader(open(os.path.join(ex, 'afs_entries.csv'))):
        i = int(r['afs_index'])
        if i in alias: continue
        buf = open(os.path.join(ex, 'raw', r['raw_file']), 'rb').read()
        seen_here = set()
        for name, sub in leaves(buf, r['raw_file'] + '/'):
            ext = os.path.splitext(name.lower())[1] or '(none)'
            if exts and ext not in exts: continue
            h = hashlib.sha1(sub).digest()
            if h in seen_here: continue
            seen_here.add(h)
            s = st[ext]; s[0] += 1; s[1] += len(sub)
            if h in owner: dup[ext] += len(sub); continue      # zlib counted once per distinct content
            owner[h] = i; s[2] += len(zlib.compress(sub, level))
            if '--chunks' in a and sub[:4] == b'NSIF':
                for t, n in nn_chunks(sub): ch[ext][t] += n
            if dump and nd[ext] < dump[1]:
                os.makedirs(dump[0], exist_ok=True); nd[ext] += 1
                open(os.path.join(dump[0], '%d_%s' % (i, os.path.basename(name))), 'wb').write(sub)
    print('ext,leaves,raw_MB,zlib_distinct_MB,cross_entry_dup_raw_MB')
    for e, s in sorted(st.items(), key=lambda x: -x[1][1]):
        print('%s,%d,%.1f,%.1f,%.1f' % (e, s[0], s[1] / 1e6, s[2] / 1e6, dup[e] / 1e6))
    for e, c in ch.items():
        print(e, 'chunks (distinct content):', ', '.join('%s %.2f MB' % (t, n / 1e6) for t, n in c.most_common()))

if __name__ == '__main__': main(sys.argv[1:])
