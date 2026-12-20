#!/usr/bin/env python3
"""Linkage gate (docs/PERF_RESCUE.md): gamelink unresolved symbols / trap stubs + `GAME: MISSING` lines of a serial log.
usage: trapgate.py TAG [--build DIR | --log DECK_BUILD_LOG] [--serial SERIAL_LOG] [--out build-gate]
  --build DIR  port root (or its build/ dir); reads build/game/report.txt (`missing`, `fail` rows) and stubs.c (trap("X") stubs)
  --log FILE   a Deck/laptop build log: `missing X` / `fail X` rows and gamelink's `missing N` summary
  --serial F   serial log: counts `GAME: MISSING <sym>` lines (distinct symbols listed too)
A `missing` row is a symbol the game objects leave undefined. gamelink emits a trap stub only for the game's own
(docs/COMPLETENESS.md section 1): C++ members (_Z...) and plain identifiers that are not platform / libc names. The
rest (dc_*, ps2_*, mips_*, libc, libgcc __*) is defined by the platform objects in the final link and is reported as
`provided`, not as a trap. With stubs.c (--build) the trap list is exactly the stubs emitted; from a log alone the
same rule gamelink applies is used (its LIBC set is read from tools/gamelink.py next to this file).
`fail` rows: a unit that did not compile; `[-> bin2asm fallback]` means it was then translated from the original
binary (complete). compile_fail_untranslated counts the rows without a fallback (no code for that address).
Writes <out>/<TAG>.txt (counts, then sorted `trap X` / `provided X` / `fail X` / `untranslated X` / `serial X` lines),
diffs it against the previous file in <out> (newest by mtime, other tag; an old-format file's `trap` rows of provided
symbols are read as `provided`), prints the diff. Exit 1 if trap_stubs, compile_fail, compile_fail_untranslated or
serial_missing_lines increased or a trap / fail / untranslated / serial row appeared; a changed `provided` row is
printed but never fails the gate. 0 otherwise."""
import argparse, ast, os, re, sys
ap = argparse.ArgumentParser()
ap.add_argument('tag'); ap.add_argument('--build'); ap.add_argument('--log'); ap.add_argument('--serial'); ap.add_argument('--out', default='build-gate')
a = ap.parse_args()

def libc_names():
    """gamelink.py's LIBC set (platform / libc names it never stubs); empty if it cannot be read"""
    try:
        m = re.search(r'^LIBC = (\{.*?\})\s*$', open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'gamelink.py')).read(), re.M | re.S)
        return set(ast.literal_eval(m.group(1)))
    except Exception: return set()
LIBC = libc_names()
def stubbed(m):
    """gamelink's stubs.c rule for a missing symbol (a leading-underscore name known to the decomp is not seen here:
    --build reads the emitted stubs instead)"""
    if m.startswith('_Z'): return True
    return bool(re.match(r'^[A-Za-z_]\w*$', m)) and not m.startswith('_') and m not in LIBC and not m.startswith('dc_')

missing, stubs, fail, hard, ser = set(), None, set(), set(), []
def rows(lines):
    for l in lines:
        m = re.match(r'^missing (\S+)$', l.strip())
        if m: missing.add(m.group(1)); continue
        m = re.match(r'^fail (\S+)', l.strip())
        if m:
            fail.add(m.group(1))
            if '[-> bin2asm fallback]' not in l and 'linked as is' not in l: hard.add(m.group(1))
if a.build:
    b = a.build
    g = os.path.join(b, 'build', 'game') if os.path.isdir(os.path.join(b, 'build', 'game')) else os.path.join(b, 'game') if os.path.isdir(os.path.join(b, 'game')) else b
    rp = os.path.join(g, 'report.txt')
    if os.path.exists(rp): rows(open(rp, errors='replace'))
    sp = os.path.join(g, 'stubs.c')
    if os.path.exists(sp): stubs = set(re.findall(r'\{ trap\("([^"]+)"\); \}', open(sp, errors='replace').read()))
if a.log: rows(open(a.log, errors='replace'))
if a.serial:
    for l in open(a.serial, errors='replace'):
        m = re.search(r'GAME: MISSING (\S+)', l)
        if m: ser.append(m.group(1))
if not (a.build or a.log): sys.exit('trapgate: need --build or --log')
trap = set(stubs) if stubs is not None else {m for m in missing if stubbed(m)}
provided = missing - trap
KEYS = ('trap_stubs', 'platform_provided', 'compile_fail', 'compile_fail_untranslated', 'serial_missing_lines')
GATED = ('trap_stubs', 'compile_fail', 'compile_fail_untranslated', 'serial_missing_lines')
cnt = dict(zip(KEYS, (len(trap), len(provided), len(fail), len(hard), len(ser))))
head = ['%s %d' % (k, cnt[k]) for k in KEYS]
body = ['trap ' + s for s in sorted(trap)] + ['provided ' + s for s in sorted(provided)] + ['fail ' + s for s in sorted(fail)] \
     + ['untranslated ' + s for s in sorted(hard)] + ['serial ' + s for s in sorted(set(ser))]
os.makedirs(a.out, exist_ok=True)
prev = sorted((os.path.join(a.out, f) for f in os.listdir(a.out) if f.endswith('.txt') and f != a.tag + '.txt'), key=os.path.getmtime)
open(os.path.join(a.out, a.tag + '.txt'), 'w').write('\n'.join(head + body) + '\n')
print('\n'.join(head))
if not prev: print('no previous gate file'); sys.exit(0)
p = prev[-1]; old = [l for l in open(p).read().split('\n') if l]
oc = {l.split()[0]: int(l.split()[1]) for l in old if len(l.split()) == 2 and l.split()[0] in KEYS and l.split()[1].isdigit()}
orow = set()
for l in old:
    w = l.split()
    if len(w) == 2 and w[0] in KEYS and w[1].isdigit(): continue
    if 'platform_provided' not in oc and w[0] == 'trap' and len(w) == 2 and not stubbed(w[1]): l = 'provided ' + w[1]   # old format
    orow.add(l)
if 'platform_provided' not in oc and 'trap_stubs' in oc: oc['trap_stubs'] = sum(1 for l in orow if l.startswith('trap '))
bad = False
for k in GATED:
    if k in oc and cnt[k] > oc[k]: bad = True
untr_known = 'compile_fail_untranslated' in oc
for l in sorted(set(body) - orow):
    soft = l.startswith('provided ') or (l.startswith('untranslated ') and not untr_known)   # first file with that row kind
    print(('~ ' if soft else '+ ') + l); bad |= not soft
for l in sorted(orow - set(body)): print('- ' + l)
print('vs %s: %s' % (os.path.basename(p), 'INCREASE' if bad else 'ok'))
sys.exit(1 if bad else 0)
