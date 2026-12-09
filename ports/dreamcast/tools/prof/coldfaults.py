#!/usr/bin/env python3
"""Cold page-ins per function from a DC_VM_FAULTLOG test build (dc_vmem/dc_cold: "cold: faults va:n ..." lines,
cumulative, printed with every dc_cold_stats report).

usage: coldfaults.py ELF RUN [--from FIELD] [--hot HOT.txt] [--out NAMES.txt] [--min N]
RUN/serial_fields.txt; --from: subtract the last report at or before FIELD (default: the first report after the
first ms_state 7 field in memtrace.csv; 0 = from boot). The faulting address is the instruction fetched (a call into
the page, or a return into it) or a literal-pool load inside a function: each is mapped to the function holding it.
Prints functions by page-ins; --out writes those with >= --min (default 1) page-ins that are not in --hot."""
import os, sys, bisect, subprocess, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from tracehot import nm, state7


def reports(run):
    """[(field, {va: n})] one per dc_cold_stats report (lines of one report share consecutive fields)"""
    out, cur, last = [], None, None
    for l in open(os.path.join(run, 'serial_fields.txt'), errors='replace'):
        f, _, s = l.rstrip('\n').partition('\t')
        if s.startswith('cold: pageins ') and 'distinct' in s:
            cur = {}; out.append((int(f), cur)); continue
        if s.startswith('cold: faults') and cur is not None:
            for w in s.split()[2:]:
                a, _, n = w.partition(':')
                try: cur[int(a, 16)] = int(n)
                except ValueError: pass
    return out


def main():
    a = sys.argv[1:]
    def opt(name, default=None, conv=str):
        if name in a:
            i = a.index(name); v = a[i + 1]; del a[i:i + 2]; return conv(v)
        return default
    frm = opt('--from', None, int); hotf = opt('--hot'); outf = opt('--out'); mn = opt('--min', 1, int)
    elf, run = a
    rs = reports(run)
    if not rs: sys.exit('coldfaults: no "cold: faults" reports in %s' % run)
    if frm is None:
        s7 = state7(run) or 0
        after = [r for r in rs if r[0] >= s7]
        base = [r for r in rs if r[0] < s7]
        frm = base[-1][0] if base else 0
    base = {}
    for f, d in rs:
        if f <= frm: base = d
    end_f, end = rs[-1]
    syms = nm(elf); addrs = [s[0] for s in syms]
    per = collections.Counter(); pages = collections.Counter(); unk = 0
    for va, n in end.items():
        d = n - base.get(va, 0)
        if d <= 0: continue
        i = bisect.bisect_right(addrs, va) - 1
        if i < 0 or not (syms[i][0] <= va < syms[i][0] + max(syms[i][1], 2)): unk += d; continue
        per[syms[i][2]] += d; pages[(va - 0x40000000) >> 16] += d
    size = {s[2]: s[1] for s in syms}
    tot = sum(per.values())
    print('coldfaults: %s fields %d-%d: %d page-ins in %d functions on %d pages (%d unmapped)' % (run, frm, end_f, tot, len(per), len(pages), unk))
    for nme, n in per.most_common(30): print('  %5d %6d B %s' % (n, size[nme], nme))
    if outf:
        hot = {l.strip() for l in open(hotf) if l.strip() and not l.startswith('#')} if hotf else set()
        sel = [nme for nme, n in per.most_common() if n >= mn and nme not in hot]
        open(outf, 'w').write(''.join(x + '\n' for x in sel))
        print('coldfaults: %d names (%d bytes) written to %s' % (len(sel), sum(size[x] for x in sel), outf))


if __name__ == '__main__':
    main()
