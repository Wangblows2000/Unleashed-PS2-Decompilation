#!/usr/bin/env python3
"""Look for what a console traps and Flycast lets pass: loads and stores off their boundary (2, 4, 8 bytes; an address error on
the SH-4) and functions that return with FPSCR.PR, SZ or FR set. Runs pads on the core that reports them, one line per place.

usage (from ports/dreamcast, after env.sh): traps.py ELF|NM[.gz] DISC.gdi PAD... [-- run_script options]
       traps.py ELF|NM[.gz] --read OUT...      only read the stderr.txt of runs made with this core (also while they run)
Output: $OUT (default /dev/shm/traps)/<pad name>/; pads run one after the other. A line: kind, at least how often, place, what, pad,
place of the return address (the caller in a leaf function only). Exit status: 0 nothing found and every run passed, 1 found, 2 a run failed.
Core: ~/Downloads/saturncast-linux-x64/flycast-traps (FLYCAST_DIR for another) = flycast-keep2 + tools/flycast/0009-console-traps.patch;
same emulated time and output. Checked only while the MMU is on (the game: from dc_mmucheck at boot)."""
import bisect, gzip, os, re, subprocess, sys

def symbols(f):
    if f.endswith('.gz'): t = gzip.open(f, 'rt').read()
    elif open(f, 'rb').read(4) == b'\x7fELF': t = subprocess.run(['sh-elf-nm', f], stdout=subprocess.PIPE, text=True, check=True).stdout
    else: t = open(f).read()
    return sorted({(int(p[0], 16), p[-1]) for p in map(str.split, t.splitlines()) if len(p) > 2 and p[-2] in 'tTwW'})

# libgcc's integer division: no FPU instruction in it, and GCC calls it in whatever mode the caller is in (aica_ast_go: doubles)
HARMLESS = {'FPMODE': ('___udivsi3_i4i', '___sdivsi3_i4i')}
LINE = re.compile(r'(MISALIGN|FPMODE) pc (\w+) (?:addr (\w+) size (\d+) (load|store)|fpscr (\w+)) pr (\w+) n (\d+)')

def main(argv):
    if len(argv) < 3: print(__doc__); return 2
    sym = symbols(argv[0]); at = [a for a, _ in sym]
    if not sym: print('traps: no function symbols in', argv[0]); return 2
    def name(a):
        i = bisect.bisect_right(at, a) - 1
        return '%s+0x%x' % (sym[i][1], a - sym[i][0]) if i >= 0 and a - sym[i][0] < 0x10000 else '0x%08x' % a
    failed = []
    if argv[1] == '--read': outs = argv[2:]
    else:
        opts = argv[argv.index('--') + 1:] if '--' in argv else []; pads = argv[2:argv.index('--')] if '--' in argv else argv[2:]
        env = dict(os.environ); env.setdefault('FLYCAST_DIR', os.path.expanduser('~/Downloads/saturncast-linux-x64/flycast-traps'))
        if b'MISALIGN pc' not in open(os.path.join(env['FLYCAST_DIR'], 'flycast_libretro.so'), 'rb').read(): print('traps: the core in %s does not report' % env['FLYCAST_DIR']); return 2
        outs = []
        for p in pads:
            o = os.path.join(os.environ.get('OUT', '/dev/shm/traps'), os.path.splitext(os.path.basename(p))[0]); os.makedirs(os.path.dirname(o), exist_ok=True)
            rc = subprocess.run([sys.executable, 'tools/input/run_script.py', p, argv[1], '--out', o] + opts, env=env).returncode; outs.append(o)
            if rc: failed.append('%s (%d)' % (p, rc))
    found = {}
    for o in outs:
        f = os.path.join(o, 'stderr.txt')
        if not os.path.exists(f): failed.append(f + ' is missing'); continue
        for m in LINE.finditer(open(f, errors='replace').read()):
            kind, pc, addr, size, way, mode, pr, n = m.groups()
            if name(int(pc, 16)).split('+')[0] in HARMLESS.get(kind, ()): continue
            v = found.setdefault((kind, int(pc, 16)), [0, '', 0, []])
            v[0] = max(v[0], int(n)); v[1] = v[1] or ('%s-byte %s at %s' % (size, way, addr) if addr else 'fpscr ' + mode); v[2] = v[2] or int(pr, 16)
            b = os.path.basename(os.path.normpath(o)); b in v[3] or v[3].append(b)
    for (kind, pc), (n, what, pr, where) in sorted(found.items(), key=lambda x: -x[1][0]):
        print('%s >=%d %s: %s; %s; return address in %s' % (kind, n, name(pc), what, ' '.join(where), name(pr)))
    print('traps: %d places in %d runs%s' % (len(found), len(outs), '; FAILED: ' + ', '.join(failed) if failed else '')); return 1 if found else 2 if failed else 0

sys.exit(main(sys.argv[1:]))
