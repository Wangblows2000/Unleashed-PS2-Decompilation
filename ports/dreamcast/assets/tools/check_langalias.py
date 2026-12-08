#!/usr/bin/env python3
"""Check that every id func_000FE1E0 can return resolves to stored ENGLISH data in a built DC ONEPS2.AFS.

usage: check_langalias.py ASSETS DC.AFS [--buttons]
func_000FE1E0 (src/gameplay/t115_func_000FE1E0.cpp) maps a base id through the remap table of the console language
(afs_langremap.csv: lang 1 English, 3 FR, 4 DE, 5 IT, 6 ES) and returns the base id itself for language 0 or a miss.
So the returnable ids are every base id and every target. For each base that has a lang-1 (English) target E,
the check decodes the AFS extent of the base and of every target (DCZ1 / DCZ2 / raw, Python zlib, independent of
build_dc_afs.py) and compares its leaves with the ORIGINAL leaves of E from extracted/oneps2/raw. Each leaf must equal
the English original, or (--buttons) its converted/buttons substitute (map.csv orig_sha1 -> out_sha1).
Bases without an English target must resolve to their own data. Also prints the table's stored / aliased counts.
Exit 1 on any failure. Read only.
"""
import csv, hashlib, os, struct, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build_dc_afs import parse_one

def leaves(buf, path=''):
    ents = parse_one(buf)
    if ents is None: return
    for raw, off, size in ents:
        name = raw.split(b'\0')[0].decode('ascii', 'replace'); sub = buf[off:off + size]
        if parse_one(sub) is not None: yield from leaves(sub, path + name + '/')
        else: yield path + name, sub

def decode(f, off, size):
    f.seek(off); d = f.read(size)
    if d[:4] == b'DCZ1':
        return zlib.decompress(d[16:16 + struct.unpack_from('<I', d, 8)[0]], -15)
    if d[:4] == b'DCZ2':
        raw, ns, hb = struct.unpack_from('<III', d, 4); out = bytearray(raw)
        for k in range(ns):
            oo, rl, src, zl = struct.unpack_from('<IIII', d, 16 + 16 * k)
            f.seek(src); out[oo:oo + rl] = zlib.decompress(f.read(zl), -15)
        return bytes(out)
    return d

def main(a):
    assets, afs = a[0], a[1]
    ex = os.path.join(assets, 'extracted/oneps2')
    ent = {int(r['afs_index']): r['raw_file'] for r in csv.DictReader(open(os.path.join(ex, 'afs_entries.csv')))}
    remap = list(csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv'))))
    sub = {}
    if '--buttons' in a:
        here = os.path.dirname(os.path.abspath(__file__))
        sub = {r['orig_sha1']: r['out_sha1'] for r in csv.DictReader(open(os.path.join(here, '../converted/buttons/map.csv')))}
    f = open(afs, 'rb'); n = struct.unpack('<I', f.read(8)[4:])[0]
    tab = [struct.unpack('<II', f.read(8)) for _ in range(n)]
    first = {}
    for i, e in enumerate(tab): first.setdefault(e, i)
    print('table: %d ids, %d distinct extents, %d ids sharing an extent' % (n, len(first), n - len(first)))
    bases = {}
    for r in remap: bases.setdefault(int(r['from_index']), {})[r['lang_code']] = int(r['to_index'])
    fails, checked, nsub, cache = 0, 0, 0, {}
    def got(i):
        if tab[i] not in cache: cache[tab[i]] = decode(f, *tab[i])
        return cache[tab[i]]
    for b, tg in sorted(bases.items()):
        e = tg.get('1', b)                                   # expected data source
        ref = list(leaves(open(os.path.join(ex, 'raw', ent[e]), 'rb').read()))
        for i in [b] + sorted(tg.values()):
            lv = list(leaves(got(i)))
            ok = [x[0] for x in lv] == [x[0] for x in ref] and len(lv) == len(ref)
            if ok:
                for (nm, d), (_, o) in zip(lv, ref):
                    if d == o: continue
                    if sub.get(hashlib.sha1(o).hexdigest()) == hashlib.sha1(d).hexdigest(): nsub += 1; continue
                    ok = False; break
            if not ok and not ref and got(i) == open(os.path.join(ex, 'raw', ent[e]), 'rb').read(): ok = True   # raw entry
            checked += 1
            if not ok:
                fails += 1
                if fails <= 10: print('FAIL id %d (base %d) does not resolve to the data of id %d' % (i, b, e))
    jp_diff = sum(1 for b, tg in bases.items() if '1' in tg and open(os.path.join(ex, 'raw', ent[b]), 'rb').read() != open(os.path.join(ex, 'raw', ent[tg['1']]), 'rb').read())
    print('check_langalias: %s: %d returnable ids of %d bases checked (%d with English targets, %d of them differ from the '
          'Japanese base), %d leaves matched as button substitutes, %d failures' %
          ('FAIL' if fails else 'PASS', checked, len(bases), sum(1 for t in bases.values() if '1' in t), jp_diff, nsub, fails))
    return 1 if fails else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
