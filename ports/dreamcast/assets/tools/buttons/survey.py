#!/usr/bin/env python3
"""Find PS2 controller prompts in the extracted assets by CONTENT (run from ports/dreamcast/assets).

usage: survey.py [OUTDIR]   (default ../build-buttons/survey; incremental: per-sha1 results cached in OUTDIR)

1. Textures (every unique SVR, sha1 list from converted/svr_index.tsv, so the 726 MB tree is not re-hashed):
   a. face buttons: connected opaque components of icon size, mostly a dark disc carrying a saturated PS2 symbol
      colour (hues measured on cp_ps2_qte00: circle ~0 deg, cross ~217, triangle ~149, square ~317);
   b. other PS2 icons (L1, R1, START, D-pad, left stick): pixel match against reference crops cut from the base
      ui_key sheets (REF_TEX), found by searching an opaque row of the reference, then comparing the whole crop.
2. Text: every .fte atlas glyph is compared (normalised cross-correlation of 24x24 alpha) with reference glyphs
   (PS2 circle / square / triangle and the letters R, L, 1, 2, 3 from the English/French tutorial atlases; the cross
   is drawn from the circle's box and stroke). Every .fco cell using a symbol glyph or an L/R+digit pair is listed.
Outputs: textures.csv, glyphs.csv, cells.csv, tex_sheet_NN.png, glyph_sheet.png (+ tex_cache.tsv, fte_cache.tsv)."""
import csv, hashlib, json, os, sys, collections
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import svrio, fcofte, fcorender

OUT = sys.argv[1] if len(sys.argv) > 1 else '../build-buttons/survey'
UNP = 'extracted/oneps2/unpacked/'
SYM = {'circle': 0.0, 'cross': 217.0, 'triangle': 149.0, 'square': 317.0}
# reference crops of the non-face PS2 icons: base texture sha1 prefix, x, y, w, h (ui_key_00 / ui_key_01 / ui_key_04)
REF_TEX = {'L1': ('85a097022e', 0, 76, 32, 16), 'R1': ('85a097022e', 0, 108, 32, 16),
           'START': ('001bd837a5', 6, 11, 24, 20), 'DPAD': ('001bd837a5', 42, 8, 21, 21),
           'LSTICK': ('aed7f34da5', 6, 6, 25, 24)}
TUT = 'evil_start_timetable.one/start_evil.one.d/tutorial_ps2.one.d/tutorial_ps2_text'
REF_GLYPH = {'circle': ('4666_', 3), 'square': ('4666_', 17), 'triangle': ('4666_', 36), 'R': ('4666_', 34),
             '1': ('4666_', 35), '2': ('4666_', 41), '3': ('4666_', 30), 'L': ('0748_', 46)}
SYMBOLS = ('circle', 'cross', 'square', 'triangle')
MONO_V = 4
TEXT_V = 3
PAIR_THR = 0.75   # L/R letter right before a digit: the Japanese full-width R scores 0.81 (vs L 0.25)
# font symbol acceptance (soft score, ink height / 90th-percentile ink height of the table), measured on the
# candidates: katakana 'mu' scores 0.79-0.84 as a triangle, lower-case o 0.80-0.83 and the degree sign 0.75 as a
# circle (at 0.25-0.71 of the line height), kanji 'kai' 0.76 as a square; real symbols 0.82-1.00
SYM_RULE = {'circle': (0.80, 0.8), 'square': (0.80, 0.6), 'triangle': (0.90, 0.5), 'cross': (0.90, 0.5)}
SYM_THR, LET_THR = 0.70, 0.90   # measured: thin baked symbols 0.77-0.92, other font glyphs <= 0.54 (soft)
NG = 24

def hsv(a):
    rgb = a[..., :3].astype(np.float32) / 255
    mx, mn = rgb.max(2), rgb.min(2); d = np.maximum(mx - mn, 1e-6)
    r, g, b = rgb[..., 0], rgb[..., 1], rgb[..., 2]
    h = np.where(mx == r, ((g - b) / d) % 6, np.where(mx == g, (b - r) / d + 2, (r - g) / d + 4)) * 60
    s = np.where(mx > 0, (mx - mn) / np.maximum(mx, 1e-6), 0)
    return h, s, mx

def label(mask):
    """connected components (8-neighbour) of a boolean mask: run-length union-find, O(runs)"""
    h, w = mask.shape
    parent = [0]
    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]; x = parent[x]
        return x
    runs_prev, lab = [], np.zeros((h, w), np.int32)
    allruns = []
    for y in range(h):
        row = mask[y]
        if not row.any(): runs_prev = []; continue
        d = np.diff(np.concatenate(([0], row.view(np.int8), [0])))
        st, en = np.nonzero(d == 1)[0], np.nonzero(d == -1)[0]
        cur = []
        for a, b in zip(st.tolist(), en.tolist()):
            l = len(parent); parent.append(l)
            for pa, pb, pl in runs_prev:
                if pa <= b and pb >= a:          # 8-connectivity: overlap of [a-1, b] with [pa, pb-1]
                    ra, rb = find(l), find(pl)
                    if ra != rb: parent[max(ra, rb)] = min(ra, rb)
            cur.append((a, b, l)); allruns.append((y, a, b, l))
        runs_prev = cur
    for y, a, b, l in allruns: lab[y, a:b] = find(l)
    return lab

def faces(a):
    al = a[..., 3]
    lab = label(al > 96)
    out = []
    ids, counts = np.unique(lab[lab > 0], return_counts=True)
    h, s, v = hsv(a)
    for i, n in zip(ids, counts):
        if n < 60: continue
        ys, xs = np.nonzero(lab == i)
        x0, x1, y0, y1 = xs.min(), xs.max() + 1, ys.min(), ys.max() + 1
        bw, bh = x1 - x0, y1 - y0
        if not (10 <= bw <= 96 and 10 <= bh <= 96 and 0.7 <= bw / bh <= 1.45): continue
        m = lab == i
        dark = (m & (v < 0.32)).sum() / n
        symm = m & (s > 0.4) & (v > 0.35)
        ns = symm.sum()
        if dark < 0.3 or ns < 0.02 * n: continue
        hh = h[symm]
        best, bd = None, 1e9
        for k, c in SYM.items():
            d = np.minimum(np.abs(hh - c), 360 - np.abs(hh - c))
            sc = np.median(d)
            if sc < bd: best, bd = k, sc
        if bd > 25: continue
        out.append([int(x0), int(y0), int(bw), int(bh), best, round(float(dark), 2)])
    return out

def mono(a, grefs):
    """white outline PS2 symbols baked into ordinary textures (e.g. QTE legends): alpha shape vs the font refs"""
    lab = label(a[..., 3] > 96)
    ids, counts = np.unique(lab[lab > 0], return_counts=True)
    h, s, v = hsv(a); out = []
    for i, n in zip(ids, counts):
        if n < 30: continue
        ys, xs = np.nonzero(lab == i)
        x0, x1, y0, y1 = xs.min(), xs.max() + 1, ys.min(), ys.max() + 1
        bw, bh = x1 - x0, y1 - y0
        if not (10 <= bw <= 96 and 10 <= bh <= 96 and 0.7 <= bw / bh <= 1.45): continue
        m = lab == i
        if (m & (s < 0.25) & (v > 0.7)).sum() < 0.7 * n: continue
        kind, sc = classify(np.where(m[y0:y1, x0:x1], a[y0:y1, x0:x1, 3], 0).astype(np.uint8), grefs)
        if kind and sc >= SYM_THR: out.append([int(x0), int(y0), int(bw), int(bh), 'mono_' + kind, round(sc, 3)])
    return out

# ---- scale-tolerant detectors (2026-12-22): the reference matches above need the ui_key sizes (32x16 caps, 25x24
# stick). The action-announce sheets of the stages (cp_ev_aa01 / cp_so_aa01: 78x31 caps, cp_ev_aa_ps201 / 202: 38x33
# sticks) carry the same art at another size and passed both the survey and the audit.
CAP_LET, CAP_DIG = 0.80, 0.70   # letter / digit score; measured over all unique SVRs: see docs/BUTTONS.md
ICON_THR = 0.84                 # luminance correlation of a component with a stick / START / D-pad reference
ICON_REFS = [('LSTICK', 'aed7f34da5', 6, 6, 25, 24), ('START', '001bd837a5', 6, 11, 24, 20), ('DPAD', '001bd837a5', 42, 8, 21, 21)]
STICK_SHEETS = ('ad0bff0396', '8806fda9d8', 'eb932f5020')   # bcp_sso_08 / _10, cp_ev_aa_ps201: tilt frames ('L' dome)
CAP_REFS = [('df65a9ddcd', 'R1'), ('a7981b07bf', 'L1')]     # cp_ev_aa01 / cp_so_aa01: letters of the big caps

def lumi(c):
    c = c.astype(np.float32)
    return ((c[..., 0] * 0.299 + c[..., 1] * 0.587 + c[..., 2] * 0.114) * c[..., 3] / 255).astype(np.uint8)

def boxes(mask, n0):
    """(x, y, w, h, pixels, label) of the components of a mask with at least n0 pixels, and the label map"""
    lab = label(mask); ys, xs = np.nonzero(lab)
    if not len(ys): return [], lab
    ll = lab[ys, xs]; o = np.argsort(ll, kind='stable'); ll, ys, xs = ll[o], ys[o], xs[o]
    cut = np.flatnonzero(np.diff(ll)) + 1; out = []
    for yy, xx, l in zip(np.split(ys, cut), np.split(xs, cut), ll[np.r_[0, cut]]):
        if len(yy) >= n0:
            out.append((int(xx.min()), int(yy.min()), int(np.ptp(xx)) + 1, int(np.ptp(yy)) + 1, len(yy), int(l)))
    return out, lab

_cr = None
def cap_refs(paths=None):
    """{'L' / 'R' / '1' / '2' / '3': [sharp vectors]}: the tutorial font's letters + the big caps' own"""
    global _cr
    if _cr is None:
        paths = paths or load_index(); g = glyph_refs()[0]
        _cr = {k: [g[k][0]] for k in 'LR123'}
        for pre, txt in CAP_REFS:
            a = svrio.rgba(svrio.read(open(UNP + paths[next(s for s in paths if s.startswith(pre))][0], 'rb').read()))
            mx = a[..., :3].max(2); m = (mx > 140) & (a[..., 3] > 96)
            m[:, :3] = False; bs, lab = boxes(m, 6)
            bs = [b for b in bs if 10 <= b[3] <= 18 and b[1] < 16 and b[0] < 60 and b[2] < 16]
            for ch, (x, y, w, h, n, l) in zip(txt, sorted(bs)):
                _cr[ch].append(norm(np.where(lab[y:y + h, x:x + w] == l, mx[y:y + h, x:x + w], 0).astype(np.uint8)))
    return _cr

def caps(a):
    """shoulder-button captions at any size: a bright L or R directly left of a bright 1 / 2 / 3 of the same height,
    on an opaque dark plate; the rect is the plate's component (alpha > 0). Read glyph by glyph, so the plate's shape, glow and neighbours do not matter."""
    al = a[..., 3] > 96
    mx = a[..., :3].max(2).astype(np.int16); mn = a[..., :3].min(2).astype(np.int16)
    out, refs, plates = [], cap_refs(), None
    for thr in (140, 178):          # small captions are antialiased: two ink thresholds
        ink_ = al & (mx > thr) & (mx - mn < 0.25 * mx)
        if ink_.sum() < 12: continue
        bs, lab = boxes(ink_, 6)
        bs = [b for b in bs if 6 <= b[3] <= 64 and b[2] <= b[3] * 1.2]
        for L in bs:
            for D in bs:
                gap = D[0] - (L[0] + L[2])
                if D is L or not (0 <= gap <= 0.7 * L[3]) or abs(D[1] - L[1]) > 0.15 * L[3] + 1 or abs(D[3] - L[3]) > 0.15 * L[3] + 1: continue
                g = []
                for (x, y, w, h, n, l), ks in ((L, 'LR'), (D, '123')):
                    v = norm(np.where(lab[y:y + h, x:x + w] == l, mx[y:y + h, x:x + w], 0).astype(np.uint8))
                    g.append(max((float(v @ rv), k) for k in ks for rv in refs[k]) if v is not None else (0, ''))
                if g[0][0] < CAP_LET or g[1][0] < CAP_DIG: continue
                m = max(2, L[3] // 4)
                x0, y0, x1, y1 = L[0] - m, min(L[1], D[1]) - m, D[0] + D[2] + m, max(L[1] + L[3], D[1] + D[3]) + m
                if x0 < 0 or y0 < 0 or x1 > a.shape[1] or y1 > a.shape[0]: continue
                rest = ~(ink_[y0:y1, x0:x1]); dark = al[y0:y1, x0:x1] & (mx[y0:y1, x0:x1] < 100)
                if (dark & rest).sum() < 0.6 * rest.sum(): continue
                if plates is None: plates = boxes(a[..., 3] > 0, 300)[0]
                p = [b for b in plates if b[0] <= x0 and b[1] <= y0 and b[0] + b[2] >= x1 and b[1] + b[3] >= y1 and b[3] <= 4 * (y1 - y0)]
                if p: x0, y0, x1, y1 = p[0][0], p[0][1], p[0][0] + p[0][2], p[0][1] + p[0][3]
                r = [x0, y0, x1 - x0, y1 - y0, g[0][1] + g[1][1], round(min(g[0][0], g[1][0]), 2)]
                if not any(q[4] == r[4] and abs(q[0] - r[0]) < 4 and abs(q[1] - r[1]) < 4 for q in out): out.append(r)
    return out

_ir = None
def icon_refs(paths=None):
    global _ir
    if _ir is None:
        paths = paths or load_index(); _ir = []
        dec = lambda pre: svrio.rgba(svrio.read(open(UNP + paths[next(s for s in paths if s.startswith(pre))][0], 'rb').read()))
        for k, pre, x, y, w, h in ICON_REFS:
            c = dec(pre)[y:y + h, x:x + w]; _ir.append((k, norm(lumi(c)), w / h))
        for pre in STICK_SHEETS:
            a = dec(pre)
            for x, y, w, h, n, l in boxes(a[..., 3] > 96, 600)[0]:
                if h >= 30 and w < 1.4 * h: _ir.append(('LSTICK', norm(lumi(a[y:y + h, x:x + w])), w / h))
    return _ir

def icons_any(a, thr=ICON_THR):
    """stick / START / D-pad icons at any size (14-96 px): luminance shape of every opaque component, dark art only"""
    out = []
    bs, lab = boxes(a[..., 3] > 96, 90)
    parts = []                      # frames of a strip that touch each other are one component: cut it in equal parts
    for x, y, w, h, n, l in bs:
        k = int(round(w / (1.12 * h)))
        parts += [(x + w * i // k, y, w * (i + 1) // k - w * i // k, h, n, l) for i in range(k)] if 2 <= k <= 8 else [(x, y, w, h, n, l)]
    for x, y, w, h, n, l in parts:
        if not (14 <= w <= 96 and 12 <= h <= 96): continue
        c = a[y:y + h, x:x + w]; m = lab[y:y + h, x:x + w] == l
        if m.sum() < 90: continue
        mx = c[..., :3].max(2).astype(np.int16)[m]; mn = c[..., :3].min(2).astype(np.int16)[m]
        if (mx < 110).mean() < 0.45 or (mx - mn > 60).mean() > 0.25: continue      # dark, unsaturated
        v = norm(np.where(m, lumi(c), 0).astype(np.uint8))
        if v is None: continue
        sc, k = max(((float(v @ rv), k) for k, rv, ra in icon_refs() if 0.8 <= w / h / ra <= 1.25), default=(0, ''))
        if sc >= thr: out.append([x, y, w, h, k, round(sc, 2)])
    return out

def premul(a):
    return a[..., :3].astype(np.int32) * a[..., 3:].astype(np.int32) // 255

def ref_needle(c):
    """longest opaque horizontal run of the crop (row, x, bytes): exact-search key"""
    best = (0, 0, 0, 0)
    for y in range(c.shape[0]):
        op = np.concatenate(([0], (c[y, :, 3] == 255).view(np.int8), [0]))
        d = np.diff(op); st, en = np.nonzero(d == 1)[0], np.nonzero(d == -1)[0]
        for s_, e_ in zip(st, en):
            if e_ - s_ > best[0]: best = (e_ - s_, y, s_, e_)
    n, y, s_, e_ = best
    return y, s_, c[y, s_:e_].tobytes()

def ref_matches(a, refs):
    H, W = a.shape[:2]
    buf = a.tobytes(); out = []
    for name, (crop, ny, nx, needle, pc) in refs.items():
        ch, cw = crop.shape[:2]; p = buf.find(needle); seen = set()
        while p >= 0:
            if p % 4 == 0:
                q = p // 4; x, y = q % W - nx, q // W - ny
                if 0 <= x and 0 <= y and x + cw <= W and y + ch <= H and (x, y) not in seen:
                    seen.add((x, y))
                    diff = np.abs(premul(a[y:y + ch, x:x + cw]) - pc).mean()
                    if diff < 6: out.append([x, y, cw, ch, name, round(float(diff), 2)])
            p = buf.find(needle, p + 1)
    return out

def load_index():
    lines = open('converted/svr_index.tsv').read().splitlines()[1:]
    paths = collections.defaultdict(list)
    for ln in lines:
        s, p = ln.split('\t'); paths[s].append(p)
    return paths

def tex_refs(paths):
    refs = {}
    for name, (pre, x, y, w, h) in REF_TEX.items():
        sha = next(s for s in paths if s.startswith(pre))
        a = svrio.rgba(svrio.read(open(UNP + paths[sha][0], 'rb').read()))
        c = a[y:y + h, x:x + w].copy()
        ny, nx, needle = ref_needle(c)
        refs[name] = (c, ny, nx, needle, premul(c))
    return refs

def load_cache(fn):
    d = {}
    if os.path.exists(fn):
        for ln in open(fn):
            k, _, v = ln.rstrip('\n').partition('\t')
            try: d[k] = json.loads(v)
            except ValueError: pass            # torn last line of a killed run: recomputed
    return d

def survey_textures(paths):
    cache_fn = os.path.join(OUT, 'tex_cache.tsv')
    cache = load_cache(cache_fn)
    refs = tex_refs(paths)
    grefs = {k: v for k, v in glyph_refs()[0].items() if k in SYMBOLS}
    import re
    # MONO_V: version of the white-symbol detector; cached entries without it only rerun that detector
    todo = [s for s in sorted(paths) if s not in cache or ('error' not in cache[s] and cache[s].get('mono') != MONO_V)]
    print('svr unique', len(paths), 'cached', len(cache), 'todo', len(todo), flush=True)
    with open(cache_fn, 'a') as cf:
        for k, sha in enumerate(todo):
            old = cache.get(sha)
            try:
                b = open(UNP + paths[sha][0], 'rb').read()
                t = svrio.read(b)
                a = svrio.rgba(t)
                op = a[..., 3] > 96
                mx = a[..., :3].max(2).astype(np.int16); mn = a[..., :3].min(2).astype(np.int16)
                if old is None:
                    res = {'w': t.w, 'h': t.h, 'pf': t.pf, 'df': t.df, 'icons': []}
                    if op.sum() >= 60:
                        sym = op & (mx > 89) & (mx - mn > 0.4 * mx)
                        if sym.sum() >= 12 and (op & (mx < 82)).sum() >= 60: res['icons'] += faces(a)
                        res['icons'] += ref_matches(a, refs)
                else:
                    res = dict(old); res['icons'] = [i for i in old['icons'] if not i[4].startswith(('mono_', 'any_'))]
                stem = re.sub(r'_\d{3}\.svr$', '', UNP + paths[sha][0])
                atlas = ci(os.path.dirname(stem), os.path.basename(stem) + '.fte') is not None
                wh = op & (mx > 178) & (mx - mn < 0.25 * mx)
                if not atlas and wh.sum() >= 40: res['icons'] += mono(a, grefs)
                ov = lambda p, q: p[0] < q[0] + q[2] and q[0] < p[0] + p[2] and p[1] < q[1] + q[3] and q[1] < p[1] + p[3]
                if not atlas:                # the same caps / sticks at any other size: 'any_<kind>'
                    res['icons'] += [[x, y, w, h, 'any_' + kd, sc] for x, y, w, h, kd, sc in caps(a) + icons_any(a)
                                     if not any(ov(i, (x, y, w, h)) for i in res['icons'])]
                res['mono'] = MONO_V
                if res['icons']: res['roundtrip'] = int(svrio.write(t) == b)
            except Exception as e:
                res = {'error': repr(e)[:120]}
            cf.write(sha + '\t' + json.dumps(res, default=lambda o: o.item()) + '\n'); cache[sha] = res
            if k % 500 == 499: cf.flush(); print('  tex', k + 1, flush=True)
    rows = []
    for sha in sorted(paths):
        r = cache.get(sha, {})
        for x, y, cw, ch, kind, q in r.get('icons', []):
            p0 = paths[sha][0]
            rows.append([sha, len(paths[sha]), int(p0.split('_')[0]), p0, r['w'], r['h'], r['pf'], hex(r['df']), r.get('roundtrip', ''), x, y, cw, ch, kind, q])
    with open(os.path.join(OUT, 'textures.csv'), 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['sha1', 'refs', 'first_afs', 'example_path', 'w', 'h', 'pf', 'df', 'roundtrip', 'x', 'y', 'cw', 'ch', 'ps2_button', 'score'])
        w.writerows(rows)
    errs = sum(1 for r in cache.values() if 'error' in r)
    hit = sorted({r[0] for r in rows})
    print('textures with prompts', len(hit), 'icons', len(rows), 'decode errors', errs, flush=True)
    tex_sheets(paths, cache, hit)
    return rows

def tex_sheets(paths, cache, hit):
    tiles = []
    for sha in hit:
        a = svrio.rgba(svrio.read(open(UNP + paths[sha][0], 'rb').read()))
        im = Image.fromarray(a, 'RGBA')
        sc = max(1, min(4, 256 // max(im.size)))
        bg = Image.new('RGBA', im.size, (70, 70, 120, 255)); bg.alpha_composite(im)
        bg = bg.resize((im.width * sc, im.height * sc), Image.NEAREST)
        d = ImageDraw.Draw(bg)
        for x, y, cw, ch, k, _ in cache[sha]['icons']:
            d.rectangle([x * sc, y * sc, (x + cw) * sc - 1, (y + ch) * sc - 1], outline=(255, 255, 0, 255))
            d.text((x * sc + 1, y * sc + 1), k[:3], fill=(255, 255, 0, 255))
        t = Image.new('RGBA', (max(270, bg.width + 4), bg.height + 16), (0, 0, 0, 255))
        t.paste(bg, (2, 2)); ImageDraw.Draw(t).text((2, bg.height + 3), '%s %s' % (sha[:8], paths[sha][0].split('/')[-1][:30]), fill=(255, 255, 255, 255))
        tiles.append(t)
    sheet_grid(tiles, 'tex_sheet_%02d.png')

def sheet_grid(tiles, pat, per=12, cols=4):
    for k in range(0, len(tiles), per):
        grp = tiles[k:k + per]
        rows_ = [grp[i:i + cols] for i in range(0, len(grp), cols)]
        W = max(sum(x.width + 2 for x in r) for r in rows_)
        H = sum(max(x.height for x in r) + 2 for r in rows_)
        sheet = Image.new('RGBA', (W, H), (0, 0, 0, 255)); yy = 0
        for r in rows_:
            xx = 0
            for x in r: sheet.paste(x, (xx, yy)); xx += x.width + 2
            yy += max(x.height for x in r) + 2
        sheet.save(os.path.join(OUT, pat % (k // per)))

# ---------------------------------------------------------------- text
_ls = {}
def ci(d, name):
    """case-insensitive file lookup (the game's file names differ in case from the .fte texture names)"""
    p = os.path.join(d, name)
    if os.path.exists(p): return p
    if d not in _ls: _ls[d] = {f.lower(): f for f in os.listdir(d)}
    f = _ls[d].get(name.lower())
    return os.path.join(d, f) if f else None

def atlases_for(fte_path, fte):
    d = os.path.dirname(fte_path)
    return [svrio.rgba(svrio.read(open(ci(d, n + '.svr'), 'rb').read())) for n, _, _ in fte['tex']]

def glyph_alpha(atl, box):
    t, x0, y0, x1, y1 = box
    if x0 is None or x1 <= x0 or y1 <= y0: return None
    return atl[t][y0:y1, x0:x1, 3]

def ink(al, thr=24):
    """crop an alpha map to its ink bbox (glyph cells carry advance padding)"""
    ys, xs = np.nonzero(al > thr)
    return al[ys.min():ys.max() + 1, xs.min():xs.max() + 1] if len(ys) else al[:0, :0]

def norm(al, soft=False):
    """zero-mean unit vector of an alpha map padded to a square. sharp: 24x24 (font vs same font: letters/digits);
    soft: 48x48 + gaussian 3 -> 16x16, tolerant to stroke width (font symbols vs thin baked outlines)"""
    if al.size == 0: return None
    h, w = al.shape; s = max(h, w)
    sq = np.zeros((s, s), np.uint8); sq[(s - h) // 2:(s - h) // 2 + h, (s - w) // 2:(s - w) // 2 + w] = al
    if soft:
        im = Image.fromarray(sq).resize((48, 48), Image.BILINEAR).filter(ImageFilter.GaussianBlur(3))
        v = np.asarray(im.resize((16, 16), Image.BOX), np.float32).ravel()
    else:
        v = np.asarray(Image.fromarray(sq).resize((NG, NG), Image.BOX), np.float32).ravel()
    v = v - v.mean(); n = np.linalg.norm(v)
    return v / n if n > 0 else None

def glyph_refs():
    refs, raw = {}, {}
    for k, (pre, gi) in REF_GLYPH.items():
        p = UNP + pre + TUT + '.fte'
        fte = fcofte.read_fte(open(p, 'rb').read())
        al = glyph_alpha(atlases_for(p, fte), fcorender.glyph_boxes(fte)[gi])
        al = ink(al); raw[k] = al; refs[k] = (norm(al), norm(al, True), al.shape[1] / al.shape[0])
    # cross: two diagonals in the circle's box with the circle's stroke width (area / perimeter of the ring)
    c = raw['circle']; h, w = c.shape
    stroke = max(1.0, (c > 128).sum() / (np.pi * (min(h, w) - 2)))
    S = 8; im = Image.new('L', (w * S, h * S), 0); d = ImageDraw.Draw(im); m = S * (stroke / 2 + 1)
    for a_, b_ in (((m, m), (w * S - m, h * S - m)), ((w * S - m, m), (m, h * S - m))):
        d.line([a_, b_], fill=255, width=int(stroke * S))
    x = ink(np.asarray(im.resize((w, h), Image.BOX), np.uint8))
    refs['cross'] = (norm(x), norm(x, True), x.shape[1] / x.shape[0]); raw['cross'] = x
    return refs, raw

def classify(al, refs):
    """best reference for a glyph alpha map: symbols by the soft score (>= SYM_THR), else letters/digits by the
    sharp score; returns (kind, score) - callers apply the thresholds"""
    al = ink(al)
    if al.size == 0 or al.shape[0] < 3: return None, 0.0
    v, vs = norm(al), norm(al, True)
    if v is None: return None, 0.0
    asp = al.shape[1] / al.shape[0]
    best = {True: (None, 0.0), False: (None, 0.0)}
    for k, (rv, rs, ra) in refs.items():
        if not (0.75 <= asp / ra <= 1.33): continue
        sym = k in SYMBOLS
        sc = float((vs @ rs) if sym else (v @ rv))
        if sc > best[sym][1]: best[sym] = (k, sc)
    if best[True][1] >= SYM_THR or best[True][1] >= best[False][1]: return best[True]
    return best[False]

def survey_text():
    refs, raw = glyph_refs()
    fte_paths = sorted(r['extracted_path'] for r in csv.DictReader(open('manifest.csv'))
                       if r['extracted_path'].endswith('.fte') and '/unpacked/' in r['extracted_path'])
    cache_fn = os.path.join(OUT, 'fte_cache.tsv'); cache = load_cache(cache_fn)
    keys = {}
    with open(cache_fn, 'a') as cf:
        for k, p in enumerate(fte_paths):
            fb = open(p, 'rb').read(); fte = fcofte.read_fte(fb)
            h = hashlib.sha1(fb)
            aps = [ci(os.path.dirname(p), n + '.svr') for n, _, _ in fte['tex']]
            if None in aps:                    # atlas names that match no file (1 unused test NPC table): reported
                print('  unresolved atlas', p[len(UNP):], flush=True); continue
            for ap in aps: h.update(open(ap, 'rb').read())
            key = 'v%d:' % TEXT_V + h.hexdigest(); keys[p] = key
            if key in cache: continue
            atl = atlases_for(p, fte); res = []
            boxes = fcorender.glyph_boxes(fte)
            als = [glyph_alpha(atl, b) for b in boxes]
            hs = [ink(a).shape[0] for a in als if a is not None and a.size]
            p90 = float(np.percentile(hs, 90)) if hs else 1.0
            for gi, (box, al) in enumerate(zip(boxes, als)):
                if al is None or al.shape[0] < 6: continue
                kind, sc = classify(al, refs)
                if kind in SYMBOLS: ok = sc >= SYM_RULE[kind][0] and ink(al).shape[0] >= SYM_RULE[kind][1] * p90
                else:
                    ok = kind is not None and sc >= LET_THR
                    if not ok and kind in ('L', 'R') and sc >= PAIR_THR: kind, ok = kind + '?', True
                if ok: res.append([gi, kind, round(sc, 3)] + list(box))
            cache[key] = res; cf.write(key + '\t' + json.dumps(res, default=lambda o: o.item()) + '\n')
            if k % 300 == 299: cf.flush(); print('  fte', k + 1, flush=True)
    grows, crows = [], []
    fte_paths = [p for p in fte_paths if p in keys]
    for p in fte_paths:
        res = cache[keys[p]]
        for gi, kind, sc, *box in res:
            grows.append([p[len(UNP):], keys[p][:12], gi, gi + fcofte.GLYPH0, kind, sc] + box)
        sym = {gi + fcofte.GLYPH0: kind for gi, kind, *_ in res}
        if not sym: continue
        fco = ci(os.path.dirname(p), os.path.basename(p)[:-4] + '.fco')
        if not fco: continue
        d = fcofte.read_fco(open(fco, 'rb').read())
        for gi_, g in enumerate(d['groups']):
            for cj, c in enumerate(g['cells']):
                cs = c['codes']; hits = []
                for i, code in enumerate(cs):
                    kd = sym.get(code)
                    if kd in SYMBOLS: hits.append('%d:%s' % (i, kd))
                    elif kd in ('L', 'R', 'L?', 'R?') and i + 1 < len(cs) and sym.get(cs[i + 1]) in ('1', '2', '3'):
                        hits.append('%d:%s%s' % (i, kd[0], sym[cs[i + 1]]))
                if hits: crows.append([fco[len(UNP):], gi_, cj, c['name'], len(cs), ' '.join(hits)])
    with open(os.path.join(OUT, 'glyphs.csv'), 'w', newline='') as f:
        w = csv.writer(f); w.writerow(['fte', 'key', 'glyph', 'code', 'kind', 'score', 'tex', 'x0', 'y0', 'x1', 'y1']); w.writerows(grows)
    with open(os.path.join(OUT, 'cells.csv'), 'w', newline='') as f:
        w = csv.writer(f); w.writerow(['fco', 'group', 'cell', 'name', 'len', 'hits']); w.writerows(crows)
    nsym = sum(1 for r in grows if r[4] in SYMBOLS)
    print('fte tables', len(fte_paths), 'unique', len(set(keys.values())), 'symbol glyphs', nsym,
          'letter/digit glyphs', len(grows) - nsym, 'cells with prompts', len(crows), flush=True)
    glyph_sheet(fte_paths, keys, cache, raw)

def glyph_sheet(fte_paths, keys, cache, raw):
    """one tile per distinct (kind, bitmap) symbol glyph, references first"""
    tiles, seen = [], set()
    def tile(al, txt):
        im = Image.new('RGBA', (60, 52), (20, 20, 40, 255))
        g = Image.fromarray(al, 'L'); g.thumbnail((40, 34))
        im.paste(Image.new('RGBA', g.size, (255, 255, 255, 255)), (10, 2), g)
        ImageDraw.Draw(im).text((1, 38), txt, fill=(255, 255, 0, 255)); return im
    for k, al in raw.items(): tiles.append(tile(al, 'REF ' + k))
    for p in fte_paths:
        if keys[p] in seen: continue
        seen.add(keys[p]); res = [r for r in cache[keys[p]] if r[1] in SYMBOLS]
        if not res: continue
        fte = fcofte.read_fte(open(p, 'rb').read()); atl = atlases_for(p, fte)
        for gi, kind, sc, *box in res:
            al = glyph_alpha(atl, box); hb = hashlib.sha1(al.tobytes()).hexdigest()
            if hb in seen: continue
            seen.add(hb); tiles.append(tile(al, '%s %.2f' % (kind[:3], sc)))
    cols = 16; rows = (len(tiles) + cols - 1) // cols
    sheet = Image.new('RGBA', (cols * 62, rows * 54), (0, 0, 0, 255))
    for i, t in enumerate(tiles): sheet.paste(t, ((i % cols) * 62, (i // cols) * 54))
    sheet.save(os.path.join(OUT, 'glyph_sheet.png'))

def main():
    os.makedirs(OUT, exist_ok=True)
    what = (sys.argv[2] if len(sys.argv) > 2 else 'tex,text').split(',')
    if 'tex' in what: survey_textures(load_index())
    if 'text' in what: survey_text()

if __name__ == '__main__':
    main()
