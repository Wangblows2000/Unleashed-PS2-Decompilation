#!/usr/bin/env python3
"""RAM size of every DC AFS entry vs the PS2 original (the game loads whole entries into a buffer of the inflated size,
func_000D6690; func_000D1D70 then copies the .svr leaves of a package into one TextureArchive block, so leaf growth
costs RAM twice).

usage: ram_delta.py ASSETS DC.AFS [--detail ID,ID,...] [--csv OUT.csv] [--top N]
PS2 size of an id = raw size of the entry whose data the DC AFS stores for it (English target of a language group,
afs_langremap.csv, else the id itself). DC size = inflated DCZ1/DCZ2/raw size. Rounded sizes use the 0x800 granule of
the whole-file buffer allocations seen in the boot log (HEAP_ALLOC ... caller func_000D6690).
--detail: per-leaf table of the given ids (original leaf vs stored leaf; PVN1 .svr: texture record formats).
Exit 1 when any distinct entry is larger than its PS2 original. Read only.
"""
import csv, os, struct, sys
from collections import Counter
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'assets', 'tools'))
sys.path.insert(0, HERE)
import check_langalias as cl  # noqa: E402  (leaves(), decode())
import pvn_decode  # noqa: E402
import pvrtex  # noqa: E402  (via pvn_decode's path)

FMT = {0: '1555', 1: '565', 2: '4444', 5: 'PAL4', 6: 'PAL8'}
def rnd(x): return (x + 0x7FF) & ~0x7FF

def tex_formats(leaf):
    """'VQ565 PAL4 ...' of the TEX records of every PVN1 stub in a leaf ('' if none)"""
    out, i = [], 0
    while True:
        i = leaf.find(struct.pack('<I', pvrtex.PVN_MAGIC), i)
        if i < 0: break
        try:
            recs, sid, src, ok = pvn_decode.block(leaf, i)
            for r in recs:
                if r[0] == pvrtex.K_TEX:
                    f = r[5]
                    out.append(('VQ' if f & pvrtex.F_VQ else '') + FMT.get(f >> 27 & 7, '?') + ('b' if r[4] & 4 else ''))
        except (struct.error, TypeError):
            pass
        i += 4
    return ' '.join(out)

def main(a):
    assets, afs = a[0], a[1]
    pvrtex._hashlib(os.environ.get('PVRTEX_OUT', os.path.join(HERE, '..', '..', 'build-pvr', 'pvrtex')))
    ex = os.path.join(assets, 'extracted/oneps2')
    ent = {int(r['afs_index']): r for r in csv.DictReader(open(os.path.join(ex, 'afs_entries.csv')))}
    grp = {}
    for r in csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv'))):
        grp.setdefault(int(r['from_index']), {})[r['lang_code']] = int(r['to_index'])
    src = {}
    for b, tg in grp.items():
        for i in [b] + list(tg.values()): src[i] = tg.get('1', b)
    f = open(afs, 'rb'); n = struct.unpack('<I', f.read(8)[4:])[0]
    tab = [struct.unpack('<II', f.read(8)) for _ in range(n)]
    rows, seen = [], {}
    for i, (o, s) in enumerate(tab):
        f.seek(o); h = f.read(8)
        dc = struct.unpack_from('<I', h, 4)[0] if h[:4] in (b'DCZ1', b'DCZ2', b'DCZ3', b'DCZ4') else s
        e = src.get(i, i)
        rows.append((i, e, ent[e]['raw_file'], int(ent[e]['size']), dc))
    if '--csv' in a:
        with open(a[a.index('--csv') + 1], 'w', newline='') as g:
            w = csv.writer(g); w.writerow(['id', 'src', 'name', 'ps2', 'dc', 'delta', 'ps2_alloc', 'dc_alloc'])
            for r in rows: w.writerow(list(r) + [r[4] - r[3], rnd(r[3]), rnd(r[4])])
    dist = {}
    for r in rows: dist.setdefault((r[1], tab[r[0]]), r)          # one row per (source, extent)
    d = list(dist.values())
    grow = sorted((r for r in d if r[4] > r[3]), key=lambda r: r[3] - r[4])
    tp, td = sum(r[3] for r in d), sum(r[4] for r in d)
    print('distinct entries %d: PS2 %d B, DC %d B (%+d); larger than PS2: %d entries, +%d B total'
          % (len(d), tp, td, td - tp, len(grow), sum(r[4] - r[3] for r in grow)))
    top = int(a[a.index('--top') + 1]) if '--top' in a else 30
    for r in grow[:top]:
        print('  id %4d %-40s PS2 %8d DC %8d %+8d  alloc 0x%X -> 0x%X' % (r[0], r[2], r[3], r[4], r[4] - r[3], rnd(r[3]), rnd(r[4])))
    if '--detail' in a:
        for i in map(int, a[a.index('--detail') + 1].split(',')):
            e = src.get(i, i)
            org = list(cl.leaves(open(os.path.join(ex, 'raw', ent[e]['raw_file']), 'rb').read()))
            new = list(cl.leaves(cl.decode(f, *tab[i])))
            print('\nid %d (%s): PS2 %d B, DC %d B, %d leaves' % (i, ent[e]['raw_file'], int(ent[e]['size']), rows[i][4], len(new)))
            kinds = Counter()
            for (nm, ob), (nn, nb) in zip(org, new):
                ext = os.path.splitext(nm.lower())[1]
                fm = tex_formats(nb) if ext in ('.svr', '.nep') else ''
                kinds[ext] += len(nb) - len(ob)
                if len(nb) != len(ob):
                    print('  %-48s %8d -> %8d %+7d  %s' % (nm[-48:], len(ob), len(nb), len(nb) - len(ob), fm))
            print('  by extension: ' + ', '.join('%s %+d' % kv for kv in sorted(kinds.items())))
    return 1 if grow else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
