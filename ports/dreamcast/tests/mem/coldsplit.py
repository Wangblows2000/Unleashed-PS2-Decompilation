#!/usr/bin/env python3
"""Hot/cold code split for the 16 MiB build (docs/MEMORY_FIT.md): writes a linker script that places cold game code
in a .cold output section at VMA 0x40000000 (demand-paged from disc by src/mem/dc_cold.c).

usage: coldsplit.py OBJS_LIST HOT.txt OUT.ld [--ldscript KOS.xc] [--objdir DIR ...] [--keep NAMES.txt ...] [--order ORDER.txt]
                    [--sizes OUT.tsv] [--pinned PINNED.txt | --no-pinned]
  OBJS_LIST  game objects (gamelink objs.list): candidates for .cold
  --objdir   more candidate objects (e.g. build/obj/vu1: function-sections, split per .text.<fn> section)
  HOT.txt    function names that must stay resident (covreport.py --hot output, one per line)
  --keep     more resident names
  --order    co-access order (tests/mem/coldorder.py make): cold objects defining a listed name are placed first in .cold in
             list order (each phase's working set packs into few 64 KiB pages); unlisted objects keep the objs.list order.
             A line "#tier NAME" (tests/mem/coldtiers.py) defines the symbol __cold_tier_NAME at the start of that tier's
             objects (src/mem/dc_cold.c: the gameplay core pages [__cold_tier_play, __cold_tier_play2) are pinned in stages)
  --pinned   never-paged set (tests/mem/pinned.py: interrupt handlers + code that may run with interrupts masked);
             default src/mem/pinned.txt, always applied unless --no-pinned
Unit of placement: a game object (one translated function per file, plain .text) is cold unless it defines a hot
name; a function-sections object is split per .text.<name> section. .rodata/.data stay resident (not paged).
"""
import sys, os, subprocess

NM = 'sh-elf-nm'
READELF = 'sh-elf-readelf'
VMA = 0x40000000

def nm_defs(files):
    """object -> list of (name, size) of defined text symbols"""
    out = {}
    for i in range(0, len(files), 400):
        chunk = files[i:i + 400]
        r = subprocess.run([NM, '-S', '--defined-only', '-A'] + chunk, capture_output=True, text=True).stdout
        for l in r.splitlines():
            f, _, rest = l.partition(':')
            p = rest.split()
            if len(p) == 4 and p[2] in 'Tt':
                out.setdefault(f, []).append((p[3], int(p[1], 16)))
    return out

def text_sections(f):
    r = subprocess.run([READELF, '-SW', f], capture_output=True, text=True).stdout
    secs = []
    for l in r.splitlines():
        l = l.replace('[ ', '[')
        p = l.split()
        if len(p) > 6 and p[0].startswith('[') and p[1].startswith('.text'):
            secs.append((p[1], int(p[5], 16)))
    return secs

def main():
    a = sys.argv[1:]
    def opt(name, multi=False):
        vals = []
        while name in a:
            i = a.index(name); vals.append(a[i + 1]); del a[i:i + 2]
        return vals if multi else (vals[0] if vals else None)
    ldscript = opt('--ldscript') or os.path.join(os.environ.get('KOS_BASE', '/opt/toolchains/kos'), 'utils/ldscripts/shlelf.xc')
    objdirs = opt('--objdir', True); keeps = opt('--keep', True); sizes_out = opt('--sizes')
    order_f = opt('--order')
    nopin = '--no-pinned' in a
    if nopin: a.remove('--no-pinned')
    pinned = opt('--pinned') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'src', 'mem', 'pinned.txt')
    if not nopin:
        if not os.path.exists(pinned): sys.exit('coldsplit: pinned list %s missing (tests/mem/pinned.py), or pass --no-pinned' % pinned)
        keeps.append(pinned)
    objs_list, hot_txt, out_ld = a
    hot = {l.strip() for l in open(hot_txt) if l.strip()}
    for k in keeps: hot |= {l.strip() for l in open(k) if l.strip()}
    files = [f for f in open(objs_list).read().split() if f.endswith('.o')]
    fs_files = []
    for d in objdirs:
        for root, _, fs in os.walk(d):
            fs_files += sorted(os.path.join(root, f) for f in fs if f.endswith('.o'))
    defs = nm_defs(files)
    cold_files, hot_b, cold_b = [], 0, 0
    for f in files:
        d = defs.get(f, [])
        sz = sum(s for _, s in d)
        if not d or any(n in hot for n, _ in d): hot_b += sz
        else: cold_files.append(f); cold_b += sz
    if order_f:
        rank, tiers = {}, []
        for i, l in enumerate(open(order_f)):
            if l.startswith('#tier '): tiers.append((i, l.split()[1]))
            elif l.strip(): rank.setdefault(l.strip(), i)
        big = 1 << 30
        key = {f: min((rank[n] for n, _ in defs.get(f, []) if n in rank), default=big) for f in cold_files}
        cold_files.sort(key=lambda f: key[f])      # stable: unlisted objects keep the objs.list order
        print('coldsplit: --order %s: %d of %d cold objects placed by co-access order' % (order_f, sum(1 for f in cold_files if key[f] != big), len(cold_files)))
    cold_secs = []
    for f in fs_files:
        for sec, sz in text_sections(f):
            name = sec[len('.text.'):] if sec.startswith('.text.') else None
            if name is None or name in hot or ('_' + name) in hot or sz == 0: hot_b += sz   # nm names carry the SH '_' prefix
            else: cold_secs.append((f, sec)); cold_b += sz
    if order_f:   # function sections (VU1) in co-access order too; they stay after __cold_game_end
        cold_secs.sort(key=lambda fs: min(rank.get('_' + fs[1][6:], big), rank.get(fs[1][6:], big)))
    q = lambda s: '"' + s + '"'
    body = ['  /* coldsplit.py: %d objects + %d sections cold (%d bytes), %d bytes hot */' % (len(cold_files), len(cold_secs), cold_b, hot_b),
            '  .cold 0x%08x : AT(0x%08x)' % (VMA, VMA), '  {', '    __cold_start = .;']
    for f in cold_files:
        while order_f and tiers and key[f] > tiers[0][0]: body.append('    __cold_tier_%s = .;' % tiers.pop(0)[1])
        body.append('    %s(.text)' % q(f))
    body += ['    __cold_tier_%s = .;' % t for _, t in (tiers if order_f else [])]
    # game objects first, then the function-sections objects (VU1): [__cold_start, __cold_game_end) is game code only
    # (asynchronous EE preemption range, src/platform/dc_ps2k_thread.c, docs/ABI_AUDIT.md section 34)
    body += ['    __cold_game_end = .;']
    body += ['    %s(%s)' % (q(f), s) for f, s in cold_secs]
    body += ['    . = ALIGN(0x10000);', '    __cold_end = .;', '  }', '  . = LOAD_OFFSET;']
    src = open(ldscript).read()
    anchor = '. = LOAD_OFFSET;\n'
    i = src.index(anchor) + len(anchor)
    open(out_ld, 'w').write(src[:i] + '\n'.join(body) + '\n' + src[i:])
    print('coldsplit: hot %d bytes, cold %d bytes (%d objects, %d sections) -> %s' % (hot_b, cold_b, len(cold_files), len(cold_secs), out_ld))
    if sizes_out:
        with open(sizes_out, 'w') as f: f.write('hot\t%d\ncold\t%d\n' % (hot_b, cold_b))

if __name__ == '__main__':
    main()
