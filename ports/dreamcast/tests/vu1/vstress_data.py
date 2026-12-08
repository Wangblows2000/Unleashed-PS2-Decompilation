#!/usr/bin/env python3
"""Build-time data for the VU1 stress scene (tests/vu1/vstress.c). Host only, read only on its inputs.

usage: vstress_data.py DC.AFS OUT_TEX.bin OUT_BND.bin CORPUS.json   (DC.AFS: an AFS with PVN1 native leaves)
  OUT_TEX.bin  tests/stress/mk_stress.py blob with no SH-4 scenes: textures (PVN1 leaves from the DC disc AFS, the
               bytes the game loads) + the VU1 corpus side table (per corpus mesh: texture index, skinned flag, node
               world matrix)
  OUT_BND.bin  'BND1', n, then per corpus mesh a bounding sphere {cx, cy, cz, r}: world space for rigid meshes (node
               transform applied), model space for skinned ones (bind pose), from the same mesh set decode
               (tests/stress/sno.py) whose vertex count must equal the corpus mesh's (else r = -1: never culled)"""
import json, os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, '..', '..')
sys.path.insert(0, os.path.join(ROOT, 'tests', 'stress'))
import mk_stress  # noqa: E402
import sno  # noqa: E402

a = sys.argv[1:]
mk_stress.SCENES = []
mk_stress.main([a[0], a[1], '--vmc', a[3]])
cj = json.load(open(a[3]))['meshes']
U = os.path.join(ROOT, 'assets', 'extracted', 'oneps2', 'unpacked')
out, cache, bad = [], {}, 0
for i, m in enumerate(cj):
    mp = m['model']
    if mp not in cache:
        s = sno.Sno(open(os.path.join(U, mp), 'rb').read()); O = s.obj()
        cache[mp] = (s, O, s.vtxlists(O), s.nodes(O), s.materials(O), s.meshsets(O), [j for j, x in enumerate(cj) if x['model'] == mp])
    s, O, vls, nodes, mats, sets, idx = cache[mp]
    k = idx.index(i)
    strips = mk_stress.decode_mesh(s, O, sets[k], vls, nodes, mats, m['nmtx'] > 0) if k < len(sets) else []
    n = sum(len(x[1]) for x in strips)
    if n != m['nvert'] or not n:
        out.append((0.0, 0.0, 0.0, -1.0)); bad += 1; continue
    P = np.vstack([x[1][:, :3] for x in strips]).astype(np.float64)
    c = (P.min(0) + P.max(0)) / 2
    out.append((float(c[0]), float(c[1]), float(c[2]), float(np.sqrt(((P - c) ** 2).sum(1)).max())))
open(a[2], 'wb').write(b'BND1' + struct.pack('<I', len(out)) + b''.join(struct.pack('<4f', *b) for b in out))
print('vstress_data: %s: %d bounding spheres (%d without: never culled)' % (a[2], len(out), bad))
