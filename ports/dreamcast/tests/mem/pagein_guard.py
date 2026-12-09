#!/usr/bin/env python3
"""Cold page-in rate guard (COLD=1 builds): runs a pad script with a trace of dc_cold's page-in counter and fails when
the page-ins inside a marked window exceed a rate. The hot set must keep menus that wait for input (SELECT FILE, the
save dialogs) and stage gameplay out of .cold paging: with 16 frames, a flow whose code straddles more pages than
there are frames thrashes (b28 SELECT FILE: ~200 page-ins per 500 fields, one rendered frame per ~30 fields, the OK
press was lost).

usage: pagein_guard.py ELF GDI PAD OUT --window FROM_MARK[+SKIP]..TO_MARK|end [--window ...] [--max PER_1000_FIELDS]
                       [-- extra run_script.py options]
  ELF:  the game ELF of GDI (the address of dc_cold.c's static `pageins` is read with sh-elf-nm)
  PAD:  copied to OUT/guard.pad with "trace <&pageins> pageins" added; run with run_script.py (--ram32 and the
        options after --); FROM_MARK / TO_MARK: text at the start of a `mark` line of the pad ("end" = last field)
  --max: page-ins per 1000 fields allowed in each window (default 20)
Exit 0 when the script passes and every window is within the limit; prints the windows' page-in counts.
Example (SELECT FILE until the game data is saved, after the A press loads the slot list):
  tests/mem/pagein_guard.py build/unleashed.elf build/gdi/disc.gdi tests/vmu/game/b19_save.pad build/guard_save \\
      --window 'start game: left MTitle+300..game data saved' -- --system build/guard_sys --wall 3000"""
import os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.normpath(os.path.join(HERE, '../..'))


def pageins_addr(elf):
    out = subprocess.run(['sh-elf-nm', elf], capture_output=True, text=True, check=True).stdout
    for l in out.splitlines():
        p = l.split()
        if len(p) == 3 and p[2] == '_pageins' and p[1] in 'bBdD': return int(p[0], 16)
    sys.exit('pagein_guard: no _pageins symbol in %s (COLD=0 build?)' % elf)


def main():
    a = sys.argv[1:]
    extra = []
    if '--' in a: i = a.index('--'); extra = a[i + 1:]; a = a[:i]
    wins, mx = [], 20.0
    while '--window' in a: i = a.index('--window'); wins.append(a[i + 1]); del a[i:i + 2]
    if '--max' in a: i = a.index('--max'); mx = float(a[i + 1]); del a[i:i + 2]
    if len(a) != 4 or not wins: sys.exit(__doc__)
    elf, gdi, pad, out = (os.path.abspath(x) for x in a)
    os.makedirs(out, exist_ok=True)
    addr = pageins_addr(elf)
    lines = open(pad).read().split('\n')
    k = next(i for i, l in enumerate(lines) if l.strip() and not l.lstrip().startswith('#'))
    lines.insert(k, 'trace 0x%08x pageins' % addr)
    gp = os.path.join(out, 'guard.pad'); open(gp, 'w').write('\n'.join(lines))
    run = os.path.join(out, 'run')
    r = subprocess.run([sys.executable, os.path.join(PORT, 'tools/input/run_script.py'), gp, gdi, '--out', run] + extra,
                       cwd=PORT, capture_output=True, text=True)
    log = r.stdout + r.stderr
    open(os.path.join(out, 'run.log'), 'w').write(log)
    ok = 'RESULT: PASS' in log
    print(next((l for l in log.splitlines() if l.startswith('RESULT:')), 'RESULT: none'))
    marks = []
    for l in open(os.path.join(run, 'input.log'), errors='replace'):
        m = re.match(r'field (\d+) mark (.*)', l)
        if m: marks.append((int(m.group(1)), m.group(2)))
    tr = []
    for l in open(os.path.join(run, 'memtrace.csv')):
        c = l.rstrip('\n').split(',')
        if len(c) == 3 and c[1] == 'pageins': tr.append((int(c[0]), int(c[2], 0)))
    last = int(open(os.path.join(run, 'harness.txt')).read().split('fields = ')[1].split()[0]) if os.path.exists(os.path.join(run, 'harness.txt')) else (tr[-1][0] if tr else 0)
    def at(f):   # counter value at field f (last change at or before f)
        v = 0
        for ff, x in tr:
            if ff > f: break
            v = x
        return v
    for w in wins:
        fr, _, to = w.partition('..')
        fm, _, skip = fr.partition('+')
        f0 = next((f for f, t in marks if t.startswith(fm)), None)
        f1 = last if to == 'end' else next((f for f, t in marks if t.startswith(to)), None)
        if f0 is None or f1 is None:
            print('window %r: mark not reached' % w); ok = False; continue
        f0 += int(skip or 0)
        n = at(f1) - at(f0); rate = n * 1000.0 / max(f1 - f0, 1)
        good = rate <= mx
        print('window %r: fields %d-%d, %d page-ins = %.1f per 1000 fields (limit %g) %s' % (w, f0, f1, n, rate, mx, 'ok' if good else 'TOO MANY'))
        ok &= good
    print('pagein_guard: %s' % ('PASS' if ok else 'FAIL'))
    sys.exit(0 if ok else 1)


if __name__ == '__main__':
    main()
