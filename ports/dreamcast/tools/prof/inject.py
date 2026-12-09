#!/usr/bin/env python3
"""Add the SH-4 sampling profiler (src/prof/dc_prof.c) to an already linked game ELF, without relinking the game.

usage: inject.py IN.elf OUT.elf [--hz 997] [--period 10000] [--frames N] [--trace]
(--frames N: a window every N rendered frames instead of every --period ms; --trace: also sample the translated-entry
ring dc_trace (TRACE=1 builds) at every tick: "PROF C" lines = MIPS function entries seen per window, tools/prof/
tracehot.py; DC_PROF_SRC=path: compile that dc_prof.c instead of src/prof/dc_prof.c; DC_PROF_CFLAGS: extra defines, e.g.
"-DDC_PROF_PC_BITS=12 -DDC_PROF_PR_BITS=11 -DDC_PROF_TR_BITS=12" = 88 KiB of tables instead of 384 KiB, for runs
where the KOS heap has little to spare: stage loads on RAM32 fail the 1 MB ENM_DAY overlay allocation otherwise)

KOS's arch_main() clears [__bss_start, end) and calls main(). The linker leaves an alignment gap between the end of
.data/.got (__bss_start) and the start of the .bss section (2**14 aligned); nothing lives there. The profiler is
compiled with -DDC_PROF_INJECT, linked at the gap against IN.elf's symbol addresses, and added as section .prof. Two
literal-pool words of arch_main are patched: &main -> &dc_prof_main (starts the profiler, then calls main), and
__bss_start -> the first byte after .prof (so the BSS clear no longer wipes it; the clear still covers all of .bss).
If the blob does not fit the gap (or INJECT_AT_END=1), it goes right after .bss (`end`) instead and KOS mm_init's
literal of `end` (the sbrk base) is moved past it; arch_main's __bss_start literal is then left alone. The script
refuses if a literal is not found exactly as expected.
"""
import os, re, shutil, struct, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.normpath(os.path.join(HERE, '../..'))


def sh(*a, **k):
    r = subprocess.run(a, capture_output=True, text=True, **k)
    if r.returncode:
        sys.exit('inject: %s failed:\n%s' % (a[0], r.stderr[-2000:]))
    return r.stdout


def sections(path):
    d = open(path, 'rb').read()
    assert d[:4] == b'\x7fELF' and d[4] == 1 and d[5] == 1, 'ELF32 little-endian expected'
    shoff, = struct.unpack_from('<I', d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x2E)
    hdrs = [struct.unpack_from('<IIIIIIIIII', d, shoff + i * shentsize) for i in range(shnum)]
    stro = hdrs[shstrndx][4]
    out = {}
    for h in hdrs:
        name = d[stro + h[0]:d.index(b'\0', stro + h[0])].decode()
        out[name] = dict(type=h[1], flags=h[2], addr=h[3], off=h[4], size=h[5])
    return out


def syms(path):
    r = {}
    for ln in sh('sh-elf-nm', '-S', path).splitlines():
        p = ln.split()
        if len(p) == 4:
            r[p[3]] = (int(p[0], 16), int(p[1], 16), p[2])
        elif len(p) == 3:
            r.setdefault(p[2], (int(p[0], 16), 0, p[1]))
    return r


def main():
    a = sys.argv[1:]
    if len(a) < 2:
        sys.exit(__doc__)
    src, dst = a[0], a[1]
    hz = int(a[a.index('--hz') + 1]) if '--hz' in a else 997
    period = int(a[a.index('--period') + 1]) if '--period' in a else 10000
    frames = int(a[a.index('--frames') + 1]) if '--frames' in a else 0
    S = syms(src)
    sec = sections(src)
    bss_start = S['__bss_start'][0]
    bss_sec = sec['.bss']['addr']
    base = (bss_start + 31) & ~31
    tmp = tempfile.mkdtemp(dir=os.path.dirname(os.path.abspath(dst)))
    obj = os.path.join(tmp, 'dc_prof_inj.o')
    sh('kos-cc', '-Os', '-Wall', '-DDC_PROF_INJECT', '-DDC_PROF_HZ=%d' % hz, '-DDC_PROF_PERIOD=%d' % period, '-DDC_PROF_FRAMES=%d' % frames,
       *(['-DDC_PROF_TRACE'] if '--trace' in a else []), *os.environ.get('DC_PROF_CFLAGS', '').split(),
       '-I' + os.path.join(PORT, 'src'), '-c', os.environ.get('DC_PROF_SRC') or os.path.join(PORT, 'src/prof/dc_prof.c'), '-o', obj)
    # resolve the object's undefined symbols to IN.elf's addresses (absolute definitions; ld -R would also merge the
    # executable's e_flags and refuse the object)
    undef = [l.split()[-1] for l in sh('sh-elf-nm', '-u', obj).splitlines() if l.strip()]
    miss = [u for u in undef if u not in S]
    if miss:
        sys.exit('inject: %s lacks symbols the profiler needs: %s' % (src, ' '.join(miss)))
    def build(base):
        lds = os.path.join(tmp, 'prof.ld')
        open(lds, 'w').write(''.join('%s = 0x%08x;\n' % (u, S[u][0]) for u in undef) +
                             'SECTIONS { . = 0x%08x; .prof : { *(.text .text.*) *(.rodata .rodata.*) *(.data .data.*) '
                             '*(.bss .bss.*) *(COMMON) } /DISCARD/ : { *(*) } }\n' % base)
        blob_elf = os.path.join(tmp, 'blob.elf')
        sh('sh-elf-gcc', '-ml', '-m4-single', '-nostdlib', '-nostartfiles', '-Wl,-T,' + lds, '-Wl,--no-warn-rwx-segments',
           '-o', blob_elf, obj)
        blob = os.path.join(tmp, 'blob.bin')
        sh('sh-elf-objcopy', '-O', 'binary', '-j', '.prof', blob_elf, blob)
        return blob_elf, blob, os.path.getsize(blob)
    blob_elf, blob, n = build(base)
    new_bss = (base + n + 31) & ~31
    # placement: the alignment gap below .bss when the blob fits (1ST_READ.BIN unchanged in size); otherwise right
    # after .bss (`end`), with KOS mm_init's literal of `end` (the sbrk base) moved past the blob so the heap starts
    # above it (1ST_READ.BIN then also carries the zero-filled .bss range: objcopy -O binary)
    mode = 'gap'
    if new_bss > bss_sec or os.environ.get('INJECT_AT_END') == '1':
        mode = 'end'
        old_end = S['_end'][0]
        base = (old_end + 31) & ~31
        blob_elf, blob, n = build(base)
        new_end = (base + n + 31) & ~31
    B = syms(blob_elf)
    entry = B['_dc_prof_main'][0]
    # .prof section + symbols for the symbolizer
    cmd = ['sh-elf-objcopy', '--add-section', '.prof=' + blob, '--set-section-flags', '.prof=alloc,load,contents,code',
           '--change-section-address', '.prof=0x%08x' % base]
    for name, (addr, size, t) in B.items():
        if t in 'TtDdBbRr' and base <= addr < base + n and name not in S:
            cmd += ['--add-symbol', '%s=.prof:0x%x,%s,local' % (name, addr - base, 'function' if t in 'Tt' else 'object')]
    sh(*cmd, src, dst)
    # patch arch_main's literal pool in dst
    D = sections(dst)
    t = D['.text']
    am, amsz, _ = S['_arch_main']
    f = bytearray(open(dst, 'rb').read())
    lo = t['off'] + am - t['addr']
    hi = lo + amsz + 256    # the pool can follow the sized body
    def patch(old, new, want):
        hits = [o for o in range(lo, hi, 4) if struct.unpack_from('<I', f, o)[0] == old]
        if len(hits) != want and not (want == 0 and hits):
            sys.exit('inject: %08x found %d times in the literal pool (expected %s)' % (old, len(hits), want or '>=1'))
        for o in hits:
            struct.pack_into('<I', f, o, new)
        return len(hits)
    nm = patch(S['_main'][0], entry, 1)
    if mode == 'gap':
        nb = patch(bss_start, new_bss, 0)
        where = 'gap to .bss %08x, __bss_start literal %d (%08x -> %08x)' % (bss_sec, nb, bss_start, new_bss)
    else:   # mm_init's pool: sbrk base = `end`
        mi, misz, _ = S['_mm_init']
        lo = t['off'] + mi - t['addr']
        hi = lo + misz + 64
        # GCC folds __align_up(end, 4) into the literal: `end + 3`, then `& ~3` (b21); accept either form
        pool = [struct.unpack_from('<I', f, o)[0] for o in range(lo, hi, 4)]
        k = 3 if pool.count(old_end + 3) == 1 and old_end not in pool else 0
        ne = patch(old_end + k, new_end + k, 1)
        where = 'after .bss, mm_init `end` literal %d (%08x -> %08x)' % (ne, old_end + k, new_end + k)
    open(dst, 'wb').write(f)
    shutil.rmtree(tmp, ignore_errors=True)
    print('inject: %s -> %s: .prof %d bytes at %08x-%08x (%s), main literal %d, %d Hz, windows %s'
          % (src, dst, n, base, base + n, where, nm, hz, '%d frames' % frames if frames else '%d ms' % period))


if __name__ == '__main__':
    main()
