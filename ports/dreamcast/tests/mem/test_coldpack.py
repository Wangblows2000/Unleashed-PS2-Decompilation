#!/usr/bin/env python3
"""Host test of the COLD.BIN writer's helpers (src/mem/tools/coldpack.py; plain .cold image since the DCC1 format was
removed 2026-12-10): page temperature parsing (--temp: "page count", "count symbol", serial "cold: temp" reports),
symbol -> page mapping, --temp-export, ambiguous names; with a real ELF also the .cold extraction (must equal
sh-elf-objcopy -O binary -j .cold) and its cold symbols.
Run from ports/dreamcast:  python3 tests/mem/test_coldpack.py [GAME_COLD.ELF]   (on demand: coldpack.py changes)"""
import os, subprocess, sys, tempfile
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'mem', 'tools'))
import coldpack
from coldpack import PAGE

fails = 0
def check(name, ok, msg=''):
    global fails
    print('TEST %s %s%s' % (name, 'PASS' if ok else 'FAIL', '' if ok else ' ' + msg))
    fails += not ok

tmp = tempfile.mkdtemp(prefix='coldpack_')
tf = os.path.join(tmp, 'temp.tsv'); open(tf, 'w').write('# page count\n0 4\n2 1\n2 2\n6 2\n')
sf = os.path.join(tmp, 'serial.txt')
open(sf, 'w').write('boot\ncold: temp 0: 1 0 0 0 0 0 0 0\nnoise 5 5 x\ncold: temp 0: 5 0 0 1 0 0 0 0\n')
check('temp_parse', coldpack.read_temp([tf], 8) == [4, 0, 3, 0, 0, 0, 2, 0]
      and coldpack.read_temp([sf], 8) == [5, 0, 0, 1, 0, 0, 0, 0]
      and coldpack.read_temp([tf, sf], 8) == [9, 0, 3, 1, 0, 0, 2, 0], str(coldpack.read_temp([tf, sf], 8)))
# symbol-level temperature (survives relinks): "count symbol" lines -> pages via the ELF's cold symbols
syms = [(0, 100, '_f_a'), (PAGE * 2 - 10, 20, '_f_b'), (PAGE * 3, 10, '_f_c'), (PAGE * 3 + 64, 8, '_f_d')]
yf = os.path.join(tmp, 'syms.txt'); open(yf, 'w').write('# x\n5 _f_a\n2 _f_b\n9 _f_unknown\n')
check('temp_symbols_to_pages', coldpack.read_temp([yf], 4, syms) == [5, 2, 2, 0], str(coldpack.read_temp([yf], 4, syms)))
ef = os.path.join(tmp, 'export.txt')
nexp = coldpack.export_temp([0, 7, 0, 3], syms, ef)
lines = [l.split() for l in open(ef) if not l.startswith('#')]
check('temp_export', nexp == 3 and lines == [['7', '_f_b'], ['3', '_f_c'], ['3', '_f_d']], str(lines))
check('temp_export_roundtrip_superset', all(a >= b for a, b in zip(coldpack.read_temp([ef], 4, syms), [0, 7, 0, 3])),
      str(coldpack.read_temp([ef], 4, syms)))
# a name defined twice (static helper copied into several objects) is ambiguous: not exported, not mapped
dsyms = syms + [(PAGE * 1 + 8, 16, '_dup'), (PAGE * 3 + 200, 16, '_dup')]
df = os.path.join(tmp, 'dup.txt'); open(df, 'w').write('4 _dup\n2 _f_a\n')
check('temp_dup_name_ignored', coldpack.read_temp([df], 4, dsyms) == [2, 0, 0, 0], str(coldpack.read_temp([df], 4, dsyms)))
dexp = os.path.join(tmp, 'dupexp.txt'); coldpack.export_temp([0, 7, 0, 3], dsyms, dexp)
check('temp_export_skips_dup', '_dup' not in open(dexp).read(), open(dexp).read())

if len(sys.argv) > 1:
    elf = sys.argv[1]
    vma, img = coldpack.elf_section(elf, '.cold')
    raw = os.path.join(tmp, 'objcopy.bin')
    subprocess.run(['sh-elf-objcopy', '-O', 'binary', '-j', '.cold', elf, raw], check=True)
    check('elf_section_equals_objcopy', open(raw, 'rb').read() == img, '%d bytes' % len(img))
    ys = coldpack.elf_cold_syms(elf, vma, len(img))
    check('elf_cold_syms', len(ys) > 100 and all(0 <= o < len(img) and o + n <= len(img) + PAGE for o, n, _ in ys), '%d' % len(ys))
print('COLDPACK TEST DONE %d' % fails)
sys.exit(1 if fails else 0)
