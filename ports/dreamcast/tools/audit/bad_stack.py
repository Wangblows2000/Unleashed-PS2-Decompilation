#!/usr/bin/env python3
"""Resolve the last `HEAP_ALLOC BAD stack:` / `GAME: abort stack:` / `GAME: exit stack:` serial line (dc_heapcfg.c; up to 24 code-address words, innermost first)
to PS2 functions, and classify each one for the bad-size hunt (docs/ABI_AUDIT.md section 21).

Per word: SH-4 symbol + offset, PS2 address, unit (native decomp / asm / bin2asm), argmask_eff vs exact original
reads (narrowed rows), whether it calls operator new 0xD6BE0 / Heap_Alloc 0xD6550 directly in the original, and
fwd_scan rows (build-abi/fwd/fwd_scan.txt) of that function.
usage: ~/src/venv/bin/python tools/audit/bad_stack.py SERIAL.txt [ELF]   (ELF default build/unleashed.elf)"""
import os, re, sys, struct, bisect, subprocess
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); os.chdir(PORT)
REPO = os.path.dirname(os.path.dirname(PORT))
serial, elf = sys.argv[1], (sys.argv[2] if len(sys.argv) > 2 else 'build/unleashed.elf')
words = []
for l in open(serial, errors='replace'):
    m = re.search(r'(HEAP_ALLOC BAD stack|GAME: abort stack|GAME: exit stack):', l)
    if m: words = [int(x, 16) for x in re.findall(r'\b(?:0x)?([0-9a-fA-F]{8})\b', l[m.end():])]
if not words: sys.exit('no HEAP_ALLOC BAD / GAME: abort / GAME: exit stack line in ' + serial)
nm = subprocess.run(['sh-elf-nm', '-n', elf], capture_output=True, text=True).stdout
syms = sorted((int(p[0], 16), p[2]) for p in (l.split() for l in nm.splitlines()) if len(p) == 3 and p[1] in 'tTwW')
sa = [s[0] for s in syms]
def table(p):
    d = {}
    if os.path.exists(p):
        for l in open(p):
            q = l.split()
            if len(q) >= 3 and q[0].startswith('func_'): d[q[0]] = (int(q[1]), int(q[2]))
    return d
eff, exact = table('build/game/argmask_eff.txt'), table('build-abi/argmask_exact.txt')
units = {}
for l in open('build/game/units.list'):
    q = l.rstrip('\n').split('\t')
    if len(q) >= 3 and q[2] != '-': units.setdefault(q[2].upper().zfill(8), q[0].split('/src/')[-1].split('/build/game/')[-1])
fwd = {}
if os.path.exists('build-abi/fwd/fwd_scan.txt'):
    for l in open('build-abi/fwd/fwd_scan.txt'):
        if not l.startswith('#'): fwd.setdefault(l.split()[0], []).append(' '.join(l.split()[3:]))
B = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
def calls(a, n=0x2000):   # direct jal / j targets of the original function at a (up to the next jr ra + slot)
    out = set()
    for pc in range(a, a + n, 4):
        x = struct.unpack_from('<I', B, 0x200 + pc - 0xD0000)[0]
        if x >> 26 in (2, 3): out.add((x & 0x3FFFFFF) << 2)
        if x == 0x03E00008: break
    return out
for i, v in enumerate(words):
    k = bisect.bisect_right(sa, v) - 1
    if k < 0: print(f'{i:2} {v:08X} ?'); continue
    a, s = syms[k]; m = re.search(r'func_([0-9A-F]{8})', s)
    line = f'{i:2} {v:08X} {s}+0x{v - a:X}'
    if m:
        f = 'func_' + m.group(1); u = units.get(m.group(1), '?')
        c = calls(int(m.group(1), 16)); new = [n for t, n in ((0xD6BE0, 'new'), (0xD6550, 'Heap_Alloc'), (0x13EAD0, 'new[]'), (0x13EAE0, 'realloc')) if t in c]
        line += (f'  {u}  eff={eff.get(f)} exact={exact.get(f)}' + (' NARROWED' if eff.get(f) and exact.get(f) and eff[f] < exact[f] else '')
                 + (f'  calls {",".join(new)}' if new else '') + ''.join(f'\n      fwd: {r}' for r in fwd.get(f, [])))
    print(line)
