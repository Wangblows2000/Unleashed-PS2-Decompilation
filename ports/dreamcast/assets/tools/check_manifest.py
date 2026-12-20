#!/usr/bin/env python3
"""Mapping completeness of manifest.csv against a built DC ONEPS2.AFS and the conversion reports (read only).

usage: check_manifest.py ASSETS [DC.AFS]
- every AFS id 0..n-1 has exactly one manifest afs row, with a status, a destination 'ONEPS2.AFS id N' and both RAM
  columns; the table has the original id count; every extent lies inside the file; extents only overlap when they are
  identical (aliases); every stored extent decodes its header (DCZ1 / DCZ2 / raw) and every DCZ2 segment lies in the file;
- language aliases are exactly afs_langremap.csv's targets; a duplicate alias points to a stored id with the same extent;
- every afs_one row's afs_index is a valid id; every disc row (PS2ROOT/ADX, PS2_MOV) has a conversion status;
- afs_coverage.csv: leaves / converted per class, totals printed; the afs_one rows of the ids whose data is stored
  (one content id per stored extent) carry per-leaf statuses (manifest_conversions.py, from the leaf cache): their
  'converted by' count per class must equal the build's own coverage count, and no stored leaf may lack a status;
- leaf-share: DCZ2 streams referenced by more than one entry, counted as build_dc_afs.py does (one group per entry set).
Leaf content (every leaf equals the plugin chain's output for the English original) is check_langalias.py's job.
Exit 1 on any failure.
"""
import csv, os, struct, sys, collections

def main(a):
    assets = a[0]; afs = a[1] if len(a) > 1 else os.path.join(assets, 'converted/disc/ONEPS2.AFS')
    fails = []
    def check(name, ok, detail=''):
        print(f'{"ok  " if ok else "FAIL"} {name}' + ('' if ok else f'  ({detail})'))
        if not ok: fails.append(name)
    size = os.path.getsize(afs); f = open(afs, 'rb'); f.seek(4); n = struct.unpack('<I', f.read(4))[0]
    tab = [struct.unpack('<II', f.read(8)) for _ in range(n)]
    man = collections.defaultdict(list); one_bad = 0; disc_unmapped = []; counts = collections.Counter()
    one = collections.defaultdict(list)                  # id -> [(ext, status)]
    for r in csv.DictReader(open(os.path.join(assets, 'manifest.csv'), newline='')):
        counts[r['source']] += 1
        if r['source'] == 'afs': man[int(r['afs_index'])].append(r)
        elif r['source'] == 'afs_one':
            if not r['afs_index'].isdigit() or not 0 <= int(r['afs_index']) < n: one_bad += 1
            else: one[int(r['afs_index'])].append((os.path.splitext(r['original_path'].lower())[1] or '(none)', r['conversion_status']))
        elif r['source'] == 'disc' and not r['conversion_status']: disc_unmapped.append(r['original_path'])
    check(f'table has {n} ids, manifest has one afs row per id', n == 4783 and sorted(man) == list(range(n)) and all(len(v) == 1 for v in man.values()),
          f'n={n}, rows={sum(map(len, man.values()))}, ids={len(man)}')
    rows = {i: v[0] for i, v in man.items()}
    check('every afs row: status, destination, RAM columns', all(r['conversion_status'] and r['dc_destination'] == f'ONEPS2.AFS id {i}'
          and r.get('ram_ps2_bytes', '').isdigit() and r.get('ram_dc_bytes', '').isdigit() for i, r in rows.items()),
          [i for i, r in rows.items() if not (r['conversion_status'] and r.get('ram_dc_bytes', '').isdigit())][:5])
    check('every extent inside the file', all(0 < o and o + l <= size for o, l in tab), [i for i, (o, l) in enumerate(tab) if not (0 < o and o + l <= size)][:5])
    ext = sorted(set(tab))
    check('distinct extents do not overlap', all(ext[k][0] + ext[k][1] <= ext[k + 1][0] for k in range(len(ext) - 1)))
    lrows = list(csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv'))))
    lang = {int(r['to_index']): int(r['from_index']) for r in lrows}
    english = {int(r['from_index']): int(r['to_index']) for r in lrows if r['lang_code'] == '1'}
    content_id = lambda i: english.get(lang.get(i, i), lang.get(i, i))
    st = collections.Counter(); bad_alias = []
    for i, r in rows.items():
        s = r['conversion_status']; k = s.split(' (')[0].split(' of id')[0]; st[k] += 1
        if s.startswith('language alias'):
            if i not in lang or s != f'language alias of id {lang[i]}': bad_alias.append(i)
        elif s.startswith('duplicate alias'):
            j = int(s.rsplit(' ', 1)[1])
            if tab[j] != tab[i] or not rows[j]['conversion_status'].startswith('stored'): bad_alias.append(i)
        elif i in lang: bad_alias.append(i)
    check('language aliases = afs_langremap.csv targets; duplicate aliases share a stored extent',
          not bad_alias and st['language alias'] == len(lang), f'{bad_alias[:5]}, language {st["language alias"]} vs {len(lang)}')
    refs = collections.Counter(); seg_bad = []; hdr_bad = []; by_src = collections.defaultdict(set)
    for e in set(tab[i] for i, r in rows.items() if r['conversion_status'].startswith('stored')):
        f.seek(e[0]); h = f.read(16)
        if h[:4] in (b'DCZ2', b'DCZ4'):
            raw, ns, _ = struct.unpack_from('<III', h, 4); f.seek(e[0] + 16); segs = f.read(16 * ns)
            for k in range(ns):
                oo, rl, src, zl = struct.unpack_from('<IIII', segs, 16 * k)
                if src + zl > size or oo + rl > raw: seg_bad.append(e)
                by_src[(src, zl)].add(e); refs[(src, zl)] += 1
        elif h[:4] not in (b'DCZ1', b'DCZ3') and not rows[min(i for i in range(n) if tab[i] == e)]['conversion_status'].startswith('stored raw'):
            hdr_bad.append(e)
    groups = {frozenset(v) for v in by_src.values() if len(v) > 1}    # build_dc_afs.py's groups: one per entry set
    groups |= {frozenset(v) for k, v in by_src.items() if len(v) == 1 and refs[k] > 1}   # ... and leaves repeated in one entry
    check('stored headers parse; DCZ2 segments inside the file', not seg_bad and not hdr_bad, f'{seg_bad[:3]} {hdr_bad[:3]}')
    check('afs_one rows point at valid ids', one_bad == 0, one_bad)
    check('every disc row (ADX, PS2_MOV) has a conversion status', not disc_unmapped, disc_unmapped[:5])
    print('  rows: ' + ', '.join(f'{k} {v}' for k, v in sorted(counts.items())))
    print('  ids: ' + ', '.join(f'{k} {v}' for k, v in sorted(st.items())) + f'; stored total {sum(v for k, v in st.items() if k.startswith("stored"))}')
    print(f'  leaf-share: {len(groups)} groups (entry sets sharing streams), {sum(1 for k in refs if refs[k] > 1)} shared '
          f'streams, {len(set().union(*groups)) if groups else 0} entries')
    cov = os.path.join(assets, 'converted/afs_coverage.csv')
    if os.path.exists(cov):
        c = list(csv.DictReader(open(cov)))
        tl, tc = sum(int(r['leaves']) for r in c), sum(int(r['converted']) for r in c)
        bi, bo = sum(int(r['bytes_in']) for r in c), sum(int(r['bytes_out']) for r in c)
        print(f'  coverage: {tc}/{tl} leaves converted ({", ".join(r["leaf_ext"] + " " + r["converted"] for r in c if int(r["converted"]))}); '
              f'leaf bytes {bi / 1e6:.1f} -> {bo / 1e6:.1f} MB')
        check('coverage report is newer than the AFS', os.path.getmtime(cov) >= os.path.getmtime(afs) - 600)
        owner = {}
        for i in range(n):
            if i not in lang: owner.setdefault(tab[i], i)
        got = collections.Counter(); nost = []
        for e, i in owner.items():
            for ext, s in one[content_id(i)]:
                if s.startswith('converted by'): got[ext] += 1
                if not s or s.startswith('converter ') or s.startswith('not on DC'): nost.append((content_id(i), ext, s))
        want = {r['leaf_ext']: int(r['converted']) for r in c if int(r['converted'])}
        check('per-leaf statuses of stored leaves match the build coverage (converted per class)',
              dict(got) == want and not nost, f'manifest {dict(got)} vs coverage {want}; {len(nost)} without status {nost[:3]}')
    rp = sum(int(r['ram_ps2_bytes']) for r in rows.values()); rd = sum(int(r['ram_dc_bytes']) for r in rows.values())
    print(f'  RAM load buffers, all ids: PS2 {rp / 1e6:.1f} MB, DC {rd / 1e6:.1f} MB')
    print(f'{"PASS" if not fails else "FAIL"}: {len(fails)} failures')
    sys.exit(1 if fails else 0)

if __name__ == '__main__':
    main(sys.argv[1:])
