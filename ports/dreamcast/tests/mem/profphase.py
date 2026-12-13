#!/usr/bin/env python3
"""Gameplay hot set from PROF windows (src/prof/dc_prof.c serial, PROF=1 builds): a phase file for coldtiers.py.

usage: profphase.py ELF OUT.tsv RUN_DIR [RUN_DIR ...] [--exclude NAMES.txt ...] [--load]
  RUN_DIR  tools/input/run_script.py output of a stage pad (input.log marks bench:loaded, bench:run_end)
Every PROF window that ends after bench:loaded and starts before bench:run_end (+ one window) counts; a function's
weight is the per mille of those windows it was sampled in * 10000 + its samples (capped at 9999), so coldtiers.py
FILE@5000000 = the code sampled in at least half of the gameplay windows. Sampling sees resident, .cold and overlay
code alike (unlike tests/mem/cov.c, which arms resident text only); names in --exclude (the resident set: hot.txt,
pinned.txt) are left out. --load: the stage-load windows instead (ending after bench:poke, starting before
bench:loaded). Used for the night (Werehog) core tier of src/mem/cold_order.txt (memory plan item 6).
Sampled return addresses (PROF R: the caller has to be resident to return into) count like PCs. The VU1 microcode
functions in .cold ([__cold_game_end, __cold_end), placed after the game code in their own order by coldsplit.py) are
eligible too: listed in a tier they come first among the VU1 sections."""
import sys, os, re, bisect, subprocess, collections
MARKS = ('_dc_gametext_begin', '_dc_gametext_end', '__cold_start', '__cold_game_end', '__cold_end')
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools', 'prof'))
from symbolize import parse_serial

def marks(run):
    m = {}
    for l in open(os.path.join(run, 'input.log'), errors='replace'):
        r = re.match(r'field (\d+) mark (\S+)', l)
        if r and r.group(2) not in m: m[r.group(2)] = int(r.group(1))
    return m

def prof_fields(run):
    """field of each PROF E line (serial_fields.txt), in order"""
    out = []
    for l in open(os.path.join(run, 'serial_fields.txt'), errors='replace'):
        c = l.split('\t', 1)
        if len(c) == 2 and c[0].isdigit() and 'PROF E' in c[1]: out.append(int(c[0]))
    return out

def main():
    a = sys.argv[1:]; excl = set(); load = '--load' in a
    if load: a.remove('--load')
    while '--exclude' in a: i = a.index('--exclude'); excl |= {l.strip() for l in open(a[i + 1]) if l.strip()}; del a[i:i + 2]
    elf, out, *runs = a
    syms = []; mk = {}
    for l in subprocess.run([os.environ.get('NM', 'sh-elf-nm'), '-S', '--defined-only', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 4 and p[2] in 'TtWw': syms.append((int(p[0], 16), int(p[1], 16), p[3]))
        if len(p) >= 3 and p[-1] in MARKS: mk[p[-1]] = int(p[0], 16)
    # game code only: resident game text and the game part of .cold (platform, KOS and library code never pages)
    rng = [(mk.get('_dc_gametext_begin', 0), mk.get('_dc_gametext_end', 0)), (mk.get('__cold_start', 0), mk.get('__cold_end', 0))]
    syms = sorted(x for x in syms if any(lo <= x[0] < hi for lo, hi in rng)); addrs = [s[0] for s in syms]
    nwin = 0; wins_of = collections.Counter(); samples = collections.Counter(); size = {}
    for run in runs:
        mk = marks(run); lo, hi = (mk.get('bench:poke'), mk.get('bench:loaded')) if load else (mk.get('bench:loaded'), mk.get('bench:run_end'))
        wins, _ = parse_serial(os.path.join(run, 'serial.txt')); ends = prof_fields(run)
        if lo is None or hi is None and load or len(ends) != len(wins): sys.exit('%s: no bench:loaded mark or PROF windows not aligned with serial_fields.txt' % run)
        prev = 0
        for w, end in zip(wins, ends):
            start, prev = prev, end
            if end <= lo or (hi is not None and start > hi): continue
            nwin += 1; seen = set()
            hits = collections.Counter(w['pc'])
            for (_, pr), n in w['pr'].items(): hits[pr] += n
            for pc, n in hits.items():
                i = bisect.bisect_right(addrs, pc) - 1
                if i < 0 or pc >= syms[i][0] + max(syms[i][1], 2): continue
                name = syms[i][2]
                if name in excl: continue
                samples[name] += n; seen.add(name); size[name] = syms[i][1]
            for name in seen: wins_of[name] += 1
    rows = sorted(wins_of, key=lambda n: (-wins_of[n], -samples[n], n))
    with open(out, 'w') as o:
        o.write('# PROF gameplay windows (tests/mem/profphase.py, %d windows): weight 0 0 size 1 name; weight = per mille of the'
                ' windows * 10000 + samples\n' % nwin)
        for n in rows: o.write('%d\t0\t0\t%d\t1\t%s\n' % (1000 * wins_of[n] // max(nwin, 1) * 10000 + min(samples[n], 9999), size[n], n))
    core = [n for n in rows if 2 * wins_of[n] >= nwin]
    print('profphase: %d windows, %d functions %d B sampled outside --exclude; in >= half of the windows: %d functions %d B -> %s' % (
        nwin, len(rows), sum(size[n] for n in rows), len(core), sum(size[n] for n in core), out))

if __name__ == '__main__':
    main()
