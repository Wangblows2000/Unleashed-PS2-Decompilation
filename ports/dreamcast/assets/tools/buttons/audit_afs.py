#!/usr/bin/env python3
"""Dreamcast button-prompt coverage audit of a BUILT DC ONEPS2.AFS (read only; writes only OUT).

usage: audit_afs.py ASSETS DC.AFS OUT [--cal]      (run with the port's tools/memguard.sh; ~7-9 min cold, ~25 s cached)

What the game binds is what the DC AFS stores, so every texture is decoded from its stored leaf through the pvrtex
path (PVN1 level 0 = what the PowerVR2 samples: PAL4/PAL8 via the CLUT record, 16-bit, VQ via its codebook;
tests/pvr/pvn_decode.py), never from the PS2 originals. Detectors (references cut from the PS2 originals, svr.py
decoder with the fixed PSMT4 swizzle):
  face   PS2 face-button discs: dark disc + saturated symbol hue (survey.faces), plus the symbol-fill rule below;
  shape  L1 / R1 caps, START, D-pad, left stick: every opaque component of a reference's size (+-2 px) compared with
         the reference component (mean |premultiplied RGBA| difference, tolerant to 16-bit / VQ storage);
  scaled the same caps / sticks at any size: L / R + digit read glyph by glyph on a dark plate (survey.caps), stick /
         START / D-pad by the luminance shape of a component (survey.icons_any);
  mono   white outline symbols in ordinary textures (survey.mono);
  glyph  font symbols (circle/square/triangle/cross) and letters of every .fte atlas (survey.classify, rules SYM_RULE);
  text   .fco cells that use a symbol glyph, or an L/R glyph before a digit (L1/R1/L2/R2/L3/R3), or (Latin tables)
         the words SELECT / START / analog / stick / DUALSHOCK / PlayStation read through letter references taken
         from the labelled tables of assets/tools/vmutext/glyphs.csv.
Coverage: each hit is matched to the leaf's source (PVN1 svr_id = sha1 prefix of the SVR it was built from;
.fco leaf sha1): 'dc' = leaf built from a buttons/vmutext substitute (a PS2 hit there is a gap inside a covered
texture), 'missed' = built from an original that map.csv replaces (substitution not applied), 'gap' = no plugin
covers the texture/table. Reviewed false positives are listed in audit_allow.csv (texture or table + reason).
Outputs: OUT/audit.csv (every hit), OUT/summary.txt, OUT/sheet_NN.png (crops of every non-allowed hit), caches.
A face / shape / mono hit in a 'gap' leaf that the exact source SVR (svr_id -> inventory, svrio decode) does not show
is allowed as a stored-form artifact (16-bit / VQ / T4-plan baked colours; storage_recheck), listed in the summary.
Exit 1 when a hit is neither 'dc'-clean nor allowed (i.e. any remaining PS2 prompt).
--cal: detector calibration on the known set (prompts.csv originals in their PVN1 form must all be found; their DC
substitutes must yield no PS2 hit inside a prompt window)."""
import collections, csv, hashlib, json, os, re, struct, sys
import numpy as np
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.normpath(os.path.join(HERE, '..', '..', '..'))
for p in (HERE, os.path.join(HERE, '..'), os.path.join(HERE, '..', 'pvrtex'), os.path.join(PORT, 'tests', 'pvr')):
    sys.path.insert(0, p)
_argv, sys.argv = sys.argv, sys.argv[:1]          # survey.py reads sys.argv at import
import survey, svrio, fcofte, fcorender, pvn_decode, pvrtex  # noqa: E402
from check_langalias import decode, leaves  # noqa: E402
sys.argv = _argv

AUDIT_V = 3
SHAPE_THR = 14.0          # mean |premultiplied RGBA| (0-255) to a reference component; calibrated with --cal
SHAPE_TOL = 2
# DC replacement discs are filled with their colour (A red, B blue, X yellow, Y green); a PS2 face disc is dark with a
# thin coloured symbol: reject components whose saturated area exceeds this fraction (measured with --cal)
FACE_FILL_MAX = 0.45
FACE_DISC = (0.55, 0.95)  # component area / bbox area: a disc is ~0.79 (rings and square tiles are rejected)
MONO_INNER_MAX = 0.08     # ink in the central 40% of a ring: PS2 circle is empty, circled A/B/X/Y are not
# words read through the letter references (case-sensitive: the button names are written in capitals; 'select' /
# 'start' as ordinary verbs are not prompts). 'left analog stick' is DualShock wording (two sticks): reported as
# 'wording', the DC pad has one analogue stick.
WORDS = [('SELECT', r'SELECT'), ('L2/R2', r'\b[LR]2\b'), ('L3/R3', r'\b[LR]3\b'), ('L1/R1', r'\b[LR]1\b'),
         ('DUALSHOCK', r'(?i)dualshock'), ('PlayStation', r'(?i)playstation'), ('PS2', r'\bPS2\b'),
         ('wording:left analog stick', r'(?i)left +analog +stick'), ('wording:right stick', r'(?i)right +(analog +)?stick')]
# (' +': space codes only; a line break code is '\n' in the read text, words never continue across it here)
LETTER_THR = 0.90

def afs_table(fn):
    f = open(fn, 'rb'); n = struct.unpack('<I', f.read(8)[4:])[0]
    tab = [struct.unpack('<II', f.read(8)) for _ in range(n)]
    ext = collections.defaultdict(list)
    for i, (o, s) in enumerate(tab):
        if s: ext[(o, s)].append(i)
    return f, ext

def entry_names(assets):
    return {int(r['afs_index']): r['raw_file'] for r in
            csv.DictReader(open(os.path.join(assets, 'extracted/oneps2/afs_entries.csv')))}

# ----------------------------------------------------------------------------------------------- references
def comp_ref(c):
    """largest opaque component of a reference crop -> (crop restricted to its bbox, premultiplied, w, h)"""
    lab = survey.label(c[..., 3] > 96)
    ids, cnt = np.unique(lab[lab > 0], return_counts=True)
    i = ids[cnt.argmax()]; ys, xs = np.nonzero(lab == i)
    r = c[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    return r, pm(r)

def pm(a):
    a = a.astype(np.float32); return np.concatenate([a[..., :3] * a[..., 3:4] / 255, a[..., 3:4]], -1)

def tex_refs():
    paths = survey.load_index(); out = {}
    for name, (pre, x, y, w, h) in survey.REF_TEX.items():
        sha = next(s for s in paths if s.startswith(pre))
        a = svrio.rgba(svrio.read(open(survey.UNP + paths[sha][0], 'rb').read()))
        out[name] = comp_ref(a[y:y + h, x:x + w].copy())
    return out

def letter_refs():
    """char -> [(sharp vector, aspect)] from the labelled vmutext tables (originals, svr.py decoder)"""
    tabs = collections.defaultdict(dict)
    for r in csv.DictReader(open(os.path.join(HERE, '..', 'vmutext', 'glyphs.csv'))):
        tabs[r['table']][int(r['glyph'])] = r['char']
    refs = collections.defaultdict(list)
    for t, gl in tabs.items():
        d = survey.UNP + t                                   # AFS entry dir <id>_<stem>.fco holding <stem>.fte
        fte_p = survey.ci(d, t.split('_', 1)[1][:-4] + '.fte')
        fte = fcofte.read_fte(open(fte_p, 'rb').read())
        atl = survey.atlases_for(fte_p, fte); boxes = fcorender.glyph_boxes(fte)
        for gi, ch in gl.items():
            al = survey.glyph_alpha(atl, boxes[gi])
            if al is None: continue
            al = survey.ink(al)
            v = survey.norm(al)
            if v is not None and al.shape[0] >= 4: refs[ch].append((v, al.shape[1] / al.shape[0]))
    return refs

def read_char(al, lrefs):
    al = survey.ink(al)
    if al.size == 0 or al.shape[0] < 4: return None, 0.0
    v = survey.norm(al)
    if v is None: return None, 0.0
    asp = al.shape[1] / al.shape[0]; best = (None, 0.0)
    for ch, lst in lrefs.items():
        for rv, ra in lst:
            if not (0.7 <= asp / ra <= 1.43): continue
            s = float(v @ rv)
            if s > best[1]: best = (ch, s)
    return best

# ----------------------------------------------------------------------------------------------- detectors
def shape_hits(a, refs, lab=None):
    if lab is None: lab = survey.label(a[..., 3] > 96)
    out = []
    ids = np.unique(lab[lab > 0])
    if not len(ids): return out
    H, W = lab.shape
    objs = {}
    ys, xs = np.nonzero(lab)
    ll = lab[ys, xs]
    order = np.argsort(ll, kind='stable'); ll, ys, xs = ll[order], ys[order], xs[order]
    cut = np.flatnonzero(np.diff(ll)) + 1
    for yy, xx, l in zip(np.split(ys, cut), np.split(xs, cut), ll[np.r_[0, cut]]):
        objs[l] = (xx.min(), yy.min(), xx.max() + 1 - xx.min(), yy.max() + 1 - yy.min())
    P = None
    for name, (rc, rp) in refs.items():
        rh, rw = rc.shape[:2]
        for l, (x0, y0, bw, bh) in objs.items():
            if abs(bw - rw) > SHAPE_TOL or abs(bh - rh) > SHAPE_TOL: continue
            if P is None: P = pm(a)
            best = 1e9
            for dy in range(-1, 2):
                for dx in range(-1, 2):
                    x, y = x0 + dx + (bw - rw) // 2, y0 + dy + (bh - rh) // 2
                    if x < 0 or y < 0 or x + rw > W or y + rh > H: continue
                    best = min(best, float(np.abs(P[y:y + rh, x:x + rw] - rp).mean()))
            if best < SHAPE_THR: out.append([int(x0), int(y0), int(bw), int(bh), 'shape', name, round(best, 2)])
    return out

FACE_HUE_TOL = 32   # survey.faces uses 25 on the 8-bit originals; 16-bit storage moves the square's hue 291 -> 317 by 26

def faces(a):
    """survey.faces with the hue tolerance of the stored (16-bit / VQ) colours"""
    lab = survey.label(a[..., 3] > 96); out = []
    ids, counts = np.unique(lab[lab > 0], return_counts=True)
    h, s, v = survey.hsv(a)
    for i, n in zip(ids, counts):
        if n < 60: continue
        ys, xs = np.nonzero(lab == i)
        x0, x1, y0, y1 = xs.min(), xs.max() + 1, ys.min(), ys.max() + 1
        bw, bh = x1 - x0, y1 - y0
        if not (10 <= bw <= 96 and 10 <= bh <= 96 and 0.7 <= bw / bh <= 1.45): continue
        if not FACE_DISC[0] <= n / float(bw * bh) <= FACE_DISC[1]: continue
        m = lab == i
        dark = (m & (v < 0.32)).sum() / n
        symm = m & (s > 0.4) & (v > 0.35); ns = symm.sum()
        if dark < 0.3 or ns < 0.02 * n: continue
        hh = h[symm]; best, bd = None, 1e9
        for k, c in survey.SYM.items():
            sc = np.median(np.minimum(np.abs(hh - c), 360 - np.abs(hh - c)))
            if sc < bd: best, bd = k, sc
        if bd > FACE_HUE_TOL: continue
        out.append([int(x0), int(y0), int(bw), int(bh), best, round(float(dark), 2)])
    return out

def face_hits(a):
    out = []
    for x0, y0, bw, bh, kind, dark in faces(a):
        c = a[y0:y0 + bh, x0:x0 + bw]
        h, s, v = survey.hsv(c)
        op = c[..., 3] > 96
        fill = float((op & (s > 0.4) & (v > 0.35)).sum()) / max(1, op.sum())
        if fill > FACE_FILL_MAX: continue
        out.append([x0, y0, bw, bh, 'face', kind, round(fill, 2)])
    return out

def tex_detect(a, refs, grefs, atlas):
    op = a[..., 3] > 96
    if op.sum() < 30: return []
    mx = a[..., :3].max(2).astype(np.int16); mn = a[..., :3].min(2).astype(np.int16)
    out = []
    sym = op & (mx > 89) & (mx - mn > 0.4 * mx)
    lab = None
    if sym.sum() >= 12 and (op & (mx < 82)).sum() >= 60: out += face_hits(a)
    if op.sum() >= 60:
        lab = survey.label(op); out += shape_hits(a, refs, lab)
    if not atlas:                 # any size: large caps, small / tilted sticks (a font atlas: glyph + text detectors)
        ov = lambda p, q: p[0] < q[0] + q[2] and q[0] < p[0] + p[2] and p[1] < q[1] + q[3] and q[1] < p[1] + p[3]
        for x, y, w, h, k, sc in survey.caps(a) + survey.icons_any(a):
            if not any(q[4] == 'shape' and ov(q, (x, y, w, h)) for q in out): out.append([x, y, w, h, 'scaled', k, sc])
    wh = op & (mx > 178) & (mx - mn < 0.25 * mx)
    if not atlas and wh.sum() >= 40:
        for x, y, w, h, k, sc in survey.mono(a, grefs):
            if k == 'mono_circle':                       # a ring around a letter / plus is a circled DC or Wii glyph
                c = a[y + h * 3 // 10:y + h * 7 // 10, x + w * 3 // 10:x + w * 7 // 10, 3]
                if c.size and (c > 96).mean() > MONO_INNER_MAX: continue
            out.append([x, y, w, h, 'mono', k[5:], sc])
    return out

def fte_glyphs(fte, atl, grefs_all, lrefs):
    """[glyph, PS2 kind or None, score, letter or None, letter score, tex, x0, y0, x1, y1] of every inked glyph"""
    boxes = fcorender.glyph_boxes(fte)
    als = [survey.glyph_alpha(atl, bx) if bx[1] is not None and bx[0] < len(atl) else None for bx in boxes]
    hs = [survey.ink(x).shape[0] for x in als if x is not None and x.size]
    p90 = float(np.percentile(hs, 90)) if hs else 1.0
    g = []
    for gi, (bx, al) in enumerate(zip(boxes, als)):
        if al is None or al.shape[0] < 4 or al.shape[1] < 1: continue
        kind, sc = survey.classify(al, grefs_all) if al.shape[0] >= 6 else (None, 0.0)
        ok = False
        if kind in survey.SYMBOLS:
            ok = sc >= survey.SYM_RULE[kind][0] and survey.ink(al).shape[0] >= survey.SYM_RULE[kind][1] * p90
        elif kind is not None:
            ok = sc >= survey.LET_THR or (kind in ('L', 'R') and sc >= survey.PAIR_THR)
        ch, cs = read_char(al, lrefs)
        g.append([gi, kind if ok else None, round(sc, 3), ch if cs >= LETTER_THR else None, round(cs, 3)]
                 + [int(v) for v in bx])
    return g

# ----------------------------------------------------------------------------------------------- walk
def svr_rgba(b):
    r = pvn_decode.svr_leaf(b)
    if r is None:
        t = svrio.read(b); return svrio.rgba(t), None
    return r[0], r[2]

def ci_find(names, d, n):
    k = (d + n).lower()
    return names.get(k)

def leaf_sid(b):
    """svr_id of a PVN1 .svr leaf without decoding it (None: not PVN1)"""
    try: o = pvrtex.svr.header(b)[4]
    except Exception: return None
    st = pvn_decode.stub_at(b, o)
    return struct.unpack_from('<I', b, o + st[1] + 8)[0] if st else None

def over_leaf(n, b, overlay, fco_over, seen):
    l = n.lower()
    if l.endswith('.svr') and overlay:
        sid = leaf_sid(b)
        if sid in overlay: seen.add(n); return overlay[sid]
    elif l.endswith('.fco') and fco_over:
        h = hashlib.sha1(b).hexdigest()
        if h in fco_over: seen.add(n); return fco_over[h]
    return b

def walk(assets, afs, out, maps, overlays=(None, None)):
    overlay, fco_over = overlays
    f, ext = afs_table(afs)
    ename = entry_names(assets)
    refs = tex_refs()
    grefs_all, _ = survey.glyph_refs()
    grefs = {k: v for k, v in grefs_all.items() if k in survey.SYMBOLS}
    lrefs = letter_refs()
    cfn = os.path.join(out, 'tex_cache.tsv'); cache = survey.load_cache(cfn)
    gfn = os.path.join(out, 'fte_cache.tsv'); gcache = survey.load_cache(gfn)
    hits, nleaf, ntex, nfte, nfco, unref, nover = [], 0, set(), 0, 0, set(), set()
    cf, gf = open(cfn, 'a'), open(gfn, 'a')
    for (off, size), ids in sorted(ext.items()):
        ent = ename.get(ids[0], str(ids[0]))
        lv = list(leaves(decode(f, off, size)))
        if not lv: lv = [(ent, decode(f, off, size))]
        if overlay or fco_over: lv = [(n, over_leaf(n, b, overlay, fco_over, nover)) for n, b in lv]
        byname = {n.lower(): (n, b) for n, b in lv}
        ftes = [(n, b) for n, b in lv if n.lower().endswith('.fte')]
        atlas_names, page_rx = set(), []
        for n, b in ftes:
            fte = fcofte.read_fte(b); d = n[:n.rfind('/') + 1] if '/' in n else ''
            for tn, _, _ in fte['tex']: atlas_names.add((d + tn + '.svr').lower())
            page_rx.append(re.compile(re.escape(n[:-4].lower()) + r'_\d{3}\.svr$'))
        for n, b in lv:
            nleaf += 1
            if not n.lower().endswith('.svr'): continue
            h = hashlib.sha1(b).hexdigest(); ntex.add(h)
            page = any(rx.match(n.lower()) for rx in page_rx)
            if page and n.lower() not in atlas_names:     # font page no stored .fte references: never drawn
                unref.add(h); continue
            key = 'v%d:%s' % (AUDIT_V, h)
            if key not in cache:
                try:
                    a, sid = svr_rgba(b)
                    res = {'sid': sid, 'w': int(a.shape[1]), 'h': int(a.shape[0]),
                           'hits': tex_detect(a, refs, grefs, n.lower() in atlas_names)}
                except Exception as e:
                    res = {'error': repr(e)[:160]}
                cache[key] = res; cf.write(key + '\t' + json.dumps(res, default=lambda o: o.item()) + '\n')
            r = cache[key]
            if 'error' in r:
                hits.append(dict(ids=ids, entry=ent, leaf=n, kind='error', ps2=r['error'], x='', y='', w='', h='',
                                 score='', sid='', src=h)); continue
            if r['sid'] is not None and maps[0].get(r['sid'], ('',))[0] == 'orig':   # substitution not applied
                hits.append(dict(ids=ids, entry=ent, leaf=n, kind='missed', ps2='PS2 original of a map.csv row', x='',
                                 y='', w='', h='', score='', sid='%08x' % r['sid'], src=h))
            for x, y, w, hh, det, k, sc in r['hits']:
                hits.append(dict(ids=ids, entry=ent, leaf=n, kind=det, ps2=k, x=x, y=y, w=w, h=hh, score=sc,
                                 sid='%08x' % r['sid'] if r['sid'] is not None else '', src=h))
        for n, b in ftes:
            nfte += 1
            fte = fcofte.read_fte(b); d = n[:n.rfind('/') + 1] if '/' in n else ''
            atl_b = [byname.get((d + tn + '.svr').lower()) for tn, _, _ in fte['tex']]
            if None in atl_b:
                hits.append(dict(ids=ids, entry=ent, leaf=n, kind='error', ps2='atlas missing', x='', y='', w='',
                                 h='', score='', sid='', src=hashlib.sha1(b).hexdigest())); continue
            hh = hashlib.sha1(b)
            for _, ab in atl_b: hh.update(ab)
            key = 'v%d:%s' % (AUDIT_V, hh.hexdigest())
            if key not in gcache:
                dec = [svr_rgba(ab) for _, ab in atl_b]
                res = {'sids': [x[1] for x in dec], 'glyphs': fte_glyphs(fte, [x[0] for x in dec], grefs_all, lrefs)}
                gcache[key] = res; gf.write(key + '\t' + json.dumps(res, default=lambda o: o.item()) + '\n')
            res = gcache[key]
            sym = {}
            for gi, kind, sc, ch, cs, *bx in res['glyphs']:
                if kind in survey.SYMBOLS:
                    t = bx[0]; sid = res['sids'][t]
                    hits.append(dict(ids=ids, entry=ent, leaf=n, kind='glyph', ps2=kind, x=bx[1], y=bx[2],
                                     w=bx[3] - bx[1], h=bx[4] - bx[2], score=sc, sid='%08x' % sid if sid is not None else '',
                                     src=atl_b[t][1] and hashlib.sha1(atl_b[t][1]).hexdigest(), glyph=gi, atlas=fte['tex'][t][0]))
                sym[gi + fcofte.GLYPH0] = (kind, ch)
            fco = byname.get((n[:-4] + '.fco').lower())
            if not fco: continue
            nfco += 1
            fb = fco[1]; fh = hashlib.sha1(fb).hexdigest(); dd = fcofte.read_fco(fb)
            if maps[1].get(fh, ('',))[0] == 'orig':
                hits.append(dict(ids=ids, entry=ent, leaf=fco[0], kind='missed', ps2='PS2 original of a map.csv row',
                                 x='', y='', w='', h='', score='', sid='', src=fh))
            for gi_, grp in enumerate(dd['groups']):
                for cj, c in enumerate(grp['cells']):
                    cs = c['codes']; found = []
                    for i, code in enumerate(cs):
                        k = sym.get(code, (None, None))[0]
                        if k in survey.SYMBOLS: found.append('%d:%s' % (i, k))
                        elif k in ('L', 'R') and i + 1 < len(cs) and sym.get(cs[i + 1], (None, None))[0] in ('1', '2', '3'):
                            found.append('%d:%s%s' % (i, k, sym[cs[i + 1]][0]))
                    txt = ''.join('\n' if code == 0 else sym[code][1] or '?' if code in sym else ' ' for code in cs)
                    for wn, rx in WORDS:
                        for m in re.finditer(rx, txt): found.append('%d:%s' % (m.start(), wn))
                    if found:
                        hits.append(dict(ids=ids, entry=ent, leaf=fco[0], kind='text', ps2=' '.join(found), x=gi_, y=cj,
                                         w=c['name'], h=len(cs), score='', sid='', src=fh, text=txt.replace('\n', '|')[:160]))
    cf.close(); gf.close()
    return hits, dict(leaves=nleaf, svr=len(ntex), fte=nfte, fco=nfco, extents=len(ext), unref=len(unref), over=len(nover))

# ----------------------------------------------------------------------------------------------- coverage
def load_maps(assets, bdir=None):
    """sid (u32) -> ('dc', name) for substitutes, ('orig', name) for replaced originals; fco sha1 likewise.
    bdir: buttons output dir to use instead of assets/converted/buttons (--overlay)"""
    sid, fco = {}, {}
    for sub in ('buttons', 'vmutext'):
        fn = os.path.join(bdir if sub == 'buttons' and bdir else os.path.join(assets, 'converted', sub), 'map.csv')
        if not os.path.exists(fn): continue
        for r in csv.DictReader(open(fn)):
            nm = r.get('name', '') or sub
            if r['ext'] == '.svr':
                sid[int(r['out_sha1'][:8], 16)] = ('dc', sub); sid.setdefault(int(r['orig_sha1'][:8], 16), ('orig', sub))
            elif r['ext'] == '.fco':
                fco[r['out_sha1']] = ('dc', sub); fco.setdefault(r['orig_sha1'], ('orig', sub))
    return sid, fco

def load_allow():
    fn = os.path.join(HERE, 'audit_allow.csv'); out = []
    if os.path.exists(fn):
        for r in csv.DictReader(l for l in open(fn) if not l.startswith('#')):
            out.append(r)
    return out

def allowed(h, allow):
    for r in allow:
        if r['kind'] and r['kind'] != h['kind']: continue
        if r['ps2'] and not re.search(r['ps2'], str(h['ps2'])): continue
        if r['match'] and not re.search(r['match'], h['entry'] + '/' + h['leaf'], re.I): continue
        return r['reason']
    return ''

STORAGE = 'stored-form artifact: the exact source SVR has no such hit (16-bit / VQ / baked 4-bit colours)'

def storage_recheck(hits):
    """A face / shape / mono hit in a 'gap' leaf (no plugin covers it, so the leaf was built from the PS2 art itself) is
    rechecked on that art decoded exactly (svr_id -> SVR of the inventory, svrio): no hit of the same detector and
    button there (IoU >= 0.3) = the detector reacts to the stored colours (16-bit / VQ, or a 4-bit texture baked by
    pvrtex's T4 plan), not to a prompt in the art. Such hits are allowed as STORAGE (listed in the summary). 'dc'
    leaves are never rechecked (their source is a substitute; a PS2 hit there stays a gap)."""
    todo = [h for h in hits if not h['allow'] and h['cover'] == 'gap' and h['kind'] in ('face', 'shape', 'scaled', 'mono') and h['sid']]
    if not todo: return
    idx = survey.load_index(); by = collections.defaultdict(list)
    for k in idx: by[k[:8]].append(k)
    refs = tex_refs(); grefs_all, _ = survey.glyph_refs()
    grefs = {k: v for k, v in grefs_all.items() if k in survey.SYMBOLS}
    memo = {}
    for h in todo:
        if h['sid'] not in memo:
            try:
                memo[h['sid']] = [tex_detect(svrio.rgba(svrio.read(open(survey.UNP + idx[k][0], 'rb').read())), refs,
                                             grefs, False) for k in by.get(h['sid'], [])]
            except Exception:
                memo[h['sid']] = []        # source not decodable here: the hit stays
        src = memo[h['sid']]
        box = tuple(int(h[c]) for c in ('x', 'y', 'w', 'h'))
        if src and not any(r[4] == h['kind'] and r[5] == h['ps2'] and iou(box, r[:4]) >= 0.3 for rs in src for r in rs):
            h['allow'] = STORAGE

def classify_hits(hits, maps):
    sid, fco = maps; allow = load_allow()
    for h in hits:
        if h['kind'] == 'text': st = fco.get(h['src'], ('gap',))[0]
        elif h['sid']: st = sid.get(int(h['sid'], 16), ('gap',))[0]
        else: st = 'gap'
        h['cover'] = {'dc': 'dc', 'orig': 'missed'}.get(st, 'gap')
        h['allow'] = allowed(h, allow)
    storage_recheck(hits)
    return hits

# ----------------------------------------------------------------------------------------------- report
COLS = ['cover', 'allow', 'kind', 'ps2', 'ids', 'entry', 'leaf', 'atlas', 'glyph', 'x', 'y', 'w', 'h', 'score', 'sid',
        'src', 'text']

def report(hits, stats, out, f_afs):
    with open(os.path.join(out, 'audit.csv'), 'w', newline='') as fo:
        w = csv.DictWriter(fo, COLS, extrasaction='ignore'); w.writeheader()
        for h in hits:
            h = dict(h); h['ids'] = ' '.join(map(str, h['ids'][:12])) + (' +%d' % (len(h['ids']) - 12) if len(h['ids']) > 12 else '')
            w.writerow(h)
    bad = [h for h in hits if not h['allow']]      # a PS2 hit in a 'dc' leaf is still a remaining prompt
    c = collections.Counter((h['cover'], h['kind'], str(h['ps2']).split(':')[-1] if h['kind'] != 'text' else 'cell')
                            for h in hits if not h['allow'])
    ca = collections.Counter(h['allow'] for h in hits if h['allow'])
    lines = ['DC AFS: %(extents)d extents, %(leaves)d leaves, %(svr)d unique .svr (%(unref)d font pages no stored .fte '
             'references, not scanned), %(fte)d .fte, %(fco)d .fco; overlay substituted %(over)d leaves' % stats,
             'hits: %d (allowed %d, remaining %d)' % (len(hits), sum(ca.values()), len(bad))]
    lines += ['  %-7s %-6s %-12s %d' % (k[0], k[1], k[2], v) for k, v in sorted(c.items())]
    lines += ['  allowed: %s x%d' % (k, v) for k, v in ca.most_common()]
    open(os.path.join(out, 'summary.txt'), 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    return bad

def iou(a, b):
    ax, ay, aw, ah = a; bx, by, bw, bh = b
    ix = max(0, min(ax + aw, bx + bw) - max(ax, bx)); iy = max(0, min(ay + ah, by + bh) - max(ay, by))
    u = aw * ah + bw * bh - ix * iy
    return ix * iy / u if u else 0.0

KIND = {'face': lambda k: k, 'mono': lambda k: k, 'shape': lambda k: k}

def calibrate(assets, out):
    """recall on the known prompts: every prompts.csv 'tex'/'glyph' row of an ORIGINAL texture, decoded from its PVN1
    form (no VQ), must be found by the same detector family with the same PS2 button (IoU >= 0.3)"""
    rows = list(csv.DictReader(open(os.path.join(HERE, 'prompts.csv'))))
    paths = survey.load_index()
    refs = tex_refs(); grefs_all, _ = survey.glyph_refs()
    grefs = {k: v for k, v in grefs_all.items() if k in survey.SYMBOLS}
    by = collections.defaultdict(list)
    for r in rows:
        if r['kind'] in ('tex', 'glyph'): by[r['key']].append(r)
    miss, other, n, worst, hit_tex = [], [], 0, collections.defaultdict(float), set()
    for k, rs in sorted(by.items()):
        p = paths[k][0]; b = open(survey.UNP + p, 'rb').read()
        a = pvn_decode.svr_leaf(pvrtex.leaf_svr(b, None, pvrtex.path_class(survey.UNP + p)))[0]
        tex = [r for r in rs if r['kind'] == 'tex']
        if tex:
            hs = tex_detect(a, refs, grefs, False)
            for r in tex:
                n += 1; rb = tuple(int(r[c]) for c in 'xywh')
                want = r['ps2'] if r['style'] != 'mono' else r['ps2']
                ok = [h for h in hs if iou(rb, h[:4]) >= 0.3]
                if hs: hit_tex.add(k[:10])
                if ok:
                    if ok[0][4] == 'shape': worst[want] = max(worst[want], ok[0][6])
                    if not any(h[5] == want for h in ok): other.append('%s %s %s found as %s' % (k[:10], p.split('/')[-1], want, ok[0][4:6]))
                else: miss.append('%s %s %s %s' % (k[:10], p.split('/')[-1], r['ps2'], rb))
        for r in rs:
            if r['kind'] != 'glyph': continue
            n += 1; x, y, w, h = (int(r[c]) for c in 'xywh')
            if r['ps2'] not in survey.SYMBOLS: continue
            kind, sc = survey.classify(a[y:y + h, x:x + w, 3], grefs_all)
            if kind != r['ps2'] or sc < survey.SYM_RULE[kind][0]:
                hit_tex.discard(k[:10])
                miss.append('%s %s glyph %s -> %s %.2f' % (k[:10], p.split('/')[-1], r['ps2'], kind, sc))
    tmiss = sorted({m.split()[0] for m in miss} - hit_tex)
    print('calibration: %d known prompts in %d textures: %d prompts missed, %d textures missed; worst shape distance %s'
          % (n, len(by), len(miss), len(tmiss), dict(worst)))
    for m in miss: print('  MISS', m)
    for m in other: print('  other kind', m)
    open(os.path.join(out, 'calibration.txt'), 'w').write('known %d missed %d\n' % (n, len(miss)) + ''.join(m + '\n' for m in miss))
    return 1 if tmiss else 0

def overlay_leaves(assets, bdir):
    """--overlay DIR (a gen_buttons output dir, e.g. a candidate prompts.csv): what the build would store with it.
    .svr: original sid (and the sid of the substitute the AFS holds now) -> buttons/afs_plugin.py substitution chained
    into the pvrtex leaf conversion (class 'btn', never VQ); .fco: original / current substitute sha1 -> new substitute"""
    cur = {}
    fn = os.path.join(assets, 'converted', 'buttons', 'map.csv')
    if os.path.exists(fn): cur = {r['orig_sha1']: r['out_sha1'] for r in csv.DictReader(open(fn))}
    svr_o, fco_o = {}, {}
    for r in csv.DictReader(open(os.path.join(bdir, 'map.csv'))):
        k = r['orig_sha1']; b = open(os.path.join(bdir, k + r['ext']), 'rb').read()
        olds = {k, cur.get(k, k)} - {r['out_sha1']}
        if r['ext'] == '.svr':
            if not olds: continue
            leaf = pvrtex.leaf_svr(b, None, 'btn')
            for o in olds: svr_o[int(o[:8], 16)] = leaf
        else:
            for o in olds: fco_o[o] = b
    return svr_o, fco_o

def main(a):
    ov = a[a.index('--overlay') + 1] if '--overlay' in a else None
    if ov: a = [x for x in a if x not in ('--overlay', ov)]; ov = os.path.abspath(ov)
    assets, afs, out = os.path.abspath(a[0]), os.path.abspath(a[1]), os.path.abspath(a[2])
    os.makedirs(out, exist_ok=True); os.chdir(assets)
    pvrtex._hashlib(os.environ.get('PVRTEX_OUT', os.path.join(PORT, 'build-pvr', 'pvrtex')))
    if '--cal' in a: return calibrate(assets, out)
    maps = load_maps(assets, ov)
    hits, stats = walk(assets, afs, out, maps, overlay_leaves(assets, ov) if ov else (None, None))
    hits = classify_hits(hits, maps)
    bad = report(hits, stats, out, afs)
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
