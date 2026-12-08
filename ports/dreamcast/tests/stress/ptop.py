"""Stress blob -> per scene, vertices by list decision of their mesh state (host; same rule as src/pvr/gs_pvr.c
build_state with the stress harness's TEX0: MODULATE, TCC 1): alpha tests that cannot fail (OP), PT kept by the texel
alpha level (PVN1 record flags FL_AMIN; PAL4: level of the CLUT entries the texels use) or by a vertex alpha, TR.

usage: python3 -B tests/stress/ptop.py build-pvr/stress/scenes.bin"""
import struct, sys, collections
import numpy as np
b = open(sys.argv[1], 'rb').read()
h = struct.unpack_from('<4s15I', b)
_, ver, nsc, ntex, nmesh, nbat, nvert, sc_off, tx_off, me_off, ba_off, ve_off, le_off, le_len, vm_off, nvmc = h
V = np.frombuffer(b, dtype=[('p', '<f4', 5), ('c', '<u4')], count=nvert, offset=ve_off)
va = (V['c'] >> 24) & 255
def tex_level(ti):
    lo_ = struct.unpack_from('<I', b, tx_off + 440 * ti)[0]; p = le_off + lo_
    mg, chk, blk, span = struct.unpack_from('<IIiI', b, p)
    if mg != 0x314E5650: return 'nopvn', 0
    q = p + blk; nrec, doff = struct.unpack_from('<II', b, q)
    recs = [struct.unpack_from('<3I4B4I', b, q + 16 + 32 * i) for i in range(nrec)]
    t = [r for r in recs if r[3] == 1]
    if not t: return 'notex', 0
    r = t[0]; fl = r[6]; fmt = r[7]; aux = r[10]
    if (fmt >> 27) & 7 == 5 and aux & 0x10000:        # PAL4: level from the CLUT entries the texels use
        c = [x for x in recs if x[3] == 2]
        if not c or not c[0][9]: return 'pal4?', 0
        e = np.frombuffer(b, '<u4', count=16, offset=q + c[0][8]) >> 24
        m = aux & 0xFFFF; used = e[[i for i in range(16) if m >> i & 1]]
        return 'pal4', 2 if (used == 255).all() else 1 if (used > 0).all() else 0
    return ('pal8' if (fmt >> 27) & 7 == 6 else 'direct'), (fl >> 6) & 3
for s in range(nsc):
    name, m0, nm, t0, nu, nt = struct.unpack_from('<24s5I', b, sc_off + 76 * s)
    name = name.split(b'\0')[0].decode()
    agg = collections.Counter(); why = collections.Counter()
    for m in range(m0, m0 + nm):
        ti, tr, test, alpha, b0, nb = struct.unpack_from('<iIIIII', b, me_off + 40 * m)
        bt = [struct.unpack_from('<III', b, ba_off + 12 * k) for k in range(b0, b0 + nb)]
        nv = sum(x[1] for x in bt)
        amin = min(int(va[x[0]:x[0] + x[1]].min()) for x in bt) if bt else 255
        ate, atst, aref = test & 1, (test >> 1) & 7, (test >> 4) & 255
        if tr: k = 'TR (blend)'
        elif not ate: k = 'OP (no ATE)'
        elif atst not in (5, 6, 7): k = 'PT atst %d' % atst
        else:
            need = aref if atst == 5 else aref + 1
            kind, lv = tex_level(ti) if ti >= 0 else ('untex', 2)
            tmin = 0x80 if lv == 2 else lv
            if need == 0: vmin = 0
            elif ti < 0: vmin = need
            elif tmin: vmin = (need * 128 + tmin - 1) // tmin
            else: vmin = 256
            if vmin > 255: k = 'PT: %s texel alpha level %d < need %d' % (kind, lv, need)
            elif amin < vmin: k = 'PT: vertex alpha %d < %d (%s lv %d)' % (amin, vmin, kind, lv)
            else: k = 'OP: alpha test cannot fail (%s lv %d, need %d)' % (kind, lv, need)
        agg[k] += nv
    tot = sum(agg.values())
    print('== %s: %d verts' % (name, tot))
    for k, n in agg.most_common(): print('  %6.1f%% %7d  %s' % (100.0 * n / tot, n, k))
