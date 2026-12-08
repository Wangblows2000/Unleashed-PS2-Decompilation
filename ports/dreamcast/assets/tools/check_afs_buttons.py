#!/usr/bin/env python3
"""Button prompts as the built DC AFS actually holds them (read only; writes only OUT_DIR).

usage: check_afs_buttons.py ASSETS DC.AFS REF_SVRINDEX_ASSETS OUT_DIR
Decodes every distinct extent of DC.AFS (DCZ1 / DCZ2 / raw, Python zlib) and walks its leaves:
  - a leaf whose sha1 is an ORIGINAL PS2-prompt leaf of converted/buttons/map.csv = FAIL (substitution missed);
  - a leaf whose sha1 is a map out_sha1 is copied to OUT_DIR/converted/buttons/<orig_sha1><ext>.
Map rows whose original leaf no longer occurs in the stored set (e.g. only in the Japanese base entries, which are
aliased to English) are listed and copied from converted/buttons so check_buttons can still run.
OUT_DIR is then an assets-like tree (tools/extracted links, map.csv, svr_index.tsv) for tests/buttons/check_buttons.py:
  python3 -I tests/buttons/check_buttons.py OUT_DIR OUT_DIR/sheets
"""
import csv, hashlib, os, shutil, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check_langalias import decode, leaves

def main(a):
    assets, afs, ref, out = a[0], a[1], a[2], a[3]
    bdir = os.path.join(assets, 'converted/buttons')
    rows = list(csv.DictReader(open(os.path.join(bdir, 'map.csv'))))
    orig = {r['orig_sha1']: r for r in rows}; outs = {r['out_sha1']: r for r in rows}
    f = open(afs, 'rb'); n = struct.unpack('<I', f.read(8)[4:])[0]
    tab = sorted({struct.unpack('<II', f.read(8)) for _ in range(n)})
    found, missed = {}, []
    for off, size in tab:
        for name, d in leaves(decode(f, off, size)):
            h = hashlib.sha1(d).hexdigest()
            if h in orig: missed.append(name)
            elif h in outs: found.setdefault(outs[h]['orig_sha1'], d)
    od = os.path.join(out, 'converted/buttons'); os.makedirs(od, exist_ok=True)
    for k, d in found.items(): open(os.path.join(od, k + orig[k]['ext']), 'wb').write(d)
    absent = [r for r in rows if r['orig_sha1'] not in found]
    for r in absent: shutil.copyfile(os.path.join(bdir, r['orig_sha1'] + r['ext']), os.path.join(od, r['orig_sha1'] + r['ext']))
    shutil.copyfile(os.path.join(bdir, 'map.csv'), os.path.join(od, 'map.csv'))
    shutil.copyfile(os.path.join(ref, 'converted/svr_index.tsv'), os.path.join(out, 'converted/svr_index.tsv'))
    for d in ('tools', 'extracted'):
        p = os.path.join(out, d)
        if not os.path.lexists(p): os.symlink(os.path.abspath(os.path.join(assets, d)), p)
    print('check_afs_buttons: %s: %d distinct extents, %d of %d substituted leaves present in the AFS, %d PS2-prompt '
          'originals left%s; %d map rows not in the stored set: %s' %
          ('FAIL' if missed else 'PASS', len(tab), len(found), len(rows), len(missed),
           (' (' + ', '.join(missed[:5]) + ')') if missed else '', len(absent), ', '.join(r['name'] for r in absent[:8])))
    return 1 if missed else 0

if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
