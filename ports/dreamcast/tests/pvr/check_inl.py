#!/usr/bin/env python3
"""Checks for pvrtest_inl (tests/pvr/pvrtest_inl.c). Usage: check_inl.py RUN_DIR [INL_DIR]
(RUN_DIR: last.png + serial.txt; INL_DIR: the test's $(B)/inl, mk_leaves.py output).
GS 640x448 -> PVR 640x480: rows at GS y 0 / 112 / 224 / 336 (56 tall) are PVR y 0 / 120 / 240 / 360 (60 tall), one
column of 640 // N pixels per texture.
Row A (original bytes, pack) must equal row B (native leaf), row C (overwritten staging copy) and row D (the game's
payload cache copy, func_005041B0 through __wrap_func_005041B0; 'payload copies' line: wrapper present) pixel for pixel,
except cells whose leaf record is reduced by the texture diet (pvrtex.DIET, record fmt & FMT_NS): there B == C == D
and the reference check below (texel = floor((pixel + 0.5) * f / 2^shift) per axis of the reduced texture) prove the UV mapping,
and every cell must hold texture content (not the clear colour, not flat). Counters from serial.txt:
inline transfers == expected, both negative cases rejected, 0 MISS, 0 preload failures. Lifetime (the screen is drawn
from the last of its reloads): every 'PVRINL: lifetime' line printed, no MISMATCH, verdict PASS.
Reference (INL_DIR given): row B of every cell against the host decode of its leaf (tests/pvr/pvn_decode.py: the texels
the PowerVR2 must sample, VQ through the codebook and the rectangular twiddle): nearest sampling, texel =
floor((pixel + 0.5) * f) mod size (f = 1.5, 7.5 for >= 512 wide: draw() in pvrtest_inl.c); no channel off by more than
12 (16-bit framebuffer). Rows A == B == C == D alone pass when every path decodes a texture the same wrong way."""
import os, re, sys
import numpy as np
from PIL import Image
d = sys.argv[1]
im = Image.open(d + '/last.png').convert('RGB')
ser = open(d + '/serial.txt', errors='replace').read()
names = ['t8_128x64', 't8_ui_128x64', 't4_128x128', 't4_32x32', 'ct32_64x64', 'ct16_64x64', 't8_mip_64x64', 'ct16_512_band',
         'nep_t4_64x64', 'nep_t8_64x64', 't8_btn_128x64', 't4_bake_vq_128x64', 't8_vq_64x128']
inl = sys.argv[2] if len(sys.argv) > 2 else None
if inl:   # names and leaf payload offsets from the generated header (same order as the columns)
    rows = re.findall(r'\{ "(\w+)", (\d+), (\d+), \d+, \d+, inl_x\d+ \}', open(os.path.join(inl, 'inl_data.h')).read())
    names, leaf_pay = [r[0] for r in rows], [int(r[2]) for r in rows]
W = 640 // len(names)
staged = {0, 2, 3, 6, 8, 9}
fail = 0
def cell(c, r): return [im.getpixel((c * W + x, r * 120 + y)) for y in range(2, 58) for x in range(2, W - 2)]
reduced = set()
if inl:   # cells whose leaf TEX record carries a diet shift
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import pvn_decode, pvrtex
    pvrtex._hashlib(inl)
    _blob = open(os.path.join(inl, 'inl_blob.bin'), 'rb').read()
    for c in range(len(names)):
        if any(r[0] == pvrtex.K_TEX and r[5] & pvrtex.FMT_NS for r in pvn_decode.block(_blob, leaf_pay[c])[0]): reduced.add(c)
for c, n in enumerate(names):
    a, b = cell(c, 0), cell(c, 1)
    content = len(set(a)) > 4 and sum(p == (40, 40, 40) for p in a) < len(a) // 4
    eq_b = a == b or (c in reduced and len(set(b)) > 4)
    eq_c = cell(c, 2) == b if c in staged else None
    eq_d = cell(c, 3) == b
    ok = content and eq_b and eq_c is not False and eq_d
    fail += not ok
    print('%-4s %-14s content %s colours %3d  A==B %s  B==C %-5s B==D %s%s' % ('ok' if ok else 'FAIL', n, content, len(set(a)), eq_b,
                                                                           eq_c, eq_d, '  (diet: A is the full-size original)' if c in reduced else ''))
pc = re.search(r'payload copies: wrapper (\w+), (\d+) copies, (\d+) hits', ser)
pok = bool(pc and pc.group(1) == 'yes' and int(pc.group(2)) == len(names) and int(pc.group(3)) == len(names)) and \
    'second call returned another copy' not in ser
fail += not pok
print('%-4s %s' % ('ok' if pok else 'FAIL', pc and pc.group(0)))
m = re.search(r'inl (\d+) \(expect (\d+)', ser); neg = re.search(r'negative: inl \+(\d+) \(expect 1\) bad \+(\d+)', ser)
f30 = re.search(r'frame 30: tex (\d+) clut (\d+) MISS (\d+).*?\| inl (\d+) fail (\d+)', ser)
cnt = bool(m and m.group(1) == m.group(2) and neg and neg.groups() == ('1', '1') and f30 and f30.group(3) == '0' and f30.group(5) == '0')
fail += not cnt
print('%-4s counters: %s %s %s' % ('ok' if cnt else 'FAIL', m and m.group(0), neg and neg.group(0), f30 and f30.group(0)))
lt = [l.strip() for l in ser.splitlines() if l.startswith('PVRINL: lifetime')]
lok = len(lt) >= 6 and not any('MISMATCH' in l for l in lt) and lt[-1].endswith('-> PASS')
fail += not lok
for l in lt: print('     ' + l[8:])
print('%-4s lifetime (release -> baseline, reload, in-place / swap reuse)' % ('ok' if lok else 'FAIL'))
if inl:
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import pvn_decode, pvrtex
    pvrtex._hashlib(inl)
    blob = open(os.path.join(inl, 'inl_blob.bin'), 'rb').read()
    shot = np.asarray(im).astype(int)
    for c, n in enumerate(names):
        img, recs, sid, ok = pvn_decode.decode_at(blob, leaf_pay[c])
        h, w = img.shape[:2]
        su, sv = pvrtex.ns_of(next(r[5] for r in recs if r[0] == pvrtex.K_TEX))
        g = 7.5 if w << su >= 512 else 1.5          # GS texel step per pixel (draw() in pvrtest_inl.c)
        fu, fv = g / (1 << su), g / (1 << sv)       # in texels of the stored size
        py, px = np.mgrid[2:58, 2:W - 2]
        exp = img[((py + 0.5) * fv).astype(int) % h, ((px + 0.5) * fu).astype(int) % w, :3].astype(int)
        d = np.abs(exp - shot[120 + py, c * W + px]).max(-1)
        vq = pvn_decode.is_vq(recs)
        cb = [(len(r[6]) - w * h // 4) // 8 for r in recs if r[0] == pvrtex.K_TEX and r[5] & pvrtex.F_VQ]
        rok = ok and int((d > 12).sum()) == 0
        fail += not rok
        print('%-4s ref %-18s %3dx%-3d fmt %d%s%s  off > 12: %4d of %d, max %3d' % (
            'ok' if rok else 'FAIL', n, w, h, next(r[5] >> 27 & 7 for r in recs if r[0] == pvrtex.K_TEX),
            ' VQ cb %d' % cb[0] if vq else '', ' diet 1/%d x 1/%d' % (1 << su, 1 << sv) if su or sv else '', int((d > 12).sum()), d.size, int(d.max())))
else:
    print('     ref: skipped (no INL_DIR)')
sys.exit(1 if fail else 0)
