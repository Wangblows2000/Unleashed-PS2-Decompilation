#!/usr/bin/env python3
"""Decomp call sites that pass fewer arguments than the callee reads (MIPS register pass-through).

MWCC-matched decomp often calls a function with an empty or short argument list while the MIPS argument registers
still hold the caller's own values: getters called as `func_00164070()` with `this` still in a0, tail-call
trampolines `void f(a, b, c, d) { switch (..) { case 1: g(); } }`, destructors called without the flag in a1.
On the PS2 the callee reads the caller's a0-t3 / f12-f19 unchanged. Compiled by GCC for SH-4 nothing is passed:
r4-r7 / fr4-fr11 hold whatever the register allocator left there (it differs with every code change), args 5+
(SH stack) are garbage.

Callee needs come from the callee's own decomp definition (parameter list, + MW hidden aggregate-return pointer),
propagated through trampolines: a caller that forwards its incoming registers needs as many from ITS callers
(least fixed point). Result is a pure function of the decomp sources (clean and incremental builds agree).
Listed callers are translated from the original binary by gamelink.py (exact register semantics, universal ABI).

usage: passthru_scan.py [--out FILE]   prints a summary; FILE: `CALLER path callee passed N declared N effective N`
API:   flagged() -> set of caller addresses (int)
"""
import os, re, sys, pickle, bisect

HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(HERE); REPO = os.path.dirname(os.path.dirname(PORT))
SRC = os.path.join(REPO, 'src'); OUT = os.path.join(PORT, 'build', 'game')
CACHE = os.path.join(OUT, 'passthru.cache')
FN = re.compile(r'\b(func_[0-9A-F]{8})\s*\(')
MARK = re.compile(r'/\* SLUS_218\.46 0x([0-9A-F]{8})')
DEFN = re.compile(r'(^|[;}\n])([^;{}\n]*?)(func_[0-9A-F]{8})\s*\(([^;{]*)\)\s*(?:const\s*)?\{')
DECL = re.compile(r'(^|[;}\n])([^;{}\n(]*?)\b(func_[0-9A-F]{8})\s*\([^;{]*\)\s*;')
FLT = re.compile(r'\b(?:float|double|f32|f64)\b')
SCALAR = re.compile(r'(?:\b(?:void|int|unsigned|signed|long|short|char|bool|float|double|[su](?:8|16|32|64)|f32|f64|'
                    r'size_t|uintptr_t|BOOL)\s*$)|[*&]\s*$')
VERSION = 4   # bump when the analysis changes (invalidates the per-file cache)


def strip(t):   # comments and string contents -> spaces (positions preserved)
    t = re.sub(r'/\*.*?\*/', lambda m: ' ' * len(m.group(0)), t, flags=re.S)
    t = re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), t)
    return re.sub(r'"(?:\\.|[^"\\])*"', lambda m: '"' + ' ' * (len(m.group(0)) - 2) + '"', t)


def struct_ret(rtype):   # MW aggregate return: hidden result pointer passed as the first argument (mwret plugin)
    rtype = re.sub(r'\b(?:extern|static|inline|const|volatile|virtual)\b|"\s*"', ' ', rtype).strip()
    return bool(rtype) and not SCALAR.search(rtype)


def params_of(plist):   # (n_int, n_float) of a parameter list (GCC SH-4: floats in FR4-11, ints in R4-7 + stack)
    plist = re.sub(r',?\s*\.\.\.\s*$', '', plist.strip())   # varargs: the fixed part only
    if plist in ('', 'void'): return 0, 0
    d = 0; parts = ['']
    for c in plist:
        if c in '(<[': d += 1
        elif c in ')>]': d -= 1
        if c == ',' and d == 0: parts.append('')
        else: parts[-1] += c
    nf = sum(1 for x in parts if FLT.search(x) and '*' not in x and '&' not in x and '(' not in x)
    return len(parts) - nf, nf


def args_of(t, i):   # t[i] == '(' -> number of top-level arguments
    d = 0; n = 0; nonempty = False; j = i
    while j < len(t):
        c = t[j]
        if c in '([{': d += 1
        elif c in ')]}':
            d -= 1
            if d == 0: return n + 1 if nonempty else 0
        elif c == ',' and d == 1: n += 1
        elif not c.isspace() and d >= 1: nonempty = True
        j += 1
    return None


def analyse(raw, faddr=None):
    """-> (definitions {func: (n_int, n_float)}, call sites [(owner address or None, callee, args passed)])"""
    t = strip(raw)
    depth = []; d = 0
    for c in t:
        depth.append(d); d += (c == '{') - (c == '}')
    mpos, maddr = [], []
    for m in MARK.finditer(raw): mpos.append(m.start()); maddr.append(int(m.group(1), 16))
    defs = {}; dpos, daddr = [], []
    for m in DEFN.finditer(t):
        if depth[m.start(3)] != 0: continue   # `if (f(x)) {` inside a body is a call
        ni, nf = params_of(m.group(4))
        defs.setdefault(m.group(3), (ni + struct_ret(m.group(2)), nf))
        dpos.append(m.start(3)); daddr.append(int(m.group(3)[5:], 16))
    sret = {m.group(3) for m in DECL.finditer(t) if depth[m.start(3)] == 0 and struct_ret(m.group(2))}
    sites = []
    for m in FN.finditer(t):
        if depth[m.start()] == 0: continue
        n = args_of(t, m.end() - 1)
        if n is None: continue
        if re.search(r'(?:\.|->)\s*$', t[max(0, m.start() - 4):m.start()]): n += 1   # member call: implicit this
        if m.group(1) in sret: n += 1
        k = bisect.bisect_left(mpos, m.start()) - 1   # owner: the enclosing SLUS address marker, else definition
        if k >= 0: own = maddr[k]
        elif faddr is not None: own = faddr   # single-function file named ..._XXXXXXXX.cpp
        else:
            k = bisect.bisect_left(dpos, m.start()) - 1
            own = daddr[k] if k >= 0 else None
        sites.append((own, m.group(1), n))
    return defs, sites


def faddr_of(p):
    m = re.search(r'_([0-9A-F]{8})\.(?:cpp|c)$', p)
    return int(m.group(1), 16) if m else None


def sources():
    for root, dirs, files in os.walk(SRC):
        dirs.sort()
        if os.path.relpath(root, SRC).split(os.sep)[0] == 'asm': continue
        for f in sorted(files):
            if f.endswith(('.c', '.cpp')): yield os.path.join(root, f)


def scan():
    try: cache = pickle.load(open(CACHE, 'rb'))
    except Exception: cache = {}
    if cache.get('__version__') != VERSION: cache = {'__version__': VERSION}
    defn = {}; sites = []; dirty = False; files = 0
    for p in sources():
        st = os.stat(p); k = (st.st_mtime_ns, st.st_size)
        e = cache.get(p)
        if not e or e[0] != k:
            raw = open(p, errors='replace').read()
            e = (k, ({}, []) if re.search(r'^extern "C" asm ', raw, re.M) else analyse(raw, faddr_of(p))); cache[p] = e; dirty = True
        files += 1
        for f, v in e[1][0].items(): defn.setdefault(f, v)
        sites += [(o, os.path.relpath(p, SRC), c, n) for o, c, n in e[1][1]]
    if dirty:
        os.makedirs(OUT, exist_ok=True)
        pickle.dump(cache, open(CACHE + '.tmp', 'wb'), protocol=pickle.HIGHEST_PROTOCOL); os.replace(CACHE + '.tmp', CACHE)
    sites = [s for s in sites if s[2] in defn]
    eff = {f: ni + nf for f, (ni, nf) in defn.items()}
    changed = True
    while changed:   # trampolines forward their own incoming registers: their callers must supply as many
        changed = False
        for owner, rel, callee, n in sites:
            if owner is None or n >= eff[callee]: continue
            f = f'func_{owner:08X}'
            if eff.get(f, 0) < eff[callee]: eff[f] = eff[callee]; changed = True
    rows = [(o, rel, c, n, sum(defn[c]), eff[c]) for o, rel, c, n in sites if n < eff[c]]
    return files, rows


def flagged():
    return {r[0] for r in scan()[1] if r[0] is not None}


def main(out=None):
    files, rows = scan()
    callers = {r[0] for r in rows if r[0] is not None}
    print(f'passthru_scan: {files} decomp files, {len(rows)} short call sites in {len(callers)} caller functions'
          f' ({sum(1 for r in rows if r[0] is None)} without an owner address)')
    if out:
        with open(out + '.tmp', 'w') as f:
            for r in sorted(rows, key=lambda r: (r[0] or 0, r[1], r[2])):
                f.write(f'{(r[0] or 0):08X} {r[1]} {r[2]} passed {r[3]} declared {r[4]} effective {r[5]}\n')
        os.replace(out + '.tmp', out)


if __name__ == '__main__':
    main(sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else None)
