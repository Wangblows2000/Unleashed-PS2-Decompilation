#!/usr/bin/env python3
"""Fault-log relayout in one command: the functions that paged in during stage play join the pinned tiers of
src/mem/cold_order.txt (dc_cold.c play_watch pins [play, menu) up to the pin limit, night core first at night).

usage: coldpromote.py ELF TAG [--day RUN_DIR ...] [--night RUN_DIR ...] [--min N] [--order ORDER.txt] [--dry]
       coldpromote.py --files ORDER.txt TIER=FILE.tsv[@N] ... [--dry]
  ELF      the ELF of the build that produced the runs (its layout names the faulting functions; a later ELF is wrong)
  RUN_DIR  tools/input/run_script.py outputs: --day = day stages (DR, 0x12, dragoon), --night = Werehog stages (0x3C)
  TAG      names the phase files kept with the order: src/mem/cold_phases/c1213b/pf<TAG>d.tsv / pf<TAG>n.tsv
           (tests/mem/faultphase.py rows: every play page-in, L2 hits and disc, by the function holding the faulting VA)
  --min N  page-ins a function needs (default 2: one-shot code stays where it is)
Each promoted name moves to the end of its tier (day -> play, night -> night); a name already in play or night keeps
its place (both are pinned for its stage type, and moving it would shift the other type's core). Everything else keeps
its order, so the L2 head and the menu / load tiers only shift by the bytes promoted. Prints what moved and, with an
ELF, the tier sizes before and after in 64 KiB pages: play + night must stay within the pin limit (dc_vmem.h
DC_VM_PIN_SPARE: frames - 6 = 23 pages, less the VU1 and overlay hot pages) and play..load within dc_cold.c L2_HEAD.
Then rebuild (the order is a coldsplit.py input) and rerun the same pads: 'cold: play pages' should shrink."""
import sys, os, re, subprocess, collections

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.dirname(os.path.dirname(HERE))
CORE = ('play', 'night')

def read_order(path):
    """[(tier or None, [names])] in file order; names before the first #tier line belong to tier None"""
    tiers = [(None, [])]
    for l in open(path):
        l = l.strip()
        if not l: continue
        if l.startswith('#tier '): tiers.append((l[6:].strip(), [])); continue
        if l.startswith('#'): continue
        tiers[-1][1].append(l)
    return tiers

def write_order(path, tiers):
    with open(path, 'w') as o:
        for t, names in tiers:
            if t is not None: o.write('#tier %s\n' % t)
            for n in names: o.write(n + '\n')

def read_phase(path, lo):
    """[(name, count, size)] of rows with count >= lo, file order (faultphase.py: most page-ins first)"""
    rows = []
    for l in open(path):
        if l.startswith('#') or not l.strip(): continue
        c = l.rstrip('\n').split('\t')
        if len(c) >= 6 and c[0].isdigit():
            if int(c[0]) >= lo: rows.append((c[5], int(c[0]), int(c[3])))
        elif len(c) == 1: rows.append((c[0], lo, 0))
    return rows

def promote(tiers, tier, rows):
    """move the rows' names to the end of `tier`; returns (moved [(name, from_tier, count, size)], kept in a core tier)"""
    where = {n: t for t, names in tiers for n in names}
    if tier not in [t for t, _ in tiers]: sys.exit('coldpromote: no "#tier %s" in the order' % tier)
    moved, kept, seen = [], 0, set()
    for name, cnt, size in rows:
        if name in seen: continue
        seen.add(name)
        if where.get(name) in CORE or where.get(name) == tier: kept += 1; continue
        moved.append((name, where.get(name, '(unlisted)'), cnt, size))
    drop = {m[0] for m in moved}
    for i, (t, names) in enumerate(tiers):
        names[:] = [n for n in names if n not in drop]
        if t == tier: names.extend(m[0] for m in moved)
    return moved, kept

def sizes_of(elf):
    s = {}
    out = subprocess.run([os.environ.get('NM', 'sh-elf-nm'), '-S', '--defined-only', elf], capture_output=True, text=True).stdout
    for l in out.splitlines():
        p = l.split()
        if len(p) == 4 and p[2] in 'TtWw': s[p[3]] = int(p[1], 16)
    return s

def tier_report(tag, tiers, sz):
    acc, parts = 0, []
    for t, names in tiers:
        if t is None or t in ('rare',): continue
        b = sum(sz.get(n, 0) for n in names); acc += b
        parts.append('%s %.1f (ends %.1f)' % (t, b / 65536.0, acc / 65536.0))
    print('coldpromote: %s tiers in 64 KiB pages (function bytes only; literals and alignment add ~5-10%%): %s' % (tag, ', '.join(parts)))

def main():
    a = sys.argv[1:]
    dry = '--dry' in a
    if dry: a.remove('--dry')
    def opt(name, default=None):
        if name in a: i = a.index(name); v = a[i + 1]; del a[i:i + 2]; return v
        return default
    def multi(name, stops):
        if name not in a: return []
        i = a.index(name); j = i + 1
        while j < len(a) and a[j] not in stops: j += 1
        v = a[i + 1:j]; del a[i:j]; return v
    jobs, sz = [], {}
    if a and a[0] == '--files':
        order = a[1]
        for spec in a[2:]:
            tier, f = spec.split('=', 1); lo = 2
            if '@' in f: f, n = f.rsplit('@', 1); lo = int(n)
            jobs.append((tier, f, lo))
    else:
        lo = int(opt('--min', '2'))
        order = opt('--order', os.path.join(PORT, 'src/mem/cold_order.txt'))
        stops = ('--day', '--night')
        day, night = multi('--day', stops), multi('--night', stops)
        if len(a) != 2 or not (day or night): sys.exit(__doc__)
        elf, tag = a
        pdir = os.path.join(PORT, 'src/mem/cold_phases/c1213b')
        for tier, runs, sfx in (('play', day, 'd'), ('night', night, 'n')):
            if not runs: continue
            out = os.path.join(pdir, 'pf%s%s.tsv' % (tag, sfx)) if not dry else os.path.join(os.environ.get('TMPDIR', '/tmp'), 'pf%s%s.tsv' % (tag, sfx))
            r = subprocess.run([sys.executable, os.path.join(HERE, 'faultphase.py'), elf, out] + runs)
            if r.returncode: sys.exit('coldpromote: faultphase.py failed')
            jobs.append((tier, out, lo))
        sz = sizes_of(elf)
    tiers = read_order(order)
    if sz: tier_report('before', tiers, sz)
    total = 0
    for tier, f, lo in jobs:
        rows = read_phase(f, lo)
        moved, kept = promote(tiers, tier, rows)
        src = collections.Counter(m[1] for m in moved)
        print('coldpromote: %s <- %s: %d functions with >= %d page-ins; %d already pinned-tier, %d moved (%d bytes, %d page-ins): from %s'
              % (tier, f, len(rows), lo, kept, len(moved), sum(m[3] for m in moved), sum(m[2] for m in moved),
                 ', '.join('%s %d' % (k, v) for k, v in src.most_common()) or '-'))
        total += len(moved)
    if sz: tier_report('after', tiers, sz)
    names = [n for _, ns in tiers for n in ns]
    if len(names) != len(set(names)): sys.exit('coldpromote: duplicate names in the result (the input order had duplicates)')
    if dry: print('coldpromote: --dry: %s not written' % order); return
    if total: write_order(order, tiers); print('coldpromote: %s rewritten (%d names moved); rebuild and rerun the pads' % (order, total))
    else: print('coldpromote: nothing to move')

if __name__ == '__main__': main()
