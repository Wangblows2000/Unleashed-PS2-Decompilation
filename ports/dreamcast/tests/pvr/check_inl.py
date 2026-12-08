#!/usr/bin/env python3
"""Checks for pvrtest_inl (tests/pvr/pvrtest_inl.c). Usage: check_inl.py RUN_DIR (last.png + serial.txt).
GS 640x448 -> PVR 640x480: rows at GS y 0 / 112 / 224 (56 tall) are PVR y 0 / 120 / 240 (60 tall), one column of
640 // N pixels per texture.
Row A (original bytes, pack) must equal row B (native leaf) and row C (overwritten staging copy) pixel for pixel,
and every cell must hold texture content (not the clear colour, not flat). Counters from serial.txt:
inline transfers == expected, both negative cases rejected, 0 MISS, 0 preload failures. Lifetime (the screen is drawn
from the last of its reloads): every 'PVRINL: lifetime' line printed, no MISMATCH, verdict PASS."""
import re, sys
from PIL import Image
d = sys.argv[1]
im = Image.open(d + '/last.png').convert('RGB')
ser = open(d + '/serial.txt', errors='replace').read()
names = ['t8_128x64', 't8_ui_128x64', 't4_128x128', 't4_32x32', 'ct32_64x64', 'ct16_64x64', 't8_mip_64x64', 'ct16_512_band',
         'nep_t4_64x64', 'nep_t8_64x64', 't8_btn_128x64']
W = 640 // len(names)
staged = {0, 2, 3, 6, 8, 9}
fail = 0
def cell(c, r): return [im.getpixel((c * W + x, r * 120 + y)) for y in range(2, 58) for x in range(2, W - 2)]
for c, n in enumerate(names):
    a, b = cell(c, 0), cell(c, 1)
    content = len(set(a)) > 4 and sum(p == (40, 40, 40) for p in a) < len(a) // 4
    eq_b = a == b
    eq_c = cell(c, 2) == b if c in staged else None
    ok = content and eq_b and eq_c is not False
    fail += not ok
    print('%-4s %-14s content %s colours %3d  A==B %s  B==C %s' % ('ok' if ok else 'FAIL', n, content, len(set(a)), eq_b, eq_c))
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
sys.exit(1 if fail else 0)
