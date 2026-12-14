#!/usr/bin/env python3
"""Phase coverage from window-mode coverage runs (cov.c COV_WIN_MS, recipe in tests/mem/covpatch.py; memory plan item 6).

usage: covphase.py COV.tsv OUTDIR TAG=RUN_DIR [TAG=RUN_DIR ...] [--hot HOT.txt DEMOTE.txt OUT_HOT.txt [--dense K] [--order OUT]] [--faults ELF OUT]
  COV.tsv  covpatch.py output of the coverage ELF (index, address, size, origin, name)
  RUN_DIR  tools/input/run_script.py output (serial.txt, serial_fields.txt, input.log)
Each "COVW w ms mode n" + "COVI idx.." block lists exactly the armed functions entered in that window. A window is
labelled with the game mode at its end and at the end of the previous window (a window spanning a mode change belongs
to both phases): title 9, attract 12, autoload 18, savemain 17 (SELECT FILE), option 8, other ids by number; mode 4
(MActionSonic) is 'load' from the pad mark bench:poke and 'play' from bench:loaded on ('boot' before bench:poke: the
boot-time mode word is 4 too); no mode word yet = 'boot'.
Writes OUTDIR/TAG_PHASE.tsv (coldorder.read_phase rows: windows 0 0 size 1 name; windows = number of windows of that
phase the function ran in, i.e. its weight), OUTDIR/TAG_PHASE_s.tsv (steady: only windows wholly inside the phase,
e.g. play_s = the run without the load->play window) and OUTDIR/windows.tsv; prints bytes per phase.
--hot: write OUT_HOT.txt = (HOT - DEMOTE) minus every armed function that is not in the dense gameplay set (armed
functions run in >= K windows, default 3, of some TAG_play phase; K with a '.' = that fraction of each stage's steady
play windows, 1.0 = every window). Unarmed names (pinned, code outside the resident game text) pass through unchanged.
--order OUT.tsv (with --hot): the armed non-resident functions that ran in steady play windows, in co-access order
(window count descending, then first window); weight = per mille of the steady play windows * 10000 + 9999 - rank
(coldtiers.py FILE@5000000 = the code run in at least half of them).
--faults ELF OUT.tsv: runs of a DC_VM_FAULTLOG build ("cold: pi PAGE VA src" per page-in): the function holding each
faulting address after bench:loaded (gameplay code outside the armed set), rows count 0 0 size 1 name; --load-faults
OUT2.tsv (with --faults): the same for the stage load (bench:poke to bench:loaded); --title-faults OUT3.tsv: the title
screen (pad mark "title: ..." to bench:poke)."""
import sys, os, re, bisect, subprocess, collections

NAMES = {9: 'title', 12: 'attract', 18: 'autoload', 17: 'savemain', 8: 'option', 4: 'actionsonic', 13: 'movie',
         10: 'load', 11: 'save', 19: 'autosave', 0xFFFFFFFF: 'boot', 0: 'boot'}

def fields_of(run):
    """serial line number (1-based, as in serial_fields.txt) -> field"""
    f = {}
    p = os.path.join(run, 'serial_fields.txt')
    if os.path.exists(p):
        for i, l in enumerate(open(p, errors='replace'), 1):
            c = l.split('\t', 1)
            if c[0].isdigit(): f[i] = int(c[0])
    return f

def marks_of(run):
    m = {}
    p = os.path.join(run, 'input.log')
    if os.path.exists(p):
        for l in open(p, errors='replace'):
            r = re.match(r'field (\d+) mark (\S+)', l)
            if r and r.group(2) not in m: m[r.group(2)] = int(r.group(1))
    return m

def windows(run):
    """[(w, ms, mode, field, [idx...])]"""
    fld = fields_of(run); out = []; cur = None
    for i, l in enumerate(open(os.path.join(run, 'serial.txt'), errors='replace'), 1):
        if l.startswith('COVW '):
            p = l.split()
            cur = [int(p[1]), int(p[2]), int(p[3], 16), fld.get(i, -1), []]; out.append(cur)
        elif l.startswith('COVI ') and cur is not None:
            for x in l.split()[1:]:      # another thread's output can land mid-line: stop at the first foreign token
                if len(x) > 4 or not re.fullmatch(r'[0-9a-f]+', x): break
                cur[4].append(int(x, 16))
    return out

FAULT_SPANS = {'play': ('bench:loaded', None), 'load': ('bench:poke', 'bench:loaded'), 'title': ('title:', 'bench:poke')}
def fault_funcs(elf, out, runs, span='play'):
    syms = []
    for l in subprocess.run([os.environ.get('NM', 'sh-elf-nm'), '-S', '--defined-only', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 4 and p[2] in 'TtWw': syms.append((int(p[0], 16), int(p[1], 16), p[3]))
    syms.sort(); addrs = [x[0] for x in syms]; cnt = collections.Counter(); size = {}; n = 0
    for r in runs:
        run = r.partition('=')[2]; mk = marks_of(run); m0, m1 = FAULT_SPANS[span]
        lo, hi = mk.get(m0, 1 << 30), mk.get(m1, 1 << 30) if m1 else 1 << 30
        for l in open(os.path.join(run, 'serial_fields.txt'), errors='replace'):
            c = l.rstrip('\n').split('\t', 1)
            if not (len(c) == 2 and c[0].isdigit() and lo <= int(c[0]) < hi): continue
            m = re.match(r'cold: pi \d+ ([0-9a-f]{8}) ', c[1])
            if m: ev = [(int(m.group(1), 16), 1)]
            elif c[1].startswith('cold: pl '): ev = [(int(x, 16), int(k)) for x, k in re.findall(r'\d+:([0-9a-f]{8}):(\d+)', c[1])]   # F1 summaries
            else: continue
            for va, k in ev:
                i = bisect.bisect_right(addrs, va) - 1; n += k
                if i >= 0 and va < syms[i][0] + max(syms[i][1], 2): cnt[syms[i][2]] += k; size[syms[i][2]] = syms[i][1]
    with open(out, 'w') as o:
        for name, k in cnt.most_common(): o.write('%d\t0\t0\t%d\t1\t%s\n' % (k, size[name], name))
    print('faults (%s): %d page-ins, %d functions -> %s' % (span, n, len(cnt), out))

def main():
    a = sys.argv[1:]; hot = None; dense = '3'; order = None
    if '--dense' in a: i = a.index('--dense'); dense = a[i + 1]; del a[i:i + 2]
    if '--order' in a: i = a.index('--order'); order = a[i + 1]; del a[i:i + 2]
    if '--hot' in a: i = a.index('--hot'); hot = a[i + 1:i + 4]; del a[i:i + 4]
    faults = None
    if '--faults' in a: i = a.index('--faults'); faults = a[i + 1:i + 3]; del a[i:i + 3]
    spans = {}
    for k in ('load', 'title'):
        if '--%s-faults' % k in a: i = a.index('--%s-faults' % k); spans[k] = a[i + 1]; del a[i:i + 2]
    covtsv, outdir, *runs = a
    if faults: fault_funcs(faults[0], faults[1], runs)
    for k, o in spans.items():
        if faults: fault_funcs(faults[0], o, runs, k)
    counts = {}; nwin = collections.Counter(); first = {}
    fn = {}
    for l in open(covtsv):
        i, a, s, o, n = l.rstrip('\n').split('\t'); fn[int(i)] = (n, int(s))
    os.makedirs(outdir, exist_ok=True)
    wt = open(os.path.join(outdir, 'windows.tsv'), 'w')
    wt.write('#tag\twindow\tms\tfield\tmode\tphases\thits\tbytes\n')
    allp = collections.OrderedDict()
    for r in runs:
        tag, _, run = r.partition('=')
        mk = marks_of(run); loaded = mk.get('bench:loaded'); poke = mk.get('bench:poke')
        ph = collections.OrderedDict(); prev = 'boot'
        for w, ms, mode, field, idx in windows(run):
            name = NAMES.get(mode, 'mode%d' % mode)
            if mode == 4:   # also the boot-time value before MAttract: stage phases only after the pad's bench:poke
                if poke is None or field < poke: name = 'boot'
                else: name = 'play' if loaded is not None and field >= loaded else 'load'
            labels = {prev, name}
            idx = [x for x in idx if x in fn]
            for lab in labels | ({name + '_s'} if prev == name else set()):
                d = ph.setdefault(lab, collections.Counter()); nwin['%s_%s' % (tag, lab)] += 1
                for x in set(idx): d[x] += 1
            if name == 'play' and prev == 'play':
                for x in idx: first.setdefault(x, (len(first), tag, w))
            wt.write('%s\t%d\t%d\t%d\t%x\t%s\t%d\t%d\n' % (tag, w, ms, field, mode, ','.join(sorted(labels)), len(idx),
                                                         sum(fn[x][1] for x in idx if x in fn)))
            prev = name
        for lab, d in ph.items():
            with open(os.path.join(outdir, '%s_%s.tsv' % (tag, lab)), 'w') as o:
                for x, c in sorted(d.items(), key=lambda kv: (-kv[1], fn[kv[0]][0])):
                    o.write('%d\t0\t0\t%d\t1\t%s\n' % (c, fn[x][1], fn[x][0]))
            allp['%s_%s' % (tag, lab)] = set(d); counts['%s_%s' % (tag, lab)] = d
            print('%-22s %5d fns %8d B' % ('%s_%s' % (tag, lab), len(d), sum(fn[x][1] for x in d)))
    tot = set().union(*allp.values()) if allp else set()
    print('armed %d fns %d B; hit in any run %d fns %d B' % (len(fn), sum(s for _, s in fn.values()), len(tot), sum(fn[x][1] for x in tot)))
    if hot:   # resident set = the dense gameplay set: armed functions in >= dense windows of some *_play phase
        hin, dem, out = hot
        if '.' in dense:   # fraction of each stage's steady play windows (1.0 = every window)
            keep = {x for k, d in counts.items() if k.endswith('_play_s') for x, c in d.items() if c >= float(dense) * nwin[k] - 1e-9}
        else:
            keep = {x for k, d in counts.items() if k.endswith('_play') for x, c in d.items() if c >= int(dense)}
        drop = {fn[x][0] for x in fn if x not in keep}
        dl = {l.strip() for l in open(dem) if l.strip() and not l.startswith('#')}
        new = [n for n in (l.strip() for l in open(hin)) if n and n not in dl and n not in drop]
        # a dense function resident only through an object-mate's name must keep its object resident on its own
        add = sorted({fn[x][0] for x in keep} - set(new))
        new += add
        print('dense functions not named in the hot list before (object-mates): %d fns %d B' % (
            len(add), sum(fn[x][1] for x in keep if fn[x][0] in set(add))))
        open(out, 'w').write(''.join(n + '\n' for n in new))
        B = lambda S: sum(fn[x][1] for x in S)
        print('dense (>= %s play windows): keep %d fns %d B, demote %d fns %d B; %s: %d names' % (
            dense, len(keep), B(keep), len(fn) - len(keep), B(set(fn) - keep), out, len(new)))
        for k in counts:
            s = set(counts[k]) - keep
            print('  demoted, ran in %-20s %5d fns %8d B' % (k, len(s), B(s)))
        print('  demoted, never ran: %d fns %d B' % (len(set(fn) - keep - tot), B(set(fn) - keep - tot)))
        if order:   # gameplay cold code in co-access order: steady-play window count (all stages) descending, then the
            # first steady window each function ran in (functions of one gameplay event stay together); weight = rank
            pw = collections.Counter()
            for k, d in counts.items():
                if k.endswith('_play_s'):
                    for x, c in d.items(): pw[x] += c
            ol = sorted((x for x in pw if x not in keep), key=lambda x: (-pw[x], first.get(x, (1 << 30,))[0], fn[x][0]))
            with open(order, 'w') as o:
                o.write('# gameplay cold functions in co-access order (tests/mem/covphase.py --order): weight 0 0 size 1 name;'
                        ' weight = per mille of the steady play windows * 10000 + 9999 - rank\n')
                tw = sum(nwin[k] for k in nwin if k.endswith('_play_s')) or 1
                for r, x in enumerate(ol):
                    o.write('%d\t0\t0\t%d\t1\t%s\n' % (min(1000, 1000 * pw[x] // tw) * 10000 + 9999 - min(r, 9999), fn[x][1], fn[x][0]))
            print('order: %d gameplay cold functions %d B (in >= half of the steady play windows: %d B) -> %s' % (
                len(ol), B(ol), B([x for x in ol if 2 * pw[x] >= sum(nwin[k] for k in nwin if k.endswith('_play_s'))]), order))

if __name__ == '__main__':
    main()
