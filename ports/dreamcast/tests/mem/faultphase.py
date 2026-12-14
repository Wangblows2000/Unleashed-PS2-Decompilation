#!/usr/bin/env python3
"""Gameplay disc faults -> a phase file for coldtiers.py (memory plan item 6).

usage: faultphase.py ELF OUT.tsv RUN_DIR [RUN_DIR ...] [--src disc,l2] [--all] [--trace PAGES.txt]
  RUN_DIR  tools/input/run_script.py output (serial_fields.txt: field<TAB>line)
dc_cold.c prints "cold: pi PAGE VA SRC" for every page-in from the disc (SRC disc) or an L2 victim slot (l2, i15+;
head hits too in DC_VM_FAULTLOG builds; b64-b67 also l3). VA = the faulting address (dc_vm_fault_va): a function entered, or a return / literal
inside one. From F1 (b108+) the L2 page-ins are aggregated: "cold: pl PAGE:VA:N ..." lines (N page-ins of PAGE
faulting at VA since the previous summary, printed every 2 s and at play start / end); both formats are read, and a
summary counts as N page-ins of source l2 (--trace: in each summary the pages are interleaved round-robin, so reuse
distances inside a 2 s window are approximate). A fault counts when it falls in stage play: between "cold: play start" and "cold: play end" lines
(dc_cold.c play_watch, i14+), or, in serials without them, after a "cold: rate" line whose core is pinned ("core N/M
pinned", N > 0: play_watch pins only in play) and before the next rate line that is not. --all: every fault.
Rows: count 0 0 size 1 name (count = page-ins entering the function), most first; --trace: the pages of the play
page-ins in order, one per line, all runs (tests/mem/l2sim.py trace); prints per run: faults counted,
functions, pages. The function list is exact for the code that pages in (unlike PROF sampling, which a disc-bound
game rarely catches running the code it waits for)."""
import sys, os, re, bisect, subprocess, collections

def syms_of(elf):
    s = []
    for l in subprocess.run([os.environ.get('NM', 'sh-elf-nm'), '-S', '--defined-only', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) == 4 and p[2] in 'TtWw': s.append((int(p[0], 16), int(p[1], 16), p[3]))
    s.sort()
    return s

def main():
    a = sys.argv[1:]
    srcs = {'disc', 'l2', 'l3'}
    trace = None
    if '--trace' in a: i = a.index('--trace'); trace = open(a[i + 1], 'w'); del a[i:i + 2]
    if '--src' in a: i = a.index('--src'); srcs = set(a[i + 1].split(',')); del a[i:i + 2]
    every = '--all' in a
    if every: a.remove('--all')
    elf, out, *runs = a
    syms = syms_of(elf); addrs = [x[0] for x in syms]
    cnt = collections.Counter(); size = {}
    rx = re.compile(r'cold: pi (\d+) ([0-9a-f]{8}) (\w+)')
    rl = re.compile(r'(\d+):([0-9a-f]{8}):(\d+)')
    for run in runs:
        play = every; marked = False; n = 0; pages = collections.Counter(); fn = set()
        p = os.path.join(run, 'serial_fields.txt')
        for l in open(p, errors='replace'):
            c = l.rstrip('\n').split('\t', 1)
            if len(c) != 2: continue
            t = c[1]
            if 'cold: play start' in t: marked = True; play = True; continue
            if 'cold: play end' in t: marked = True; play = every; continue
            if not marked and t.startswith('cold: rate'):
                m = re.search(r'core (\d+)/\d+ pinned', t)
                play = every or bool(m and int(m.group(1)) > 0)
                continue
            j = t.find('cold: pl ')
            if j >= 0:                  # F1 summary: PAGE:VA:N tokens, source l2
                if not play or 'l2' not in srcs: continue
                ev = [(int(a), int(v, 16), int(k)) for a, v, k in rl.findall(t[j + 9:])]
            else:
                m = rx.search(t)        # another thread's output can precede it on the line
                if not m or not play or m.group(3) not in srcs: continue
                ev = [(int(m.group(1)), int(m.group(2), 16), 1)]
            for pg, va, k in ev:
                i = bisect.bisect_right(addrs, va) - 1
                n += k; pages[pg] += k
                if i >= 0 and va < syms[i][0] + max(syms[i][1], 2):
                    cnt[syms[i][2]] += k; size[syms[i][2]] = syms[i][1]; fn.add(syms[i][2])
            if trace:
                src = 'l2' if j >= 0 else m.group(3)
                left = [[pg, k] for pg, _, k in ev]
                while left:
                    for e in left: trace.write('%d %s\n' % (e[0], src)); e[1] -= 1
                    left = [e for e in left if e[1] > 0]
        print('faultphase: %s: %d play page-ins (%s), %d functions, %d pages%s' % (run, n, ','.join(sorted(srcs)), len(fn), len(pages),
              '' if marked else ' (play from pinned-core rate lines)'))
        print('  pages (page-ins): ' + ' '.join('%d:%d' % x for x in sorted(pages.items())))
    with open(out, 'w') as o:
        o.write('# gameplay page-ins by faulting function (tests/mem/faultphase.py): count 0 0 size 1 name\n')
        for name, k in sorted(cnt.items(), key=lambda x: (-x[1], x[0])): o.write('%d\t0\t0\t%d\t1\t%s\n' % (k, size[name], name))   # ties by name: the same rows from either log format
    print('faultphase: %d functions, %d bytes -> %s' % (len(cnt), sum(size.values()), out))

if __name__ == '__main__':
    main()
