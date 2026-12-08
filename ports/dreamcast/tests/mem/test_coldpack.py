#!/usr/bin/env python3
"""Host round trip of the COLD.BIN packer (src/mem/tools/coldpack.py): synthetic images through the Python
reference reader AND the port's decoder (tests/mem/coldpack_host.c = src/platform/dc_inflate.c), plus an
optional real ELF (its .cold section must equal sh-elf-objcopy -O binary -j .cold).
Run from ports/dreamcast:  python3 tests/mem/test_coldpack.py [GAME_COLD.ELF]"""
import os, random, subprocess, sys, tempfile
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'mem', 'tools'))
import coldpack
from coldpack import PAGE, SECTOR, STORED

fails = 0
def check(name, ok, msg=''):
    global fails
    print('TEST %s %s%s' % (name, 'PASS' if ok else 'FAIL', '' if ok else ' ' + msg))
    fails += not ok

tmp = tempfile.mkdtemp(prefix='coldpack_')
host = os.path.join(tmp, 'coldpack_host')
subprocess.run(['cc', '-O2', '-Wall', '-o', host, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'coldpack_host.c')], check=True)

def host_ok(blob, img, tag):
    zp, ip = os.path.join(tmp, tag + '.z'), os.path.join(tmp, tag + '.img')
    open(zp, 'wb').write(blob); open(ip, 'wb').write(img)
    r = subprocess.run([host, zp, ip], capture_output=True, text=True)
    return r.returncode == 0, r.stdout.strip()

def table(blob):
    import struct
    np, = struct.unpack_from('<I', blob, 12)
    return [struct.unpack_from('<II', blob, 32 + 8 * i) for i in range(np)]

rnd = random.Random(1951)
code = bytes(rnd.choice(b'\x00\x01\x09\x2f\x6e\xe3\x8c\x40\x0b\xd1\x7f') for _ in range(PAGE))   # compressible
noise = bytes(rnd.getrandbits(8) for _ in range(PAGE))                                            # incompressible
cases = {
    'compressible': code * 3,
    'incompressible': noise * 2,
    'mixed_partial_last': code + noise + code[:5000] + noise[:777],
    'zeros': bytes(PAGE * 2 + 123),
    'one_byte': b'\x09',
}
# near-64 KiB DEFLATE output after a packed page: stored when offset % 2048 + length > 64 KiB (one 32-sector read)
p1 = noise[:PAGE - 900] + bytes(900)
z1 = len(coldpack.deflate_zlib(p1))
for k in range(0, PAGE, 499):
    p0 = code[:k] + bytes(PAGE - k)
    if (SECTOR + len(coldpack.deflate_zlib(p0))) % SECTOR + z1 > PAGE: break
cases['bound'] = p0 + p1
for tag, img in cases.items():
    blob, rows = coldpack.pack(img, 'zlib', 2)
    check(tag + '_python', coldpack.unpack(blob) == img)
    ok, out = host_ok(blob, img, tag)
    check(tag + '_dc_inflate', ok, out)
    t = table(blob)
    check(tag + '_layout', all((o % SECTOR == 0 and l & ~STORED <= PAGE) if l & STORED else (o % SECTOR + l <= PAGE)
                               for o, l in t) and len(blob) % SECTOR == 0, str(t))
check('incompressible_stored', all(l & STORED for _, l in table(coldpack.pack(noise * 2, 'zlib')[0])))
check('compressible_packed', not any(l & STORED for _, l in table(coldpack.pack(code * 3, 'zlib')[0])))
b = coldpack.pack(cases['bound'], 'zlib')[0]; tb = table(b)
check('bound_respected', all(o % SECTOR + l <= PAGE for o, l in tb if not l & STORED) and z1 < PAGE and tb[1][1] & STORED, str(tb))
import struct as _st
bc = coldpack.pack(code * 2, 'zlib', 2, 4)[0]
check('chunk_hint', _st.unpack_from('<I', bc, 24)[0] == 4 and coldpack.unpack(bc) == code * 2 and host_ok(bc, code * 2, 'chunk')[0])
# --target-saving / --temp: coldest pages compressed first, the smallest such set that reaches the target
half = bytes(rnd.choice(b'\x00\x01\x09') for _ in range(PAGE // 2)) + noise[:PAGE // 2]          # compresses ~50%
timg = code * 4 + half * 4                                    # pages 0-3 shrink a lot, 4-7 about half
tpages, tcomp = coldpack.compress_all(timg, 'zlib', 2)
tsave = [len(p) - len(z) for p, (_, z) in zip(tpages, tcomp)]
temp = [9, 0, 3, 1, 0, 0, 2, 0]                                # page-in counts: 1, 4, 5, 7 coldest (0), then 3, 6, 2, 0
plain_sz = len(timg)
def saved(allow): return plain_sz - coldpack.layout(timg, tpages, tcomp, 0, allow, True)[0]
tgt = saved({1, 4, 5}) + 1                                    # needs a 4th page; the next coldest is 7 (count 0)
al = coldpack.select_pages(timg, tpages, tcomp, tgt, temp)
check('target_coldest_first', al == {1, 4, 5, 7}, str(sorted(al)))
check('target_minimal', saved(al) >= tgt and saved(al - {7}) < tgt, '%d %d' % (saved(al), tgt))
tb2, tr2 = coldpack.pack(timg, 'zlib', 2, 0, tgt, temp)
st = [r[0] for r in tr2 if r[3] == 'stored']
check('target_rest_stored', st == [0, 2, 3, 6], str(st))
check('target_roundtrip', coldpack.unpack(tb2) == timg and host_ok(tb2, timg, 'target')[0]
      and plain_sz - len(tb2) >= tgt and all(o % SECTOR == 0 for o, l in table(tb2) if l & STORED))
al0 = coldpack.select_pages(timg, tpages, tcomp, 0, temp)   # all stored = plain + header sector: one page pays for it
check('target_zero_not_bigger_than_plain', al0 == {1} and saved(al0) >= 0 and saved(set()) < 0, str(sorted(al0)))
check('target_unreachable_all', coldpack.select_pages(timg, tpages, tcomp, 10**9, temp) == set(range(8)))
al_nt = coldpack.select_pages(timg, tpages, tcomp, tgt)        # no temperature: largest saving first (pages 0-3)
check('target_no_temp_largest_first', al_nt <= {0, 1, 2, 3} and len(al_nt) == len(al_nt & {0, 1, 2, 3}), str(sorted(al_nt)))
tf = os.path.join(tmp, 'temp.tsv'); open(tf, 'w').write('# page count\n0 4\n2 1\n2 2\n6 2\n')
sf = os.path.join(tmp, 'serial.txt')
open(sf, 'w').write('boot\ncold: temp 0: 1 0 0 0 0 0 0 0\nnoise 5 5 x\ncold: temp 0: 5 0 0 1 0 0 0 0\n')
check('temp_parse', coldpack.read_temp([tf], 8) == [4, 0, 3, 0, 0, 0, 2, 0]
      and coldpack.read_temp([sf], 8) == [5, 0, 0, 1, 0, 0, 0, 0]
      and coldpack.read_temp([tf, sf], 8) == [9, 0, 3, 1, 0, 0, 2, 0], str(coldpack.read_temp([tf, sf], 8)))
check('size_parse', coldpack.parse_size('3.0M') == 3000000 and coldpack.parse_size('2Mi') == 2097152
      and coldpack.parse_size('1500') == 1500 and coldpack.parse_size('64KiB') == 65536)
# --store-min-pageins: pages with fewer page-ins compressed, hotter stored; --target-saving as a floor
al_k = coldpack.select_pages(timg, tpages, tcomp, None, temp, 0, 2)
check('store_min_cold_compressed', al_k == {1, 3, 4, 5, 7}, str(sorted(al_k)))
al_kt = coldpack.select_pages(timg, tpages, tcomp, saved({1, 3, 4, 5, 7}) + 1, temp, 0, 2)
check('store_min_target_floor', al_kt == {1, 3, 4, 5, 6, 7}, str(sorted(al_kt)))
bk, rk = coldpack.pack(timg, 'zlib', 2, 0, None, temp, 2)
check('store_min_roundtrip', coldpack.unpack(bk) == timg and [r[0] for r in rk if r[3] == 'stored'] == [0, 2, 6]
      and host_ok(bk, timg, 'storemin')[0], str([r[0] for r in rk if r[3] == 'stored']))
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
if coldpack.shutil.which('7z'):
    blob7, rows7 = coldpack.pack(code * 2 + noise[:3000], 'auto', 2)
    check('auto_7z_roundtrip', coldpack.unpack(blob7) == code * 2 + noise[:3000] and host_ok(blob7, code * 2 + noise[:3000], 'auto')[0])

if len(sys.argv) > 1:
    elf = sys.argv[1]
    vma, img = coldpack.elf_section(elf, '.cold')
    raw = os.path.join(tmp, 'objcopy.bin')
    subprocess.run(['sh-elf-objcopy', '-O', 'binary', '-j', '.cold', elf, raw], check=True)
    check('elf_section_equals_objcopy', open(raw, 'rb').read() == img, '%d bytes' % len(img))
    ys = coldpack.elf_cold_syms(elf, vma, len(img))
    check('elf_cold_syms', len(ys) > 100 and all(0 <= o < len(img) and o + n <= len(img) + PAGE for o, n, _ in ys), '%d' % len(ys))
    blob, rows = coldpack.pack(img, os.environ.get('COLDPACK_ENCODER', 'auto'), 2)
    check('elf_python', coldpack.unpack(blob) == img)
    ok, out = host_ok(blob, img, 'elf')
    check('elf_dc_inflate', ok, out)
    print('INFO', out)
    print('INFO elf .cold %d bytes -> %d bytes (%.1f%%), %d pages, %d stored' % (len(img), len(blob), 100.0 * len(blob) / len(img),
          len(rows), sum(1 for r in rows if r[3] == 'stored')))
print('COLDPACK TEST DONE %d' % fails)
sys.exit(1 if fails else 0)
