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
import hashlib, os, re, sys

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

# What a source file says, kept from link to link: gamelink asks some 20,000 files the same questions, one after the other, and
# hardly any of them has changed. FACTS: path -> ((mtime_ns, size), {question: answer}); a question names everything the answer
# depends on besides the file
FACTS = {}; _SEEN = {}; _DIRTY = [False]
def fact(path, key, fn):
    if path not in _SEEN:
        try: st = os.stat(path); k = (st.st_mtime_ns, st.st_size)
        except OSError: return fn()
        e = FACTS.get(path); _SEEN[path] = (k, {}, e[1] if e and e[0] == k else {})
    _, now, old = _SEEN[path]
    if key not in now:
        if key in old: now[key] = old[key]
        else: now[key] = fn(); _DIRTY[0] = True
    return now[key]
def facts_load(p, version, respell=lambda d: d):
    """answers of the last link, if the code that gave them (version) is the same; respell: the paths of a copied tree"""
    import pickle
    try: v, d = pickle.load(open(p, 'rb'))
    except Exception: v = None
    FACTS.clear(); _SEEN.clear(); _DIRTY[0] = False
    if v == version: FACTS.update(respell(d))
def facts_save(p, version, all_asked=False):
    """all_asked: at the end of a link, only what this link asked is kept"""
    import pickle
    if not _DIRTY[0]: return
    d = {} if all_asked else dict(FACTS)
    for f, (k, now, old) in _SEEN.items(): d[f] = (k, now if all_asked else {**old, **now})
    pickle.dump((version, d), open(p + '.tmp', 'wb'), 4); os.replace(p + '.tmp', p); _DIRTY[0] = False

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
    def wide(u):   # the unit's declarations / definitions with a 64-bit integer; None: it names no 64-bit type
        def f():
            t = unit_text(*u)
            return [x for x in sigs(t) if has_wide(x[1] + ' ' + x[2])] if has_wide(t) else None
        return fact(u[0], ('wide', u[1]), f)
    def defn(u, n): return next((regs(ret, ps) for _, ret, ps, k in sigs(unit_text(*u), {n}) if k == 'def'), 0)
    lsig = {n for u in units for n, _, _, _ in wide(u) or () if n in natives}   # pass 1
    defs = {n: r for n in lsig if (r := fact(natives[n][0], ('def', natives[n][1], n), lambda: defn(natives[n], n))) != 0}   # the linked definition of every such name
    ldef = sorted(n for n, r in defs.items() if r and any(c == 'L' for _, c in r)); names = set(defs)
    rx = re.compile(r'\b(?:' + '|'.join(map(re.escape, ldef)) + r')\s*\(') if ldef else None
    asked = hashlib.sha1(repr((ldef, sorted(names))).encode()).hexdigest()
    def decls(u):
        w = wide(u) is not None; t = unit_text(*u)
        return [(n, ret, ps) for n, ret, ps, k in sigs(t, names) if k == 'decl'] if w or rx and rx.search(t) else ()
    out = []
    for u in units:   # pass 2: every declaration of those names (also in units without 64-bit types)
        for n, ret, ps in fact(u[0], ('decls', u[1], asked), lambda: decls(u)):
            if u == natives.get(n): continue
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
