#!/usr/bin/env python3
"""Host test of the build-time VMU art (assets/tools/vmuicon/vmuicon.py) and of its path into a VMS save.
usage: check_icon.py ICON.ICO OUTDIR        (make -f tests/vmu/Makefile icon; run from ports/dreamcast)
  1 determinism: two runs give byte-identical vmuicon_gen.c and raw dumps
  2 palette: 16 ARGB4444 entries, entry 0 fully transparent, every used entry 1..15 fully opaque, no duplicate used
    colours, unused entries zero; at least 8 colours used
  3 icon: 32x32, opaque share 30-90 %, top corners transparent, figure centred (+-2 px), colours within a mean
    4-bit-step error of the float render (quantizing loses at most a few steps)
  4 LCD: 48x32, 8-45 % dots, centred (+-2 px), the generated C array equals the raw dump
  5 VMS: tests/vmu/icon_image.c saves SYS + DAT0 through src/vmu with the generated arrays; tests/vmu/vmu_ls.py
    parses the image: header CRC ok, 1 icon frame, speed 0, no eyecatch, palette and pixels equal the dump, block
    counts unchanged (SYS 2, DAT0 within MCC_SLOT_BLOCKS)
Previews (verification only): OUTDIR/png/{icon,lcd,render}.png, OUTDIR/vms/<file>_0.png. Exit 0 = ALL PASS."""
import filecmp, os, re, struct, subprocess, sys
import numpy as np

PORT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
TOOL = os.path.join(PORT, 'assets', 'tools', 'vmuicon', 'vmuicon.py')
sys.path.insert(0, os.path.dirname(TOOL)); sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import vmuicon, vmu_ls

fails = 0
def check(ok, what):
    global fails
    print('  %s %s' % ('ok  ' if ok else 'FAIL', what))
    if not ok: fails += 1


def gen(ico, d, png=False):
    os.makedirs(d, exist_ok=True)
    cmd = [sys.executable, TOOL, ico, os.path.join(d, 'vmuicon_gen.c'), '--bin', os.path.join(d, 'vmuicon.bin')]
    subprocess.check_call(cmd + (['--png', os.path.join(d, 'png')] if png else []))
    return open(os.path.join(d, 'vmuicon.bin'), 'rb').read(), os.path.join(d, 'vmuicon_gen.c')


def main(a):
    sys.stdout.reconfigure(line_buffering=True)
    ico, out = a[0], a[1]
    b1, c1 = gen(ico, os.path.join(out, 'run1'), True)
    b2, c2 = gen(ico, os.path.join(out, 'run2'))
    print('1 determinism')
    check(b1 == b2 and filecmp.cmp(c1, c2, shallow=False), 'two runs: identical vmuicon_gen.c and dump')
    check(len(b1) == 8 + 32 + 512 + 192 and b1[:4] == b'VMIC', 'dump layout (%d B)' % len(b1))
    pal = list(struct.unpack_from('<16H', b1, 8)); bmp = b1[40:552]; lcd = b1[552:744]
    idx = np.array([(bmp[i // 2] >> (4 if i % 2 == 0 else 0)) & 15 for i in range(1024)]).reshape(32, 32)
    used = sorted(set(idx.ravel().tolist()))
    print('2 palette')
    check(pal[0] == 0, 'entry 0 = 0x0000 (transparent)')
    check(all(pal[k] >> 12 == 15 for k in used if k), 'used entries 1..15 opaque (alpha 15)')
    check(len(set(pal[k] for k in used)) == len(used), 'no duplicate used colours')
    check(all(pal[k] == 0 for k in range(16) if k not in used and k), 'unused entries zero')
    check(len(used) >= 8, '%d colours used (>= 8)' % len(used))
    print('3 icon')
    op = idx > 0
    check(0.3 <= op.mean() <= 0.9, 'opaque share %.0f %%' % (100 * op.mean()))
    check(not op[0, 0] and not op[0, 31], 'top corners transparent')
    xs = np.nonzero(op.any(0))[0]
    check(abs((xs[0] + xs[-1]) / 2 - 15.5) <= 2, 'centred across (columns %d..%d)' % (xs[0], xs[-1]))
    pos, uv, tex = vmuicon.parse_ico(open(ico, 'rb').read())
    col, cov = vmuicon.render(pos, uv, tex, 32, 32)
    inner = (cov >= 0.5) & (idx > 1)                      # figure pixels (the outline ring is entry 1)
    got = np.array([[(pal[v] >> 8 & 15, pal[v] >> 4 & 15, pal[v] & 15) for v in r] for r in idx], float) * 17
    err = np.abs(got - col)[inner].mean() / 17
    check(err <= 1.5, 'mean colour error %.2f 4-bit steps vs the render (<= 1.5)' % err)
    print('4 LCD')
    on = np.array([[(lcd[y * 6 + x // 8] >> (7 - x % 8)) & 1 for x in range(48)] for y in range(32)], bool)
    check(0.08 <= on.mean() <= 0.45, 'dots %.0f %%' % (100 * on.mean()))
    xs = np.nonzero(on.any(0))[0]
    check(abs((xs[0] + xs[-1]) / 2 - 23.5) <= 2, 'centred across (columns %d..%d)' % (xs[0], xs[-1]))
    carr = re.search(r'dc_vmu_lcd_bmp\[192\][^{]*\{([^}]*)\}', open(c1).read()).group(1)
    check(bytes(int(x, 16) for x in carr.replace(',', ' ').split()) == lcd, 'C array dc_vmu_lcd_bmp = dump')
    print('5 VMS save through src/vmu (icon_image.c + vmuicon_gen.c)')
    exe = os.path.join(out, 'icon_image'); img = os.path.join(out, 'vmu_icon.bin')
    subprocess.check_call(['cc', '-std=c11', '-O2', '-Wall', '-Wextra', '-o', exe,
                           os.path.join(PORT, 'tests/vmu/icon_image.c'), c1] +
                          [os.path.join(PORT, 'src/vmu', f) for f in ('vmu_card.c', 'vmu_fs.c', 'vmu_util.c')])
    subprocess.check_call([exe, img])
    s, files = vmu_ls.parse(open(img, 'rb').read())
    names = {f['name']: f for f in files}
    check(set(names) == {'SONICULSYS_A', 'SONICULDAT0A'}, 'files %s' % sorted(names))
    hdr = re.search(r'#define MCC_SLOT_BLOCKS (\d+)', open(os.path.join(PORT, 'src/vmu/vmu_card.h')).read())
    for n, f in sorted(names.items()):
        check(f['crc_ok'] and f['nicon'] == 1 and f['speed'] == 0 and f['eye'] == 0,
              '%s: VMS CRC ok, 1 icon frame, speed 0, no eyecatch' % n)
        check(f['pal'] == pal, '%s: header palette = generated palette' % n)
        want = [[vmu_ls.argb(pal[v]) for v in r] for r in idx.tolist()]
        check(f['icons'][0] == want, '%s: header icon pixels = generated bitmap' % n)
    check(names.get('SONICULSYS_A', {}).get('size') == 2, 'SYS = 2 blocks')
    check(names.get('SONICULDAT0A', {}).get('size', 99) <= int(hdr.group(1)), 'DAT0 = %s blocks (<= MCC_SLOT_BLOCKS %s)'
          % (names.get('SONICULDAT0A', {}).get('size'), hdr.group(1)))
    subprocess.call([sys.executable, os.path.join(PORT, 'tests/vmu/vmu_ls.py'), img, '--icon-png', os.path.join(out, 'vms')])
    print('check_icon: %s' % ('ALL PASS' if not fails else '%d FAIL' % fails))
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
