#!/usr/bin/env python3
"""Translation-failure census of one game link (docs/ABI_AUDIT.md section 18).

Inputs (a snapshot of build/game, read only): report.txt (gamelink: `fail SYM SRC: MSG [-> bin2asm fallback]`, `missing SYM`),
stubs.c (trap stubs), units.lst (objs.list of that link) and nmcache.pickle (obj -> nm rows of that link).
For every symbol whose unit failed for good (no object) or that links to a trap stub:
  - cause class (from the failure message / name form / address region),
  - original address and region: main code [0x0D0000, 0x8CEA00), overlay ENM region [0x8CEA00, 0x983B00), overlay boss
    region [0x983B00, 0x9A6980) (tools/overlays.py: 11 MWo3 overlays, one resident per region),
  - who references it: linked objects with the symbol undefined. Every linked object is in gamelink's closure from the
    roots (symbol, vtable, code-pointer and data-record edges), so a symbol referenced by a linked main-region object
    is reachable from linked code ('main-code'); 'overlay-code-only' = referenced only by overlay-region objects (linked
    into the main image although the overlay code proper is tools/overlays.py's); 'data-only' = wanted by a data /
    vtable scan, no symbol reference (the word keeps its PS2 address).
usage: xlfail.py SNAPDIR [--tsv OUT]   (SNAPDIR holds the four files above)
Rows -> OUT (default SNAPDIR/xlfail.tsv), class summary on stdout."""
import os, re, sys, pickle, struct, collections

HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(PORT))
MAIN_END, ENM, BOSS, OVL_END = 0x008CEA00, 0x008CEA00, 0x00983B00, 0x009A6980
PLATFORM = {'abort', 'memcpy', 'memmove', 'memset', 'sqrtf', '__dso_handle'}   # resolved by the final link (KOS / libgcc / platform)


def region(a):
    if a is None: return 'none'
    if a < MAIN_END: return 'main'
    if a < BOSS: return 'ovl_enm'
    if a < OVL_END: return 'ovl_boss'
    return 'beyond'


def names_map():
    n = {}
    for l in open(os.path.join(REPO, 'config', 'symbols.txt'), errors='replace'):
        m = re.match(r'\s*([\w$.]+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
        if m: n[m.group(1)] = int(m.group(2), 16)
    return n


def sym_addr(s, names):
    """original address of a link symbol: func_/sym_/lbl_ form, symbols.txt, or the address a placeholder name carries"""
    m = re.match(r'^(?:func|sym|lbl)_([0-9A-F]{8})$', s)
    if m: return int(m.group(1), 16)
    if s in names: return names[s]
    m = re.search(r'N\d+CO_([0-9A-F]{8})_([0-9A-F]{8})(C[12]|D[012])E', s)
    if m: return int(m.group(1 if m.group(3)[0] == 'C' else 2), 16)
    m = re.search(r'\d+func_([0-9A-F]{8})E', s) or re.search(r'N\d+C[CD]_([0-9A-F]{8})(C[12]|D[012])E', s) \
        or re.search(r'_([0-9A-F]{8})E', s) or re.search(r'_Z\d+func_([0-9A-F]{8})', s)
    return int(m.group(1), 16) if m else None


def obj_addr(o, rows, names):
    m = re.findall(r'([0-9A-F]{8})', os.path.basename(o))
    if m: return int(m[-1], 16)
    a = [sym_addr(s[1:], names) for t, s in rows if t in 'TW' and s.startswith('_')]
    a = [x for x in a if x is not None]
    return min(a) if a else None


TEXT_END = 0x006FF1E4   # end of the main executable code (gamelink bin2asm range [0x0D0000, TEXT_END))


def classify(sym, a, msg, names):
    reg = region(a)
    data_addr = a is not None and TEXT_END <= a < MAIN_END
    if msg is None:   # trap stub (missing)
        if reg.startswith('ovl'): return 'overlay-region function referenced by the main link (trap)'
        if data_addr: return 'func_/lbl_ name for a DATA address bound to a trap function'
        if re.match(r'_Z\d+func_[0-9A-F]{8}[^E]', sym): return 'C++-mangled free-function reference to a C-linkage func_ (trap)'
        if re.search(r'W\d+Pmf', sym): return 'family PMF placeholder member not in the family table (trap)'
        if a is None: return 'name with no original address (trap)'
        return 'main-region function with no linked unit (trap)'
    if 'struct.error' in msg or 'requires a buffer' in msg or msg.strip().endswith('^^^^'):
        return 'bin2asm on an overlay-region address (reads past the SLUS image)' if reg.startswith('ovl') else \
            'func_ name for a DATA address sent to bin2asm (reads past the image)'
    if 'no end found' in msg: return 'bin2asm on data in the text tail (no function end)'
    if 'unsupported branch target' in msg: return 'mips2c: branch target before the entry (switch-case fragment wanted as a function)'
    if reg.startswith('ovl'): return 'overlay-region decomp unit does not compile (no bin2asm fallback for overlays)'
    return 'other (' + re.sub(r'[0-9A-F]{8}', 'X', msg)[:60] + ')'


def main():
    args = [x for x in sys.argv[1:] if not x.startswith('--')]
    snap = args[0]
    opt = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
    out = opt('--tsv', os.path.join(snap, 'xlfail.tsv'))
    if out in args: args.remove(out)
    names = names_map()
    rep = open(os.path.join(snap, 'report.txt'), errors='replace').read().splitlines()
    fails, final = [], {}
    for l in rep:
        m = re.match(r'fail (\S+) (\S+): (.*)$', l)
        if not m: continue
        fb = m.group(3).endswith('[-> bin2asm fallback]')
        fails.append((m.group(1), m.group(2), m.group(3), fb))
        if not fb: final[m.group(1)] = (m.group(2), m.group(3))
    traps = set(re.findall(r'trap\("([^"]+)"\)', open(os.path.join(snap, 'stubs.c'), errors='replace').read()))
    objs = [l.strip() for l in open(os.path.join(snap, 'units.lst')) if l.strip()]
    nmc = pickle.load(open(os.path.join(snap, 'nmcache.pickle'), 'rb'))
    rows = {o: nmc[o][1] for o in objs if o in nmc}
    miss_obj = [o for o in objs if o not in nmc]
    defs = collections.defaultdict(list); und = {}
    for o, r in rows.items():
        und[o] = [s[1:] for t, s in r if t == 'U' and s.startswith('_')]
        for t, s in r:
            if t in 'TWDBRV' and s.startswith('_'): defs[s[1:]].append(o)
    oaddr = {o: obj_addr(o, r, names) for o, r in rows.items()}
    oreg = {o: region(a) for o, a in oaddr.items()}
    refs = collections.defaultdict(list)
    for o, us in und.items():
        for s in us: refs[s].append(o)
    lines = []; C = collections.Counter(); R = collections.Counter()
    syms = sorted(set(final) | traps)
    for s in syms:
        a = sym_addr(s, names)
        src, msg = final.get(s, (None, None))
        cls = classify(s, a, msg, names)
        rf = refs.get(s, [])
        main_reach = [o for o in rf if not oreg.get(o, '').startswith('ovl')]
        reach = 'main-code' if main_reach else ('overlay-code-only' if rf else 'data-only')
        C[cls] += 1; R[(cls, reach)] += 1
        ex = ','.join(os.path.basename(o)[:-2] for o in (main_reach or rf)[:3])
        lines.append(f'{s}\t{a and f"{a:08X}" or "-"}\t{region(a)}\t{cls}\t{reach}\t{len(rf)}\t{len(main_reach)}\t{ex}\t{(msg or "trap")[:120]}')
    with open(out, 'w') as f:
        f.write('symbol\taddr\tregion\tclass\treach\treferrers\tmain_referrers\treferrer_units\tmessage\n')
        f.write('\n'.join(lines) + '\n')
    ovl_linked = [o for o in objs if oreg.get(o, '').startswith('ovl')]
    print(f'xlfail {snap}: {len(fails)} unit failures ({sum(1 for x in fails if x[3])} rescued by the bin2asm fallback, '
          f'{len(final)} final), {len(traps)} trap stubs; {len(objs)} linked objects ({len(miss_obj)} not in nmcache), '
          f'{len(ovl_linked)} overlay-region objects linked')
    for cls, n in C.most_common():
        print(f'  {n:4d}  {cls}')
        for (c2, r), m in sorted(R.items()):
            if c2 == cls: print(f'          {m:4d} {r}')
    rescued = collections.Counter()
    for s, src, msg, fb in fails:
        if fb:
            k = 'mips2c: ' + re.sub(r'mips2c: mips2c: ', '', msg) if 'mips2c' in msg else 'decomp C/C++ compile'
            k = re.sub(r'D_[0-9A-F]{8}', 'D_X', re.sub(r'@?L?[0-9A-F]{8}|@\w+', 'L', k))[:60]
            rescued[k] += 1
    print('  rescued by the bin2asm fallback (linked, translated from the binary):')
    for k, n in rescued.most_common(): print(f'    {n:4d}  {k}')
    print(f'  rows -> {out}')


if __name__ == '__main__':
    main()
