#!/usr/bin/env python3
"""COLD.BIN writer (src/mem/dc_cold.c, docs/MEMORY_FIT.md sections 12, 18): the ELF's .cold section as the plain
image (= sh-elf-objcopy -O binary -j .cold). dc_cold.c reads a 64 KiB page straight into its frame (one disc command,
no inflate) and checks that COLD.BIN is exactly as long as .cold. (The DCC1 per-page DEFLATE format was removed
2026-12-10: inflate cost ~21 ms per page-in for 3.5 MB of disc; docs/MEMORY_FIT.md section 19.)

usage: coldpack.py GAME.ELF COLD.BIN [--temp FILE ... --temp-export FILE]

--temp-export FILE writes the --temp inputs (page-in counts per page) as "count symbol" lines for this ELF (every
function of a paged-in page), robust across relinks. A --temp file holds "page count" lines, "count symbol" lines
(cold function names: a page takes the largest count of its functions), or is a serial log of a test build
(dc_cold.c with DC_COLD_REPORT): its last "cold: temp" report is used.
"""
import argparse, os, struct, subprocess, sys

PAGE = 0x10000

def elf_section(path, name):
    d = open(path, 'rb').read()
    if d[:4] != b'\x7fELF' or d[4] != 1 or d[5] != 1: sys.exit('coldpack: %s: not a 32-bit little-endian ELF' % path)
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2E)
    sh = [struct.unpack_from('<IIIIII', d, shoff + i * shentsize) for i in range(shnum)]
    stro = sh[shstrndx][4]
    for nm, typ, _fl, addr, off, size in sh:
        if d[stro + nm:d.index(b'\0', stro + nm)].decode() == name:
            if typ == 8: sys.exit('coldpack: %s is NOBITS' % name)
            return addr, d[off:off + size]
    return None, b''


def elf_cold_syms(path, vma, size):
    """(offset in .cold, size, name) of the ELF's sized symbols inside .cold (sh-elf-nm -S; NM overrides)"""
    out = subprocess.run([os.environ.get('NM', 'sh-elf-nm'), '-S', '--defined-only', path], capture_output=True,
                         text=True, check=True).stdout
    syms = []
    for line in out.splitlines():
        f = line.split()
        if len(f) == 4 and all(ch in '0123456789abcdefABCDEF' for ch in f[0] + f[1]):
            a, n = int(f[0], 16), int(f[1], 16)
            if vma <= a < vma + size and n: syms.append((a - vma, n, f[3]))
    return syms


def sym_pages(off, n):
    return range(off // PAGE, (off + n - 1) // PAGE + 1)


def read_temp(paths, npages, syms=None):
    """page-in count per page, summed over files. A file holds "page count" lines, "count symbol" lines (a cold
    function name: survives relinks; a page gets the largest count of its functions; needs syms = elf_cold_syms),
    or is a serial log whose last "cold: temp" report is used. A name defined more than once (static helpers such
    as dc_ee_divf, copied into many objects) is ambiguous and ignored."""
    byname = {}
    for o, n, name in syms or ():
        byname.setdefault(name, []).append((o, n))
    byname = {k: v for k, v in byname.items() if len(v) == 1}
    tot = [0] * npages
    for p in paths:
        rows, plain = {}, [0] * npages
        for line in open(p, errors='replace'):
            if line.startswith('cold: temp '):           # "cold: temp FIRST: c c c ..." (rows of 16 pages)
                head, _, cnt = line[len('cold: temp '):].partition(':')
                rows[int(head)] = [int(c) for c in cnt.split()]
                continue
            f = line.split()
            if len(f) != 2 or line.startswith('#') or not f[0].isdigit(): continue
            if f[1].isdigit():
                if int(f[0]) < npages: plain[int(f[0])] += int(f[1])
            else:
                for o, n in byname.get(f[1], ()):
                    for pg in sym_pages(o, n):
                        if pg < npages: plain[pg] = max(plain[pg], int(f[0]))
        for first, cnt in rows.items():
            for k, c in enumerate(cnt):
                if first + k < npages: plain[first + k] = c
        tot = [a + b for a, b in zip(tot, plain)]
    return tot


def export_temp(temp, syms, out):
    """page temperature -> "count symbol" lines: every cold function of a paged-in page, with the largest count of
    the pages it spans (a superset of the functions that faulted; robust input for a later link). Names defined
    more than once are left out: a later link could not tell their copies apart."""
    best = {}
    cnt = {}
    for o, n, name in syms: cnt[name] = cnt.get(name, 0) + 1
    for o, n, name in syms:
        if cnt[name] > 1: continue
        c = max((temp[pg] for pg in sym_pages(o, n) if pg < len(temp)), default=0)
        if c: best[name] = max(best.get(name, 0), c)
    with open(out, 'w') as f:
        f.write('# coldpack.py --temp input: page-ins of the 64 KiB COLD page holding each cold function, measured\n'
                '# boot(s); a later link maps the names back to its own pages (src/mem/tools/coldpack.py)\n')
        for name in sorted(best): f.write('%d %s\n' % (best[name], name))
    return len(best)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('elf'); ap.add_argument('out')
    ap.add_argument('--temp', action='append', default=[]); ap.add_argument('--temp-export', metavar='FILE')
    a = ap.parse_args()
    vma, img = elf_section(a.elf, '.cold')
    if not img:
        if os.path.exists(a.out): os.remove(a.out)
        print('coldpack: %s has no .cold section, %s removed' % (a.elf, a.out)); return
    npages = (len(img) + PAGE - 1) // PAGE
    if a.temp_export:
        syms = elf_cold_syms(a.elf, vma, len(img))
        temp = read_temp(a.temp, npages, syms) if a.temp else [0] * npages
        print('coldpack: %d cold functions with page-ins -> %s' % (export_temp(temp, syms, a.temp_export), a.temp_export))
    tmp = a.out + '.tmp'
    open(tmp, 'wb').write(img); os.replace(tmp, a.out)
    print('coldpack: .cold %#x %d bytes, %d pages -> %s (plain image)' % (vma, len(img), npages, a.out))


if __name__ == '__main__':
    main()
