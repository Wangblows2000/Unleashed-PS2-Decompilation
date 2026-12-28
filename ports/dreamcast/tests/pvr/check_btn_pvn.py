#!/usr/bin/env python3
"""Dreamcast button prompts as PVN1 native leaves in a built DC ONEPS2.AFS (read only; writes only OUT_DIR).

usage: check_btn_pvn.py ASSETS DC.AFS OUT_DIR [PVRTEX_OUT]
ASSETS: the real assets dir (converted/buttons, converted/svr_index.tsv, extracted). PVRTEX_OUT: build-pvr/pvrtex.
1. Walks every distinct extent of DC.AFS (DCZ1 / DCZ2 / raw, Python zlib). For each .svr leaf that is PVN1 the block's
   svr_id (sha1 prefix of the SVR it was built from) is matched against converted/buttons/map.csv:
   - svr_id of an ORIGINAL PS2-prompt texture = FAIL (substitution missed before the PVN1 conversion);
   - svr_id of a substituted texture: the leaf must equal pvrtex.leaf_svr(substituted, class 'btn') rebuilt here (so
     records, stub check and svr_id come from the substituted pixels), its stub check must verify, it must hold no VQ
     record, and its decoded level 0 must equal the substituted SVR's pixels in the PVR form (T4 / T8: PAL4 / PAL8 with
     an ARGB8888 CLUT, exact; CT32: 16-bit colour by alpha content, exact to that format). .fco rows: leaf == substitute.
   Map rows whose leaf is not stored (Japanese / FR / DE / IT / ES entries alias English) are rebuilt here instead.
   Every .svr leaf built from a converted/vmutext/map.csv substitute (memory-card wording atlases, options-menu label
   images: all UI) must be stored at full size (no texture-diet shift; pvrtex afs_plugin gives a substitute its
   original's class, the substituted sha1 being in no inventory).
2. Runs tests/buttons/check_buttons.py unchanged, with svrio.rgba answering the PVN1-decoded pixels: the DC texture =
   the leaf from the AFS, the PS2 texture = its own PVN1 form (same class), so "pixels changed outside prompts" compares
   two textures through the same encoding. Sheets go to OUT_DIR/sheets.
Exit 1 on any failure.
"""
import csv, hashlib, importlib.util, os, struct, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', '..', 'assets', 'tools'))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'assets', 'tools', 'buttons'))
import pvn_decode, pvrtex  # noqa: E402
from check_langalias import decode, leaves  # noqa: E402
import svrio  # noqa: E402

def seen_off(a, b, most):
    """the pixels with a channel further off than `most` on black or on white"""
    a, b = a.astype(float), b.astype(float); f = lambda x, bg: x[..., :3] * x[..., 3:] / 255 + bg * (1 - x[..., 3:] / 255)
    return (np.abs(f(a, 0) - f(b, 0)) > most + 1e-6).any(2) | (np.abs(f(a, 255) - f(b, 255)) > most + 1e-6).any(2)

def near(a, b, most=8):
    """the same picture but for the T8 palettes' 256 -> 128 colours: on black and on white no channel further off than `most`, alpha 0 and 255 kept"""
    return not seen_off(a, b, most).any() and all(((a[..., 3] == v) == (b[..., 3] == v)).all() for v in (0, 255))

def pvr_form(b):
    """level-0 RGBA of SVR b in its PVN1 'btn' form, computed from the SVR pixels (independent of the PVN1 encoder)"""
    t = svrio.read(b)
    if t.pf != 9: raise ValueError('pf %d' % t.pf)
    def a8(a): return np.where(a >= 128, 255, a.astype(np.uint32) * 2).astype(np.uint32)
    if t.bits:
        p = t.pal.astype(np.uint32); argb = (a8(p[:, 3]) << 24) | (p[:, 0] << 16) | (p[:, 1] << 8) | p[:, 2]
        px = argb[t.idx]
        return pvn_decode.argb_rgba(px)          # T4 -> PAL4 + ARGB8888 CLUT, exact; T8 -> PAL8, 128 colours: near() compares
    else:
        c = t.rgba.astype(np.uint32); px = (a8(c[..., 3]) << 24) | (c[..., 0] << 16) | (c[..., 1] << 8) | c[..., 2]
    al = px >> 24
    kind = 0 if (al == 255).all() else 2 if ((al > 0) & (al < 255)).any() else 1
    return pvn_decode.expand16(pvrtex.pack16(kind, px), (1, 0, 2)[kind])

def main(a):
    assets, afs, out = a[0], a[1], a[2]
    po = a[3] if len(a) > 3 else os.path.join(HERE, '..', '..', 'build-pvr', 'pvrtex')
    pvrtex._hashlib(po); vq = os.path.join(po, 'vq')
    bdir = os.path.join(assets, 'converted/buttons')
    rows = list(csv.DictReader(open(os.path.join(bdir, 'map.csv'))))
    S = {r['orig_sha1']: open(os.path.join(bdir, r['orig_sha1'] + r['ext']), 'rb').read() for r in rows}
    sub_id = {int(r['out_sha1'][:8], 16): r['orig_sha1'] for r in rows if r['ext'] == '.svr'}
    org_id = {int(r['orig_sha1'][:8], 16): r['orig_sha1'] for r in rows if r['ext'] == '.svr'}
    fco_out = {r['out_sha1']: r['orig_sha1'] for r in rows if r['ext'] == '.fco'}
    fco_org = {r['orig_sha1'] for r in rows if r['ext'] == '.fco'}
    vpath = os.path.join(assets, 'converted/vmutext/map.csv')
    vm_id = {int(r['out_sha1'][:8], 16): r['name'] for r in (csv.DictReader(open(vpath)) if os.path.exists(vpath) else ())
             if r['ext'] == '.svr'}
    vm_ok = set()
    f = open(afs, 'rb'); n = struct.unpack('<I', f.read(8)[4:])[0]
    tab = sorted({struct.unpack('<II', f.read(8)) for _ in range(n)})
    found, missed, npvn, nplain, bad = {}, [], 0, 0, []
    for off, size in tab:
        for name, d in leaves(decode(f, off, size)):
            low = name.lower()
            if low.endswith('.fco'):
                h = hashlib.sha1(d).hexdigest()
                if h in fco_org: missed.append(name)
                elif h in fco_out: found.setdefault(fco_out[h], d)
                continue
            if not low.endswith('.svr'): continue
            o = pvrtex.svr.header(d)[4] if d[:4] == b'GBIX' else None
            if o is None or not pvn_decode.stub_at(d, o): nplain += 1; continue
            npvn += 1
            sid = struct.unpack_from('<I', d, o + pvn_decode.stub_at(d, o)[1] + 8)[0]
            if sid in org_id: missed.append(name)
            elif sid in sub_id: found.setdefault(sub_id[sid], d)
            elif sid in vm_id:
                shifts = [pvrtex.ns_of(x[5]) for x in pvn_decode.block(d, o)[0] if x[0] == pvrtex.K_TEX]
                if any(sh != (0, 0) for sh in shifts): bad.append('reduced UI substitute %s %s' % (vm_id[sid], shifts))
                else: vm_ok.add(sid)
    print('AFS: %d distinct extents, %d PVN1 .svr leaves, %d .svr leaves not PVN1; %d of %d map rows stored, %d PS2-prompt '
          'originals left%s' % (len(tab), npvn, nplain, len(found), len(rows), len(missed),
                                (' (' + ', '.join(missed[:5]) + ')') if missed else ''))
    print('vmutext UI substitutes stored at full size: %d of %d distinct' % (len(vm_ok), len(set(vm_id))))
    DEC, T8, exact, stats = {}, set(), 0, []
    for r in rows:
        k = r['orig_sha1']
        if r['ext'] == '.fco':
            if k in found and found[k] != S[k]: bad.append('fco leaf != substitute ' + r['name'])
            continue
        want = pvrtex.leaf_svr(S[k], vq, 'btn')
        leaf = found.get(k, want)
        if leaf != want: bad.append('leaf != leaf_svr(substituted) ' + r['name'])
        img, recs, sid, ok = pvn_decode.svr_leaf(leaf)
        if not ok: bad.append('stub check ' + r['name'])
        if sid != int(r['out_sha1'][:8], 16): bad.append('svr_id ' + r['name'])
        if pvn_decode.is_vq(recs): bad.append('VQ record on a prompt texture ' + r['name'])
        e = pvr_form(S[k])
        t8 = any(x[0] == pvrtex.K_TEX and x[5] == pvrtex.F_PAL8 for x in recs)
        if t8 and any(x[0] == pvrtex.K_CLUT and x[7] != pvrtex.CLUT_HALF for x in recs): bad.append('T8 prompt with a whole palette bank ' + r['name'])
        if img.shape != e.shape or not (near(img, e) if t8 else (img == e).all()): bad.append('decoded pixels != PVR form of the substitute ' + r['name'])
        else: exact += 1
        ps2 = svrio.rgba(svrio.read(S[k])).astype(int)
        dd = np.abs(img.astype(int) - ps2)
        stats.append((dd.max(), dd.mean(), r['name'], [hex(x[5]) for x in recs if x[0] == pvrtex.K_TEX][0]))
        DEC[hashlib.sha1(S[k]).hexdigest()] = img
        if t8: T8.add(hashlib.sha1(S[k]).hexdigest())
    print('PVN1 prompt textures: %d/%d decode to the substitute in PVR form (no VQ; T4 exact, T8 at 128 colours within 8 of 255); vs PS2 display RGBA: '
          'mean |diff| %.2f, max %d (format quantisation: PAL4/PAL8 = ARGB8888 CLUT, 16-bit = 1555/565/4444)' %
          (exact, len(stats), np.mean([s[1] for s in stats]), max(s[0] for s in stats)))
    fm = {}
    for s in stats: fm[s[3]] = fm.get(s[3], 0) + 1
    print('  formats:', {('PAL4' if v == hex(pvrtex.F_PAL4) else 'PAL8' if v == hex(pvrtex.F_PAL8) else 'ARGB4444' if v == hex(pvrtex.F_ARGB4444) else 'ARGB1555'
          if v == hex(pvrtex.F_ARGB1555) else 'RGB565' if v == hex(pvrtex.F_RGB565) else v): c for v, c in fm.items()})
    for s in sorted(stats, key=lambda s: -s[1])[:3]: print('  largest mean |diff|: %s %s mean %.2f max %d' % (s[2], s[3], s[1], s[0]))
    # 2. check_buttons on the decoded pixels
    real_read, real_rgba = svrio.read, svrio.rgba
    def read(b):
        t = real_read(b); t._b = b; return t
    def rgba(t):
        b = getattr(t, '_b', None)
        if b is None: return real_rgba(t)
        h = hashlib.sha1(b).hexdigest()
        if h not in DEC: DEC[h] = pvn_decode.svr_leaf(pvrtex.leaf_svr(b, vq, 'btn'))[0]
        return DEC[h]
    svrio.read, svrio.rgba = read, rgba
    spec = importlib.util.spec_from_file_location('check_buttons', os.path.join(HERE, '..', 'buttons', 'check_buttons.py'))
    cb = importlib.util.module_from_spec(spec); spec.loader.exec_module(cb)
    cb.svrio.read, cb.svrio.rgba = read, rgba
    # outside the prompts: exact, but T8 ones by 5 of 255, since the substitute's own palette was cut to 128 colours (pal128)
    exactly = cb.off
    cb.off = lambda a0, a1, t: seen_off(a0, a1, 5) if hashlib.sha1(t._b).hexdigest() in T8 else exactly(a0, a1, t)
    rc = cb.main(os.path.abspath(assets), os.path.abspath(os.path.join(out, 'sheets')))
    for x in bad[:20]: print('FAIL', x)
    print('check_btn_pvn: %s (%d leaf failures, check_buttons exit %d)' % ('FAIL' if bad or missed or rc else 'PASS', len(bad), rc))
    return 1 if bad or missed or rc else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
