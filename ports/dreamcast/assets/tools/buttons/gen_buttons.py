#!/usr/bin/env python3
"""Build-time Dreamcast controller prompts. Rewrites the PS2 prompt pixels / glyph codes INSIDE copies of the original
files, so the game's own UI code still finds them by the original file names, AFS ids, texture coordinates and
glyph codes. Nothing is converted at runtime: the outputs replace the original leaves when the DC AFS is built, and the
replaced SVRs then go through the normal build-time texture conversion (converted/tex/<sha1>.dt) like any other SVR.

usage: gen_buttons.py ASSETS_DIR       (run from anywhere; deterministic; outputs are rewritten only when changed)
in : tools/buttons/prompts.csv (curated: what to replace, keyed by the ORIGINAL file sha1 - no game data),
     extracted/oneps2/unpacked (originals, read only), converted/svr_index.tsv (sha1 -> path of every SVR)
out: converted/buttons/<orig sha1>.svr|.fco (same format, size and header as the original),
     converted/buttons/map.csv (orig_sha1, ext, out_sha1, bytes, edits, quantisation error) - the substitution table.

prompts.csv rows (kind,key,x,y,w,h,ps2,dc,style,path):
  tex   key = SVR sha1, rect = the PS2 icon (opaque bbox), dc = A/B/X/Y/L/R/START/DPAD/STICK,
        style icon (coloured DC icon) | crack (DC icon + the original cracks/ring overlaid) | mono (white outline)
  glyph key = SVR sha1 of a font atlas, rect = the glyph cell from the .fte UVs, style mono (tinted by the renderer)
  text  key = FCO sha1, x = group, y = cell, w = code position of the L/R letter, ps2 = L1/R1, dc = L/R:
        the digit code after the letter is removed and the cell's run positions are shifted (runs are inclusive);
        ps2 = WORD: the h codes from w are removed (DualShock wording, e.g. 'left ' of 'left analog stick': the DC
        pad has one analogue stick), dc = the removed words
Pixels outside the replaced icons stay bit-identical; palette entries used outside are never changed (only entries
freed by the removed PS2 icon, or unused ones, receive new colours; the rest maps to the nearest existing colour)."""
import csv, hashlib, os, sys, collections
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import svrio, fcofte, dcglyphs, survey

FIELDS = ['kind', 'key', 'x', 'y', 'w', 'h', 'ps2', 'dc', 'style', 'path']

# ------------------------------------------------------------------ colour helpers
def disp_pal(t):
    if t.pf == 9:
        p = t.pal.astype(np.int32).copy(); p[:, 3] = np.minimum(p[:, 3] * 255 // 128, 255); return p
    return survey_colors16(t.pal)

def survey_colors16(v):
    import svr
    return svr.colors16(np.asarray(v)).astype(np.int32)

def enc16(c):
    """display RGBA -> RGB5A3 (opaque: 1rrrrrgggggbbbbb, else 0aaarrrrggggbbbb)"""
    r, g, b, a = [int(x) for x in c]
    if a >= 255: return 0x8000 | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3)
    return (((a * 7 + 127) // 255) << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4)

def enc_entry(t, c):
    """display RGBA -> stored palette entry of this texture's format"""
    if t.pf == 9: return np.array([c[0], c[1], c[2], (int(c[3]) * 128 + 127) // 255], np.uint8)
    return enc16(c)

def pm(c):
    c = np.asarray(c, np.float64); a = c[..., 3:4] / 255.0
    return np.concatenate([c[..., :3] * a, c[..., 3:4]], -1)

def median_cut(cols, wts, k):
    """deterministic weighted median cut: cols (n,4) premultiplied, returns <= k centroids"""
    boxes = [np.arange(len(cols))]
    while len(boxes) < k:
        best, bi, ax = -1, -1, 0
        for i, bx in enumerate(boxes):
            if len(bx) < 2: continue
            rng = cols[bx].max(0) - cols[bx].min(0); a = int(np.argmax(rng))
            sc = rng[a] * wts[bx].sum()
            if sc > best: best, bi, ax = sc, i, a
        if bi < 0: break
        bx = boxes.pop(bi); bx = bx[np.argsort(cols[bx, ax], kind='stable')]
        cw = np.cumsum(wts[bx]); cut = int(np.searchsorted(cw, cw[-1] / 2)) + 1
        cut = min(max(cut, 1), len(bx) - 1)
        boxes += [bx[:cut], bx[cut:]]
    return [np.average(cols[bx], 0, wts[bx]) for bx in boxes]

def unpm(p):
    a = p[3]
    if a < 0.5: return np.array([0, 0, 0, 0])
    return np.clip(np.round([p[0] * 255 / a, p[1] * 255 / a, p[2] * 255 / a, a]), 0, 255).astype(int)

# ------------------------------------------------------------------ pixel edits
def icon_mask(a, x, y, w, h, pad=3):
    """original icon pixels: alpha>0 components that touch the opaque core rect, inside rect+pad"""
    H, W = a.shape[:2]
    X0, Y0, X1, Y1 = max(0, x - pad), max(0, y - pad), min(W, x + w + pad), min(H, y + h + pad)
    lab = survey.label(a[Y0:Y1, X0:X1, 3] > 0)
    core = lab[y - Y0:y - Y0 + h, x - X0:x - X0 + w]
    ids = np.unique(core[core > 0])
    m = np.zeros((H, W), bool); m[Y0:Y1, X0:X1] = np.isin(lab, ids) & (lab > 0)
    return m

def over(dst, src):
    """straight-alpha 'src over dst' for uint8 RGBA arrays"""
    sa = src[..., 3:4] / 255.0; da = dst[..., 3:4] / 255.0
    oa = sa + da * (1 - sa)
    rgb = (src[..., :3] * sa + dst[..., :3] * da * (1 - sa)) / np.maximum(oa, 1e-6)
    return np.concatenate([np.round(rgb), np.round(oa * 255)], -1).clip(0, 255).astype(np.uint8)

def apply_rect(a, new, wm, r):
    x, y, w, h = (int(r[k]) for k in 'xywh')
    H, W = a.shape[:2]
    if r['kind'] == 'glyph':
        # font cell: keep the cell, draw the DC glyph over the original glyph's alpha bbox in the original ink colour
        cell = a[y:y + h, x:x + w]
        ys, xs = np.nonzero(cell[..., 3] > 24)
        # square box on the original ink centre, side = the ink's larger extent (a flat triangle / small cross
        # still gets a full-size circled letter), clipped to the cell
        side = int(min(max(xs.max() + 1 - xs.min(), ys.max() + 1 - ys.min()), w, h))
        cxg, cyg = (xs.min() + xs.max() + 1) / 2, (ys.min() + ys.max() + 1) / 2
        gx0 = int(min(max(round(cxg - side / 2), 0), w - side)); gy0 = int(min(max(round(cyg - side / 2), 0), h - side))
        gx1, gy1 = gx0 + side, gy0 + side
        ink = np.median(cell[cell[..., 3] > 200][:, :3], 0) if (cell[..., 3] > 200).any() else np.array([255, 255, 255])
        g = dcglyphs.draw(r['dc'], side, side, 'mono').astype(np.int32)
        g[..., :3] = g[..., :3] * ink[None, None, :] // 255
        out = np.zeros_like(cell); out[gy0:gy1, gx0:gx1] = g
        new[y:y + h, x:x + w] = out; wm[y:y + h, x:x + w] = True
        return
    m = icon_mask(a, x, y, w, h)
    new[m] = 0; wm |= m
    X0, Y0, X1, Y1 = max(0, x - 1), max(0, y - 1), min(W, x + w + 1), min(H, y + h + 1)
    style = r['style']
    g = dcglyphs.draw(r['dc'], X1 - X0, Y1 - Y0, 'mono' if style == 'mono' else 'icon')
    if style == 'mono':                       # baked white outline symbol: same ink as the original
        sel = m[Y0:Y1, X0:X1] & (a[Y0:Y1, X0:X1, 3] > 200)
        if sel.any():
            ink = np.median(a[Y0:Y1, X0:X1][sel][:, :3], 0).astype(np.int32)
            g = g.astype(np.int32); g[..., :3] = g[..., :3] * ink // 255; g = g.astype(np.uint8)
    if style == 'crack':                      # keep the original's bright unsaturated cracks / ring on top
        o = a[Y0:Y1, X0:X1]
        h_, s_, v_ = survey.hsv(o)
        keep = m[Y0:Y1, X0:X1] & (s_ < 0.22) & (v_ > 0.55) & (o[..., 3] > 96)
        top = np.where(keep[..., None], o, 0).astype(np.uint8)
        g = over(g, top)
    region = (a[Y0:Y1, X0:X1, 3] == 0) | wm[Y0:Y1, X0:X1]
    put = region & (g[..., 3] > 0)
    sub = new[Y0:Y1, X0:X1]; sub[put] = g[put]
    wm[Y0:Y1, X0:X1] |= put

def encode(t, a, new, wm):
    """write the changed pixels back in the texture's own format; returns (bytes, mean err, max err) in premul units"""
    tgt = new[wm].astype(np.int32)
    if t.bits == 0:
        if t.pf == 9:
            v = tgt.copy(); v[:, 3] = (v[:, 3] * 128 + 127) // 255
            t.rgba[wm] = v.astype(np.uint8)
            back = v.copy(); back[:, 3] = np.minimum(back[:, 3] * 255 // 128, 255)
        else:
            t.raw16[wm] = [enc16(c) for c in tgt]; back = survey_colors16(t.raw16[wm])
        e = np.abs(pm(back) - pm(tgt)).max(1)
        return svrio.write(t), float(e.mean()) if len(e) else 0.0, float(e.max()) if len(e) else 0.0
    n = 1 << t.bits
    pal = disp_pal(t)
    used = set(np.unique(t.idx[~wm]).tolist())
    free = [i for i in range(n) if i not in used]
    fixed = sorted(used)
    ucol, inv, cnt = np.unique(tgt, axis=0, return_inverse=True, return_counts=True)
    inv = inv.ravel()
    P = pm(pal[fixed]) if fixed else np.zeros((0, 4))
    up = pm(ucol)
    # colours an existing (kept) entry reproduces exactly need no new entry
    if len(P):
        d0 = np.abs(up[:, None, :] - P[None, :, :]).max(2); exact = d0.min(1) < 0.5
    else: exact = np.zeros(len(ucol), bool)
    rest = np.nonzero(~exact)[0]
    newcols = []
    if len(rest) and free:
        if len(rest) <= len(free): cents = [up[i] for i in rest]
        else: cents = median_cut(up[rest], cnt[rest].astype(np.float64), len(free))
        for slot, c in zip(free, cents):
            col = unpm(c)
            if t.pf == 9: t.pal[slot] = enc_entry(t, col)
            else: t.pal[slot] = enc_entry(t, col)
            newcols.append(slot)
    pal = disp_pal(t)
    cand = fixed + newcols
    C = pm(pal[cand])
    d = ((up[:, None, :] - C[None, :, :]) ** 2).sum(2)
    pick = np.array(cand)[np.argmin(d, 1)]
    t.idx[wm] = pick[inv].astype(t.idx.dtype)
    e = np.abs(pm(pal[pick]) - up).max(1)[inv]
    return svrio.write(t), float(e.mean()) if len(e) else 0.0, float(e.max()) if len(e) else 0.0

def edit_svr(b, rows):
    t = svrio.read(b)
    assert svrio.write(t) == b, 'svr round trip'
    a = svrio.rgba(t).copy(); new = a.copy(); wm = np.zeros(a.shape[:2], bool)
    for r in rows: apply_rect(a, new, wm, r)
    out, em, ex = encode(t, a, new, wm)
    assert len(out) == len(b) and out[:t.o] == b[:t.o], 'header/size must not change'
    return out, int(wm.sum()), em, ex

# ------------------------------------------------------------------ text edits
def deleted(r):
    """code positions a text row removes: L1/R1 -> the digit after the letter at w; WORD -> codes w .. w+h-1"""
    w = int(r['w'])
    return list(range(w, w + int(r['h']))) if r['ps2'] == 'WORD' else [w + 1]

def edit_fco(b, rows):
    d = fcofte.read_fco(b)
    assert fcofte.write_fco(d) == b, 'fco round trip'
    n = 0
    for r in sorted(rows, key=lambda r: (int(r['x']), int(r['y']), -int(r['w']))):
        c = d['groups'][int(r['x'])]['cells'][int(r['y'])]
        dl = deleted(r)
        for pos in reversed(dl): del c['codes'][pos]
        # runs are inclusive [st, en]: st moves left by the deleted codes before it, en by those at or before it
        sh = lambda st, en: (st - sum(p < st for p in dl), en - sum(p <= en for p in dl))
        c['runs1'] = [sh(st, en) + tuple(rest) for st, en, *rest in c['runs1']]
        c['runs2'] = [sh(st, en) + tuple(rest) for st, en, *rest in c['runs2']]
        c['runs3'] = [sh(st, en) + (k,) for st, en, k in c['runs3']]
        n += 1
    return fcofte.write_fco(d), n

# ------------------------------------------------------------------ driver
def main(assets):
    os.chdir(assets)
    rows = list(csv.DictReader(open(os.path.join(HERE, 'prompts.csv'))))
    idx = {}
    for ln in open('converted/svr_index.tsv').read().splitlines()[1:]:
        s, p = ln.split('\t'); idx.setdefault(s, p)
    by = collections.OrderedDict()
    for r in rows: by.setdefault((r['kind'] == 'text', r['key']), []).append(r)
    od = 'converted/buttons'; os.makedirs(od, exist_ok=True)
    mp, tot = [], collections.Counter()
    for (is_text, key), rs in by.items():
        if is_text: p = survey.UNP + rs[0]['path']
        else: p = survey.UNP + idx[key]
        b = open(p, 'rb').read()
        assert hashlib.sha1(b).hexdigest() == key, 'stale prompts.csv row: ' + p
        if is_text:
            out, n = edit_fco(b, rs); ext, px, em, ex = '.fco', 0, 0.0, 0.0
        else:
            out, px, em, ex = edit_svr(b, rs); ext, n = '.svr', len(rs)
        fn = os.path.join(od, key + ext)
        if not os.path.exists(fn) or open(fn, 'rb').read() != out:
            with open(fn + '.tmp', 'wb') as f: f.write(out)
            os.replace(fn + '.tmp', fn)
        mp.append([key, ext, hashlib.sha1(out).hexdigest(), len(b), len(out), n, px, round(em, 2), round(ex, 2),
                   sum(1 for i, j in zip(b, out) if i != j), os.path.basename(p)])
        tot[ext] += 1; tot['edits' + ext] += n
    with open(os.path.join(od, 'map.csv.tmp'), 'w', newline='') as f:
        w = csv.writer(f)
        w.writerow(['orig_sha1', 'ext', 'out_sha1', 'bytes_in', 'bytes_out', 'edits', 'pixels', 'err_mean', 'err_max', 'bytes_changed', 'name'])
        w.writerows(mp)
    os.replace(os.path.join(od, 'map.csv.tmp'), os.path.join(od, 'map.csv'))
    print('buttons: %d svr (%d icons/glyphs), %d fco (%d text edits) -> %s/map.csv'
          % (tot['.svr'], tot['edits.svr'], tot['.fco'], tot['edits.fco'], od))

if __name__ == '__main__':
    main(sys.argv[1] if len(sys.argv) > 1 else '.')
