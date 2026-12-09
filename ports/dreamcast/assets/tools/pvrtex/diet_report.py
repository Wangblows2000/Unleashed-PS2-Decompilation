#!/usr/bin/env python3
"""Texture diet, per AFS entry: texture-leaf bytes in RAM (the whole-file buffer holds the rebuilt leaves) and VRAM
(TEX record data), full-size PVN1 leaves vs the diet (pvrtex.DIET). Read only.
usage (port root): PVRTEX_OUT=assets/converted/pvrtex python3 assets/tools/pvrtex/diet_report.py [--jobs N] [--csv F] ID...
Leaves from assets/manifest.csv (afs_one rows) read from the extracted tree; .svr by inventory class, .nep as 'fx'.
RAM figures are leaf bytes padded to 32 (container alignment); the entry's other leaves are unchanged."""
import csv, hashlib, os, struct, sys
from multiprocessing import Pool
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import afs_plugin, pvrtex  # noqa: E402
DIET_ON = dict(pvrtex.DIET)

def pad(n): return (n + 31) & ~31

def recs_of(leaf):
    """[(fmt, size, twth)] of the TEX records of every PVN1 block in a leaf"""
    out, i = [], 0
    while True:
        j = leaf.find(struct.pack('<I', pvrtex.PVN_MAGIC), i)
        if j < 0 or j + 16 > len(leaf): return out
        i = j + 4
        _, chk, blk, span = struct.unpack_from('<IIiI', leaf, j)
        b = j + blk
        if blk < 16 or b + 16 > len(leaf): continue
        n = struct.unpack_from('<I', leaf, b)[0]
        if not 0 < n <= 64 or b + 16 + 32 * n > len(leaf): continue
        for k in range(n):
            hh, hl, us, kind, psm, twth, fl, fmt, off, size, aux = struct.unpack_from('<3I4B4I', leaf, b + 16 + 32 * k)
            if kind == 1: out.append((fmt, size, twth))

def job(a):
    path, ext, cls = a
    b = open(path, 'rb').read()
    res = [len(b)]
    for diet in (False, True):
        pvrtex.DIET = DIET_ON if diet else {}
        try:
            out = afs_plugin.conv_nep(b, path) if ext == '.nep' else afs_plugin.conv_svr(b, path)
        except Exception as e:
            out = None
        leaf = out if out is not None else b
        r = recs_of(leaf) if out is not None else []
        res += [len(leaf), sum(pad(x[1]) for x in r), sum(1 for x in r if x[0] & pvrtex.FMT_NS)]
    return path, ext, cls, res

def main(a):
    jobs = 2; csvp = None
    if '--jobs' in a: i = a.index('--jobs'); jobs = int(a[i + 1]); del a[i:i + 2]
    if '--csv' in a: i = a.index('--csv'); csvp = a[i + 1]; del a[i:i + 2]
    ids = set(a)
    rows = [r for r in csv.reader(open('assets/manifest.csv')) if r and r[0] == 'afs_one' and r[1] in ids]
    names = {r[1]: r[2] for r in csv.reader(open('assets/manifest.csv')) if r and r[0] == 'afs' and r[1] in ids}
    cls = afs_plugin._classes()
    work = []
    for r in rows:
        ext = os.path.splitext(r[2])[1].lower()
        if ext not in ('.svr', '.nep'): continue
        p = os.path.join('assets', r[3])
        if not os.path.isfile(p): continue
        c = 'fx' if ext == '.nep' else cls.get(hashlib.sha1(open(p, 'rb').read()).hexdigest(), 'world')
        work.append((p, ext, c))
    with Pool(jobs) as pool: res = pool.map(job, work, chunksize=1)
    per = {}
    out = []
    for path, ext, c, (ps2, ln0, v0, _, ln1, v1, nred) in res:
        eid = path.split('/unpacked/')[1].split('_')[0].lstrip('0') or '0'
        e = per.setdefault(eid, {})
        k = (ext, c)
        t = e.setdefault(k, [0, 0, 0, 0, 0, 0, 0])
        for i, v in enumerate((1, pad(ps2), pad(ln0), pad(ln1), v0, v1, nred)): t[i] += v
        out.append((eid, path, ext, c, ps2, ln0, ln1, v0, v1, nred))
    for eid in sorted(per, key=int):
        print('entry %s %s' % (eid, names.get(eid, names.get(eid.zfill(4), ''))))
        tot = [0] * 7
        for (ext, c), t in sorted(per[eid].items()):
            print('  %-4s %-5s leaves %4d  RAM PS2 %9d  now %9d  diet %9d  (%+9d)  VRAM now %9d  diet %9d  reduced views %d'
                  % (ext, c, t[0], t[1], t[2], t[3], t[3] - t[2], t[4], t[5], t[6]))
            tot = [x + y for x, y in zip(tot, t)]
        print('  all             %4d  RAM PS2 %9d  now %9d  diet %9d  (%+9d = %.1f frames)  VRAM now %9d  diet %9d  (%+d)'
              % (tot[0], tot[1], tot[2], tot[3], tot[3] - tot[2], (tot[3] - tot[2]) / 65536, tot[4], tot[5], tot[5] - tot[4]))
    if csvp:
        with open(csvp, 'w', newline='') as f:
            w = csv.writer(f); w.writerow(['entry', 'leaf', 'ext', 'class', 'ps2', 'leaf_now', 'leaf_diet', 'vram_now', 'vram_diet', 'reduced'])
            w.writerows(out)

if __name__ == '__main__': main(sys.argv[1:])
