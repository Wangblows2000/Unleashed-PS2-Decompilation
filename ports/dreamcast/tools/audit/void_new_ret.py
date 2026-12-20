#!/usr/bin/env python3
"""Decomp functions defined `void` whose original returns a freshly allocated object in v0.

MWCC-matched decomp sometimes reproduces a value-returning function as `void f() { p = operator new(n); if (p) {
init *p } }`: on the PS2 v0 still holds p at `jr ra`, and the callers (often virtual: boost::any holder<T>::clone,
vtable slot 2) use it. GCC for SH-4 is free to reuse r0 after the call (func_00176180: `mov.b @(4,r2),r0` -> clone()
returned the held bool, 1, and ~CStateBase deleted "1": FAULT pc func_000FBE70+0x2a, tea 00000001).
Criterion (original instructions only, no false positive possible short of a leak in the original): every `jr ra` of
a void-defined decomp function is reached with v0 = the result of `jal func_000D6BD0` (game operator new), v0 is not
rewritten, the object is written through it, and the pointer itself is stored nowhere -> it can only be the return
value. Those functions must be in src/game/force_bin.txt (translated from the binary: exact v0).

usage: void_new_ret.py   prints `ADDRESS path` per function and `missing from force_bin` lines; exit 1 if any is missing
API:   scan() -> [(address, source path relative to src/)]"""
import os, re, sys, struct, bisect
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
REPO = os.path.dirname(os.path.dirname(PORT)); SRC = os.path.join(REPO, 'src')
ELF = os.path.join(REPO, 'orig', 'SLUS_218.46'); TLO, THI, NEW = 0x000D0000, 0x006FF1E0, 0x000D6BD0
MARK = re.compile(r'/\* SLUS_218\.46 0x([0-9A-F]{8}) \((\d+) bytes\) \*/')
DEFN = re.compile(r'(^|[;}\n])([^;{}\n]*?)\b([A-Za-z_]\w*)\s*\(([^;{]*)\)\s*(?:const\s*)?\{')
STORES = {0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x3F, 0x1F}   # sb sh swl sw sdl sdr swr cache / sd / sq
RT_DEST = {8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x1A, 0x1B, 0x37, 0x1E}


def void_defs():
    """{address: (path, size or None)} of decomp functions defined with return type void (asm fallbacks excluded)."""
    syms = {}
    for l in open(os.path.join(REPO, 'config', 'symbols.txt')):
        m = re.match(r'(\w+) = 0x([0-9A-Fa-f]{8});', l)
        if m: syms[m.group(1)] = int(m.group(2), 16)
    out = {}; known = set(syms.values())   # known: every function start the sources name (extent of unsized functions)
    inv = {}   # exact sizes: analysis/functions/inventory.tsv
    for l in open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv')):
        c = l.split('\t')
        if c[0] == 'SLUS_218.46' and c[2].isdigit(): inv[int(c[1], 16)] = int(c[2])
    for root, dirs, files in os.walk(SRC):
        dirs.sort()
        top = os.path.relpath(root, SRC).split(os.sep)[0]
        for fn in sorted(files):
            if not fn.endswith('.cpp'): continue
            m = re.search(r'_([0-9A-F]{8})\.cpp$', fn)
            if m: known.add(int(m.group(1), 16))
            p = os.path.join(root, fn); raw = open(p, errors='replace').read()
            known.update(int(m.group(1), 16) for m in MARK.finditer(raw))
            known.update(int(x, 16) for x in re.findall(r'\bfunc_([0-9A-F]{8})\b', raw))
            if top in ('asm', 'templates', 'overlays'): continue
            if re.search(r'^(?:extern "C" )?asm ', raw, re.M): continue
            t = re.sub(r'/\*.*?\*/', lambda m: ' ' * len(m.group(0)), raw, flags=re.S)
            t = re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), t)
            marks = [(m.start(), int(m.group(1), 16), int(m.group(2))) for m in MARK.finditer(raw)]
            depth = []; d = 0
            for c in t: depth.append(d); d += (c == '{') - (c == '}')
            for m in DEFN.finditer(t):
                if depth[m.start(3)] != 0: continue
                rt = re.sub(r'\b(?:extern|static|inline|const|volatile|virtual)\b|"\s*C?\s*"', ' ', m.group(2)).strip()
                if rt != 'void': continue
                name = m.group(3)
                a = int(name[5:], 16) if re.fullmatch(r'func_[0-9A-F]{8}', name) else syms.get(name)
                if a is None or not TLO <= a < THI: continue
                size = inv.get(a) or next((s for pos, ma, s in reversed(marks) if ma == a), None)
                out.setdefault(a, (os.path.relpath(p, SRC), size))
    return out, sorted(a for a in known if TLO <= a < THI)


def scan():
    img = open(ELF, 'rb').read()
    W = lambda a: struct.unpack_from('<I', img, 0x200 + a - TLO)[0]
    voids, starts = void_defs(); out = []
    for a, (p, size) in sorted(voids.items()):
        if size is None:
            i = bisect.bisect_right(starts, a); size = min((starts[i] if i < len(starts) else a + 0x400) - a, 0x2000)
        st = None; rets = []   # st: None, or [object written through v0, pointer escaped] since the last operator new
        def step(x):
            nonlocal st
            op = x >> 26; rs = (x >> 21) & 31; rt = (x >> 16) & 31; rd = (x >> 11) & 31
            if st is not None and op in STORES:
                if rs == 2: st[0] = True
                if rt == 2: st[1] = True
            if x and ((op in (0, 0x1C) and rd == 2 and (x & 63) not in (8, 0x18, 0x19, 0x1A, 0x1B)) or (op in RT_DEST and rt == 2)): st = None
            elif st is not None and x and (op in (0, 0x1C) and 2 in (rs, rt)) and rd != 0: st[1] = True   # copied to another register
        pc = a
        while pc < a + size:
            x = W(pc); op = x >> 26
            if op == 3 or (op == 0 and (x & 63) == 9):
                step(W(pc + 4)); st = [False, False] if op == 3 and (x & 0x3FFFFFF) << 2 == NEW else None; pc += 8
            elif x == 0x03E00008: step(W(pc + 4)); rets.append(st and list(st)); pc += 8
            elif op == 2: step(W(pc + 4)); rets.append(None); pc += 8
            else: step(x); pc += 4
        if rets and all(r and r[0] and not r[1] for r in rets): out.append((a, p))
    return out


def main():
    forced = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
    rows = scan(); miss = [r for r in rows if r[0] not in forced]
    for a, p in rows: print(f'{a:08X} {p}')
    for a, p in miss: print(f'missing from force_bin: {a:08X} {p}')
    return 1 if miss else 0


if __name__ == '__main__': sys.exit(main())
