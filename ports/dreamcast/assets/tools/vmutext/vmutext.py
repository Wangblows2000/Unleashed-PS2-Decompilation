#!/usr/bin/env python3
"""Build-time Dreamcast wording for the game's memory-card messages (PS2 "memory card (PS2)" / "MEMORY CARD slot 1" /
"67KB" -> "VMU" / "Controller A, Expansion Socket 1" / VMU blocks). Rewrites copies of the ORIGINAL .fco message
tables (same groups, cells, cell order and run attributes, so the game's string ids and calls are unchanged), adds
glyphs a table lacks to free space of its own atlas (.svr, same size/format/palette) and to its .fte, and writes the
results as converted/vmutext/<orig sha1>.<ext> + map.csv for afs_plugin.py. Nothing happens at runtime.

usage: vmutext.py ASSETS_DIR [--png DIR]       (deterministic; outputs rewritten only when changed)
in : tools/vmutext/wording.csv (tables, rewrite rules, glyph borrowing; no game data), tools/vmutext/glyphs.csv (glyph
     index -> character of each processed table, verified by decoding every cell), src/vmu/vmu_card.h (capacity
     mapping -> block counts; env VMU_CARD_H overrides the path), extracted/oneps2/unpacked/<table>/ (originals, read only)
out: converted/vmutext/<orig sha1>.fco|.fte|.svr, converted/vmutext/map.csv (orig_sha1, ext, out_sha1, name, edits);
     --png DIR: before/after renders of every changed cell (verification only, never tracked)

Text model (fcofte.py): a cell is a list of glyph codes (0 = line break, c >= 10 = glyph c - 10 of the table's .fte;
zero-height glyphs are spaces). A changed cell keeps its leading/trailing codes (blank lines, spaces), its word gap
(the cell's most common run of space codes) and its run attributes (all full-span in the processed cells: the end
index is moved to the new last code). Glyph sizes differ per table and per font class (glyphs that share cells), so
every character is taken from the cell's own class. Fit: each paragraph is re-wrapped (balanced: the narrowest width
with the greedy line count) within the widest original line of the cell (of its group if needed), and the cell may
not get more lines than it had."""
import csv, hashlib, os, re, sys, collections
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'buttons'))
import fcofte, fcorender, svrio

UNP = 'extracted/oneps2/unpacked/'
OUT = 'converted/vmutext'
NB = '~'          # no-break space in replacement text

# ------------------------------------------------------------------ capacity (mirror of src/vmu mcc_free_clusters)
def vmu_consts(root):
    h = open(os.environ.get('VMU_CARD_H') or os.path.join(root, 'src/vmu/vmu_card.h')).read()
    k = {}
    for n in ('MCC_PS2_SLOT_CLUSTERS', 'MCC_PS2_SYS_CLUSTERS', 'MCC_SLOT_BLOCKS', 'MCC_SYS_BLOCKS'):
        k[n] = int(re.search(r'#define %s (\d+)' % n, h).group(1))
    return k
def free_clusters(b, k):
    a = b - k['MCC_SLOT_BLOCKS']
    if a < k['MCC_SYS_BLOCKS']: return 0
    return (a // k['MCC_SLOT_BLOCKS'] * k['MCC_PS2_SLOT_CLUSTERS'] +
            (k['MCC_PS2_SYS_CLUSTERS'] if a % k['MCC_SLOT_BLOCKS'] >= k['MCC_SYS_BLOCKS'] else 0))
def blocks_for(kb, k):
    """free VMU blocks at which the game's own check 'free clusters >= kb' passes"""
    for b in range(0, 256):
        if free_clusters(b, k) >= kb: return b
    raise ValueError('no block count reaches %d clusters' % kb)

# ------------------------------------------------------------------ inputs
def load_wording():
    rows = [r for r in csv.reader(open(os.path.join(HERE, 'wording.csv'))) if r and not r[0].startswith('#')][1:]
    W = {'tables': [], 'rules': [], 'breaks': [], 'forbid': None, 'borrow': {}}
    for kind, table, pat, rep, extra in (r + [''] * (5 - len(r)) for r in rows):
        if kind == 'table': W['tables'].append(table)
        elif kind == 'rule': W['rules'].append((re.compile(pat), rep))
        elif kind == 'break': W['breaks'].append(re.compile(pat))
        elif kind == 'forbid': W['forbid'] = re.compile(pat)
        elif kind == 'borrow': W['borrow'][(table, pat)] = (rep, extra)
        else: raise ValueError('wording.csv: unknown kind ' + kind)
    return W
def load_labels():
    L = collections.defaultdict(dict)
    for r in csv.DictReader(open(os.path.join(HERE, 'glyphs.csv'))): L[r['table']][int(r['glyph'])] = r['char']
    return L

class Table:
    def __init__(self, name):
        self.name, d = name, UNP + name
        self.stem = name[5:-4]
        self.files = {}
        for f in sorted(os.listdir(d)): self.files[f] = open(os.path.join(d, f), 'rb').read()
        self.fco_b, self.fte_b = self.files[self.stem + '.fco'], self.files[self.stem + '.fte']
        self.fco, self.fte = fcofte.read_fco(self.fco_b), fcofte.read_fte(self.fte_b)
        assert fcofte.write_fco(self.fco) == self.fco_b and fcofte.write_fte(self.fte) == self.fte_b, name + ': round trip'
        self.svr_name = [n + '.svr' if n + '.svr' in self.files else '%s_%03d.svr' % (self.stem, i) for i, (n, w, h) in enumerate(self.fte['tex'])]
        self.tex = [svrio.read(self.files[n]) for n in self.svr_name]
        for n, t in zip(self.svr_name, self.tex): assert svrio.write(t) == self.files[n], n + ': svr round trip'
        self.boxes = fcorender.glyph_boxes(self.fte)
    def is_space(self, g): return self.boxes[g][1] is None
    def width(self, g): b = self.boxes[g]; return b[3] if b[1] is None else b[3] - b[1]
    def cells(self):
        for gi, g in enumerate(self.fco['groups']):
            for ci, c in enumerate(g['cells']): yield gi, ci, g, c
    def alpha(self, g):
        t, x0, y0, x1, y1 = self.boxes[g]; tx = self.tex[t]
        return tx.pal[tx.idx[y0:y1, x0:x1]][:, :, 3].astype(np.float64)

def classes(T):
    """union-find over glyphs that share a cell -> class id per glyph"""
    p = list(range(len(T.boxes)))
    def f(x):
        while p[x] != x: p[x] = p[p[x]]; x = p[x]
        return x
    for _, _, _, c in T.cells():
        gs = [x - 10 for x in c['codes'] if x]
        for g in gs[1:]: p[f(g)] = f(gs[0])
    return [f(g) for g in range(len(T.boxes))]

def decode(T, codes, lab):
    o = []
    for x in codes:
        if x == 0: o.append('\n')
        elif T.is_space(x - 10): o.append(' ')
        else: o.append(lab[x - 10])
    return ''.join(o)

# ------------------------------------------------------------------ glyph borrowing
def ink(a):
    ys, xs = np.nonzero(a > 8)
    return (ys.min(), ys.max() + 1, xs.min(), xs.max() + 1) if len(ys) else None
def ref_metrics(T, lab, cls, cl, refs):
    """median ink top / bottom of the reference characters in one font class"""
    tops, bots = [], []
    for g, ch in lab.items():
        if ch in refs and cls[g] == cl and not T.is_space(g):
            e = ink(T.alpha(g))
            if e: tops.append(e[0]); bots.append(e[1])
    assert tops, '%s: no reference glyphs %r in class %d' % (T.name, refs, cl)
    return float(np.median(tops)), float(np.median(bots))
def class_height(T, cls, cl):
    hs = collections.Counter(T.boxes[g][4] - T.boxes[g][2] for g in range(len(T.boxes)) if cls[g] == cl and not T.is_space(g))
    return hs.most_common(1)[0][0]
def borrowed_alpha(T, lab, cls, cl, ch, spec, tables, labels):
    """alpha image (box incl. bearings) of character ch drawn for class cl of table T"""
    src, refs = spec
    H = class_height(T, cls, cl)
    if src.startswith('rot180:'):
        sch = src[7:]
        g = next(g for g, c in lab.items() if c == sch and cls[g] == cl)
        a = T.alpha(g); e = ink(a); out = np.zeros_like(a)
        out[e[0]:e[1], e[2]:e[3]] = a[e[0]:e[1], e[2]:e[3]][::-1, ::-1]
        return out
    dname, dch = src.split(':')
    D = tables[dname]; dl = labels[dname]; dcls = classes(D)
    g = next(g for g, c in dl.items() if c == dch)
    dt, db = ref_metrics(D, dl, dcls, dcls[g], refs)
    tt, tb = ref_metrics(T, lab, cls, cl, refs)
    s = (tb - tt) / (db - dt)
    a = D.alpha(g); h, w = a.shape
    W = max(1, int(round(w * s)))
    if abs(s - 1) < 0.03 and abs(tt - dt) < 0.5 and h == H:
        return a                                                    # same metrics: the donor glyph as it is
    from PIL import Image
    im = Image.fromarray(a.astype(np.float32), 'F').resize((W, max(1, int(round(h * s)))), Image.LANCZOS)
    r = np.clip(np.asarray(im, np.float64), 0, 128)
    out = np.zeros((H, W)); y0 = int(round(tt - dt * s))
    for y in range(r.shape[0]):
        if 0 <= y + y0 < H: out[y + y0] = r[y]
    return out

def place(T, alphas):
    """append glyphs (alpha images) to the free area below the used rows of texture 0; returns new glyph ids"""
    tx = T.tex[0]; w, h = T.fte['tex'][0][1], T.fte['tex'][0][2]
    used = max(b[4] for b in T.boxes if b[1] is not None and b[0] == 0)
    pal_a = tx.pal[:, 3].astype(np.float64)
    x, y, rowh, ids = 0, used + 2, 0, []
    for a in alphas:
        ah, aw = a.shape
        if x + aw > w: x, y, rowh = 0, y + rowh + 2, 0
        assert y + ah <= h, T.name + ': atlas full'
        q = np.abs(a[:, :, None] - pal_a[None, None, :]).argmin(2).astype(tx.idx.dtype)
        assert not tx.idx[y:y + ah, x:x + aw].any(), T.name + ': target area not empty'
        tx.idx[y:y + ah, x:x + aw] = q
        T.fte['glyphs'].append((0, x / w, y / h, (x + aw) / w, (y + ah) / h))
        ids.append(len(T.fte['glyphs']) - 1)
        x += aw + 2; rowh = max(rowh, ah)
    T.boxes = fcorender.glyph_boxes(T.fte)
    return ids

# ------------------------------------------------------------------ text
def paragraphs(text, breaks):
    lines = [l.strip() for l in text.split('\n')]
    out = []
    for l in lines:
        if not l: continue
        if out and not (re.search(r'[.?!]$', out[-1]) or any(b.search(l) for b in breaks)): out[-1] += ' ' + l
        else: out.append(l)
    return [re.sub(r' +', ' ', p) for p in out]
def rewrite(paras, W, k):
    out = []
    for p in paras:
        for rx, rep in W['rules']: p = rx.sub(rep, p)
        p = re.sub(r'\{blocks:(\d+)(?:\+(\d+))?\}', lambda m: str(blocks_for(int(m.group(1)) + int(m.group(2) or 0), k)), p)
        out.append(p)
    return out

def wrap(words, widths, gap, maxw):
    lines, cur, cw = [], [], 0
    for wd, ww in zip(words, widths):
        nw = ww if not cur else cw + gap + ww
        if cur and nw > maxw: lines.append(cur); cur, cw = [wd], ww
        else: cur.append(wd); cw = nw
    if cur: lines.append(cur)
    return lines

def main(root, png=None):
    os.chdir(os.path.join(root, 'assets'))
    W, labels, k = load_wording(), load_labels(), vmu_consts(root)
    names = set(W['tables']) | {s.split(':')[0] for s, _ in W['borrow'].values() if not s.startswith('rot180:')}
    tables = {n: Table(n) for n in sorted(names)}
    bmap = 'converted/buttons/map.csv'   # the buttons plugin's leaves must stay disjoint (afs_plugin.py chain order)
    if os.path.exists(bmap):
        btn = {r['orig_sha1'] for r in csv.DictReader(open(bmap))}
        for n in W['tables']:
            for fn, b in tables[n].files.items(): assert hashlib.sha1(b).hexdigest() not in btn, n + '/' + fn + ': also a buttons leaf'
    os.makedirs(OUT, exist_ok=True)
    mp, report = [], []
    for name in W['tables']:
        T = tables[name]; lab = dict(labels[name]); cls = classes(T)
        gl = [g for g in range(len(T.boxes)) if not T.is_space(g)]
        assert all(g in lab for g in gl), name + ': unlabelled glyphs ' + str([g for g in gl if g not in lab])
        orig_cells = {(gi, ci): (list(c['codes']), decode(T, c['codes'], lab)) for gi, ci, g, c in T.cells()}
        def line_w(codes):
            ws, cur = [], 0
            for x in codes:
                if x == 0: ws.append(cur); cur = 0
                else: cur += T.width(x - 10)
            return ws + [cur]
        group_w = collections.defaultdict(float)
        for (gi, ci), (codes, _) in orig_cells.items(): group_w[gi] = max(group_w[gi], max(line_w(codes)))
        pending, borrow_req = [], []
        for gi, ci, g, c in T.cells():
            codes, text = orig_cells[(gi, ci)]
            paras = paragraphs(text, W['breaks'])
            new = rewrite(paras, W, k)
            if new == paras:
                assert not W['forbid'].search(' '.join(new)), '%s %s/%s: PS2 wording left: %s' % (name, g['name'], c['name'], text)
                continue
            body = [x for x in codes]
            i0 = 0
            while i0 < len(body) and (body[i0] == 0 or T.is_space(body[i0] - 10)): i0 += 1
            i1 = len(body)
            while i1 > i0 and (body[i1 - 1] == 0 or T.is_space(body[i1 - 1] - 10)): i1 -= 1
            cl = cls[next(x - 10 for x in body if x and not T.is_space(x - 10))]
            for ch in sorted(set(''.join(new).replace(' ', '').replace(NB, ''))):
                if not any(lab.get(gg) == ch and cls[gg] == cl for gg in gl) and (cl, ch) not in borrow_req:
                    assert (name, ch) in W['borrow'], '%s: character %r missing and no borrow rule' % (name, ch)
                    borrow_req.append((cl, ch))
            pending.append((gi, ci, g, c, codes, i0, i1, cl, paras, new))
        if borrow_req:
            alphas = [borrowed_alpha(T, lab, cls, cl, ch, W['borrow'][(name, ch)], tables, labels) for cl, ch in borrow_req]
            ids = place(T, alphas)
            for (cl, ch), g in zip(borrow_req, ids): lab[g] = ch; cls.append(cl); gl.append(g)
        edits = 0
        for gi, ci, g, c, codes, i0, i1, cl, paras, new in pending:
            used = collections.Counter(x - 10 for x in codes if x)
            def glyph(ch):
                cands = [gg for gg in gl if lab.get(gg) == ch and cls[gg] == cl]
                return max(cands, key=lambda gg: (used[gg], -gg))
            gaps = collections.Counter()
            run = []
            for x in codes[i0:i1]:
                if x and T.is_space(x - 10): run.append(x)
                else:
                    if run: gaps[tuple(run)] += 1
                    run = []
            gap = list(gaps.most_common(1)[0][0])
            gap_w = sum(T.width(x - 10) for x in gap)
            def word_codes(word):
                o = []
                for ch in word:
                    o.extend(gap if ch == NB else [10 + glyph(ch)])
                return o
            ow = line_w(codes[i0:i1]); nlines = len(ow)
            def layout(maxw):
                lines = []
                for p in new:
                    words = p.split(' ')
                    ws = [sum(T.width(x - 10) for x in word_codes(wd)) for wd in words]
                    n, lo, hi = len(wrap(words, ws, gap_w, maxw)), max(ws), maxw
                    while hi - lo > 0.5:                 # balanced: the narrowest width giving the same line count
                        m = (lo + hi) / 2
                        if len(wrap(words, ws, gap_w, m)) <= n: hi = m
                        else: lo = m
                    lines += wrap(words, ws, gap_w, hi)
                return lines
            maxw = max(ow); lines = layout(maxw)
            if len(lines) > nlines:
                maxw = group_w[gi]; lines = layout(maxw)
            assert len(lines) <= nlines, '%s %s/%s: %d lines > %d' % (name, g['name'], c['name'], len(lines), nlines)
            mid = []
            for li, ln in enumerate(lines):
                if li: mid.append(0)
                for wi, wd in enumerate(ln):
                    if wi: mid.extend(gap)
                    mid.extend(word_codes(wd))
            nc = codes[:i0] + mid + codes[i1:]
            for runs in ('runs1', 'runs2'):
                for r in c[runs]: assert r[0] == 0 and r[1] == len(codes) - 1, '%s: partial run in %s' % (name, c['name'])
                c[runs] = [(0, len(nc) - 1) + tuple(r[2:]) for r in c[runs]]
            assert not c['runs3'], name + ': ruby runs in a changed cell'
            c['codes'] = nc
            txt = decode(T, nc, lab)
            assert not W['forbid'].search(txt.replace('\n', ' ')), txt
            nw = max(line_w(nc[i0:len(nc) - (len(codes) - i1)]))
            report.append((name, g['name'], c['name'], nlines, len(lines), max(ow), round(maxw, 1), round(nw, 1), txt.replace('\n', '|')))
            edits += 1
            if png:
                os.makedirs(png, exist_ok=True)
                from PIL import Image
                atl = [Image.fromarray(svrio.rgba(t), 'RGBA') for t in T.tex]
                a = fcorender.render_cell(codes, T.boxes, atl)
                b = fcorender.render_cell(nc, T.boxes, atl)
                im = Image.new('RGBA', (max(a.width, b.width), a.height + b.height + 4), (0, 0, 0, 255))
                im.paste(a, (0, 0)); im.paste(b, (0, a.height + 4))
                im.save(os.path.join(png, '%s_%s_%s.png' % (name[:4], g['name'], c['name'])))
        outs = {T.stem + '.fco': fcofte.write_fco(T.fco)}
        if borrow_req:
            outs[T.stem + '.fte'] = fcofte.write_fte(T.fte)
            outs[T.svr_name[0]] = svrio.write(T.tex[0])
        for fn, ob in outs.items():
            ib = T.files[fn]; ext = os.path.splitext(fn)[1]
            if ext == '.svr': assert len(ob) == len(ib) and ob[:T.tex[0].o] == ib[:T.tex[0].o], fn + ': svr header/size changed'
            key = hashlib.sha1(ib).hexdigest(); p = os.path.join(OUT, key + ext)
            if not os.path.exists(p) or open(p, 'rb').read() != ob:
                with open(p + '.tmp', 'wb') as f: f.write(ob)
                os.replace(p + '.tmp', p)
            mp.append([key, ext, hashlib.sha1(ob).hexdigest(), name + '/' + fn, edits if ext == '.fco' else len(borrow_req)])
        print('vmutext: %s: %d cells reworded, %d glyphs added %s' % (name, edits, len(borrow_req), ''.join(ch for _, ch in borrow_req)))
    # options screen: vibration row -> 'Frame Skip' (fskip_menu.py; textures disjoint from the tables above and buttons)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # python3 -I (Makefile) drops the script dir
    import fskip_menu
    fs = fskip_menu.rows('.', OUT)
    if os.path.exists(bmap): assert not {r[0] for r in fs} & btn, 'fskip_menu: a buttons leaf'
    assert not {r[0] for r in fs} & {r[0] for r in mp}, 'fskip_menu: a vmutext leaf'
    mp += fs
    print('vmutext: fskip_menu: %d option label/value textures' % len(fs))
    with open(os.path.join(OUT, 'map.csv.tmp'), 'w', newline='') as f:
        w = csv.writer(f); w.writerow(['orig_sha1', 'ext', 'out_sha1', 'name', 'edits']); w.writerows(mp)
    os.replace(os.path.join(OUT, 'map.csv.tmp'), os.path.join(OUT, 'map.csv'))
    with open(os.path.join(OUT, 'report.tsv'), 'w') as f:
        f.write('table\tgroup\tcell\tlines_orig\tlines_new\twidth_orig\twidth_budget\twidth_new\ttext\n')
        for r in report: f.write('\t'.join(map(str, r)) + '\n')
    print('vmutext: %d cells, %d leaves -> %s/map.csv (blocks: system %d, game %d, both %d)'
          % (len(report), len(mp), OUT, blocks_for(k['MCC_PS2_SYS_CLUSTERS'], k), blocks_for(k['MCC_PS2_SLOT_CLUSTERS'], k),
             blocks_for(k['MCC_PS2_SYS_CLUSTERS'] + k['MCC_PS2_SLOT_CLUSTERS'], k)))

if __name__ == '__main__':
    a = sys.argv[1:]
    png = a[a.index('--png') + 1] if '--png' in a else None
    root = os.path.abspath(os.path.join(a[0] if a and not a[0].startswith('--') else os.path.join(HERE, '../..'), '..'))
    main(root, png and os.path.abspath(png))
