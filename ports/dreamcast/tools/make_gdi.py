#!/usr/bin/env python3
"""Build a bootable Dreamcast GDI from an ELF and a data directory.

usage: make_gdi.py ELF DATA_DIR OUT_DIR [--title TEXT]
GD-ROM layout (as used by GDIBuilder images that boot on GD-EMU/Flycast):
  track 1  data, LBA 0, >=300 sectors, small ISO (low-density area)
  track 2  audio, 302 silent sectors at LBA 450
  track 3  data, LBA 45000..549150 (~1 GB): IP.BIN in the 16-sector system area, ISO9660 with absolute
           extents (mkisofs -C 0,45000); unscrambled 1ST_READ.BIN relocated to the end of the area.
IP.BIN from KOS makeip, plus the high-density track table at 0x104 (track 3 start FAD, 0x41 = data).
Limit: track 3 holds 504,150 sectors (1,032,499,200 bytes) including 1ST_READ.BIN.
"""
import os, shutil, struct, subprocess, sys, tempfile

GD_START, GD_END = 45000, 549150
KOS = os.environ.get('KOS_BASE', '/opt/toolchains/kos')
OBJCOPY = '/opt/toolchains/sh-elf/bin/sh-elf-objcopy'

def iptoc(ip):
    ip = bytearray(ip)
    for t in range(97):
        ip[0x104 + 4 * t:0x108 + 4 * t] = (struct.pack('<I', GD_START + 150)[:3] + b'\x41') if t == 0 else b'\xff' * 4
    return bytes(ip)

def move_to_end(path, name):
    with open(path, 'r+b') as f:
        f.seek(16 * 2048); pvd = bytearray(f.read(2048))
        assert pvd[:6] == b'\x01CD001'
        root, rsize = struct.unpack_from('<I', pvd, 158)[0], struct.unpack_from('<I', pvd, 166)[0]
        used = os.path.getsize(path) // 2048
        for s in range((rsize + 2047) // 2048):
            f.seek((root - GD_START + s) * 2048); sec = bytearray(f.read(2048)); p = 0
            while p < 2048 and sec[p]:
                if sec[p + 33:p + 33 + sec[p + 32]].split(b';')[0].upper() == name.encode():
                    old, size = struct.unpack_from('<I', sec, p + 2)[0], struct.unpack_from('<I', sec, p + 10)[0]
                    n = (size + 2047) // 2048; new = GD_END - 150 - n
                    if new < GD_START + used: sys.exit('make_gdi: data does not fit the high-density area')
                    f.seek((old - GD_START) * 2048); data = f.read(n * 2048)
                    f.seek((old - GD_START) * 2048); f.write(bytes(n * 2048))
                    f.seek((new - GD_START) * 2048); f.write(data)
                    struct.pack_into('<I', sec, p + 2, new); struct.pack_into('>I', sec, p + 6, new)
                    f.seek((root - GD_START + s) * 2048); f.write(sec)
                    struct.pack_into('<I', pvd, 80, GD_END - GD_START); struct.pack_into('>I', pvd, 84, GD_END - GD_START)
                    f.seek(16 * 2048); f.write(pvd); f.truncate((GD_END - GD_START) * 2048)
                    return used
                p += sec[p]
    sys.exit('make_gdi: boot file not in root')

def main(a):
    if len(a) < 3: sys.exit(__doc__)
    elf, data, out = a[:3]
    title = a[a.index('--title') + 1] if '--title' in a else 'SONIC UNLEASHED DC'
    os.makedirs(out, exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        root = os.path.join(tmp, 'root')
        shutil.copytree(data, root, copy_function=os.link if os.stat(data).st_dev == os.stat(tmp).st_dev else shutil.copy2) \
            if os.path.isdir(data) else os.makedirs(root)
        subprocess.run([OBJCOPY, '-O', 'binary', '-R', '.stack', elf, os.path.join(root, '1ST_READ.BIN')], check=True)
        ip = os.path.join(tmp, 'IP.BIN')
        subprocess.run([os.path.join(KOS, 'utils/makeip/makeip'), '-f', '-g', title[:128], '-c', 'UNLEASHED-DC',
                        '-i', 'GD-ROM1/1', ip], check=True, capture_output=True)
        ipd = open(ip, 'rb').read()
        assert len(ipd) == 32768 and ipd.startswith(b'SEGA SEGAKATANA'), 'bad IP.BIN'
        open(ip, 'wb').write(iptoc(ipd))
        t3 = os.path.join(out, 'track03.bin')
        subprocess.run(['xorriso', '-as', 'mkisofs', '-quiet', '-C', '0,%d' % GD_START, '-V', 'UNLEASHED_DC',
                        '-G', ip, '-l', '-J', '-o', t3, root], check=True)
        used = move_to_end(t3, '1ST_READ.BIN')
        low = os.path.join(tmp, 'low'); os.makedirs(low)
        open(os.path.join(low, 'README.TXT'), 'w').write('Sonic Unleashed Dreamcast port GD-ROM image\n')
        t1 = os.path.join(out, 'track01.bin')
        subprocess.run(['xorriso', '-as', 'mkisofs', '-quiet', '-V', 'UNLEASHED_DC', '-o', t1, low], check=True)
        ls = max(os.path.getsize(t1) // 2048, 300)
        with open(t1, 'r+b') as f: f.truncate(ls * 2048)
        open(os.path.join(out, 'track02.raw'), 'wb').write(b'\0' * 2352 * 302)
        open(os.path.join(out, 'disc.gdi'), 'w').write(
            '3\n1 0 4 2048 track01.bin 0\n2 %d 0 2352 track02.raw 0\n3 %d 4 2048 track03.bin 0\n' % (ls + 150, GD_START))
    print('GDI %s: track03 file system %d sectors (%.1f MB of %.1f MB)' % (out, used, used * 2048 / 1e6, (GD_END - GD_START) * 2048 / 1e6))

if __name__ == '__main__':
    main(sys.argv[1:])
