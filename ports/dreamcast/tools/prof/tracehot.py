#!/usr/bin/env python3
"""Resident-code candidates for the COLD=1 split from profiler runs with translated-entry sampling (inject.py --trace).

usage: tracehot.py ELF RUN[:A-B] [RUN[:A-B] ...] [--min-windows K] [--budget BYTES] [--hot src/mem/hot.txt]
                   [--out NAMES.txt] [--tsv OUT.tsv] [--seen ALL.tsv] [--symbols ../../config/symbols.txt]
RUN: a run_script.py output directory (serial_fields.txt: "field<TAB>serial line"). A-B: only profiler windows that
end in fields [A, B] (default: from the first ms_state 7 field in memtrace.csv, i.e. stage setup, to the end).
Two signals per window, both mapped to SH-4 functions of ELF (sh-elf-nm -S):
  - "PROF C mips n": MIPS entries seen in the dc_trace ring (translated functions; SH-4 name from config/symbols.txt,
    else _func_XXXXXXXX);
  - "PROF P pc n": sampled PCs (also covers decomp / hand-written functions, which store no trace entry).
A function counts once per window in which either signal saw it. Candidates = functions linked in .cold
(0x40000000..) seen in at least K windows (default 2) of the selected spans, ranked by windows seen, then by trace
count. --budget stops the list at that many bytes of code. --out writes the names (one per line, hot.txt format)
that are not in --hot yet; --tsv the full ranking (windows, trace count, samples, size, cold page, name); --seen
every function seen in the spans, resident or not (windows, trace, samples, size, cold flag, name).
Limits: sampling misses functions called rarely (a phase's steady state, not its full coverage); hand-written and
decomp functions are seen only through PC samples."""
import os, re, subprocess, sys, collections

HERE = os.path.dirname(os.path.abspath(__file__))
COLD_LO, COLD_HI = 0x40000000, 0x41000000


def nm(elf):
    out = []
    for l in subprocess.run(['sh-elf-nm', '-S', elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if len(p) == 4 and p[2] in 'tT':
            out.append((int(p[0], 16), int(p[1], 16), p[3]))
    out.sort()
    return out


def mips_names(path):
    m = {}
    if path and os.path.exists(path):
        for l in open(path, errors='replace'):
            r = re.match(r'\s*([A-Za-z_][\w$.]*)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
            if r: m[int(r.group(2), 16)] = r.group(1)
    return m


def state7(run):
    p = os.path.join(run, 'memtrace.csv')
    if not os.path.exists(p): return None
    for l in open(p):
        c = l.rstrip('\n').split(',')
        if len(c) == 3 and c[1] == 'ms_state':
            try:
                if int(c[2], 0) == 7: return int(c[0])
            except ValueError:
                pass
    return None


def windows(run, lo, hi):
    """yield (end field, {mips: n}, {pc: n}) per profiler window ending in [lo, hi]"""
    cur_c, cur_p = collections.Counter(), collections.Counter()
    for l in open(os.path.join(run, 'serial_fields.txt'), errors='replace'):
        f, _, s = l.rstrip('\n').partition('\t')
        if not s.startswith('PROF '): continue
        t = s.split()
        if t[1] == 'W': cur_c, cur_p = collections.Counter(), collections.Counter()
        elif t[1] in ('C', 'P'):
            d = cur_c if t[1] == 'C' else cur_p
            for i in range(2, len(t) - 1, 2):
                try: d[int(t[i], 16)] += int(t[i + 1], 16)
                except ValueError: pass
        elif t[1] == 'E':
            if lo <= int(f) <= hi: yield int(f), cur_c, cur_p
            cur_c, cur_p = collections.Counter(), collections.Counter()


def main():
    a = sys.argv[1:]
    def opt(name, default=None, conv=str):
        if name in a:
            i = a.index(name); v = a[i + 1]; del a[i:i + 2]; return conv(v)
        return default
    kmin = opt('--min-windows', 2, int)
    budget = opt('--budget', 0, int)
    hotf = opt('--hot')
    outf = opt('--out')
    tsvf = opt('--tsv')
    seenf = opt('--seen')
    symf = opt('--symbols', os.path.normpath(os.path.join(HERE, '../../../../config/symbols.txt')))
    if len(a) < 2: sys.exit(__doc__)
    elf, runs = a[0], a[1:]
    syms = nm(elf)
    addrs = [s[0] for s in syms]
    by_name = {s[2]: s for s in syms}
    mn = mips_names(symf)
    import bisect
    def at(pc):
        i = bisect.bisect_right(addrs, pc) - 1
        if i >= 0 and syms[i][0] <= pc < syms[i][0] + max(syms[i][1], 2): return syms[i]
        return None
    def from_mips(x):
        n = mn.get(x)
        for cand in (['_' + n] if n else []) + ['_func_%08X' % x]:
            if cand in by_name: return by_name[cand]
        return None
    win = collections.Counter(); trc = collections.Counter(); smp = collections.Counter()
    unk = collections.Counter(); nwin = 0
    for r in runs:
        run, _, span = r.partition(':')
        if span: lo, hi = (int(x) for x in span.split('-'))
        else:
            lo, hi = state7(run), 1 << 30
            if lo is None: sys.exit('tracehot: %s: no ms_state 7 in memtrace.csv; give RUN:A-B' % run)
        n0 = nwin
        for _f, c, p in windows(run, lo, hi):
            nwin += 1
            seen = set()
            for x, n in c.items():
                s = from_mips(x)
                if s is None: unk[x] += n; continue
                trc[s[2]] += n; seen.add(s[2])
            for pc, n in p.items():
                s = at(pc)
                if s is None: continue
                smp[s[2]] += n; seen.add(s[2])
            for s in seen: win[s] += 1
        print('tracehot: %s fields %d-%s: %d windows' % (run, lo, hi if hi < 1 << 30 else 'end', nwin - n0))
    hot = set()
    if hotf:
        hot = {l.strip() for l in open(hotf) if l.strip() and not l.startswith('#')}
    cand = [n for n in win if COLD_LO <= by_name[n][0] < COLD_HI and win[n] >= kmin]
    cand.sort(key=lambda n: (-win[n], -trc[n], -smp[n], n))
    tot, sel, pages = 0, [], set()
    rows = []
    for n in cand:
        a0, sz, _ = by_name[n]
        if budget and tot + sz > budget: break
        tot += sz; sel.append(n); pages.add((a0 - COLD_LO) >> 16)
        rows.append((win[n], trc[n], smp[n], sz, (a0 - COLD_LO) >> 16, n))
    allcold = [n for n in win if COLD_LO <= by_name[n][0] < COLD_HI]
    print('tracehot: %d windows; %d functions seen, %d of them in .cold (%d bytes on %d pages); %d unmapped MIPS entries'
          % (nwin, len(win), len(allcold), sum(by_name[n][1] for n in allcold),
             len({(by_name[n][0] - COLD_LO) >> 16 for n in allcold}), len(unk)))
    print('tracehot: candidates (>= %d windows%s): %d functions, %d bytes, on %d cold pages'
          % (kmin, ', budget %d' % budget if budget else '', len(sel), tot, len(pages)))
    for w, t, s, sz, pg, n in rows[:25]:
        print('  %4d win %8d trace %6d samples %6d B page %3d %s' % (w, t, s, sz, pg, n))
    if tsvf:
        with open(tsvf, 'w') as o:
            o.write('windows\ttrace\tsamples\tsize\tpage\tname\n')
            for r in rows: o.write('\t'.join(str(x) for x in r) + '\n')
    if seenf:   # every function seen (resident or .cold): steady-state sets for the hot/cold split (item 2 inputs)
        with open(seenf, 'w') as o:
            o.write('# windows\ttrace\tsamples\tsize\tcold\tname (%d windows: %s)\n' % (nwin, ' '.join(runs)))
            for n in sorted(win, key=lambda n: (-win[n], -trc[n], n)):
                o.write('%d\t%d\t%d\t%d\t%d\t%s\n' % (win[n], trc[n], smp[n], by_name[n][1],
                                                     int(COLD_LO <= by_name[n][0] < COLD_HI), n))
        print('tracehot: %d seen functions written to %s' % (len(win), seenf))
    if outf:
        new = [n for n in sel if n not in hot]
        with open(outf, 'w') as o:
            for n in new: o.write(n + '\n')
        print('tracehot: %d names written to %s (%d already in %s)' % (len(new), outf, len(sel) - len(new), hotf or '-'))


if __name__ == '__main__':
    main()
