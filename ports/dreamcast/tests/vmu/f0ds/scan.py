#!/usr/bin/env python3
"""Call sites whose float result (f0) is read in the delay slot of the next branch / call, e.g.
    jalr t9 ; nop ; jal func_001EC4E0 ; mov.s $f12, $f0      (MAutoSave func_004FAB60: dt -> card message timer)
tools/mips2c.py's f0_read_after() stopped at the next branch without looking at its delay slot, so these calls were
emitted with a u32 return and f0 kept a stale value. Lists every such site of the asm the game build translates
(decomp asm fallbacks + bin2asm output) and checks a given mips2c.py: with the fix, f0_read_after() is True for all.
usage: scan.py MIPS2C.py [--list] [SRC_DIR ...]   (default dirs: ../../src, build/game/bin2asm)  exit 1 if a site
is still mis-typed by MIPS2C.py"""
import glob, importlib.util, os, re, sys
here = os.path.dirname(os.path.abspath(__file__)); port = os.path.normpath(os.path.join(here, '..', '..', '..'))
args = [a for a in sys.argv[1:] if not a.startswith('--')]
spec = importlib.util.spec_from_file_location('m2c', args[0]); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
dirs = args[1:] or [os.path.join(port, '..', '..', 'src'), os.path.join(port, 'build', 'game', 'bin2asm')]
def ds_reads_f0(body, j):
    d = j + 1
    while d < len(body) and body[d][0] == 'label': d += 1
    return d < len(body) and body[d][0] == 'ins' and body[d][1] not in m.BRANCH and m.F is not None and \
        any(x == 'f0' for x in reads(body[d][1], body[d][2]))
def reads(mn, ops):
    fo = [o for o in ops if re.fullmatch(r'\$?f\d+', o)]
    w = mn not in ('swc1', 'mfc1') and not mn.startswith('c.') and not mn.endswith('a.s')
    r = fo[1:] if w else fo
    if mn in ('madda.s', 'mula.s', 'adda.s', 'msuba.s', 'suba.s'): r = fo
    return [m.F(x) for x in r]
def writes_f0(mn, ops):
    fo = [o for o in ops if re.fullmatch(r'\$?f\d+', o)]
    return bool(fo) and mn not in ('swc1', 'mfc1') and not mn.startswith('c.') and not mn.endswith('a.s') and m.F(fo[0]) == 'f0'
sites, bad, nfiles = [], 0, 0
for d in dirs:
    for f in sorted(glob.glob(os.path.join(d, '**', '*.cpp'), recursive=True)):
        t = open(f, errors='replace').read()
        if 'asm void' not in t and 'asm u32' not in t and 'asm int' not in t and 'asm f32' not in t: continue
        try: funcs = m.parse(t)
        except Exception: continue
        nfiles += 1
        for name, body in funcs:
            for i, b in enumerate(body):
                if b[0] != 'ins' or b[1] not in ('jal', 'jalr'): continue
                k = i + 1
                while k < len(body) and body[k][0] == 'label': k += 1
                for j in range(k + 1, min(len(body), k + 40)):   # straight line to the next branch, f0 untouched
                    kind, mn, ops = body[j]
                    if kind == 'label': continue
                    if kind != 'ins': break
                    if mn in m.BRANCH:
                        if ds_reads_f0(body, j):
                            ok = m.f0_read_after(body, i)
                            sites.append((os.path.relpath(f, port), name, i, b[1], b[2][-1] if b[2] else '', body[j][1], ok))
                            bad += not ok
                        break
                    if 'f0' in reads(mn, ops) or writes_f0(mn, ops): break
print('%d asm files, %d call sites with the f0 result read in a later delay slot; %d mis-typed by %s' % (nfiles, len(sites), bad, args[0]))
if '--list' in sys.argv:
    for s in sites: print('  %s %s body[%d] %s %s -> delay slot of %s: %s' % (s[0], s[1], s[2], s[3], s[4], s[5], 'f32' if s[6] else 'u32 (stale f0)'))
sys.exit(1 if bad else 0)
