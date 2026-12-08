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
if coldpack.shutil.which('7z'):
    blob7, rows7 = coldpack.pack(code * 2 + noise[:3000], 'auto', 2)
    check('auto_7z_roundtrip', coldpack.unpack(blob7) == code * 2 + noise[:3000] and host_ok(blob7, code * 2 + noise[:3000], 'auto')[0])

if len(sys.argv) > 1:
    elf = sys.argv[1]
    vma, img = coldpack.elf_section(elf, '.cold')
    raw = os.path.join(tmp, 'objcopy.bin')
    subprocess.run(['sh-elf-objcopy', '-O', 'binary', '-j', '.cold', elf, raw], check=True)
    check('elf_section_equals_objcopy', open(raw, 'rb').read() == img, '%d bytes' % len(img))
    blob, rows = coldpack.pack(img, os.environ.get('COLDPACK_ENCODER', 'auto'), 2)
    check('elf_python', coldpack.unpack(blob) == img)
    ok, out = host_ok(blob, img, 'elf')
    check('elf_dc_inflate', ok, out)
    print('INFO', out)
    print('INFO elf .cold %d bytes -> %d bytes (%.1f%%), %d pages, %d stored' % (len(img), len(blob), 100.0 * len(blob) / len(img),
          len(rows), sum(1 for r in rows if r[3] == 'stored')))
print('COLDPACK TEST DONE %d' % fails)
sys.exit(1 if fails else 0)
