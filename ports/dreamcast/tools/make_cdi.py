#!/usr/bin/env python3
"""Build a self-boot DiscJuggler CDI (CD-R, audio+data multisession) from the same content as the GDI.

usage: make_cdi.py ELF DATA_DIR OUT.cdi [--work DIR] [--title TEXT] [--exclude REL]... [--overlay DIR]... [--cap BYTES]
  1. 1ST_READ.BIN = objcopy of ELF (as make_gdi.py), then KOS `scramble` (CD-R boot needs the scrambled binary)
  2. IP.BIN = KOS makeip (default CD-ROM1/1 meta, boot file 1ST_READ.BIN)
  3. ISO9660 = mkisofs -C 0,11702 -G IP.BIN: extents absolute for session 2 starting at LBA 11702
  4. cdi4dc ISO OUT.cdi (default Audio/Data): session 1 dummy audio track, session 2 the data track, descriptor.
cdi4dc binary: $CDI4DC (default /home/wobbles/Desktop/srdc_kit/bin/cdi4dc). Scratch: --work (default build-cdi/work).
Game side: dc_disc_init() takes the last CTRL=4 TOC track (session 2 -> LBA 11702), PVD there, absolute extents.
"""
import os, shutil, subprocess, sys

KOS = os.environ.get('KOS_BASE', '/opt/toolchains/kos')
OBJCOPY = '/opt/toolchains/sh-elf/bin/sh-elf-objcopy'
CDI4DC = os.environ.get('CDI4DC', '/home/wobbles/Desktop/srdc_kit/bin/cdi4dc')
MSINFO = 11702
BOOT = '1ST_READ.BIN'

def main(a):
    if len(a) < 3: sys.exit(__doc__)
    elf, data, out = a[:3]
    multi = lambda k: [a[i + 1] for i, x in enumerate(a) if x == k]
    opt = lambda k, d=None: a[a.index(k) + 1] if k in a else d
    work = opt('--work', 'build-cdi/work'); title = opt('--title', 'SONIC UNLEASHED DC'); cap = int(opt('--cap', 700000000))
    excl = {e.strip('/').upper() for e in multi('--exclude')}
    os.makedirs(work, exist_ok=True)
    boot_raw, boot, ip, iso = (os.path.join(work, n) for n in ('boot.raw', BOOT, 'IP.BIN', 'unleashed.iso'))
    subprocess.run([OBJCOPY, '-O', 'binary', '-R', '.stack', '-R', '.cold', elf, boot_raw], check=True)
    subprocess.run([os.path.join(KOS, 'utils/scramble/scramble'), boot_raw, boot], check=True, capture_output=True)
    os.unlink(boot_raw)
    if os.path.exists(ip): os.unlink(ip)
    subprocess.run([os.path.join(KOS, 'utils/makeip/makeip'), '-f', '-g', title[:128], '-c', 'UNLEASHED-DC', ip],
                   check=True, capture_output=True)
    assert os.path.getsize(ip) == 32768, 'bad IP.BIN'
    # path specs: DATA_DIR top entries (minus excludes) + overlays, merged by mkisofs; boot file last
    specs = []
    for root in [data] + multi('--overlay'):
        if not os.path.isdir(root): sys.exit(f'make_cdi: {root}: not a directory')
        for n in sorted(os.listdir(root)):
            if root == data and n.upper() in excl: continue
            specs.append(f'{n}={os.path.join(root, n)}')   # graft: a bare dir path would merge its contents into the root
    if any(s.split('=')[0].upper() == BOOT for s in specs): sys.exit('make_cdi: DATA_DIR must not contain 1ST_READ.BIN')
    # mkisofs -x excludes only exact paths; nested excludes (a/b) are filtered via -x on the full path
    xs = []
    for e in excl:
        if '/' in e:
            for r in (data,):
                xs += ['-x', os.path.join(r, e)]
    cmd = ['mkisofs', '-C', f'0,{MSINFO}', '-G', ip, '-iso-level', '3', '-l', '-V', 'UNLEASHED_DC', '-sysid', 'SEGA SEGAKATANA',
           '-A', 'SONIC UNLEASHED DREAMCAST PORT', '-quiet', '-graft-points', '-o', iso] + xs + [BOOT + '=' + boot] + specs
    subprocess.run(cmd, check=True)
    # NB: -C makes mkisofs treat the image as the continuation of an earlier session at 0; extents start at MSINFO
    if os.path.exists(out): os.unlink(out)
    r = subprocess.run([CDI4DC, iso, out], capture_output=True, text=True)
    if r.returncode or not os.path.exists(out): sys.exit('make_cdi: cdi4dc failed:\n' + r.stdout + r.stderr)
    size = os.path.getsize(out)
    print(f'CDI {out}: {size} bytes ({size / 1e6:.1f} MB, cap {cap / 1e6:.0f} MB); iso {os.path.getsize(iso) / 1e6:.1f} MB')
    os.unlink(iso)
    if size > cap: sys.exit('make_cdi: over cap')

if __name__ == '__main__':
    main(sys.argv[1:])
