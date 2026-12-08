#!/usr/bin/env python3
"""Build-time scene extractor for the src/pvr stress test (tests/stress/stress.c). Host only, read only on its inputs.

usage: mk_stress.py DC.AFS OUT.bin [--max-verts N] [--vmc build-vu1/meshes/corpus.json] [--reconvert BASE.AFS] [--dup]
  --reconvert: textures taken unconverted from BASE.AFS (same entry ids) and converted by the current AFS plugin
               (assets/tools/pvrtex/afs_plugin.py, or the copy in $PVRTEX_DIR), so converter changes are tested
               without an AFS rebuild (VQ cache, RAM / T4 plans: $PVRTEX_OUT, default build-pvr/pvrtex).
  --dup: keep models repeated across a stage's chunk sets (default: each model basename once per scene).
Reads REAL game content from a built Dreamcast ONEPS2.AFS (DCZ1 / DCZ2 / raw entries): Ninja .sno models (tests/stress/
sno.py) and their textures as stored on the DC disc (PVN1 native leaves, the bytes the game loads). Writes one blob
(build-pvr/stress/, git-ignored: game-derived data) that stress.c links:
  header, scene table, texture table (leaf offset + the game's upload transfers: pvrtex.svr_transfers on the leaf,
  whose GBIX/PVRT header is the original), mesh table (texture, GS TEST / ALPHA words of the material, transparent
  flag, bounding sphere, batches), batch table (strips: first vertex, count, GS PRIM), vertices {x, y, z, s, t, rgba},
  then the PVN1 leaves (32-aligned, payload 32-aligned).
Geometry: the VIF1 packets of each vertex list decoded here (positions, colours, UVs); node transforms applied (world =
inverse of the node's inverse bind matrix). Prelit stage meshes keep their vertex colours; skinned character meshes are
drawn in their bind pose (model-space positions), coloured from the normal (fixed light) at build time. This stands in
for VU1 until the VU1 agent's corpus drives the real VIF1 -> VU1 -> GS path.
"""
import os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', '..', 'assets', 'tools'))
sys.path.insert(0, os.environ.get('PVRTEX_DIR', os.path.join(HERE, '..', '..', 'assets', 'tools', 'pvrtex')))   # converter copy
import sno  # noqa: E402
import check_langalias as cl  # noqa: E402
import pvrtex  # noqa: E402

# scene: (name, model basename prefix, geometry entry ids, extra texture entry ids). Stage families: stage_model (props,
# textures), stage_model_NN / _A.. (terrain chunks), havok_* (collision + chunk textures); ids from the extracted tree.
# vertex cap per scene (DC RAM: the whole blob is linked into the test ELF).
SCENES = [
    ('stg061', 'stg061', [3156] + list(range(3158, 3164)), [3150, 3151, 3152, 3164, 3165], 150000),
    ('stg174', 'stg174', list(range(3645, 3658)), list(range(3640, 3645)), 40000),
    ('stg031', 'stg031', [2990] + list(range(2992, 3000)), list(range(3000, 3006)), 60000),
    ('sonic', 'sonic.sno', [4209], [], 10000),
]
GEOM_DIRS = ('stage_model', 'sonic_model_default', 'ssonic_model_default')

def afs_table(f):
    f.seek(4); n = struct.unpack('<I', f.read(4))[0]
    return [struct.unpack('<II', f.read(8)) for _ in range(n)]

def entry_leaves(f, tab, i):
    try: buf = cl.decode(f, *tab[i])
    except Exception: return []
    return list(cl.leaves(buf))

def inv44(m): return np.linalg.inv(np.array(m, np.float64).reshape(4, 4))

def tex_info(leaf):
    """(payload offset, pf, [(kind, dpsm, rrw, rrh, off, bytes)], view (psm, tw, th)) of a PVN1 (or PS2) .svr leaf"""
    pf, df, w, h, o, ln = pvrtex.svr.header(leaf)
    offs = []
    xf = pvrtex.svr_transfers(leaf, offs)
    out, view = [], None
    for (role, raw, dpsm, rrw, rrh, v), off in zip(xf, offs):
        bits = pvrtex.PSM_TABLE[dpsm][0]
        kind = 0 if role == 'clut' else 1 if v else 2
        if v: view = v
        out.append((kind, dpsm, rrw, rrh, off, rrw * rrh * bits // 8))
    return o, pf, out, view

def decode_mesh(s, O, ms, vls, nodes, mats, skinned):
    """mesh set -> (material, [(prim, verts)]) with world-space vertices (x, y, z, s, t, rgba)"""
    v = vls[ms['vtx']]
    nd = ms['node']
    M = inv44(nodes[nd]['inv']) if 0 <= nd < len(nodes) and not skinned else np.eye(4)
    # Ninja matrices are row-major with the translation in the last row (row vector * M); check by shape
    strips = []
    for bt in sno.batches(s.b, v['off'], v['qwc']):
        nv = bt['nv']
        if bt['pos'] is not None:
            P = np.array(bt['pos'][:nv], np.float64); UV = np.array(bt['uv'][:nv] if bt['uv'] else [(0, 0)] * nv)
            C = np.array(bt['col'][:nv] if bt['col'] else [0x80808080] * nv, np.uint32)
        elif bt['inline'] is not None:
            d = np.frombuffer(bt['inline'][:48 * nv], np.float32).reshape(nv, 12).astype(np.float64)
            P = d[:, 0:3]; N = d[:, 4:7]; UV = d[:, 8:10]
            L = np.array([0.4, 0.8, 0.45]); L /= np.linalg.norm(L)
            k = np.clip(N @ L, 0, 1) * 0.7 + 0.3
            g = (k * 128).astype(np.uint32)
            C = g | (g << 8) | (g << 16) | (np.uint32(0x80) << 24)
        else:
            continue
        H = np.hstack([P, np.ones((nv, 1))])
        W = H @ M
        strips.append((bt['prim'], np.hstack([W[:, :3], UV]).astype(np.float32), C.astype(np.uint32)))
    return strips

def main(a):
    afs, out = a[0], a[1]
    maxv = int(a[a.index('--max-verts') + 1]) if '--max-verts' in a else 400000
    pvrtex._hashlib(os.environ.get('PVRTEX_OUT', os.path.join(HERE, '..', '..', 'build-pvr', 'pvrtex')))
    f = open(afs, 'rb'); tab = afs_table(f)
    # --reconvert BASE.AFS: textures from the unconverted AFS (same entry ids), converted here by the AFS plugin
    # (assets/tools/pvrtex/afs_plugin.py conv_svr, the build's converter) instead of the leaves stored in AFS
    conv = None
    if '--reconvert' in a:
        import afs_plugin
        fb = open(a[a.index('--reconvert') + 1], 'rb'); tab_b = afs_table(fb); memo = {}
        def conv(d, tn):
            if d not in memo: memo[d] = afs_plugin.conv_svr(d, tn) or d
            return memo[d]
    texs, tex_ix, meshes, batches, verts, scenes, leaves = [], {}, [], [], [], [], bytearray()
    nvert = 0
    def add_tex(key, tn, leaf):
        """texture table index of a PVN1 leaf (once per key), -1 when it has no level-0 view"""
        nonlocal leaves
        if key in tex_ix: return tex_ix[key]
        try:
            o, pf, xf, view = tex_info(leaf)
            if view is None or len(xf) > 16: raise ValueError('no view')
        except Exception:
            tex_ix[key] = -1; return -1
        leaves += b'\0' * (-len(leaves) % 32)
        tex_ix[key] = len(texs); texs.append((len(leaves) + o, pf, view, xf, len(leaf), tn)); leaves += leaf
        return tex_ix[key]
    for name, prefix, geo, extra, cap in SCENES:
        pool = {}
        L = {i: entry_leaves(f, tab, i) for i in geo + extra}
        for i in geo + extra:
            for p, d in (entry_leaves(fb, tab_b, i) if conv else L[i]):
                if p.lower().endswith('.svr'): pool.setdefault(p.rsplit('/', 1)[-1].lower(), d)
        seen = set()   # model basenames loaded: stage_model chunk sets repeat models (each is drawn once)
        m0, t0, sv, missing, nsno, nv0 = len(meshes), len(texs), 0, set(), 0, len(verts)
        lo, hi = np.full(3, 1e30), np.full(3, -1e30)
        for i in geo:
            for p, d in L[i]:
                if not p.lower().endswith('.sno') or not any(g in p for g in GEOM_DIRS) or d[:4] != b'NSIF': continue
                bn = p.rsplit('/', 1)[-1]
                if not bn.startswith(prefix) or ('--dup' not in a and bn in seen): continue
                seen.add(bn)
                try:
                    s = sno.Sno(d); O = s.obj(); vls = s.vtxlists(O); nodes = s.nodes(O); mats = s.materials(O)
                    tl = s.textures(); sets = s.meshsets(O)
                except Exception as e:
                    print('skip %s (%s)' % (p, e)); continue
                nsno += 1
                skinned = any(v['flags'] & 0x10 for v in vls) and not any(v['flags'] == 6 for v in vls)
                for ms in sets:
                    if not (0 <= ms['vtx'] < len(vls)) or not (0 <= ms['mat'] < len(mats)): continue
                    mat = mats[ms['mat']]
                    tn = tl[mat['tex']].lower() if mat['tex'] < len(tl) else ''
                    ti = -1
                    if tn in pool:
                        ti = add_tex((name, tn), tn, conv(pool[tn], tn) if conv else pool[tn])
                        if ti < 0: missing.add(tn + ' (no view)')
                    elif tn: missing.add(tn)
                    strips = decode_mesh(s, O, ms, vls, nodes, mats, skinned)
                    if not strips or nvert + sum(len(x[1]) for x in strips) > maxv or sv + sum(len(x[1]) for x in strips) > cap: continue
                    b0 = len(batches)
                    allp = np.vstack([x[1][:, :3] for x in strips])
                    c = (allp.min(0) + allp.max(0)) / 2; r = float(np.sqrt(((allp - c) ** 2).sum(1)).max())
                    lo = np.minimum(lo, allp.min(0)); hi = np.maximum(hi, allp.max(0))
                    for prim, V, C in strips:
                        batches.append((nvert, len(V), prim))
                        rec = np.zeros(len(V), dtype=[('p', '<f4', 5), ('c', '<u4')]); rec['p'] = V; rec['c'] = C
                        verts.append(rec.tobytes()); nvert += len(V); sv += len(V)
                    tr = 1 if ms['sub'] & 0x2 or ms['sub'] == 0x102 else 0
                    meshes.append((ti, tr, mat['regs'][0], mat['regs'][3], b0, len(batches) - b0, c, r))
        nused = len(texs) - t0
        for tn, leaf in sorted(pool.items()):             # the rest of the family's textures: residency scenario only
            if (name, tn) not in tex_ix: add_tex((name, tn), tn, conv(leaf, tn) if conv else leaf)
        cen = (lo + hi) / 2; rad = float(np.linalg.norm(hi - lo) / 2)
        allv = np.frombuffer(b''.join(verts[nv0:]), dtype=[('p', '<f4', 5), ('c', '<u4')])['p'][:, :3] if len(verts) > nv0 else np.zeros((1, 3))
        foc = np.median(allv, 0); ext = float(np.percentile(np.sqrt(((allv - foc) ** 2).sum(1)), 70)) if len(allv) > 1 else 1.0
        scenes.append((name, m0, len(meshes) - m0, t0, nused, len(texs) - t0, cen, rad, foc, ext))
        print('%s: %d models, %d meshes, %d textures drawn + %d resident only (%d B leaves), %d verts, %d strips; missing textures %d%s' % (
            name, nsno, len(meshes) - m0, nused, len(texs) - t0 - nused, sum(t[4] for t in texs[t0:]), sv,
            sum(m[5] for m in meshes[m0:]), len(missing), (': ' + ', '.join(sorted(missing)[:6])) if missing else ''))
    # ---- VU1 corpus side table (tests/vu1/mesh_corpus.py index): per corpus mesh its texture (PVN1 leaf from the model's
    # family entries) and node world matrix W (column vectors, column-major), so stress.c can set MVP = P * V * W
    vmc = []
    if '--vmc' in a:
        import json
        cj = json.load(open(a[a.index('--vmc') + 1]))['meshes']
        U = os.path.join(HERE, '..', '..', 'assets', 'extracted', 'oneps2', 'unpacked')
        pools, models = {}, {}
        for m in cj:
            mp = m['model']; mid = int(mp[:4])
            if mp not in pools:
                pool = {}
                for i in [mid] + [j for j in range(mid - 12, mid + 13) if j != mid]:
                    for pth, d in (entry_leaves(fb, tab_b, i) if conv else entry_leaves(f, tab, i)):
                        if pth.lower().endswith('.svr'): pool.setdefault(pth.rsplit('/', 1)[-1].lower(), d)
                pools[mp] = pool
                sm = sno.Sno(open(os.path.join(U, mp), 'rb').read()); models[mp] = sm.nodes(sm.obj())
            tn = (m.get('texture') or '').lower()
            ti = add_tex(('vmc', mp, tn), tn, conv(pools[mp][tn], tn) if conv else pools[mp][tn]) if tn in pools[mp] else -1   # same converter as the scenes
            nodes = models[mp]; nd = m.get('node', -1)
            skinned = m.get('nmtx', 0) > 0
            W = np.eye(4)
            if not skinned and 0 <= nd < len(nodes):
                W = np.linalg.inv(np.array(nodes[nd]['inv'], np.float64).reshape(4, 4).T)   # from_ps2 = transpose
            vmc.append((ti, 1 if skinned else 0, W))
        print('vmc: %d corpus meshes, %d with a texture, %d models' % (len(vmc), sum(1 for x in vmc if x[0] >= 0), len(pools)))
    # ---- blob
    hdr_sz = 64
    sc_off = hdr_sz; sc = b''.join(struct.pack('<24s5I8f', n.encode()[:23], m0, nm, t0, nu, nt, *c, r, *fo, ex) for n, m0, nm, t0, nu, nt, c, r, fo, ex in scenes)
    tx_off = sc_off + len(sc)
    tx = b''
    for lo_, pf, view, xf, ln, tn in texs:
        e = struct.pack('<IIIIII', lo_, pf, view[0], view[1], view[2], len(xf))
        for k in range(16):
            e += struct.pack('<IIIIII', *(xf[k] if k < len(xf) else (0,) * 6))
        tx += e + struct.pack('<32s', tn.encode()[:31])
    me_off = tx_off + len(tx)
    me = b''.join(struct.pack('<iIIIII4f', ti, tr, test, alpha, b0, nb, *c, r) for ti, tr, test, alpha, b0, nb, c, r in meshes)
    ba_off = me_off + len(me)
    ba = b''.join(struct.pack('<III', *b) for b in batches)
    vm_off = ba_off + len(ba)
    vm = b''.join(struct.pack('<iI16f', ti, sk, *[float(W[r][c]) for c in range(4) for r in range(4)]) for ti, sk, W in vmc)
    ve_off = (vm_off + len(vm) + 31) & ~31
    ve = b''.join(verts)
    le_off = (ve_off + len(ve) + 31) & ~31
    hdr = struct.pack('<4s15I', b'STR1', 1, len(scenes), len(texs), len(meshes), len(batches), nvert,
                      sc_off, tx_off, me_off, ba_off, ve_off, le_off, len(leaves), vm_off, len(vmc))
    blob = hdr + sc + tx + me + ba + vm
    blob += b'\0' * (ve_off - len(blob)) + ve
    blob += b'\0' * (le_off - len(blob)) + bytes(leaves)
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    tmp = '%s.%d.tmp' % (out, os.getpid())
    open(tmp, 'wb').write(blob); os.replace(tmp, out)
    print('mk_stress: %s: %d B (vertices %d B, leaves %d B), %d scenes, %d textures, %d meshes, %d strips, %d verts' % (
        out, len(blob), len(ve), len(leaves), len(scenes), len(texs), len(meshes), len(batches), nvert))

if __name__ == '__main__':
    main(sys.argv[1:])
