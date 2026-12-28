#!/usr/bin/env python3
"""Host checks + before/after contact sheets for the build-time Dreamcast button prompts.

usage: check_buttons.py ASSETS_DIR [SHEET_DIR]     (after tools/buttons/gen_buttons.py; sheets default build-buttons/sheets)
Checks (exit 1 on any failure):
  svr : output parses, same size and header bytes, svrio round trip; every changed pixel lies inside a listed prompt
        window (rect +3 px); each face icon rect now carries its DC colour (A red / B blue / X yellow / Y green) and no
        PS2 symbol hue; each replaced font glyph no longer correlates with a PS2 symbol and does correlate with the DC
        glyph drawn for it.
  fco : only the listed cells differ, each by exactly the removed codes (the digit of L1/R1, the words of a WORD
        row); the file re-parses and round-trips.
Sheets: per texture original | Dreamcast (2x, prompt boxes), per prompt crop pairs, and the edited text cells."""
import csv, hashlib, os, sys, collections
import numpy as np
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '../../assets/tools/buttons'))
import svrio, fcofte, fcorender, dcglyphs, survey

HUE = {'A': 357.0, 'B': 220.0, 'X': 45.0, 'Y': 140.0}
fails = []

def off(a0, a1, t):
    """the pixels that differ (tests/pvr/check_btn_pvn.py has its own for the T8 palettes)"""
    return (a0 != a1).any(2)

def chk(ok, msg):
    if not ok: fails.append(msg)
    return ok

def pm(a):
    a = a.astype(np.float64); return np.concatenate([a[..., :3] * a[..., 3:4] / 255, a[..., 3:4]], -1)

def hue_frac(a, center, tol=22):
    h, s, v = survey.hsv(a)
    m = (a[..., 3] > 128) & (s > 0.45) & (v > 0.35)
    if not m.any(): return 0.0, 0
    d = np.minimum(np.abs(h[m] - center), 360 - np.abs(h[m] - center))
    return float((d < tol).mean()), int(m.sum())

def main(assets, sheets):
    os.chdir(assets); os.makedirs(sheets, exist_ok=True)
    rows = list(csv.DictReader(open('tools/buttons/prompts.csv')))
    mp = {r['orig_sha1']: r for r in csv.DictReader(open('converted/buttons/map.csv'))}
    idx = {}
    for ln in open('converted/svr_index.tsv').read().splitlines()[1:]:
        s, p = ln.split('\t'); idx.setdefault(s, p)
    by = collections.OrderedDict()
    for r in rows: by.setdefault(r['key'], []).append(r)
    grefs = {k: v for k, v in survey.glyph_refs()[0].items() if k in survey.SYMBOLS}
    tiles, pairs, n_ok = [], [], collections.Counter()
    for key, rs in by.items():
        if not chk(key in mp, 'not generated: ' + key): continue
        m = mp[key]
        out = open('converted/buttons/' + key + m['ext'], 'rb').read()
        chk(hashlib.sha1(out).hexdigest() == m['out_sha1'], 'map sha mismatch ' + key)
        if m['ext'] == '.fco':
            check_fco(key, rs, out, mp); continue
        b = open(survey.UNP + idx[key], 'rb').read()
        t0, t1 = svrio.read(b), svrio.read(out)
        chk(len(out) == len(b) and out[:t0.o] == b[:t0.o], 'header/size ' + key)
        chk(svrio.write(t1) == out, 'round trip ' + key)
        a0, a1 = svrio.rgba(t0), svrio.rgba(t1)
        win = np.zeros(a0.shape[:2], bool)
        for r in rs:
            x, y, w, h = (int(r[k]) for k in 'xywh'); p = 0 if r['kind'] == 'glyph' else 3
            win[max(0, y - p):y + h + p, max(0, x - p):x + w + p] = True
        diff = off(a0, a1, t1)
        chk(not (diff & ~win).any(), 'pixels changed outside prompts: %s (%d)' % (key, (diff & ~win).sum()))
        for r in rs:
            x, y, w, h = (int(r[k]) for k in 'xywh')
            c0, c1 = a0[y:y + h, x:x + w], a1[y:y + h, x:x + w]
            ok = True
            if r['kind'] == 'glyph' or r['style'] == 'mono':
                if r['kind'] != 'glyph':                    # baked symbols are drawn into rect + 1 px
                    H_, W_ = a1.shape[:2]
                    c1 = a1[max(0, y - 1):min(H_, y + h + 1), max(0, x - 1):min(W_, x + w + 1)]
                al = c1[..., 3]
                kind, sc = survey.classify(al, grefs)
                ok &= chk(r['dc'] == 'STICK' or not (kind and sc >= survey.SYM_THR), 'still a PS2 symbol glyph %s %s,%s (%s %.2f)' % (key[:10], x, y, kind, sc))
                ys, xs = np.nonzero(al > 24)
                if r['kind'] == 'glyph':                    # drawn in a square box on the ink centre
                    ref = dcglyphs.draw(r['dc'], int(np.ptp(xs) + 1), int(np.ptp(ys) + 1), 'mono')[..., 3]
                    v1, v2 = survey.norm(al[ys.min():ys.max() + 1, xs.min():xs.max() + 1]), survey.norm(ref)
                else:                                       # drawn over the whole rect + 1 px window
                    v1, v2 = survey.norm(al), survey.norm(dcglyphs.draw(r['dc'], al.shape[1], al.shape[0], 'mono')[..., 3])
                ok &= chk(float(v1 @ v2) > 0.9, 'DC glyph mismatch %s %s,%s' % (key[:10], x, y))
            else:
                if r['dc'] in HUE:
                    f, n = hue_frac(c1, HUE[r['dc']])
                    ok &= chk(f > 0.8 and n > 0.08 * w * h, 'DC colour %s missing %s %s,%s (%.2f, %d px)' % (r['dc'], key[:10], x, y, f, n))
                # the drawn pixels are the DC icon for the mapped button (quantised): compare with a fresh rendering
                H_, W_ = a1.shape[:2]
                X0, Y0, X1, Y1 = max(0, x - 1), max(0, y - 1), min(W_, x + w + 1), min(H_, y + h + 1)
                g = dcglyphs.draw(r['dc'], X1 - X0, Y1 - Y0, 'icon')
                sel = g[..., 3] > 0
                d = np.abs(pm(a1[Y0:Y1, X0:X1]) - pm(g))[sel].mean()
                # mean premultiplied error vs a fresh rendering: quantisation into the texture's own palette
                # (16-colour textures keep their other entries) and, for cracked icons, the kept original cracks
                lim = 50 if r['style'] == 'crack' else 18 if t1.bits == 4 else 12
                ok &= chk(d < lim, 'not the DC %s icon %s %s,%s (diff %.1f)' % (r['dc'], key[:10], x, y, d))
                ch = (a0[y:y + h, x:x + w] != a1[y:y + h, x:x + w]).any(2).mean()
                ok &= chk(ch > 0.3, 'icon barely changed %s %s,%s (%.2f)' % (key[:10], x, y, ch))
            n_ok['ok' if ok else 'bad'] += 1
            n_ok[r['ps2'] + '->' + r['dc']] += 1
            pairs.append((c0, c1, '%s>%s' % (r['ps2'][:6], r['dc'])))
        tiles.append(texture_tile(a0, a1, rs, m['name']))
    survey.OUT = sheets
    survey.sheet_grid(tiles, 'tex_%02d.png', per=8, cols=2)
    pair_sheet(pairs, os.path.join(sheets, 'prompts.png'))
    if TEXT:
        W = max(a.width + b.width for a, b in TEXT) + 12; H = sum(max(a.height, b.height) + 4 for a, b in TEXT)
        sh = Image.new('RGBA', (min(W, 2400), H), (0, 0, 0, 255)); yy = 0
        for a, b in TEXT:
            sh.paste(a, (0, yy)); sh.paste(b, (a.width + 12, yy)); yy += max(a.height, b.height) + 4
        sh.save(os.path.join(sheets, 'text.png'))
    print('checked prompts:', dict(n_ok))
    print('FAIL' if fails else 'ALL PASS', len(fails))
    for f in fails[:40]: print('  ', f)
    return 1 if fails else 0

TEXT = []      # (before, after) renders of edited cells

def atlases(fte_path, fte, mp, dc):
    d = os.path.dirname(fte_path); out = []
    for n, _, _ in fte['tex']:
        b = open(survey.ci(d, n + '.svr'), 'rb').read(); k = hashlib.sha1(b).hexdigest()
        if dc and k in mp: b = open('converted/buttons/' + k + '.svr', 'rb').read()
        out.append(Image.fromarray(svrio.rgba(svrio.read(b)), 'RGBA'))
    return out

def check_fco(key, rs, out, mp=None):
    p = survey.UNP + rs[0]['path']
    d0 = fcofte.read_fco(open(p, 'rb').read()); d1 = fcofte.read_fco(out)
    fp = survey.ci(os.path.dirname(p), os.path.basename(p)[:-4] + '.fte')
    if fp and mp is not None and len(TEXT) < 40:
        fte = fcofte.read_fte(open(fp, 'rb').read()); bx = fcorender.glyph_boxes(fte)
        A0, A1 = atlases(fp, fte, mp, False), atlases(fp, fte, mp, True)
        for r in rs[:3]:
            c0 = d0['groups'][int(r['x'])]['cells'][int(r['y'])]; c1 = d1['groups'][int(r['x'])]['cells'][int(r['y'])]
            TEXT.append((fcorender.render_cell(c0['codes'], bx, A0), fcorender.render_cell(c1['codes'], bx, A1)))
    chk(fcofte.write_fco(d1) == out, 'fco round trip ' + key)
    want = collections.defaultdict(set)              # (group, cell) -> code positions the rows remove
    for r in rs:
        w = int(r['w']); want[(int(r['x']), int(r['y']))] |= set(range(w, w + int(r['h']))) if r['ps2'] == 'WORD' else {w + 1}
    for gi, (g0, g1) in enumerate(zip(d0['groups'], d1['groups'])):
        for ci, (c0, c1) in enumerate(zip(g0['cells'], g1['cells'])):
            dl = want.get((gi, ci), set())
            chk(c1['codes'] == [x for i, x in enumerate(c0['codes']) if i not in dl],
                'fco cell codes %s %d/%d (only the listed codes may be removed)' % (key[:10], gi, ci))
            if not dl: chk(c0 == c1, 'unlisted fco cell changed %s %d/%d' % (key[:10], gi, ci))

def texture_tile(a0, a1, rs, name):
    sc = max(1, min(3, 300 // max(a0.shape[:2])))
    def up(a):
        im = Image.fromarray(a, 'RGBA'); bg = Image.new('RGBA', im.size, (60, 60, 110, 255)); bg.alpha_composite(im)
        bg = bg.resize((im.width * sc, im.height * sc), Image.NEAREST); d = ImageDraw.Draw(bg)
        for r in rs:
            x, y, w, h = (int(r[k]) for k in 'xywh')
            d.rectangle([x * sc - 1, y * sc - 1, (x + w) * sc, (y + h) * sc], outline=(255, 255, 0, 160))
        return bg
    l, r = up(a0), up(a1)
    t = Image.new('RGBA', (l.width * 2 + 6, l.height + 14), (0, 0, 0, 255))
    t.paste(l, (0, 0)); t.paste(r, (l.width + 6, 0))
    ImageDraw.Draw(t).text((2, l.height + 2), name[:60] + '   PS2 | DC', fill=(255, 255, 255, 255))
    return t

def pair_sheet(pairs, fn):
    cols, tw, th = 10, 112, 64
    sheet = Image.new('RGBA', (cols * tw, ((len(pairs) + cols - 1) // cols) * th), (0, 0, 0, 255))
    for i, (c0, c1, lab) in enumerate(pairs):
        t = Image.new('RGBA', (tw - 2, th - 2), (60, 60, 110, 255))
        for j, c in enumerate((c0, c1)):
            im = Image.fromarray(np.ascontiguousarray(c), 'RGBA'); im.thumbnail((48, 44)); t.alpha_composite(im, (2 + j * 54, 2))
        ImageDraw.Draw(t).text((2, 48), lab, fill=(255, 255, 0, 255))
        sheet.paste(t, ((i % cols) * tw, (i // cols) * th))
    sheet.save(fn)

if __name__ == '__main__':
    sys.exit(main(os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else
             os.path.join(HERE, '../../build-buttons/sheets'))))
