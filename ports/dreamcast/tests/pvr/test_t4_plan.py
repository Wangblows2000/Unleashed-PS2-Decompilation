#!/usr/bin/env python3
"""Converter test (assets/tools/pvrtex/t4_plan.py, host): button-prompt textures are never planned for the T4 bake.

usage: python3 -B tests/pvr/test_t4_plan.py [--t4plan DIR]     (DIR: a t4_plan.py copy, default assets/tools/pvrtex)

pvrtex.leaf_svr never bakes class 'btn' (prompt glyphs stay PAL4 / PAL8, exact), so a planned prompt keeps its CLUT in
palette RAM while the plan counts it as removed (b19: 24 prompts planned, stg176 18: up to 18 CLUTs over budget).
The class must be the AFS stage's (afs_plugin._classes: 'btn' = original or substituted sha1 of a
converted/buttons/map.csv .svr row), not pvrtex.path_class (never 'btn').
Synthetic assets tree (temp dir, no game data): one stage family (0100_stg011.one between two *_space.bin entries),
T4 SVRs (CT32 CLUT, < 64x64: 16-bit bake, no VQ) with 5 distinct CLUTs:
  A: prompt 16x16 (the cheapest bake)      B: prompt 16x16 + world 32x32 sharing one CLUT
  C: world 16x32   D: world 32x32   E: world 32x64
Checks: --budget 2 plans exactly C, D, E (3 CLUTs removed); --budget 1 plans the same (the budget cannot be reached:
A and B cannot be baked), and no run plans a prompt sha1. The pre-fix plan takes A first. Exit 1 on any failure."""
import csv, hashlib, importlib, io, os, shutil, struct, sys, tempfile
from contextlib import redirect_stdout
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
D = sys.argv[sys.argv.index('--t4plan') + 1] if '--t4plan' in sys.argv else os.path.join(ROOT, 'assets', 'tools', 'pvrtex')
sys.path.insert(0, os.path.abspath(D))
sys.path.insert(1, os.path.join(ROOT, 'assets', 'tools', 'pvrtex'))
sys.path.insert(2, os.path.join(ROOT, 'assets', 'tools'))

fails = 0
def check(ok, what):
    global fails
    if not ok: fails += 1
    print(('PASS ' if ok else 'FAIL ') + what)

def t4_svr(w, h, seed):
    rng = np.random.default_rng(seed)
    c = rng.integers(0, 256, (16, 3), dtype=np.uint32)
    clut = (c[:, 0] | (c[:, 1] << 8) | (c[:, 2] << 16) | (0x80 << 24)).astype('<u4').tobytes()
    nib = rng.integers(0, 16, w * h).astype(np.uint8)
    pay = clut + (nib[0::2] | (nib[1::2] << 4)).astype(np.uint8).tobytes()
    pv = b'PVRT' + struct.pack('<I', 8 + len(pay)) + bytes([9, 0x66, 0, 0]) + struct.pack('<HH', w, h) + pay
    return b'GBIX' + struct.pack('<I', 8) + b'\0' * 8 + pv

def with_clut(b, donor):
    """b with the CLUT (first 64 payload bytes) of donor: same CLUT content, other texels"""
    return b[:0x20] + donor[0x20:0x60] + b[0x60:]

def main():
    tmp = tempfile.mkdtemp(prefix='t4plan_%d_' % os.getpid())
    try:
        assets, work = os.path.join(tmp, 'assets'), os.path.join(tmp, 'work')
        unp = os.path.join(assets, 'extracted', 'oneps2', 'unpacked')
        stg = os.path.join(unp, '0100_stg011.one')
        os.makedirs(stg); os.makedirs(os.path.join(assets, 'converted', 'buttons')); os.makedirs(work)
        for e in ('0099_a_space.bin', '0101_b_space.bin'): open(os.path.join(unp, e), 'wb').write(b'\0' * 16)
        tex = {'A_btn': t4_svr(16, 16, 1), 'B_btn': t4_svr(16, 16, 2), 'C': t4_svr(16, 32, 4), 'D': t4_svr(32, 32, 5),
               'E': t4_svr(32, 64, 6)}
        tex['B_world'] = with_clut(t4_svr(32, 32, 3), tex['B_btn'])
        sha = {k: hashlib.sha1(b).hexdigest() for k, b in tex.items()}
        rows = []
        for k, b in tex.items():
            open(os.path.join(stg, k + '.svr'), 'wb').write(b)
            rows.append({'format': 'svr_texture', 'extracted_path': 'extracted/oneps2/unpacked/0100_stg011.one/%s.svr' % k})
        with open(os.path.join(assets, 'manifest.csv'), 'w', newline='') as f:
            w = csv.DictWriter(f, ['format', 'extracted_path']); w.writeheader(); w.writerows(rows)
        # prompts: A by its original sha1, B by its original sha1 (out_sha1: the substituted leaf, also class btn)
        with open(os.path.join(assets, 'converted', 'buttons', 'map.csv'), 'w', newline='') as f:
            w = csv.writer(f); w.writerow(['orig_sha1', 'ext', 'out_sha1', 'name'])
            w.writerow([sha['A_btn'], '.svr', '1' * 40, 'A_btn.svr']); w.writerow([sha['B_btn'], '.svr', '2' * 40, 'B_btn.svr'])
        os.environ['PVRTEX_OUT'] = work
        T = importlib.import_module('t4_plan')
        print('t4_plan under test: %s' % T.__file__)
        btn = {sha['A_btn'], sha['B_btn']}
        for budget, want in ((2, {'C', 'D', 'E'}), (1, {'C', 'D', 'E'})):
            out = os.path.join(tmp, 'plan_%d.tsv' % budget)
            log = io.StringIO()
            with redirect_stdout(log): T.main([assets, out, '--budget', str(budget)])
            for l in log.getvalue().splitlines(): print('    ' + l)
            got = {l.split('\t', 1)[0] for l in open(out).read().splitlines()[1:] if l}
            names = sorted(k for k, s in sha.items() if s in got)
            check(not (got & btn), 'budget %d: no button prompt planned (planned: %s)' % (budget, names))
            check(got == {sha[k] for k in want}, 'budget %d: planned exactly %s' % (budget, sorted(want)))
        if hasattr(T, 'CLS'):
            check(T.CLS.get(sha['A_btn']) == 'btn' and T.CLS.get('2' * 40) == 'btn' and T.CLS.get(sha['C']) == 'world',
                  'classes: prompt original and substituted sha1 btn, stage texture world')
        else:
            check(False, 'classes: t4_plan has no AFS class map (CLS)')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    print('test_t4_plan: %s' % ('FAIL (%d)' % fails if fails else 'PASS'))
    sys.exit(1 if fails else 0)

if __name__ == '__main__':
    main()
