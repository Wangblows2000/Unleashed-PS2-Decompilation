#!/usr/bin/env python3
"""Build-time 'Frame Skip' option (docs: src/platform/dc_fskip_menu.c): the options screen's vibration row
(ui_option_ps2_us, AFS 4720) is repurposed. Rewrites, in copies of the label/value textures of EVERY language
(all get the English words):
  ui_option_txt0100/0101_*.svr : rows 'Rumble Settings' (1, 3) and 'Vibration Settings' (6) -> 'Frame Skip'
  ui_option_txt0300/0301_*.svr : value row 'ON' (3) -> 'AUTO' ('OFF' kept: the original image), values 2..12 (VALUES)
  ui_option_txt0100/0101_*.svr : values 14, 16 in the free rows (VALUES)
The value sub-images of the sncp are full-width rows (u 0..1, v 72..96 / 95..119 px), so a value is centred on x 128.
Text is rendered with DejaVu Sans Bold at the row's height; fill colour per scanline, outline and soft outer edge
are the original row's own palette entries (4-bit CLUT kept, only indices change). The leading bar of a label is kept.
Deterministic (fixed font file, no randomness). Rows are found by their alpha bands and asserted against the
known layout. Called by vmutext.py (rows appended to converted/vmutext/map.csv, substituted by its afs_plugin.py).
Standalone: fskip_menu.py ROOT [PNG] writes a preview of the edited English textures."""
import glob, hashlib, os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'buttons')); sys.path.insert(0, os.path.join(HERE, '..'))
import svrio  # noqa: E402

FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
LABEL_BANDS = 8            # 7 label rows + '60Hz'
VALUE_BANDS = 10
EDITS = {'0100': ((1, 'Frame Skip'), (3, 'Frame Skip'), (6, 'Frame Skip')),
         '0101': ((1, 'Frame Skip'), (3, 'Frame Skip'), (6, 'Frame Skip')),
         '0300': ((3, 'AUTO'),),
         '0301': ((3, 'AUTO'),)}
# Frame skip values 2..16 (src/platform/dc_fskip_menu.c FS_RECT: same tops, same texture pairs). A value sub-image is
# a full-width 24-row rect whose text sits in rows +5..+21 (as ON in [72, 96)); tops 20 apart keep every rect free of
# its neighbours' text. 0300/0301: rows 117.. (Progressive / Normal / Wii controller items, unused on PS2) cleared;
# 0100/0101: the free rows between the last label and '60Hz'. Style: the ON row (0300) / the first label (0100).
VALUES = {'0300': (3, ((117, '2'), (137, '4'), (157, '6'), (177, '8'), (197, '10'), (217, '12')), 117),
          '0100': (0, ((189, '14'), (210, '16')), None)}
VALUES['0301'] = VALUES['0300']; VALUES['0101'] = VALUES['0100']


def bands(a):
    on = (a[..., 3] > 0).any(1)
    out, y, h = [], 0, a.shape[0]
    while y < h:
        if on[y]:
            y0 = y
            while y < h and on[y]: y += 1
            xs = np.where((a[y0:y, :, 3] > 0).any(0))[0]
            out.append((y0, y, int(xs[0]), int(xs[-1]) + 1))
        y += 1
    return out


def lum(c):
    return 0.299 * c[..., 0] + 0.587 * c[..., 1] + 0.114 * c[..., 2]


def render(t, a, band, text, label, style=None, src=None):
    """style: (y0, y1) rows of the pristine texture (src = its index plane) whose colours are used"""
    y0, y1, x0, x1 = band
    idx = t.idx
    clear = _clear_index(t)
    tx0 = x0
    if label:  # keep the leading bar: first transparent column gap after x0
        cols = (a[y0:y1, :, 3] > 0).any(0)
        x = x0
        while x < x1 and cols[x]: x += 1
        while x < x1 and not cols[x]: x += 1
        tx0 = x
    else:      # value rows: the sub-image is the whole texture width; centre on it
        tx0, x1 = 0, t.w
    sy0, sy1 = style if style else (y0, y1)
    reg = (src if src is not None else idx)[sy0:sy1, tx0:x1]
    ra = a[sy0:sy1, tx0:x1]
    opaque = ra[..., 3] > 0
    L = lum(ra.astype(float))
    # fill index per scanline = the brightest opaque index of that row; outline = most common dark index
    fill_rows = []
    for r in range(sy1 - sy0):
        m = opaque[r]
        if m.any():
            ii = reg[r][m]; ll = L[r][m]
            fill_rows.append(int(ii[np.argmax(ll)]))
        else:
            fill_rows.append(None)
    # outline = the darkest colour at full alpha; soft = the same colour at the alpha nearest half (outer edge)
    al = ra[..., 3]
    dk = opaque & (L <= L[opaque].min() + 8)
    cand = np.unique(reg[dk])
    alpha = {int(i): int(ra[..., 3][reg == i].max()) for i in cand}
    outline = max(cand, key=lambda i: (alpha[int(i)], -int(i)))
    soft = min(cand, key=lambda i: (abs(alpha[int(i)] - 128), int(i)))
    # last-resort fill for empty rows
    known = [f for f in fill_rows if f is not None]
    fill_rows = [f if f is not None else known[len(known) // 2] for f in fill_rows]
    H = y1 - y0
    fill_rows = [fill_rows[r * len(fill_rows) // H] for r in range(H)]
    W = x1 - tx0
    # font size: largest whose ink (+2 px outline/shadow) fits the band height
    best = None
    for size in range(6, 60):
        f = ImageFont.truetype(FONT, size)
        bb = f.getbbox(text)
        if bb[3] - bb[1] + 3 > H: break
        best = (size, f, bb)
    size, f, bb = best
    tw, th = bb[2] - bb[0], bb[3] - bb[1]
    m = Image.new('L', (tw + 4, H), 0)
    ImageDraw.Draw(m).text((1 - bb[0], (H - th) // 2 - bb[1] - 1), text, font=f, fill=255)
    if tw + 4 > W:  # squeeze horizontally into the original slot
        m = m.resize((W, H), Image.LANCZOS)
    mask = np.array(m) >= 112
    mi = Image.fromarray((mask * 255).astype(np.uint8))
    ol = np.array(mi.filter(ImageFilter.MaxFilter(3))) > 0
    sh = np.array(mi.filter(ImageFilter.MaxFilter(5))) > 0
    out = np.full((H, W), clear, np.uint8)
    mw = mask.shape[1]
    ox = (W - mw) // 2 if not label else 0
    sl = (slice(None), slice(ox, ox + mw))
    o = out[sl]
    o[sh] = soft
    o[ol] = outline
    for r in range(H):
        o[r][mask[r]] = fill_rows[r]
    idx[y0:y1, tx0:x1] = out


def _clear_index(t):
    p = t.pal
    al = p[:, 3] if p.ndim == 2 else (p >> 15) & 1
    return int(np.where(al == 0)[0][0])


def edit(b, which):
    t = svrio.read(b)
    a = svrio.rgba(t)
    bs = bands(a)
    assert len(bs) == (LABEL_BANDS if which in ('0100', '0101') else VALUE_BANDS), (which, bs)
    src = t.idx.copy()
    for row, text in EDITS[which]:
        render(t, a, bs[row], text, which in ('0100', '0101'))
    srow, vals, clear_from = VALUES[which]
    if clear_from is not None:
        t.idx[clear_from:, :] = _clear_index(t)
    for top, text in vals:
        assert not (t.idx[top:top + 24] != _clear_index(t)).any(), (which, top, 'slot not empty')
        render(t, a, (top + 5, top + 21, 0, t.w), text, False, style=bs[srow][:2], src=src)
    return svrio.write(t)


def rows(root, out_dir):
    """write the edited leaves to out_dir/<orig sha1>.svr; return map.csv rows (orig_sha1, ext, out_sha1, name, edits)"""
    src = os.path.join(root, 'extracted/oneps2/unpacked')
    mp, seen = [], set()
    for p in sorted(glob.glob(os.path.join(src, '*_ui_option_ps2_*.sncp', 'ui_option_txt0[13]0[01]_*.svr'))):
        which = os.path.basename(p)[13:17]
        b = open(p, 'rb').read()
        k = hashlib.sha1(b).hexdigest()
        if k in seen: continue
        seen.add(k)
        eng = open(os.path.join(os.path.dirname(p), 'ui_option_txt%s_eng.svr' % which), 'rb').read()
        nb = edit(eng, which)   # every language shows the English edit
        assert len(nb) == len(b) and svrio.svr.header(nb)[:4] == svrio.svr.header(b)[:4], p + ': format differs from eng'
        open(os.path.join(out_dir, k + '.svr'), 'wb').write(nb)
        mp.append([k, '.svr', hashlib.sha1(nb).hexdigest(), os.path.basename(p), 'fskip'])
    assert mp, 'no ui_option_txt textures under ' + src
    return mp


if __name__ == '__main__':
    root = sys.argv[1]
    src = os.path.join(root, 'extracted/oneps2/unpacked')
    ims = []
    for n in ('0100', '0300'):
        p = glob.glob(os.path.join(src, '*_ui_option_ps2_us.sncp', 'ui_option_txt%s_eng.svr' % n))[0]
        b = open(p, 'rb').read()
        for x in (b, edit(b, n)):
            ims.append(Image.fromarray(svrio.rgba(svrio.read(x))))
    if len(sys.argv) > 2:
        c = Image.new('RGBA', (512 * 2, 512), (40, 40, 80, 255))
        for i, im in enumerate(ims):
            c.alpha_composite(im, ((i % 2) * 256, (i // 2) * 256))
        c.save(sys.argv[2])
