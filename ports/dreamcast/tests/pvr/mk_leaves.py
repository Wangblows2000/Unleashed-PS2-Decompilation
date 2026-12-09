#!/usr/bin/env python3
"""Synthetic SVR textures -> native leaves (PVN1) + a pack of their original transfers, for pvrtest_inl.

Usage: mk_leaves.py OUTDIR     writes OUTDIR/inl_blob.bin (32-aligned originals and leaves), OUTDIR/inl_pack.bin
                               (records of the ORIGINAL transfers, same VQ gate per texture) and OUTDIR/inl_data.h
No game data: the SVRs are generated here (GBIX + PVRT header, payload laid out like the game's: CLUT, then levels
rounded to 16 bytes; levels >= 0x7FFF1 bytes are sent in row bands by the upload builder).
"""
import os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'assets', 'tools', 'pvrtex'))
import pvrtex  # noqa: E402

def svr_bytes(pf, df, w, h, payload):
    return (b'GBIX' + struct.pack('<III', 8, 0x1234, 0) + b'PVRT' + struct.pack('<IBBHHH', 8 + len(payload), pf, df, 0, w, h)
            + payload)

def mk(name, pf, df, w, h, rng, smooth=True, graded=False):
    bits = 4 if df in (0x66, 0x67, 0x68, 0x69) else 8 if df in (0x6A, 0x6B, 0x6C, 0x6D) else 0
    mips = df in (0x61, 0x67, 0x69, 0x6B, 0x6D)
    out = bytearray()
    if bits:
        n = 16 if bits == 4 else 256
        t = np.linspace(0, 1, n)
        if pf == 9:
            c = np.stack([t * 255, (1 - t) * 255, np.abs(np.sin(t * 6)) * 255, t * 128 if graded else np.full(n, 128)], -1).astype(np.uint8)
            out += c.tobytes()
        else:
            r, g, b = (t * 31).astype(int), ((1 - t) * 31).astype(int), (np.abs(np.sin(t * 6)) * 31).astype(int)
            out += (r | g << 5 | b << 10 | 0x8000).astype('<u2').tobytes()
    lw, lh = w, h
    while lw and lh:
        bpp = bits or (32 if pf == 9 else 16)
        y, x = np.mgrid[0:lh, 0:lw]
        if smooth: v = ((x // 8 + y // 8) * 37 + (x * 3 + y * 5) // 16) & 0xFFFF
        else: v = rng.integers(0, 1 << 16, (lh, lw))
        if bits == 8: lev = (v & 255).astype(np.uint8).tobytes()
        elif bits == 4: q = (v & 15).astype(np.uint8).ravel(); lev = (q[0::2] | (q[1::2] << 4)).astype(np.uint8).tobytes()
        elif bpp == 32: lev = np.stack([(x * 4) & 255, (y * 4) & 255, v & 255, np.full_like(v, 128)], -1).astype(np.uint8).tobytes()
        else: lev = ((x >> 1) & 31 | ((y >> 1) & 31) << 5 | (v & 31) << 10 | 0x8000).astype('<u2').tobytes()
        out += lev + b'\0' * (-len(lev) % 16)
        if not mips: break
        lw >>= 1; lh >>= 1
    return name, svr_bytes(pf, df, w, h, bytes(out))

def main():
    od = sys.argv[1]; os.makedirs(od, exist_ok=True)
    vq = os.path.join(od, 'vq'); os.makedirs(vq, exist_ok=True)
    pvrtex._hashlib(od)
    rng = np.random.default_rng(7)
    # (svr, class, embedded): world T8 -> VQ when it reaches the gate, ui T8 -> exact 16-bit colour, btn T8 -> PAL8
    tex = [(mk('t8_128x64', 9, 0x6C, 128, 64, rng), 'world', 0),
           (mk('t8_ui_128x64', 9, 0x6C, 128, 64, rng, False), 'ui', 0),
           (mk('t4_128x128', 9, 0x68, 128, 128, rng), 'world', 0),
           (mk('t4_32x32', 8, 0x68, 32, 32, rng), 'world', 0),
           (mk('ct32_64x64', 9, 0x60, 64, 64, rng), 'world', 0),
           (mk('ct16_64x64', 8, 0x60, 64, 64, rng), 'world', 0),
           (mk('t8_mip_64x64', 9, 0x6D, 64, 64, rng), 'world', 0),
           (mk('ct16_512_band', 8, 0x60, 512, 512, rng), 'world', 0),
           (mk('nep_t4_64x64', 9, 0x68, 64, 64, rng), 'fx', 1),
           (mk('nep_t8_64x64', 9, 0x6C, 64, 64, rng), 'fx', 1),
           (mk('t8_btn_128x64', 9, 0x6C, 128, 64, rng, False), 'btn', 0),
           # nonsquare small-codebook VQ: T4 baked by the T4 plan (FORCE_T4BAKE) to ARGB4444 VQ with graded alpha (the
           # b19 ui_fs_11 case: 128x64, 80-entry codebook), and a tall T8 VQ
           (mk('t4_bake_vq_128x64', 9, 0x68, 128, 64, rng, graded=True), 'ui', 0),
           (mk('t8_vq_64x128', 9, 0x6C, 64, 128, rng), 'world', 0),
           # texture diet (pvrtex.DIET): a T8 whose VQ form at 128x128 beats the full-size one (reduced VQ record:
           # codebook offset from the reduced size); ct16_512_band above takes the 1/3 tier (one axis 1/4)
           (mk('t8_diet_256', 9, 0x6C, 256, 256, rng), 'world', 0)]
    import hashlib
    pvrtex.FORCE_T4BAKE = frozenset(hashlib.sha1(b).hexdigest() for (name, b), cls, emb in tex if name.startswith('t4_bake'))
    blob, rows, pk = bytearray(), [], pvrtex.Pack(os.path.join(od, 'inl_pack.data.tmp'))
    def put(b):
        blob.extend(b'\0' * (-len(blob) % 32)); o = len(blob); blob.extend(b); return o
    # the embedded textures share one .nep chunk list (func_000DD850 layout): texture, particle, texture, end. The
    # first texture chunk changes size in the leaf, so the second one moves (leaf_nep rewrites the size fields).
    def chunk(t, name, d):
        hs = 0x40; tot = hs + len(d) + (-(hs + len(d)) % 32)
        return struct.pack('<4I', t, hs, len(d), tot) + name.encode().ljust(48, b'\0') + d + b'\0' * (tot - hs - len(d))
    embs = [(name, b) for (name, b), cls, emb in tex if emb]
    host = chunk(0, embs[0][0], embs[0][1]) + chunk(2, 'fx_test.pef', b'PEB0' + bytes(range(256)) * 3) + \
        chunk(0, embs[1][0], embs[1][1]) + struct.pack('<4I', 3, 0x20, 0, 0) + b'\0' * 16
    nep_leaf = pvrtex.leaf_nep(host, vq, 'fx')
    def tex_chunks(b): return [p + hs for p, t, hs, ds, ts in pvrtex.nep_chunks(b) if t == 0]
    nep_oo = nep_lo = None; ei = 0
    for (name, b), cls, emb in tex:
        offs = []
        xf = pvrtex.svr_transfers(b, offs)
        recs, notes = pvrtex.convert_transfers(xf, *pvrtex.vq_args(b, vq, cls), t8_pal=cls == 'btn',
                                               t4_bake=cls != 'btn' and hashlib.sha1(b).hexdigest() in pvrtex.FORCE_T4BAKE)
        for r in recs: pk.add(*r)
        pf, df, w, h, o, ln = pvrtex.svr.header(b)
        if emb:   # texture chunk k of the shared .nep: payload = chunk data + o, in the original and in the leaf
            leaf, orig = nep_leaf, host
            so, sl = tex_chunks(host)[ei] + o, tex_chunks(nep_leaf)[ei] + o; ei += 1
        else:
            leaf = pvrtex.leaf_svr(b, vq, cls); orig = b; so = sl = o
        kinds = ['VQ%d cb %d' % (r[7] >> 27 & 7, (len(r[8]) - (1 << r[4]) * (1 << r[5]) // 4) // 8) if r[6] & pvrtex.FL_VQ
                 else 'fmt%d' % (r[7] >> 27 & 7) for r in recs if r[2] == pvrtex.K_TEX]
        print('mk_leaves: %-14s %-5s orig %6d leaf %6d  transfers %d  tex %s %s' % (name, cls, len(orig), len(leaf), len(xf), kinds,
              '; '.join(notes)))
        if emb and nep_oo is not None: oo, lo = nep_oo, nep_lo          # one copy of the shared .nep
        else: oo, lo = put(orig), put(leaf)
        if emb: nep_oo, nep_lo = oo, lo
        tx = []
        for (role, raw, dpsm, rrw, rrh, view), off in zip(xf, offs):
            k = 0 if role == 'clut' else 1 if view else 2
            vp, tw, th = view if view else (0, 0, 0)
            tx.append('{%d, %d, %d, %d, %d, %d, %d, %d, %d}' % (off, dpsm, rrw, rrh, len(raw), k, vp, tw, th))
        rows.append((name, oo + so, lo + sl, len(xf), ', '.join(tx), pf))
    open(os.path.join(od, 'inl_blob.bin'), 'wb').write(blob)
    n, ntex, nclut, size = pk.write(os.path.join(od, 'inl_pack.bin'))
    with open(os.path.join(od, 'inl_data.h'), 'w') as f:
        f.write('/* generated by tests/pvr/mk_leaves.py (synthetic textures) */\n')
        f.write('typedef struct { uint32_t off; uint8_t dpsm; uint16_t rrw, rrh; uint32_t bytes; uint8_t kind, vpsm, tw, th; } inl_xfer_t;\n')
        f.write('typedef struct { const char *name; uint32_t orig_pay, leaf_pay, nx; uint8_t pf; const inl_xfer_t *x; } inl_tex_t;\n')
        for i, r in enumerate(rows): f.write('static const inl_xfer_t inl_x%d[] = { %s };\n' % (i, r[4]))
        f.write('static const inl_tex_t inl_tex[] = {\n%s\n};\n#define INL_N %d\n' % (
            ',\n'.join('  { "%s", %d, %d, %d, %d, inl_x%d }' % (r[0], r[1], r[2], r[3], r[5], i) for i, r in enumerate(rows)), len(rows)))
    print('mk_leaves: pack %d records, %d bytes; blob %d bytes; .nep %d -> %d bytes, texture chunks at %s -> %s' %
          (n, size, len(blob), len(host), len(nep_leaf), tex_chunks(host), tex_chunks(nep_leaf)))

if __name__ == '__main__':
    main()
