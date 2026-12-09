#!/usr/bin/env python3
"""Replace 1ST_READ.BIN in a copy of a game GDI (test ELFs on the real disc data).

usage: patch_gdi.py ELF SRC_GDI_DIR OUT_GDI_DIR [NAME=FILE ...]
First run copies SRC (track03 sparse); later runs only rewrite the boot file in OUT. The boot file is placed at
the end of the high-density area like tools/make_gdi.py (old copy zeroed, directory record updated).
NAME=FILE replaces another root-directory file in place (must fit in its current extent), e.g.
PSDATA.BIN=build-gdrom/chk/psdata_dcz1.bin; the replacement stays in OUT until the GDI dir is recreated."""
import os, shutil, struct, subprocess, sys, tempfile

GD_START, GD_END = 45000, 549150
OBJCOPY = '/opt/toolchains/sh-elf/bin/sh-elf-objcopy'

def records(f):
    f.seek(16 * 2048); pvd = f.read(2048); assert pvd[:6] == b'\x01CD001'
    root, rsize = struct.unpack_from('<I', pvd, 158)[0], struct.unpack_from('<I', pvd, 166)[0]
    for s in range((rsize + 2047) // 2048):
        f.seek((root - GD_START + s) * 2048); sec = bytearray(f.read(2048)); p = 0
        while p < 2048 and sec[p]:
            yield root - GD_START + s, sec, p, sec[p + 33:p + 33 + sec[p + 32]].split(b';')[0].upper()
            p += sec[p]

def replace(t3, name, path):
    data = open(path, 'rb').read()
    with open(t3, 'r+b') as f:
        for rs, sec, p, nm in records(f):
            if nm != name.upper().encode(): continue
            lba, size = struct.unpack_from('<I', sec, p + 2)[0], struct.unpack_from('<I', sec, p + 10)[0]
            old_n, n = (size + 2047) // 2048, (len(data) + 2047) // 2048
            if n > old_n: sys.exit('patch_gdi: %s: %d bytes do not fit in %d' % (name, len(data), size))
            f.seek((lba - GD_START) * 2048); f.write(data + bytes(old_n * 2048 - len(data)))
            struct.pack_into('<I', sec, p + 10, len(data)); struct.pack_into('>I', sec, p + 14, len(data))
            f.seek(rs * 2048); f.write(sec)
            print('patch_gdi: %s <- %s (%d bytes, was %d) at LBA %d' % (name, path, len(data), size, lba))
            return
    sys.exit('patch_gdi: %s not found' % name)

def main(elf, src, out, *extra):
    os.makedirs(out, exist_ok=True)
    for n in ('disc.gdi', 'track01.bin', 'track02.raw'):
        if not os.path.exists(os.path.join(out, n)): shutil.copy2(os.path.join(src, n), os.path.join(out, n))
    t3 = os.path.join(out, 'track03.bin')
    if not os.path.exists(t3):
        subprocess.run(['cp', '--sparse=always', os.path.join(src, 'track03.bin'), t3], check=True)
    for e in extra:
        replace(t3, *e.split('=', 1))
    with tempfile.TemporaryDirectory() as tmp:
        b = os.path.join(tmp, 'b.bin')
        subprocess.run([OBJCOPY, '-O', 'binary', '-R', '.stack', '-R', '.cold', elf, b], check=True)   # .cold ships as COLD.BIN (as make_gdi.py)
        data = open(b, 'rb').read()
    n = (len(data) + 2047) // 2048
    with open(t3, 'r+b') as f:
        f.seek(16 * 2048); pvd = f.read(2048); assert pvd[:6] == b'\x01CD001'
        root, rsize = struct.unpack_from('<I', pvd, 158)[0], struct.unpack_from('<I', pvd, 166)[0]
        for s in range((rsize + 2047) // 2048):
            f.seek((root - GD_START + s) * 2048); sec = bytearray(f.read(2048)); p = 0
            while p < 2048 and sec[p]:
                if sec[p + 33:p + 33 + sec[p + 32]].split(b';')[0].upper() == b'1ST_READ.BIN':
                    old, size = struct.unpack_from('<I', sec, p + 2)[0], struct.unpack_from('<I', sec, p + 10)[0]
                    f.seek((old - GD_START) * 2048); f.write(bytes(((size + 2047) // 2048) * 2048))
                    new = GD_END - 150 - n
                    f.seek((new - GD_START) * 2048); f.write(data + bytes(n * 2048 - len(data)))
                    struct.pack_into('<I', sec, p + 2, new); struct.pack_into('>I', sec, p + 6, new)
                    struct.pack_into('<I', sec, p + 10, len(data)); struct.pack_into('>I', sec, p + 14, len(data))
                    f.seek((root - GD_START + s) * 2048); f.write(sec)
                    print('patch_gdi: %s -> LBA %d, %d bytes (was LBA %d, %d bytes)' % (elf, new, len(data), old, size))
                    return
                p += sec[p]
    sys.exit('patch_gdi: 1ST_READ.BIN not found')

if __name__ == '__main__':
    if len(sys.argv) < 4: sys.exit(__doc__)
    main(*sys.argv[1:])
