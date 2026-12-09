#!/usr/bin/env python3
"""Build-time Dreamcast VMU art from the game's own memory-card icon (PS2ROOT/ICONS/ICON.ICO: the 3D save icon the
PS2 browser shows, Chip holding a chocolate bar). Renders the model once, front view, and derives
  - the VMS file-header icon (BIOS file manager): 32x32, 4 bits per pixel, 16 x ARGB4444 palette, entry 0 fully
    transparent, entries 1..15 opaque; one frame (a static icon keeps every save at its tested block count:
    vmu_card.h MCC_SYS_BLOCKS / MCC_SLOT_BLOCKS count one 512-byte icon frame);
  - the VMU LCD emblem: 48x32, 1 bit per pixel (1 = dark dot), row-major, MSB = left pixel, first byte = top-left
    (the layout KOS vmu_draw_lcd_rotated takes for a VMU sitting in a controller).
Nothing happens at runtime: the arrays are compiled into the game (src/platform/dc_rpc_mc.c uses them).

usage: vmuicon.py ICON.ICO OUT.c [--bin OUT.bin] [--png DIR]       (deterministic: same input, same bytes)
  OUT.c   const uint16_t dc_vmu_icon_pal[16]; const uint8_t dc_vmu_icon_bmp[512]; const uint8_t dc_vmu_lcd_bmp[192]
  --bin   the same bytes raw: 'VMIC' u16 version, u16 0, pal[16] (LE u16), bmp[512], lcd[192] (tests/vmu/check_icon.py)
  --png   previews (verification only, never tracked): icon.png (x8), lcd.png (x8), render.png (32x32 before quantizing)

ICON.ICO (PS2 memory-card icon, little endian): u32 0x00010000, u32 shapes, u32 texture type (bit 3: RLE texture),
f32 1.0, u32 vertex count (multiple of 3: triangles); per vertex shapes x s16[4] position (1/4096), s16[4] normal,
s16[2] uv (1/4096), u8[4] colour; animation header u32 1, u32 frame length, f32 speed, u32 offset, u32 frames; per
frame u32 shape, u32 keys, keys x {f32, f32}; texture 128x128 ABGR1555 (RLE: u32 byte size, then u16 codes: code
>= 0xFF00 -> 0x10000 - code literal pixels follow, else the next pixel repeated code times)."""
import hashlib, os, struct, sys
import numpy as np

VERSION = 1
SS = 4                 # supersampling per icon pixel
YAW = np.pi + 0.85     # turn the model to face the viewer (both ears, both eyes; the PS2 browser spins it anyway)
CROP = 0.8             # bust: the top 80 % of the figure (head, ears, chocolate bar); the cut runs off the bottom edge
LCD_W, LCD_H = 48, 32


def parse_ico(b):
    magic, shapes, textype, _one, nv = struct.unpack_from('<IIIfI', b, 0)
    if magic != 0x00010000 or not shapes or nv % 3: raise ValueError('not a PS2 icon (magic/shape/vertex count)')
    off = 20; vs = 8 * shapes + 8 + 4 + 4
    raw = np.frombuffer(b, np.uint8, nv * vs, off).reshape(nv, vs); off += nv * vs
    pos = raw[:, :8].copy().view('<i2').reshape(nv, 4)[:, :3].astype(np.float64) / 4096.0   # shape 0 (rest pose)
    uv = raw[:, 8 * shapes + 8:8 * shapes + 12].copy().view('<i2').reshape(nv, 2).astype(np.float64) / 4096.0
    one, _flen, _spd, _poff, nframes = struct.unpack_from('<IIfII', b, off); off += 20
    if one != 1: raise ValueError('animation header')
    for _ in range(nframes):
        _sid, nkeys = struct.unpack_from('<II', b, off); off += 8 + 8 * nkeys
    if textype & 8:
        size, = struct.unpack_from('<I', b, off); off += 4; end = off + size; px = []
        while off < end:
            code, = struct.unpack_from('<H', b, off); off += 2
            if code >= 0xFF00:
                n = 0x10000 - code; px.extend(struct.unpack_from('<%dH' % n, b, off)); off += 2 * n
            else:
                px.extend([struct.unpack_from('<H', b, off)[0]] * code); off += 2
    else:
        px = list(struct.unpack_from('<16384H', b, off))
    if len(px) != 128 * 128: raise ValueError('texture: %d pixels' % len(px))
    t = np.array(px, np.uint32).reshape(128, 128)
    tex = np.stack([(t & 31), (t >> 5) & 31, (t >> 10) & 31], -1).astype(np.float64) * (255.0 / 31.0)
    return pos, uv, tex


def project(pos, yaw):
    c, s = np.cos(yaw), np.sin(yaw)
    x = pos[:, 0] * c + pos[:, 2] * s
    z = -pos[:, 0] * s + pos[:, 2] * c
    return np.stack([x, pos[:, 1], z], 1)     # screen x right, y down (PS2 icon y points down), z towards the viewer


def raster(p, uv, tex, w, h, box):
    """z-buffered textured triangles (nearest texel) into w x h; box = (x0, y0, scale) maps model x/y to pixels.
    Returns rgb (h, w, 3) and coverage mask (h, w)."""
    sx = (p[:, 0] - box[0]) * box[2]; sy = (p[:, 1] - box[1]) * box[2]
    rgb = np.zeros((h, w, 3)); zb = np.full((h, w), -np.inf); cov = np.zeros((h, w), bool)
    for t in range(len(p) // 3):
        i = slice(3 * t, 3 * t + 3)
        xs, ys, zs, us = sx[i], sy[i], p[i, 2], uv[i]
        den = (ys[1] - ys[2]) * (xs[0] - xs[2]) + (xs[2] - xs[1]) * (ys[0] - ys[2])
        if abs(den) < 1e-12: continue
        x0 = max(int(np.floor(xs.min())), 0); x1 = min(int(np.ceil(xs.max())), w - 1)
        y0 = max(int(np.floor(ys.min())), 0); y1 = min(int(np.ceil(ys.max())), h - 1)
        if x0 > x1 or y0 > y1: continue
        gx, gy = np.meshgrid(np.arange(x0, x1 + 1) + 0.5, np.arange(y0, y1 + 1) + 0.5)
        a = ((ys[1] - ys[2]) * (gx - xs[2]) + (xs[2] - xs[1]) * (gy - ys[2])) / den
        bb = ((ys[2] - ys[0]) * (gx - xs[2]) + (xs[0] - xs[2]) * (gy - ys[2])) / den
        cc = 1.0 - a - bb
        m = (a >= 0) & (bb >= 0) & (cc >= 0)
        if not m.any(): continue
        z = a * zs[0] + bb * zs[1] + cc * zs[2]
        sub = zb[y0:y1 + 1, x0:x1 + 1]
        m &= z > sub
        u = a * us[0, 0] + bb * us[1, 0] + cc * us[2, 0]; v = a * us[0, 1] + bb * us[1, 1] + cc * us[2, 1]
        tx = np.clip((u * 128).astype(int), 0, 127); ty = np.clip((v * 128).astype(int), 0, 127)
        sub[m] = z[m]
        rgb[y0:y1 + 1, x0:x1 + 1][m] = tex[ty[m], tx[m]]
        cov[y0:y1 + 1, x0:x1 + 1] |= m
    return rgb, cov


def render(pos, uv, tex, w, h):
    """Front view of the CROP bust fitted (aspect kept, centred across) into w x h: 1 pixel margin left, right and
    top, the cut at the bottom edge; area-averaged from SS x SS samples.
    Returns rgb (h, w, 3) float 0..255 (mean of covered samples) and coverage (h, w) 0..1."""
    p = project(pos, YAW)
    lo = p[:, :2].min(0); hi = p[:, :2].max(0).copy()
    hi[1] = lo[1] + (hi[1] - lo[1]) * CROP
    sc = min((w - 2) / (hi[0] - lo[0]), (h - 1) / (hi[1] - lo[1]))
    ox = lo[0] - ((w / sc) - (hi[0] - lo[0])) / 2; oy = lo[1] - 1 / sc
    rgb, cov = raster(p, uv, tex, w * SS, h * SS, (ox, oy, sc * SS))
    n = cov.reshape(h, SS, w, SS).sum((1, 3)).astype(np.float64)
    s = (rgb * cov[..., None]).reshape(h, SS, w, SS, 3).sum((1, 3))
    col = np.where(n[..., None] > 0, s / np.maximum(n, 1)[..., None], 0.0)
    return col, n / (SS * SS)


def median_cut(px, n):
    """Deterministic median cut on (N, 3) colours -> up to n box means (sorted by luminance, then RGB)."""
    boxes = [px]
    while len(boxes) < n:
        k = max(range(len(boxes)), key=lambda j: (np.ptp(boxes[j], 0).max() if len(boxes[j]) > 1 else -1, -j))
        bx = boxes[k]
        if len(bx) < 2 or np.ptp(bx, 0).max() == 0: break
        ch = int(np.argmax(np.ptp(bx, 0)))
        bx = bx[np.lexsort((bx[:, (ch + 2) % 3], bx[:, (ch + 1) % 3], bx[:, ch]))]
        h = len(bx) // 2
        boxes[k:k + 1] = [bx[:h], bx[h:]]
    cs = np.array([b.mean(0) for b in boxes])
    return cs[np.lexsort((cs[:, 2], cs[:, 1], cs[:, 0], cs @ [0.299, 0.587, 0.114]))]


def quantize(col, opaque, ncol):
    """Opaque pixels -> ncol colours in 4-bit-per-channel space (median cut + 8 k-means rounds, all deterministic).
    Returns palette (ncol, 3) of 0..15 ints and the index map (h, w) (-1 = transparent)."""
    px = col[opaque]
    cs = median_cut(px, ncol)
    for _ in range(8):
        d = ((px[:, None, :] - cs[None]) ** 2).sum(-1); a = d.argmin(1)
        cs = np.array([px[a == k].mean(0) if (a == k).any() else cs[k] for k in range(len(cs))])
    pal = np.clip(np.round(cs / 17.0), 0, 15).astype(int)
    pal = np.unique(pal, axis=0)                       # distinct 4444 entries only (sorted: deterministic)
    pal = pal[np.lexsort((pal[:, 2], pal[:, 1], pal[:, 0], pal @ [299, 587, 114]))]
    d = ((col[..., None, :] - pal[None, None] * 17.0) ** 2).sum(-1)
    idx = np.where(opaque, d.argmin(-1), -1)
    return pal, idx


def build_icon(pos, uv, tex):
    col, cov = render(pos, uv, tex, 32, 32)
    opaque = cov >= 0.5
    # 1-pixel dark outline around the silhouette: keeps the shape readable on the BIOS file-manager backgrounds
    pad = np.pad(opaque, 1)
    ring = ~opaque & (pad[:-2, 1:-1] | pad[2:, 1:-1] | pad[1:-1, :-2] | pad[1:-1, 2:])
    pal, idx = quantize(col, opaque, 14)
    outline = np.array([[2, 1, 2]])                     # near-black (dark plum), ARGB4444 0xF212
    pal = np.concatenate([outline, pal[~(pal == outline[0]).all(1)]])[:15]
    d = ((col[..., None, :] - pal[None, None] * 17.0) ** 2).sum(-1)
    d[..., 0] = np.inf                                  # the outline colour is for the ring only
    idx = np.where(opaque, d.argmin(-1) + 1, 0)
    idx[ring] = 1
    pal16 = [0x0000] + [0xF000 | r << 8 | g << 4 | b for r, g, b in pal] + [0x0000] * (15 - len(pal))
    bmp = bytes((int(idx[y, 2 * x]) << 4) | int(idx[y, 2 * x + 1]) for y in range(32) for x in range(16))
    return pal16, bmp, col, cov


def build_lcd(pos, uv, tex):
    """48x32 mono, the same bust: silhouette outline + dark areas (luminance below half the figure's median: Chip's
    crimson fur, eyes, the chocolate bar), so it reads like a black-ink cartoon on the green-grey LCD."""
    col, cov = render(pos, uv, tex, LCD_W, LCD_H)
    inside = cov >= 0.5
    pad = np.pad(inside, 1)
    edge = inside & ~(pad[:-2, 1:-1] & pad[2:, 1:-1] & pad[1:-1, :-2] & pad[1:-1, 2:])
    lum = col @ np.array([0.299, 0.587, 0.114])
    dark = inside & (lum < 0.5 * np.median(lum[inside]))
    on = edge | dark
    out = bytearray(LCD_W * LCD_H // 8)
    for y in range(LCD_H):
        for x in range(LCD_W):
            if on[y, x]: out[y * 6 + x // 8] |= 0x80 >> (x & 7)
    return bytes(out), on


def c_array(name, ctype, vals, per, fmt, align=''):
    rows = [', '.join(fmt % v for v in vals[i:i + per]) for i in range(0, len(vals), per)]
    return 'const %s %s[%d]%s = {\n    %s\n};\n' % (ctype, name, len(vals), align, ',\n    '.join(rows))


def main(a):
    if len(a) < 2: sys.exit(__doc__)
    src = open(a[0], 'rb').read()
    pos, uv, tex = parse_ico(src)
    pal, bmp, col, cov = build_icon(pos, uv, tex)
    lcd, on = build_lcd(pos, uv, tex)
    sha = hashlib.sha1(src).hexdigest()
    c = ('/* GENERATED by assets/tools/vmuicon/vmuicon.py (v%d) from ICONS/ICON.ICO sha1 %s: do not edit, never tracked\n'
         ' * (derived from game data). VMS icon: 32x32 4bpp + ARGB4444 palette; LCD: 48x32 1bpp, MSB left. */\n'
         '#include <stdint.h>\n' % (VERSION, sha))
    c += c_array('dc_vmu_icon_pal', 'uint16_t', pal, 8, '0x%04X')
    c += c_array('dc_vmu_icon_bmp', 'uint8_t', list(bmp), 16, '0x%02X', ' __attribute__((aligned(4)))')
    c += c_array('dc_vmu_lcd_bmp', 'uint8_t', list(lcd), 12, '0x%02X', ' __attribute__((aligned(4)))')
    out = a[1]
    if not os.path.exists(out) or open(out).read() != c:
        os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
        open(out + '.tmp', 'w').write(c); os.replace(out + '.tmp', out)
    if '--bin' in a:
        p = a[a.index('--bin') + 1]
        open(p, 'wb').write(b'VMIC' + struct.pack('<HH16H', VERSION, 0, *pal) + bmp + lcd)
    if '--png' in a:
        from PIL import Image
        d = a[a.index('--png') + 1]; os.makedirs(d, exist_ok=True)
        rgba = np.zeros((32, 32, 4), np.uint8)
        for y in range(32):
            for x in range(32):
                v = (bmp[y * 16 + x // 2] >> (4 if x % 2 == 0 else 0)) & 15; p16 = pal[v]
                rgba[y, x] = [((p16 >> 8) & 15) * 17, ((p16 >> 4) & 15) * 17, (p16 & 15) * 17, (p16 >> 12) * 17]
        Image.fromarray(rgba).resize((256, 256), Image.NEAREST).save(os.path.join(d, 'icon.png'))
        lc = np.where(on, 40, 200).astype(np.uint8)
        Image.fromarray(lc).resize((384, 256), Image.NEAREST).save(os.path.join(d, 'lcd.png'))
        r = np.dstack([np.clip(col, 0, 255), cov * 255]).astype(np.uint8)
        Image.fromarray(r).resize((256, 256), Image.NEAREST).save(os.path.join(d, 'render.png'))
    used = sorted(set(b >> 4 for b in bmp) | set(b & 15 for b in bmp))
    print('vmuicon: %s -> %s: %d colours used, %d/1024 icon pixels opaque, %d/1536 LCD dots' % (
        os.path.basename(a[0]), out, len(used), int((cov >= 0.5).sum()), int(on.sum())))


if __name__ == '__main__':
    main(sys.argv[1:])
