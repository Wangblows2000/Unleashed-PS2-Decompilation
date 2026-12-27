#!/usr/bin/env python3
"""Our natives' calls and prototypes against the original's assembly (docs/ABI_AUDIT.md section 46).

A native that calls a game function with fewer arguments than the function reads hands it whatever is in the register or
stack slot (0x615610 did: a call with seven arguments, the callee reads eight).  From the original: for every function a
native defines or calls, the registers it reads before it writes them (a0-t3, f12-f19, and those no prototype names: at, v0,
v1, t4-t9, f0-f11), the incoming stack words it reads, and which result registers its direct callers read.  From our sources
(libclang): the prototype in force at every call, the definitions, the types of computed calls.

usage: native_calls.py FUNCADDRS.txt [PORT]     (~/src/venv/bin/python: rabbitizer, clang; PORT: port root, default this one)
Lines: CALL  a native's direct call hands over less than the callee reads
       DEF   a native's definition takes less than the original reads (it may not need it)
       RET   result registers: read by the original's callers and not returned so, or taken by a native from the wrong file
       VCALL computed calls of a native whose float arguments differ from the original's jalr sites
       STUB  a host test's stand-in with fewer arguments than the original reads
"~": only through a computed call or jump the register may reach (an upper bound)."""
import bisect, collections, glob, os, pickle, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.dirname(HERE))
import argmask as G
B = G.B
ARGI, ARGF = G.ARGI, G.ARGF
ODD = ['at', 'v0', 'v1'] + [f't{n}' for n in range(4, 10)] + [f'f{n}' for n in range(12)]
REGS = ARGI + ARGF + ODD
G.BIT.clear(); G.BIT.update({r: 1 << i for i, r in enumerate(REGS)})
ARGS = (1 << 16) - 1; ALL = (1 << len(REGS)) - 1; RES = G.bits(['v0', 'v1', 'f0', 'f1'])
END = 0x006FF1E4
FA = sorted({int(l, 16) for l in open(sys.argv[1]) if l.strip()}); FA = [a for a in FA if B.BASE <= a < END]; FS = set(FA)
PORT = os.path.abspath(sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, '..', '..'))
def word(a): return struct.unpack_from('<I', B.ELF, B.FOFF + a - B.BASE)[0]
def names(m): return ' '.join(r for r in REGS if m & G.BIT[r])
def fstart(a): return FA[bisect.bisect_right(FA, a) - 1]
def fend(a): k = bisect.bisect_right(FA, a); return FA[k] if k < len(FA) else END

class Fn:
    def __init__(s, a):
        s.a, s.e = a, fend(a); s.n = (s.e - a) // 4; s.ins = []
        for p in range(a, s.e, 4):
            try: s.ins.append(G.decode(p))
            except Exception: s.ins.append(('?', [], None))
        s.reads = s.maybe = 0; s.stack = set(); s.calls = {}; s.jalr = []   # calls: index -> target
        s.frame = 0
        for mn, ops, t in s.ins[:12]:
            if mn in ('addiu', 'daddiu') and ops[:2] == ['sp', 'sp'] and G.M.num(ops[2]) < 0: s.frame = -G.M.num(ops[2]); break
        s.ud = []; s.succ = []
        for i, (mn, ops, t) in enumerate(s.ins):
            u, d = G.use_def(mn, ops) if mn != '?' else (0, 0)
            if mn in ('ldl', 'ldr', 'lwl', 'lwr'): u &= ~d
            if mn == 'c1' and ops: u = G.bits([f'f{G.M.num(ops[0]) >> 16 & 31}'])   # sqrt.s fd, ft: the fs field is no operand
            if mn == 'syscall': u = G.bits(['v1'] + ARGI[:5])
            if mn in ('jal', 'jalr'): u = G.bits(G.toks(ops[-1])[0]) if mn == 'jalr' else 0; d = 0
            s.ud.append((u, d))
            for o in ops:
                m = re.fullmatch(r'(0x[0-9A-Fa-f]+|\d+)\(sp\)', o)
                if m and mn in G.LOADS and s.frame <= G.M.num(m.group(1)) < s.frame + 0x80 and (s.frame or G.M.num(m.group(1)) >= 0) \
                   and not (s.frame == 0 and any(x[0] in ('sw', 'sd', 'sq', 'swc1') and x[1][-1:] == [o] for x in s.ins[:i])): s.stack.add(G.M.num(m.group(1)) - s.frame)
        at = {}   # a variadic function stores a1.. t3 (GCC also f12-f19) side by side in its prologue: no use of them
        for i, (mn, ops, t) in enumerate(s.ins[:64]):
            m = re.fullmatch(r'(0x[0-9A-Fa-f]+|\d+)\(sp\)', ops[1]) if mn in ('sd', 'swc1', 'sdc1') and len(ops) == 2 else None
            if m and G.toks(ops[0])[0][0] in ARGI + ARGF: at[i] = (G.toks(ops[0])[0][0], G.M.num(m.group(1)))
        off = {x: o for x, o in at.values()}
        s.variadic = 't3' in off and 't2' in off and off['t3'] - off['t2'] == 8
        if s.variadic:
            for i in at: s.ud[i] = (0, 0)
        s.blocks()
    def table(s, i, r):
        hi = lo = bound = None
        for j in range(i - 1, max(-1, i - 24), -1):
            mn, ops, t = s.ins[j]
            if mn == 'lui' and hi is None: hi = G.M.num(ops[1]) & 0xFFFF
            elif mn == 'addiu' and lo is None and len(ops) == 3 and ops[0] == ops[1] != 'sp': lo = G.M.num(ops[2])
            elif mn == 'sltiu' and bound is None: bound = G.M.num(ops[2])
        if None in (hi, lo, bound) or not 0 < bound < 1024: return None
        tb = ((hi << 16) + lo) & 0xFFFFFFFF
        if not END <= tb < G.DATA_END - 4 * bound: return None
        ts = {word(tb + 4 * k) for k in range(bound)}
        return ts if all(s.a <= t < s.e and not t & 3 for t in ts) else None
    def blocks(s):
        """successors as (index | 'ret'), with the delay slot folded: node i of a transfer carries its slot's use / def"""
        n = s.n; s.xfer = {}
        for i, (mn, ops, t) in enumerate(s.ins):
            if t is None and mn not in ('jr', 'jalr'): continue
            likely = mn in G.COND and (mn.endswith('l') and mn not in ('bltzal', 'bgezal') or mn.endswith('all'))
            after = [i + 2] if i + 2 < n else []
            inn = lambda x: [(x - s.a) // 4] if s.a <= x < s.e else []
            if mn in G.COND:
                k = ('cond', inn(t), after, likely, None if inn(t) else t)
            elif mn in ('jal',): k = ('call', after, t)
            elif mn == 'jalr': k = ('call', after, None); s.jalr.append(i)
            elif mn in ('j', 'b'): k = ('jump', inn(t), t) if inn(t) else ('tail', [], t)
            else:
                r = G.toks(ops[0])[0][0]
                if r == 'ra': k = ('ret', [])
                else:
                    ts = s.table(i, r); k = ('jump', [(x - s.a) // 4 for x in ts], None) if ts else ('tail', [], None)
                    if not ts: s.jalr.append(i)
            s.xfer[i] = k
            if k[0] in ('call', 'tail'): s.calls[i] = k[2]
            if k[0] == 'cond' and k[4]: s.calls[i] = k[4]
    def live(s, deep, ret=0):
        """live registers before every instruction; deep(target) -> what a callee reads; a call ends every register of REGS"""
        n = s.n; L = [0] * (n + 1); ch = True
        slots = {i + 1 for i in s.xfer}
        def L1(j, v):   # through instruction j
            u, d = s.ud[j]; return (v & ~d) | u
        def at(j): return L[j] if j < n else 0
        while ch:
            ch = False
            for i in range(n - 1, -1, -1):
                k = s.xfer.get(i)
                if k is None: v = L1(i, at(i + 1))
                else:
                    ds = i + 1 if i + 1 < n else None
                    thru = (lambda v: L1(ds, v)) if ds is not None else (lambda v: v)
                    if k[0] == 'call': v = thru(deep(k[2]))
                    elif k[0] == 'tail': v = thru(deep(k[2]))
                    elif k[0] == 'ret': v = thru(ret)
                    elif k[0] == 'jump': v = 0; v = thru(sum_or(at(x) for x in k[1]))
                    else:
                        tk = sum_or(at(x) for x in k[1]) | (deep(k[4]) if k[4] else 0); fl = sum_or(at(x) for x in k[2])
                        v = thru(tk) | fl if k[3] else thru(tk | fl)
                    u, d = s.ud[i]; v = (v & ~d) | u
                if v != L[i]: L[i] = v; ch = True
        return L
    def after(s, i, L): return L[i + 2] if i + 2 < s.n else 0
def sum_or(it):
    v = 0
    for x in it: v |= x
    return v
F = {}
def fn(a):
    if a not in F: F[a] = Fn(a)
    return F[a]
def given(p):
    """argument registers written on the way to the call at p (delay slot included), back to the last call or the function's start, linear"""
    lo = fstart(p); m = 0; q = p + 4
    while q >= lo:
        if q != p:
            try: mn, ops, t = G.decode(q)
            except Exception: mn, ops, t = '?', [], None
            if q < p and q - 4 >= lo:
                try: pm = G.decode(q - 4)[0]
                except Exception: pm = '?'
                if pm in ('jal', 'jalr'): break      # q is that call's delay slot
            if mn != '?': m |= G.use_def(mn, ops)[1] & ARGS
        q -= 4
    return m
def closure(roots):
    todo = list(roots); seen = set()
    while todo:
        a = todo.pop()
        if a in seen or a not in FS: continue
        seen.add(a); todo += [t for t in fn(a).calls.values() if t]
    return seen
def solve(cl):
    """what each function of the closure reads: (surely, with computed calls taking everything)"""
    for which, unk in (('reads', 0), ('maybe', ARGS)):
        dep = collections.defaultdict(set)
        for a in cl:
            for t in fn(a).calls.values():
                if t in FS: dep[t].add(a)
        todo = collections.deque(sorted(cl)); inq = set(todo)
        while todo:
            a = todo.popleft(); inq.discard(a); f = fn(a)
            v = f.live(lambda t: getattr(F[t], which) if t in F else unk if t is None else 0)[0]
            if v != getattr(f, which):
                setattr(f, which, v)
                for d in dep[a] - inq: todo.append(d); inq.add(d)

# ---- our sources
import clang.cindex as C
for lib in sorted(glob.glob('/usr/lib/llvm-*/lib/libclang-*.so*')) + sorted(glob.glob('/usr/lib/x86_64-linux-gnu/libclang-*.so*')):
    if '-cpp' not in lib: C.Config.set_library_file(lib); break
K, T = C.CursorKind, C.TypeKind
SYM = {}
for l in open(os.path.join(PORT, '..', '..', 'config', 'symbols.txt'), errors='replace'):
    m = re.match(r'\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]+)', l)
    if m: SYM[m.group(1)] = int(m.group(2), 16)
def addr(n):
    m = re.fullmatch(r'(?:__wrap_|__real_)?func_([0-9A-F]{8})(?:_\w+)?', n)
    if m: return int(m.group(1), 16)
    return SYM.get(re.sub(r'^__(wrap|real)_', '', n))
def cls(t):
    t = t.get_canonical(); k = t.kind
    if k in (T.FLOAT, T.DOUBLE): return 'f'
    if k == T.VOID: return 'v'
    if k in (T.LONGLONG, T.ULONGLONG): return 'w'
    if k in (T.RECORD, T.ELABORATED): return 'S'
    return 'i'
def sig(t):
    t = t.get_canonical()
    if t.kind == T.POINTER: t = t.get_pointee().get_canonical()
    if t.kind == T.FUNCTIONNOPROTO: return cls(t.get_result()), None, False
    if t.kind != T.FUNCTIONPROTO: return None
    return cls(t.get_result()), ''.join(cls(x) for x in t.argument_types()), t.is_function_variadic()
class Src: pass
def scan(path, inc, defs):
    ix = C.Index.create(); cpp = path.endswith('.cpp')
    a = ['-w', '-ferror-limit=0', '-std=gnu++17' if cpp else '-std=gnu11'] + defs + [f'-I{i}' for i in inc]
    if '/tests/' not in path:   # the port's types: newlib and KOS headers, 32-bit; SH-4 asm statements are errors that leave the calls
        rd = sorted(glob.glob('/usr/lib/llvm-*/lib/clang/*/include'))[-1]
        a += ['--target=armv7-none-eabi', '-ffreestanding', '-nostdinc', '-isystem', rd] + (['-isystem', '/opt/toolchains/sh-elf/sh-elf/include'] if not cpp or True else [])
        a += ['-D__sh__', '-D__SH4__', '-D__SH4_SINGLE__', '-D__DREAMCAST__', '-D_arch_dreamcast', '-DDC_NOSTATS']
    try: tu = ix.parse(path, args=a)
    except C.TranslationUnitLoadError: return None
    r = Src(); r.path = path; r.defs = []; r.calls = []; r.v = []; r.err = [f'{d.spelling} {d.location.file}:{d.location.line}' for d in tu.diagnostics if d.severity >= 4 or d.severity == 3 and 'asm' not in d.spelling]
    base = os.path.dirname(path)
    def used(c, par): return not par or par.kind != K.COMPOUND_STMT
    def walk(c, cur, par):
        for x in c.get_children():
            f = x.location.file
            if c.kind == K.TRANSLATION_UNIT and (not f or not os.path.realpath(f.name).startswith(os.path.realpath(PORT))): continue
            now = cur
            if x.kind in (K.FUNCTION_DECL, K.CXX_METHOD, K.FUNCTION_TEMPLATE) and x.is_definition():
                now = x.spelling; r.defs.append((x.spelling, sig(x.type), x.location.line, f.name))
            if x.kind == K.CALL_EXPR:
                ref = x.referenced
                kids = list(x.get_children()); s = None
                if ref is not None and ref.kind == K.FUNCTION_DECL: r.calls.append((cur, ref.spelling, sig(ref.type), ''.join(cls(y.type) for y in x.get_arguments()), used(x, c), x.location.line, f.name if f else path))
                elif kids:
                    s = sig(kids[0].type)
                    if s: r.v.append((cur, s, used(x, c), x.location.line, f.name if f else path))
            walk(x, now, x if x.kind != K.UNEXPOSED_EXPR else c)
    walk(tu.cursor, '', None)
    return r

def main():
    inc = [os.path.join(PORT, d) for d in ('src', 'src/platform', 'src/game/asm_c', 'src/pvr', 'src/mem', 'src/game/include', 'include', 'tests/asm_c')] + [os.path.join(PORT, '..', '..', 'include')]
    for d in (os.environ.get('KOS_BASE', ''), '/opt/toolchains/kos'):
        if d and os.path.isdir(d): inc += [d + '/include', d + '/kernel/arch/dreamcast/include', d + '/addons/include']; break
    files = [p for d in ('src/game/asm_c/*.cpp', 'src/*/*.c', 'src/*/*.cpp', 'src/*/*/*.c') for p in glob.glob(os.path.join(PORT, d))]
    only = os.environ.get('NC_ONLY', '.')   # source files whose path matches
    files = [p for p in files if re.search(only, p)]
    files = sorted({p for p in files if re.search(r'func_[0-9A-F]{8}', open(p, errors='replace').read())})
    srcs = [s for s in (scan(p, inc, []) for p in files) if s]
    tests = sorted({p for d in ('*.cpp', '*.c') for p in glob.glob(os.path.join(PORT, 'tests/asm_c', d)) if re.search(only, p) and re.search(r'func_[0-9A-F]{8}', open(p, errors='replace').read())})
    tsts = [s for s in (scan(p, inc, []) for p in tests) if s]
    native = {}   # address -> (name, sig, where)
    seen = set()
    for s in srcs:
        for n, g, line, f in s.defs:
            a = addr(n)
            if a and g and not n.startswith('__real_'): native.setdefault(a, (n, g, f'{os.path.relpath(f, PORT)}:{line}'))
    want = set(native) | {addr(c[1]) for s in srcs for c in s.calls if addr(c[1])} | {addr(d[0]) for s in tsts for d in s.defs if addr(d[0])}
    want = {a for a in want if a in FS}
    # results the original's direct callers read
    callers = collections.defaultdict(set); sites = collections.defaultdict(list)
    for p in range(B.BASE, END, 4):
        w = word(p)
        if w >> 26 == 3:
            t = (p & 0xF0000000) | (w & 0x3FFFFFF) << 2
            if t in want: callers[t].add(fstart(p)); sites[t].append(p)
    cache = os.environ.get('NC_CACHE'); have = {}
    if cache and os.path.exists(cache): have = pickle.load(open(cache, 'rb'))
    fresh = {a for a in want if a not in have}
    cl = closure(fresh); solve(cl); callers = collections.defaultdict(set, {t: c for t, c in callers.items() if t in fresh})
    for a in {c for t in callers for c in callers[t]} - cl: fn(a)
    for a in sorted({c for t in callers for c in callers[t]} - cl): solve(closure([a]) - cl if False else {a} | (closure([a]) - set(F)))
    memo = {}
    def lv(a):
        if a not in memo: memo[a] = fn(a).live(lambda t: F[t].reads if t in F else 0, 0)
        return memo[a]
    dem = collections.Counter(); demand = {}; who = collections.defaultdict(list)
    for t in want:
        d = 0
        for c in callers[t]:
            f = fn(c); L = lv(c)
            for i, x in f.calls.items():
                if x == t and f.xfer[i][0] == 'call':
                    u = f.after(i, L) & RES; d |= u
                    if u & ~G.bits(['v0']): who[t].append(f'{c + 4 * i:08X}:{names(u)}')
        demand[t] = d
    for a in fresh:
        f = F[a]; L = lv(a); rows = []
        for i in f.jalr:
            got = set(); j = i + 1
            if j < f.n: got |= {r for r in ARGF if f.ud[j][1] & G.BIT[r]}
            j = i - 1
            while j >= 0 and not (j - 1 in f.xfer and f.xfer[j - 1][0] in ('call', 'tail', 'ret')): got |= {r for r in ARGF if f.ud[j][1] & G.BIT[r]}; j -= 1
            res = f.after(i, L) & RES if f.xfer[i][0] == 'call' else 0
            if got or res & ~G.bits(['v0']): rows.append((a, a + 4 * i, sorted(got), names(res)))
        have[a] = (f.reads, f.maybe, sorted(f.stack), demand[a], rows, who[a])
    if cache: pickle.dump(have, open(cache, 'wb'))
    O = collections.namedtuple('O', 'reads maybe stack demand rows who'); F.clear(); F.update({a: O(*v) for a, v in have.items()})
    def cnt(g):
        s = g[1] or ''; return sum(1 for c in s if c in 'iw'), s.count('f')
    def lack(m, g):
        """registers of m past what the signature hands over"""
        if g[2] or g[1] is None: return m & ~ARGS
        ni, nf = cnt(g); return m & (sum_or(G.BIT[r] for r in ARGI[ni:]) | sum_or(G.BIT[r] for r in ARGF[nf:]))
    print('files %d (with errors %d), tests %d, functions defined %d, looked at %d, closure %d' % (len(srcs), sum(1 for s in srcs if s.err), len(tsts), len(native), len(want), len(cl)))
    for s in srcs + tsts:
        if s.err: print(f'ERR  {os.path.relpath(s.path, PORT)}: {len(s.err)}, first {s.err[0]}')
    done = set(); gv = {}
    for s in srcs:
        for cur, n, g, na, us, line, f in s.calls:
            a = addr(n)
            if a not in F or a not in want or g is None: continue
            if g[1] is None:   # declared (): what the call hands over, a float as a double
                if na.replace('w', 'i').count('f'): print(f'CALL {os.path.relpath(f, PORT)}:{line} {cur} -> {n}(): no prototype, a float goes as a double')
                g = (g[0], na, False)
            fx = F[a]; w = f'{os.path.relpath(f, PORT)}:{line}'
            nat = native.get(a) if not n.startswith('__real_') else None
            key = (os.path.basename(f), cur, n, g)
            if key in done: continue
            done.add(key)
            if nat and (nat[1][1] or '').replace('w', 'i') != (g[1] or '').replace('w', 'i') and cnt(nat[1]) != cnt(g):
                if (cnt(g)[0] < cnt(nat[1])[0] or cnt(g)[1] < cnt(nat[1])[1]) and (lack(fx.reads | fx.maybe, g) or cnt(nat[1]) != (8, 8)): print(f'CALL {w} {cur} -> {n}{g}: the native takes {nat[1]} {nat[2]}')
            if nat and ('w' in (nat[1][1] or '') or 'w' in (g[1] or '')) and nat[1][1] != g[1]: print(f'CALL {w} {cur} -> {n}{g}: 64-bit argument, the native takes {nat[1]} {nat[2]}')
            if nat and g[0] != nat[1][0] and g[0] != 'v' and us: print(f'RET  {w} {cur} takes {g[0]} from {n}, the native returns {nat[1][0]}')
            if not nat:
                h = lack(fx.reads, g); mb = lack(fx.maybe, g) & ~h
                if h or fx.stack: print(f'CALL {w} {cur} -> {n}{g}: reads {names(h)}{" stack " + str(sorted(fx.stack)) if fx.stack else ""}')
                elif mb:   # handed over by the original's callers as well? (how many of its call sites set each)
                    if a not in gv: gv[a] = [given(p) for p in sites[a]]
                    c = {r: sum(1 for x in gv[a] if x & G.BIT[r]) for r in REGS if mb & G.BIT[r]}
                    c = {r: k for r, k in c.items() if k}
                    if c: print(f'CALL~ {w} {cur} -> {n}{g}: may read, and set at so many of {len(gv[a])} original calls: ' + ' '.join(f'{r}:{k}' for r, k in c.items()))
                if us and g[0] == 'i' and fx.demand and not fx.demand & G.bits(['v0']): print(f'RET  {w} {cur} takes v0 from {n}, callers of the original read {names(fx.demand)}')
                if us and g[0] == 'f' and fx.demand and not fx.demand & G.bits(['f0']): print(f'RET  {w} {cur} takes f0 from {n}, callers of the original read {names(fx.demand)}')
    for a, (n, g, w) in sorted(native.items()):
        if a not in F: continue
        fx = F[a]; h = lack(fx.reads, g)
        if h or fx.stack: print(f'DEF  {w} {n}{g}: the original reads {names(h)}{" stack " + str(sorted(fx.stack)) if fx.stack else ""}')
        d = fx.demand; ok = {'f': 'f0', 'i': 'v0', 'w': 'v0', 'v': '', 'S': 'v0'}[g[0]]
        if d & ~G.bits([ok]): print(f'RET  {w} {n}{g}: callers of the original read {names(d)} ({" ".join(fx.who[:4])})')
    # computed calls: float arguments and float results, per native
    byfn = collections.defaultdict(list)
    for s in srcs:
        top = {}
        for cur, g, us, line, f in s.v: byfn[(s.path, cur)].append((g, us, line))
    file_natives = collections.defaultdict(set)
    for a, (n, g, w) in native.items(): file_natives[os.path.join(PORT, w.rsplit(':', 1)[0])].add(a)
    for s in srcs:
        o = []; mine = [(cur, g, us, line) for cur, g, us, line, f in s.v]
        for a in sorted(file_natives.get(s.path, ())):
            if a not in F: continue
            o += F[a].rows
        m = [x for x in mine if 'f' in (x[1][1] or '') or x[1][0] == 'f']
        if o or m:
            print(f'VCALL {os.path.relpath(s.path, PORT)}: ours ' + '; '.join(f'{c}:{l} {g[0]}({g[1]})' for c, g, us, l in m) + ' | original ' + '; '.join(f'{p:08X} {" ".join(x)}{" -> " + r if r else ""}' for a, p, x, r in o))
    for s in tsts:
        for n, g, line, f in s.defs:
            a = addr(n)
            if a not in F or n.startswith('__wrap_') or g is None: continue
            fx = F[a]; h = lack(fx.reads, g); mb = lack(fx.maybe, g) & ~h & ARGS
            if h & ARGS or fx.stack: print(f'STUB {os.path.relpath(f, PORT)}:{line} {n}{g}: the original reads {names(h & ARGS)}{" stack " + str(sorted(fx.stack)) if fx.stack else ""}')
            elif mb and any(given(p) & mb for p in sites[a]): print(f'STUB~ {os.path.relpath(f, PORT)}:{line} {n}{g}: may read {names(mb)}')
if __name__ == '__main__': main()
