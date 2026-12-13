#!/usr/bin/env python3
"""Phase coverage from window-mode coverage runs (tests/mem/covwin.mk, cov.c COV_WIN_MS; memory plan item 6).

usage: covphase.py COV.tsv OUTDIR TAG=RUN_DIR [TAG=RUN_DIR ...] [--hot HOT.txt DEMOTE.txt OUT_HOT.txt [--dense K]]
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
functions run in >= K windows, default 3, of some TAG_play phase). Unarmed names (pinned, code outside the resident
game text) pass through unchanged."""
import sys, os, re, collections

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

def main():
    a = sys.argv[1:]; hot = None; dense = 3
    if '--dense' in a: i = a.index('--dense'); dense = int(a[i + 1]); del a[i:i + 2]
    if '--hot' in a: i = a.index('--hot'); hot = a[i + 1:i + 4]; del a[i:i + 4]
    covtsv, outdir, *runs = a
    counts = {}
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
                d = ph.setdefault(lab, collections.Counter())
                for x in set(idx): d[x] += 1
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
        keep = {x for k, d in counts.items() if k.endswith('_play') for x, c in d.items() if c >= dense}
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
        print('dense (>= %d play windows): keep %d fns %d B, demote %d fns %d B; %s: %d names' % (
            dense, len(keep), B(keep), len(fn) - len(keep), B(set(fn) - keep), out, len(new)))
        for k in counts:
            s = set(counts[k]) - keep
            print('  demoted, ran in %-20s %5d fns %8d B' % (k, len(s), B(s)))
        print('  demoted, never ran: %d fns %d B' % (len(set(fn) - keep - tot), B(set(fn) - keep - tot)))

if __name__ == '__main__':
    main()
