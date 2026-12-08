#!/usr/bin/env python3
"""Price leaf-level deduplication across stored AFS entries (read only, deterministic).

usage: leaf_dedupe_probe.py ASSETS [--level 6] [--csv OUT.csv]
Groups every leaf content that occurs in more than one stored entry by its exact referrer set (leaves shared by the same
entries can sit contiguously: one extra read per group per entry). Prints zlib bytes now (each entry compressed whole, as
build_dc_afs does) vs zlib bytes with each shared content stored once, the number of groups, and per entry the number of
foreign groups it would read (extra GD-ROM seeks). --csv: afs_index,raw,groups_read,shared_raw.
"""
import csv, hashlib, os, sys, zlib, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from build_dc_afs import parse_one, rebuild

def leaves(buf):
    ents = parse_one(buf)
    if ents is None: return
    for raw, off, size in ents:
        sub = buf[off:off + size]
        if parse_one(sub) is not None: yield from leaves(sub)
        else: yield raw.split(b'\0')[0].decode('ascii', 'replace'), sub

def main(a):
    assets = a[0]; ex = os.path.join(assets, 'extracted/oneps2')
    level = int(a[a.index('--level') + 1]) if '--level' in a else 6
    alias = {int(r['to_index']) for r in csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv')))}
    refs = collections.defaultdict(set); size = {}; zl = {}; ext = {}; ent_leaves = {}; whole = {}; entry_hash = {}
    for r in csv.DictReader(open(os.path.join(ex, 'afs_entries.csv'))):
        i = int(r['afs_index'])
        if i in alias: continue
        buf = open(os.path.join(ex, 'raw', r['raw_file']), 'rb').read()
        rb = rebuild(buf, None)
        hh = hashlib.sha1(rb).digest()
        if hh in entry_hash: continue                      # identical entry: --dedupe already shares it
        entry_hash[hh] = i
        whole[i] = (len(rb), len(zlib.compress(rb, level)))
        hs = []
        for name, sub in leaves(rb):
            h = hashlib.sha1(sub).digest(); hs.append(h); refs[h].add(i)
            if h not in size:
                size[h] = len(sub); zl[h] = len(zlib.compress(sub, level)); ext[h] = os.path.splitext(name.lower())[1]
        ent_leaves[i] = hs
    now = sum(z for _, z in whole.values())
    shared = {h for h, s in refs.items() if len(s) > 1}
    groups = collections.defaultdict(list)
    for h in shared: groups[frozenset(refs[h])].append(h)
    # after: each entry keeps its non-shared leaves (zlib per entry ~ sum of leaf zlib + table), shared stored once
    own = {i: sum(zl[h] for h in set(hs) if h not in shared) for i, hs in ent_leaves.items()}
    after = sum(own.values()) + sum(zl[h] for h in shared)
    leafsum = sum(zl[h] for hs in ent_leaves.values() for h in set(hs))
    by_ext = collections.Counter()
    for h in shared: by_ext[ext[h]] += zl[h] * (len(refs[h]) - 1)
    print('entries %d, distinct leaves %d, shared contents %d in %d referrer-set groups' % (len(whole), len(size), len(shared), len(groups)))
    print('zlib-%d: entries whole %.1f MB, per-leaf sum %.1f MB, shared stored once %.1f MB -> saving %.1f MB' %
          (level, now / 1e6, leafsum / 1e6, after / 1e6, (leafsum - after) / 1e6))
    print('saving by ext (zlib MB):', ', '.join('%s %.1f' % (e, n / 1e6) for e, n in by_ext.most_common(10)))
    gread = collections.Counter()
    for g in groups:
        for i in g: gread[i] += 1
    # the first referrer (lowest id) can hold the group inline: no extra read for it
    extra = collections.Counter()
    for g in groups:
        for i in sorted(g)[1:]: extra[i] += 1
    v = sorted(extra.get(i, 0) for i in whole)
    print('extra group reads per entry: median %d, p90 %d, max %d, entries with any %d' %
          (v[len(v) // 2], v[int(len(v) * 0.9)], v[-1], sum(1 for x in v if x)))
    gs = sorted((sum(zl[h] for h in hs), len(g)) for g, hs in groups.items())
    small = sum(1 for z, _ in gs if z < 16384)
    print('groups: %d under 16 KiB zlib (%.1f MB total in them), largest %.1f MB' % (small, sum(z for z, _ in gs if z < 16384) / 1e6, gs[-1][0] / 1e6))
    names = {int(r['afs_index']): r['raw_file'] for r in csv.DictReader(open(os.path.join(ex, 'afs_entries.csv')))}
    top = int(a[a.index('--top') + 1]) if '--top' in a else 0
    for g, hs in sorted(groups.items(), key=lambda x: -sum(zl[h] for h in x[1]) * (len(x[0]) - 1))[:top]:
        e = collections.Counter(ext[h] for h in hs)
        print('group %.2f MB x%d refs %s: %s' % (sum(zl[h] for h in hs) / 1e6, len(g), dict(e),
              ' '.join(names[i][:28] for i in sorted(g)[:8]) + (' ...' if len(g) > 8 else '')))
    for thr in (16384, 65536, 262144):
        keep = {g for g, hs in groups.items() if sum(zl[h] for h in hs) >= thr}
        sav = sum(sum(zl[h] for h in hs) * (len(g) - 1) for g, hs in groups.items() if g in keep)
        ex2 = collections.Counter()
        for g in keep:
            for i in sorted(g)[1:]: ex2[i] += 1
        v = sorted(ex2.get(i, 0) for i in whole)
        print('share groups >= %d B zlib: saving %.1f MB, extra reads/entry median %d p90 %d p99 %d max %d' %
              (thr, sav / 1e6, v[len(v) // 2], v[int(len(v) * 0.9)], v[int(len(v) * 0.99)], v[-1]))
    if '--csv' in a:
        with open(a[a.index('--csv') + 1], 'w', newline='') as f:
            w = csv.writer(f); w.writerow(['afs_index', 'raw', 'zlib_whole', 'groups_read', 'extra_reads', 'shared_zlib'])
            for i in sorted(whole):
                w.writerow([i, whole[i][0], whole[i][1], gread.get(i, 0), extra.get(i, 0),
                            sum(zl[h] for h in set(ent_leaves[i]) if h in shared)])

if __name__ == '__main__': main(sys.argv[1:])
