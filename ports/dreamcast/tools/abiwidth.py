#!/usr/bin/env python3
"""64-bit integer argument width across the translated / native boundary (ABI audit 2026-12-20 F1-u64-mask-1FF660).

The MW EE ABI passes a 64-bit integer (s64 / u64 / long long) in ONE register, GCC SH-4 in TWO consecutive slots
(tools/mips2c.py gcc_slots). Three kinds of caller reach a natively compiled decomp definition (GCC):
  - translated code (mips2c / bin2asm) passes what the argmask row says: a register in its wide column (5) as two
    slots, any other as one. A native definition whose 64-bit parameters differ from the wide column reads every later
    argument from the wrong slot (func_001FF660(u64 *p, u64 m): row `2 0 0 -`, so m = r5 | r6 << 32 with r6 left over).
    eff_row() makes the row's wide set the definition's (the native code is what runs);
  - decomp C/C++ passes what ITS declaration says: decl_def_mismatches() lists every linked declaration whose int
    argument widths differ from the linked definition's (w2_tail_call_arg_zero `func_001FF660(void*, s32)` vs the
    u64 definition): gamelink fails the link on any;
  - sdk aliases / platform code: not decomp, not checked here.
Positions are MW argument registers a0..t3 (ints, `long` = 32-bit after tools/gamelink.py long64, an aggregate return
takes a0); floats use f12.. and are skipped. A parameter or return type that is not a known scalar ends the comparison
(unknown), so only provable mismatches are reported.
usage (audit of a linked tree): abiwidth.py UNITS_LIST   -> one line per mismatching declaration, exit 1 if any."""
import os, re, sys

ARGI = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
INT = {'s8', 'u8', 's16', 'u16', 's32', 'u32', 'int', 'char', 'short', 'long', 'bool', 'size_t', 'uint', 'u_int', 'unsigned',
       'signed', 'uintptr_t', 'intptr_t', 'uint32_t', 'int32_t', 'uint16_t', 'int16_t', 'uint8_t', 'int8_t', 'BOOL', 'wchar_t',
       'u_char', 'uchar', 'ushort', 'ulong', 'ptrdiff_t', 'ssize_t'}
FLT = {'float', 'f32'}
WIDE = re.compile(r'\b(?:s64|u64|int64_t|uint64_t|__int64)\b|\blong\s+long\b')
DROP = {'const', 'volatile', 'register', 'static', 'inline', '__inline', '__inline__', 'extern', '"C"', 'struct', 'class',
        'union', 'enum', 'typename'}
STRIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', re.S)
MARK = re.compile(r'^/\* SLUS_218\.46 0x([0-9A-F]{8})', re.M)
KW = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'catch', 'defined', 'alignof', 'decltype', 'operator'}

def cls(decl, isret=False):
    """MW EE register class of one declarator: 'i' (one GPR), 'L' (64-bit int: one EE GPR, two SH-4 slots),
    'f' (float register), 'v' (void return), 'A' (aggregate return: hidden pointer in a0), None (unknown)."""
    decl = re.sub(r'__attribute__\s*\(\(.*?\)\)', '', decl).strip()
    decl = re.sub(r'=.*$', '', decl)                           # default argument
    if '...' in decl or 'double' in decl.split() or re.search(r'\bf64\b', decl): return None
    if '(' in decl: return 'i' if '*' in decl else None         # function pointer declarator
    if '*' in decl or '&' in decl or '[' in decl: return 'i'
    if WIDE.search(decl): return 'L'
    toks = [t for t in re.findall(r'[\w"]+', decl) if t not in DROP]
    if not toks: return None
    if isret and toks == ['void']: return 'v'
    if toks[0] in INT or 'enum' in decl.split(): return 'i'
    if toks[0] in FLT: return 'f'
    if isret: return 'A' if toks[0][:1].isupper() or toks[0].startswith(('CC_', 'C_')) else None
    return None

def split_params(p):
    p = p.strip()
    if p in ('', 'void'): return []
    d = 0; out = ['']
    for c in p:
        d += c in '(<[' ; d -= c in ')>]'
        if c == ',' and d == 0: out.append('')
        else: out[-1] += c
    return [x.strip() for x in out]

def regs(ret, params):
    """[(MW int register, 'i'|'L')] in argument order, or None when a class is unknown"""
    rc = cls(ret, True)
    if rc is None: return None
    out = [('a0', 'i')] if rc == 'A' else []
    for p in split_params(params):
        c = cls(p)
        if c is None: return None
        if c == 'f': continue
        if len(out) >= 8: break
        out.append((ARGI[len(out)], c))
    return out

_FILES = {}
def _file(path):
    """(text, marker offsets) per source file, read once (family files hold thousands of instances)"""
    if path not in _FILES:
        try: t = open(path, errors='replace').read()
        except OSError: t = ''
        _FILES[path] = (t, [m.start() for m in MARK.finditer(t)] if '#if FAMILY_INSTANCE' in t else [])
    return _FILES[path]
def unit_text(path, inst):
    """comment/string-stripped text one unit compiles: a family instance = shared prefix + its own block"""
    t, ms = _file(path)
    if inst is not None and ms and inst < len(ms):
        t = t[:ms[0]] + t[ms[inst]:ms[inst + 1] if inst + 1 < len(ms) else len(t)]
    return STRIP.sub(' ', t)

NAME = re.compile(r'(?<![\w:~.>])([A-Za-z_]\w*)\s*\(')
def sigs(text, only=None):
    """(name, return text, params text, 'decl'|'def') of free functions (methods `C::f` excluded) declared / defined;
    only: restrict to these names"""
    for m in NAME.finditer(text):
        name = m.group(1)
        if name in KW or (only is not None and name not in only): continue
        i = m.end() - 1; d = 0; j = i
        while j < len(text):
            d += text[j] == '('; d -= text[j] == ')'
            if d == 0: break
            j += 1
        mm = re.match(r'\s*(?:const\s*)?([;{])', text[j + 1:j + 40])
        if not mm: continue
        b = m.start()
        while b > 0 and text[b - 1] not in ';{}\n': b -= 1
        ret = text[b:m.start()].strip()
        if not ret or ret.startswith('#') or re.search(r'[=,(]|\breturn\b|\belse\b', ret): continue   # calls, macros
        ret = re.sub(r'^.*\bextern\s+"C"\s*\{?', '', ret).strip()
        yield name, ret, text[i + 1:j], 'def' if mm.group(1) == '{' else 'decl'

def has_wide(text): return bool(WIDE.search(text))

def eff_row(fields, r):
    """argmask row fields + the native definition's regs -> new wide column text, or None when it already agrees"""
    if r is None: return None
    ni = int(fields[1])
    want = [g for g, c in r if c == 'L' and ARGI.index(g) < ni]
    have = [] if fields[4] == '-' else [g for g in fields[4].split(',') if g in ARGI]
    other = [] if fields[4] == '-' else [g for g in fields[4].split(',') if g not in ARGI]   # float wide marks: untouched
    if sorted(want) == sorted(have): return None
    return ','.join(sorted(want + other, key=lambda g: (ARGI + [g]).index(g))) or '-'

def mismatch(dr, fr):
    """first int-argument position where a declaration's and a definition's classes differ, else None"""
    if dr is None or fr is None: return None
    for (g, a), (_, b) in zip(dr, fr):
        if a != b: return g, a, b
    return None

def wrap_mismatches(rows, wraps, files):
    """rows: argmask_eff lines (split); wraps: {func_XXXXXXXX: names the link wraps it by}; files: C sources of the port.
    -> [(function, row, what its __wrap_ definition says)]: a 64-bit argument / result of the function that the native
    does not declare 64-bit, or the other way round (hw-prep4 580700ba9: a register's upper word lost)"""
    defs = {}
    for f in files:
        t = STRIP.sub(' ', open(f, errors='replace').read())
        if '__wrap_' in t:
            for n, ret, ps, k in sigs(t):
                if k == 'def' and n.startswith('__wrap_'): defs[n[7:]] = (ret, ps)
    out = []
    for p in rows:
        for n in wraps.get(p[0], ()) if len(p) >= 5 else ():
            d = defs.get(n); r = regs(*d) if d else None
            w64 = len(p) >= 6 and p[5] == 'w'
            if d is None or r is None:
                if p[4] != '-' or w64: out.append((n, ' '.join(p), 'no readable prototype'))
            elif eff_row(p, r) is not None or w64 != (cls(d[0], True) == 'L'): out.append((n, ' '.join(p), f'{d[0]} ({" ".join(d[1].split())})'))
    return out

def decl_def_mismatches(units, natives):
    """units: [(path, inst)] linked decomp C/C++ units; natives: {name: (path, inst)} = the unit linked for name.
    -> [(decl unit, name, reg, decl class, def class)] for names whose declaration or definition has a 64-bit int arg"""
    texts = {}
    def tx(u):
        if u not in texts: texts[u] = unit_text(*u)
        return texts[u]
    lsig = {}   # pass 1: units naming a 64-bit type -> their declarations / definitions with a 64-bit int argument
    for u in units:
        t = tx(u)
        if not has_wide(t): texts[u] = None; continue
        for n, ret, ps, k in sigs(t, natives):
            if has_wide(ret + ' ' + ps): lsig.setdefault(n, []).append((u, k, ret, ps))
    defs = {}
    for n in lsig:   # the linked definition of every such name
        u = natives[n]; t = tx(u) if texts.get(u) is not None else unit_text(*u)
        for n2, ret, ps, k in sigs(t, {n}):
            if k == 'def': defs[n] = regs(ret, ps); break
    ldef = {n for n, r in defs.items() if r and any(c == 'L' for _, c in r)}
    rx = re.compile(r'\b(?:' + '|'.join(map(re.escape, sorted(ldef))) + r')\s*\(') if ldef else None
    out = []
    for u in units:   # pass 2: every declaration of those names (also in units without 64-bit types)
        t = texts.get(u, '')
        if t is None: t = unit_text(*u)
        if not (has_wide(t) or (rx and rx.search(t))): continue
        for n, ret, ps, k in sigs(t, set(defs)):
            if k != 'decl' or u == natives.get(n): continue
            dr = regs(ret, ps); fr = defs[n]
            if not (dr and fr) or not (any(c == 'L' for _, c in dr) or any(c == 'L' for _, c in fr)): continue
            mm = mismatch(dr, fr)
            if mm: out.append((u, n) + mm)
    return out

if __name__ == '__main__':
    rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[1])]
    SRC = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'src'))
    units = []; asm = {}
    for p, i, a in (r for r in rows if len(r) == 3):
        if '/src/' not in p or '/build/' in p or '/asm/' in p: continue
        q = (os.path.join(SRC, '..', 'ports', 'dreamcast', p.split('/ports/dreamcast/', 1)[1]) if '/ports/dreamcast/' in p
             else os.path.join(SRC, p.split('/src/', 1)[1]))
        if not os.path.exists(q): continue
        if q not in asm: asm[q] = not q.endswith(('.cpp', '.c')) or bool(re.search(r'^extern "C" asm ', _file(q)[0], re.M))
        if asm[q]: continue
        units.append((q, None if i == '-' else int(i), a))
    natives = {}
    for q, i, a in units:
        natives.setdefault(f'func_{a}', (q, i))
        stem = re.match(r'(\w+?)_([0-9A-F]{8})\.cpp$', os.path.basename(q))
        if stem and stem.group(2) == a: natives.setdefault(stem.group(1), (q, i))
    mm = decl_def_mismatches([(q, i) for q, i, _ in units], natives)
    for (q, i), n, g, a, b in mm: print(f'{os.path.relpath(q, SRC)}{"" if i is None else f" [{i}]"}: {n} {g} declared {a}, defined {b}')
    print(f'units {len(units)} natives {len(natives)} mismatches {len(mm)}')
    sys.exit(1 if mm else 0)
