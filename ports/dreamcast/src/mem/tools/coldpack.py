#!/usr/bin/env python3
"""COLD.BIN packer (src/mem/dc_cold.c, docs/MEMORY_FIT.md section 12): the ELF's .cold section as independently
compressed 64 KiB pages (the dc_cold page) behind a page table.

usage: coldpack.py GAME.ELF COLD.BIN [--raw] [--encoder auto|zlib|7z] [--jobs N] [--chunk SECTORS] [--stats FILE.tsv]
                   [--target-saving SIZE] [--store-min-pageins K] [--temp FILE ...] [--temp-export FILE]

Format 'DCC1' (little endian):
  0  'DCC1'   4  u32 version (1)   8  u32 page size (65536)   12 u32 npages   16 u32 image bytes (.cold size)
  20 u32 table offset (32)   24 u32 read chunk hint (sectors per chained read request, 1..32; 0 = reader default)   28 u32 0
  32 npages x { u32 file offset, u32 length | 0x80000000 if the page is stored }
A compressed page is raw DEFLATE (RFC 1951, the dialect of src/platform/dc_inflate.c and the DCZ1 disc entries),
packed right after the previous page; offset % 2048 + length <= 65536, so one 32-sector read holds it. A page is
stored (copied) when DEFLATE does not make it shorter or the bound fails; a stored page starts on a sector, so it
is read straight into the frame. The last page may be short (image bytes). The file is padded to whole sectors.
--chunk: the reader reads a page as chained requests of this many sectors and inflates while they land (32 = one
request: read, then inflate); tunable per disc without a relink.
--target-saving SIZE (bytes; suffix K/M = 10^3/10^6, Ki/Mi = 2^10/2^20): compress only as many pages as it takes
to make COLD.BIN at least SIZE smaller than the plain image; every other page is stored (plain page-in cost: no
inflate). Pages are taken coldest first: page-in count from --temp (summed over the files; a page not listed
counts 0), then the larger saving, then the lower index. A --temp file holds "page count" lines, "count symbol" lines
(cold function names, robust across relinks: a page takes the largest count of its functions), or is a serial log
of a test build (dc_cold.c with DC_COLD_REPORT): its last "cold: temp" report is used. --temp-export FILE writes the
--temp inputs as "count symbol" lines for this ELF (every function of a paged-in page).
--store-min-pageins K: pages with K or more page-ins stay stored, all colder pages are compressed (with
--target-saving as a floor: hotter pages are added, coldest first, until it is met). Without --temp the pages
with the largest saving go first. A target the image cannot reach compresses every page that shrinks.
--raw writes the plain image instead (= sh-elf-objcopy -O binary -j .cold), for A/B comparison boots.
--encoder auto (default): per page the shorter of zlib level 9 and 7-Zip -mx9 DEFLATE (7z when installed); every
page is round-tripped through zlib before it is written. Deterministic for a given input and encoder versions.
"""
import argparse, os, struct, subprocess, sys, zlib, shutil
from concurrent.futures import ThreadPoolExecutor

PAGE, SECTOR, MAGIC, STORED = 0x10000, 2048, b'DCC1', 0x80000000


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


def deflate_zlib(buf):
    c = zlib.compressobj(9, zlib.DEFLATED, -15)
    return c.compress(buf) + c.flush()


def deflate_7z(buf):
    g = subprocess.run(['7z', 'a', '-tgzip', '-mx=9', '-si', '-so', '-an'], input=buf, capture_output=True,
                       check=True).stdout
    flg, o = g[3], 10                                   # gzip wrapper: header, raw DEFLATE, CRC32 + ISIZE
    if flg & 4: o += 2 + struct.unpack_from('<H', g, o)[0]
    if flg & 8: o = g.index(b'\0', o) + 1
    if flg & 16: o = g.index(b'\0', o) + 1
    if flg & 2: o += 2
    return g[o:-8]


def compress_page(page, encoder):
    cands = []
    if encoder in ('auto', 'zlib'): cands.append(('zlib9', deflate_zlib(page)))
    if encoder == '7z' or (encoder == 'auto' and shutil.which('7z')): cands.append(('7z-mx9', deflate_7z(page)))
    best = None
    for tag, z in cands:
        if zlib.decompress(z, -15) != page: raise RuntimeError('coldpack: %s round trip failed' % tag)
        if best is None or len(z) < len(best[1]): best = (tag, z)
    return best


def compress_all(img, encoder='auto', jobs=2):
    """img -> (64 KiB pages, per page (encoder tag, raw DEFLATE))"""
    npages = (len(img) + PAGE - 1) // PAGE
    pages = [img[i * PAGE:(i + 1) * PAGE] for i in range(npages)]
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as ex:
        comp = list(ex.map(lambda p: compress_page(p, encoder), pages))
    return pages, comp


def layout(img, pages, comp, chunk=0, allow=None, size_only=False):
    """pages -> (COLD.BIN bytes, rows (index, raw, stored bytes, encoder, offset)); allow: page indices that may be
    compressed (None = all). size_only: (file size, None) without building the file."""
    hdr = 32 + 8 * len(pages)
    pos = (hdr + SECTOR - 1) // SECTOR * SECTOR          # pages start on the sector after the table
    table, blob, rows = [], bytearray(), []
    for i, (page, (tag, z)) in enumerate(zip(pages, comp)):
        if (allow is None or i in allow) and len(z) < len(page) and pos % SECTOR + len(z) <= PAGE:
            table.append((pos, len(z))); rows.append((i, len(page), len(z), tag, pos)); pos += len(z)
            if not size_only: blob += z
        else:
            pad = -pos % SECTOR
            pos += pad
            table.append((pos, len(page) | STORED)); rows.append((i, len(page), len(page), 'stored', pos)); pos += len(page)
            if not size_only: blob += b'\0' * pad + page
    if size_only: return pos + (-pos % SECTOR), None
    out = bytearray(MAGIC + struct.pack('<7I', 1, PAGE, len(pages), len(img), 32, chunk, 0))
    for o, n in table: out += struct.pack('<II', o, n)
    out += b'\0' * ((hdr + SECTOR - 1) // SECTOR * SECTOR - len(out))
    out += blob
    out += b'\0' * (-len(out) % SECTOR)
    return bytes(out), rows


def select_pages(img, pages, comp, target, temp=None, chunk=0, store_min=None):
    """pages to compress. store_min K: every page with fewer than K page-ins (temp) is compressed, the hotter ones
    stay stored; target: then add pages, coldest first (largest saving first among equals), until COLD.BIN is
    >= target bytes smaller than img (without store_min: the smallest such set)"""
    t = lambda i: temp[i] if temp and i < len(temp) else 0
    order = sorted((i for i in range(len(pages)) if len(comp[i][1]) < len(pages[i])),
                   key=lambda i: (t(i), len(comp[i][1]) - len(pages[i]), i))
    allow = set(i for i in order if t(i) < store_min) if store_min is not None else set()
    saved = lambda: len(img) - layout(img, pages, comp, chunk, allow, True)[0]
    if target is None or saved() >= target: return allow
    for i in order:
        if i in allow: continue
        allow.add(i)
        if saved() >= target: break
    return allow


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


def parse_size(s):
    m = {'K': 10**3, 'M': 10**6, 'KI': 2**10, 'MI': 2**20}
    u = s.upper().rstrip('B')
    for suf in ('KI', 'MI', 'K', 'M'):
        if u.endswith(suf): return int(float(u[:-len(suf)]) * m[suf])
    return int(u)


def pack(img, encoder='auto', jobs=2, chunk=0, target=None, temp=None, store_min=None):
    """img -> (COLD.BIN bytes, per-page rows (index, raw, stored bytes, encoder, offset))"""
    pages, comp = compress_all(img, encoder, jobs)
    allow = None if target is None and store_min is None else select_pages(img, pages, comp, target, temp, chunk, store_min)
    return layout(img, pages, comp, chunk, allow)


def unpack(blob):
    """reference reader (host tests): COLD.BIN -> image"""
    if blob[:4] != MAGIC: return blob
    ver, page, npages, size, toff = struct.unpack_from('<5I', blob, 4)
    assert ver == 1 and page == PAGE, (ver, page)
    img = bytearray()
    for i in range(npages):
        o, n = struct.unpack_from('<II', blob, toff + 8 * i)
        want = min(PAGE, size - i * PAGE)
        if n & STORED:
            assert o % SECTOR == 0 and n & ~STORED == want, (i, o, n)
            img += blob[o:o + want]
        else:
            assert o % SECTOR + n <= PAGE, (i, o, n)
            d = zlib.decompress(blob[o:o + n], -15)
            assert len(d) == want, (i, len(d), want)
            img += d
    return bytes(img)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('elf'); ap.add_argument('out')
    ap.add_argument('--raw', action='store_true'); ap.add_argument('--encoder', default='auto', choices=('auto', 'zlib', '7z'))
    ap.add_argument('--jobs', type=int, default=2); ap.add_argument('--stats')
    ap.add_argument('--chunk', type=int, default=0, choices=range(0, 33), metavar='0..32')
    ap.add_argument('--target-saving', type=parse_size, metavar='SIZE'); ap.add_argument('--temp', action='append', default=[])
    ap.add_argument('--temp-export', metavar='FILE'); ap.add_argument('--store-min-pageins', type=int, metavar='K')
    a = ap.parse_args()
    vma, img = elf_section(a.elf, '.cold')
    if not img:
        if os.path.exists(a.out): os.remove(a.out)
        print('coldpack: %s has no .cold section, %s removed' % (a.elf, a.out)); return
    npages = (len(img) + PAGE - 1) // PAGE
    syms = elf_cold_syms(a.elf, vma, len(img)) if a.temp or a.temp_export else None
    temp = read_temp(a.temp, npages, syms) if a.temp else None
    if a.temp_export:
        print('coldpack: %d cold functions with page-ins -> %s' % (export_temp(temp or [0] * npages, syms, a.temp_export), a.temp_export))
    if a.raw:
        data, rows = img, []
    else:
        data, rows = pack(img, a.encoder, a.jobs, a.chunk, a.target_saving, temp, a.store_min_pageins)
        if unpack(data) != img: sys.exit('coldpack: verification failed')
        if a.target_saving is not None or a.store_min_pageins is not None:
            z = [r[0] for r in rows if r[3] != 'stored']; t = temp or [0] * npages
            hist = {}
            for i in z: hist[min(t[i], 2)] = hist.get(min(t[i], 2), 0) + 1
            print('coldpack: target saving %d bytes, stored if >= %s page-ins%s: %d of %d pages compressed (page-ins 0: %d, 1: %d, >=2: %d), saving %d bytes'
                  % (a.target_saving or 0, a.store_min_pageins, ' (temperature from %s)' % ' '.join(a.temp) if a.temp else '', len(z), npages,
                     hist.get(0, 0), hist.get(1, 0), hist.get(2, 0), len(img) - len(data)))
            if a.target_saving and len(img) - len(data) < a.target_saving: print('coldpack: WARNING target saving not reachable')
    tmp = a.out + '.tmp'
    open(tmp, 'wb').write(data); os.replace(tmp, a.out)
    if a.stats and rows:
        with open(a.stats, 'w') as f:
            f.write('page\traw\tstored\tencoder\toffset\tsectors\tpageins\n')
            for r in rows: f.write('%d\t%d\t%d\t%s\t%d\t%d\t%d\n' % (r + ((r[4] % SECTOR + r[2] + SECTOR - 1) // SECTOR,
                                                                         temp[r[0]] if temp else 0)))
    if rows:
        st = sum(1 for r in rows if r[3] == 'stored'); enc = {}
        for r in rows: enc[r[3]] = enc.get(r[3], 0) + 1
        sct = sum((r[4] % SECTOR + r[2] + SECTOR - 1) // SECTOR for r in rows)
        print('coldpack: .cold %#x %d bytes, %d pages -> %s %d bytes (%.1f%%), %d stored, encoders %s; '
              'sectors per page-in avg %.1f (raw 32)' % (vma, len(img), len(rows), a.out, len(data), 100.0 * len(data) / len(img),
              st, ' '.join('%s %d' % kv for kv in sorted(enc.items())), sct / len(rows)))
    else:
        print('coldpack: .cold %#x %d bytes -> %s (raw image)' % (vma, len(img), a.out))


if __name__ == '__main__':
    main()
