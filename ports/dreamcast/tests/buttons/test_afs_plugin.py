#!/usr/bin/env python3
"""End-to-end host test of the AFS substitution (no disc, no caches written): every original AFS entry that holds a
listed prompt leaf is rebuilt with tools/build_dc_afs.py's own rebuild() and the buttons plugin; checks that
- every leaf whose original sha1 is in converted/buttons/map.csv now holds exactly converted/buttons/<sha1>.<ext>,
- every other leaf is byte-identical, and every container keeps its entry count, names and order.
usage: test_afs_plugin.py ASSETS_DIR [--all]   (default: the entries that contain a listed leaf; --all: every entry)
Run with DC_AFS_TEX unset (svr mode: the leaf bytes themselves go into the AFS)."""
import csv, hashlib, os, sys, struct, importlib.util, collections
A = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), '../../assets'))
sys.path.insert(0, os.path.join(A, 'tools'))
import build_dc_afs as B

def leaves(buf, out, path=''):
    ents = B.parse_one(buf)
    if ents is None: return
    for raw, off, size in ents:
        sub = buf[off:off + size]; name = raw.split(b'\0')[0].decode('ascii', 'replace')
        if B.parse_one(sub) is not None: out.append(('dir', path + name, len(B.parse_one(sub)))); leaves(sub, out, path + name + '/')
        else: out.append(('leaf', path + name, sub))

def main():
    os.environ.pop('DC_AFS_TEX', None)
    spec = importlib.util.spec_from_file_location('afs_plugin', os.path.join(A, 'tools/buttons/afs_plugin.py'))
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    B.CONVERTERS.clear(); B.CONVERTERS.update(m.CONVERTERS); B.LEAF_CACHE = None
    mp = {r['orig_sha1']: r for r in csv.DictReader(open(os.path.join(A, 'converted/buttons/map.csv')))}
    ex = os.path.join(A, 'extracted/oneps2')
    entries = list(csv.DictReader(open(os.path.join(ex, 'afs_entries.csv'))))
    if '--all' not in sys.argv:
        want = set()
        for ln in open(os.path.join(A, 'converted/svr_index.tsv')).read().splitlines()[1:]:
            s, p = ln.split('\t')
            if s in mp: want.add(int(p.split('_')[0]))
        for r in csv.DictReader(open(os.path.join(A, 'tools/buttons/prompts.csv'))):
            if r['kind'] == 'text': want.add(int(r['path'].split('_')[0]))
        entries = [e for e in entries if int(e['afs_index']) in want]
    fails, st = [], collections.Counter()
    for e in entries:
        raw = open(os.path.join(ex, 'raw', e['raw_file']), 'rb').read()
        new = B.rebuild(raw, os.path.join(A, 'converted/tex'))
        L0, L1 = [], []; leaves(raw, L0); leaves(new, L1)
        if [(k, n) for k, n, _ in L0] != [(k, n) for k, n, _ in L1]: fails.append('layout %s' % e['afs_index']); continue
        touched = 0
        for (k, n, a), (_, _, b) in zip(L0, L1):
            if k == 'dir':
                if a != b: fails.append('dir count %s %s' % (e['afs_index'], n))
                continue
            h = hashlib.sha1(a).hexdigest()
            if h in mp:
                want_b = open(os.path.join(A, 'converted/buttons', h + mp[h]['ext']), 'rb').read()
                if b != want_b: fails.append('not substituted %s %s' % (e['afs_index'], n))
                else: touched += 1; st['leaves'] += 1; st['bytes'] += sum(1 for x, y in zip(a, b) if x != y)
            elif a != b: fails.append('changed %s %s' % (e['afs_index'], n))
        st['entries'] += 1; st['entries_touched'] += touched > 0
    print('entries rebuilt %d, entries with substituted leaves %d, leaves substituted %d, leaf bytes changed %d'
          % (st['entries'], st['entries_touched'], st['leaves'], st['bytes']))
    print('FAIL %d' % len(fails) if fails else 'ALL PASS')
    for f in fails[:20]: print('  ', f)
    return 1 if fails else 0

if __name__ == '__main__':
    sys.exit(main())
