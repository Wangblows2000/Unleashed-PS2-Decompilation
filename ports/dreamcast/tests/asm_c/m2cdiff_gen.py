#!/usr/bin/env python3
"""m2cdiff_gen.py ADIR BDIR OUT -- prepare the byte-exact differential test of two mips2c translations of the same
units (tests/asm_c/run_m2cdiff.sh): A = reference translator, B = patched translator.

Every unit present in both dirs (and translated without #error) is rewritten IDENTICALLY for the host harness
(tests/asm_c/m2cdiff.cpp), so the only difference between OUT/A/u and OUT/B/u is what the translators emitted:
  * address-of references to the unit's own functions (&func_X built by lui/addiu folding) -> one shared dummy
    HADDR_func_X; the definitions are renamed A_<name> / B_<name> AFTER compiling (objcopy), so a unit the patch did
    not change is compiled once (content-addressed object cache) and linked as both variants
  * every call site `((T (*)(ARGS))&callee)(` / `((MIPS_FN_x)(&callee))(` -> a generated recording stub of exactly
    that prototype (H_<sig>_<callee>): the call, its arguments and dc_mips_argsp go to the trace, the return value is
    a deterministic hash; indirect calls `mips_resolve[_w](r_jt)` -> h_resolve[_w]_I/F (record the address, return a
    recording 8+8 thunk)
  * the MIPS stack frame `u8 frame[N]` -> a deterministic bump allocation (HFrame): r_sp values (stored to memory,
    published in dc_mips_argsp, passed to callees) are then identical in both variants
Writes OUT/src/<md5>.cpp (rewritten units, content-addressed), OUT/build.txt (`<variant> <unit> <md5> <names>`),
OUT/stubs.cpp (stubs, dummies) and OUT/tab.cpp (per function: run wrappers of both variants taking the argument
vector of its prototype)."""
import hashlib, os, re, sys, zlib

adir, bdir, out = sys.argv[1:4]
DEF = re.compile(r'^extern "C" (u32|u64|f32) (\w+)\((.*)\) \{$', re.M)
CAST = re.compile(r'\(\((u32|f32|u64) \(\*\)\(([^()]*)\)\)&(\w+)\)\(')
FNP = re.compile(r'\(\(MIPS_FN_([IF])\)\(&(\w+)\)\)\(')
RES = re.compile(r'\(\(MIPS_FN_([IF])\)\(mips_resolve(_w)?\(')
RESIC = re.compile(r'\(\(MIPS_FN_([IF])\)\((?:mips_ic(_w)?\(&\w+, |mips_rs(?:(_w)\(\d, |\())')
# a computed call cast to its narrowed prototype (mips2c: union row of the site): a typed recording thunk HT_<sig> of
# exactly that prototype, returned by HR[W]_<sig> (records the address like h_resolve[_w]_I/F)
RESC = re.compile(r'\(\((u32|f32|u64) \(\*\)\(([^()]*)\)\)\((?:mips_resolve(_w)?\(|mips_ic(_w)?\(&\w+, |mips_rs(?:(_w)\(\d, |\())')
tres = {}   # HR name -> (rt, [arg types], wide)   # mips_ic[_w] / mips_rs[_w]: the inline forms at hot sites (until / since 27 Dec 2026), same arguments
FRAME = re.compile(r'u8 frame\[(\d+)\] __attribute__\(\(aligned\((?:16|4)\)\)\);')   # 4: no 128-bit frame access (mips2c B55-R)
U8F8 = ', '.join(['u32'] * 8 + ['f32'] * 8)
stubs = {}     # stub name -> (rt, [arg types], callee)
dummies = set()
# callee view (M2CDIFF_VIEW=file of `callee ni nf [argsp]`): such a callee's stubs record only its first ni int / nf
# float arguments, the ones it reads (native prototype or mask row: src/prof/patches/argmask_proto.patch,
# mips2c_named.patch), and dc_mips_argsp only when argsp = 1 (mask column 4; default 1)
# M2CDIFF_S1=1 (src/prof/patches/argmask_clobber.patch): both variants get `S1_CLOBBER;` after every call line (direct
# stub, h_resolve, typed computed call), which sets the caller-saved argument registers (a0-a3, t0-t3, f12-f19) to
# poison values: the MIPS calling convention leaves them undefined after a call, so the comparison then proves a mask
# narrowing exact under that convention (values the translation carries over a call are the same poison in both
# variants). Each executed call site poisons each register with its own value (h_s1n: calls recorded so far in the run,
# identical in both variants while their traces agree), and an unspecified / dropped argument (mips2c XGI / XGF, E1)
# is recorded as a third value: a leftover one variant forwards and the other drops then traces differently.
# M2CDIFF_MAYDEF=<may-def file> (argmask column 3, with S1): a direct stub records only the argument registers in its
# callee's column 3 (what the callee or a call it forwards to reads; a callee whose M2CDIFF_VIEW row has 64-bit
# arguments, or without a row: all). With the column 3 of a corrected argmask as the reference, an E1 translation that
# drops a leftover its callee forwards (tools/argmask.py forwarding, docs/ABI_AUDIT.md section 43) fails.
# M2CDIFF_GIVEN=<may-def file> (argmask `given`, section 46): an argument that is a leftover in the reference is unspecified
# in both variants (m2cdiff.cpp); one the reference defines and the patched variant drops still fails.
S1 = os.environ.get('M2CDIFF_S1') == '1'
S1CALL = re.compile(r'&H_[a-z]_[if]*_\w+\)+\(|h_resolve(?:_w)?_[IF]\(|\bHRW?_[a-z]_[if]*\(')
S1DEF = ('extern "C" unsigned h_s1n(void);\n'
         'static inline unsigned long long h_s1i(unsigned k) { return 0x5A5A00005A000000ull | ((h_s1n() & 0xFFFFFu) << 4) | k; }\n'
         'static inline float h_s1f(unsigned k) { union { unsigned u; float f; } x; x.u = 0xBA800000u | (((h_s1n() << 4) | k) & 0x7FFFFFu); return x.f; }\n'
         '#define S1_CLOBBER (r_a0 = h_s1i(0), r_a1 = h_s1i(1), r_a2 = h_s1i(2), r_a3 = h_s1i(3), r_t0 = h_s1i(4), '
         'r_t1 = h_s1i(5), r_t2 = h_s1i(6), r_t3 = h_s1i(7), f12 = h_s1f(0), f13 = h_s1f(1), f14 = h_s1f(2), f15 = h_s1f(3), '
         'f16 = h_s1f(4), f17 = h_s1f(5), f18 = h_s1f(6), f19 = h_s1f(7))\n')
XGIV, XGFV = '0xC3C3C3C3u', ('-7.5e-5f' if S1 else '-1.25e-7f')   # unspecified argument: never a poison value
COL3 = {}
if S1 and os.environ.get('M2CDIFF_MAYDEF'):
    COL3 = {p[0]: int(p[2], 16) for p in (l.split() for l in open(os.environ['M2CDIFF_MAYDEF'])) if len(p) >= 3 and p[0].startswith('func_')}
# M2CDIFF_INLINE=<inline.txt> (mips2c B56-L, gamelink build/game/inline.txt): a stub of a callee listed there is
# transparent: it runs the callee's core (translated by M2CDIFF_MIPS2C's simple(), default tools/mips2c.py) on its
# arguments, then records the call of its tail-call target with the target's mask row (callee view applied) or returns
# v0 / f0 (leaf). A translator that inlines those callees (B) then compares equal to one that calls them (A) where the
# inlining is exact; registers the core writes stay visible to B's caller only (A's call returns them unchanged).
INL = {}; M = None
if os.environ.get('M2CDIFF_INLINE'):
    import importlib.util
    mp = os.environ.get('M2CDIFF_MIPS2C', os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'tools', 'mips2c.py'))
    sp_ = importlib.util.spec_from_file_location('mips2c', mp); M = importlib.util.module_from_spec(sp_)
    sys.modules['mips2c'] = M; sp_.loader.exec_module(M)
    os.environ['MIPS2C_INLINE'] = os.environ['M2CDIFF_INLINE']; M.load_tables(); INL = dict(M.INLINE)
    # named callees (config/symbols.txt, e.g. MovieManager_Construct = func_0023B610): A calls them by name; the
    # translator inlines them through SYM2F like a func_ operand
    INL.update({n_: INL[f_] for n_, f_ in M.SYM2F.items() if f_ in INL and n_ not in INL})
def chain(f):   # an inlinable callee's composed core (thunk chains followed like the translator's passes) and final target
    tgt, core = INL[f]; core = list(core); hop = 0
    while tgt and tgt in INL and hop < 16: tgt, c2 = INL[tgt]; core += list(c2); hop += 1
    return tgt, core
# inlinable callees that leave v0 unchanged on MIPS (no core op writes v0; a thunk chain ending in a KEEPV0 callee):
# B's caller keeps its v0 (the translator emits the forwarded call without a v0 result); A's call of F is rewritten the
# same way in both variants (MIPS: v0 after `jal F` is the caller's), not a B difference
KVF = set()
for f_ in INL:
    t_, c_ = chain(f_)
    if all(not o or o[0] != 'v0' or mn in M.INL_MEM - {'lw', 'lh', 'lhu', 'lb', 'lbu', 'ld', 'lwc1'} for mn, o in c_) and (not t_ or t_ in M.KEEPV0):
        KVF.add(f_)
KVC = re.compile(r'r_v0 = \(u64\)\(s64\)\(s32\)(?=\(\(u32 \(\*\)\([^)]*\)\)&(func_\w+)\)\()')
VIEW = {}; WIDEV = {}; VNAME = {}   # WIDEV: callee row has 64-bit arguments (column 5); VNAME: symbol -> func_X
if os.environ.get('M2CDIFF_VIEW'):
    for l in open(os.environ['M2CDIFF_VIEW']):
        q = l.split()
        if q: VIEW[q[0]] = (int(q[1]), int(q[2]), int(q[3]) if len(q) > 3 else 1)   # [3]: reads dc_mips_argsp
        if len(q) > 4: WIDEV[q[0]] = set(q[4].split(',')) - {'-'}
if VIEW or COL3:
    # named callees (config/symbols.txt, e.g. sq_pushstring = func_00116C00) take their address's row, as in mips2c
    sy_ = os.path.join('..', '..', 'config', 'symbols.txt')   # run from ports/dreamcast (run_m2cdiff.sh)
    if os.path.exists(sy_):
        for l in open(sy_):
            m_ = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
            if not m_: continue
            f_ = f'func_{int(m_.group(2), 16):08X}'; VNAME.setdefault(m_.group(1), f_)
            if f_ in VIEW and m_.group(1) not in VIEW: VIEW[m_.group(1)] = VIEW[f_]
            if f_ in WIDEV and m_.group(1) not in WIDEV: WIDEV[m_.group(1)] = WIDEV[f_]

# thunks whose final target reads dc_mips_argsp (callee view column 4 = 1 / no row): on MIPS the thunk restores sp before
# `j G`, so G's incoming area is the caller's; B's forwarded call publishes the caller's sp. A call of such a thunk gets
# the same publication in both variants (A's own row may say 0: argmask column 4 covers the thunk's extent only)
APF = {f_ for f_ in INL if VIEW and (lambda t_: t_ and (t_ not in VIEW or VIEW[t_][2] == 1))(chain(f_)[0])}
APC = re.compile(r'&(func_[0-9A-F]{8})\)\(')
def apub(src):
    ls = src.split('\n')
    for k, l in enumerate(ls):
        if 'dc_mips_argsp = (u32)r_sp;' not in l and any(f in APF for f in APC.findall(l)) and not l.lstrip().startswith(('extern', '#', 'typedef')):
            ls[k] = l[:len(l) - len(l.lstrip())] + 'dc_mips_argsp = (u32)r_sp; ' + l.lstrip()
    return '\n'.join(ls)

def sig(rt, args):
    a = [x.strip() for x in args.split(',')] if args.strip() not in ('', 'void') else []
    if any(x not in ('u32', 'f32') for x in a): raise SystemExit(f'm2cdiff_gen: arg type {args}')
    return rt[0] + '_' + ''.join('i' if x == 'u32' else 'f' for x in a), a

def stub(rt, args, callee):
    s, a = sig(rt, args); n = f'H_{s}_{callee}'
    stubs.setdefault(n, (rt, a, callee)); return n

def rewrite(src):
    defs = DEF.findall(src)
    # mips2c XGI / XGF (an unspecified argument value, SH-4 inline asm "=f" has no host form): a fixed poison value in
    # both variants (a stub records it only where the callee view says the callee reads that argument)
    src = src.replace('({ u32 g_; __asm__("" : "=r"(g_)); g_; })', f'((u32){XGIV})').replace('({ f32 g_; __asm__("" : "=f"(g_)); g_; })', f'({XGFV})')
    # a linked address (>= 0x40000000) called without a lookup (mips2c resolver of a hot function): the lookup in both variants
    src = re.sub(r'\(\(s32\)\(\(u32\)r_jt << 1 \| \(u32\)r_jt\) < 0 \? \(void \*\)\(u32\)r_jt : (mips_ic\(&\w+, \(u32\)r_jt\))\)', r'\1', src)
    if KVF: src = KVC.sub(lambda m: '' if m.group(1) in KVF else m.group(0), src)
    if APF: src = apub(src)
    # B56-S: a tail call at the entry sp forwards the caller's dc_mips_argsp; the harness has no MIPS caller frame (the
    # function under test is entered with a constant), so the forwarded value compares as the frame pointer it replaced
    src = src.replace('(u32)r_sp == sp0_ ? argsp_in_ : (u32)r_sp', '(u32)r_sp')
    src = CAST.sub(lambda m: f'(({m.group(1)} (*)({m.group(2)}))&{stub(m.group(1), m.group(2), m.group(3))})(', src)
    src = FNP.sub(lambda m: f'((MIPS_FN_{m.group(1)})(&{stub("u32" if m.group(1) == "I" else "f32", U8F8, m.group(2))}))(', src)
    src = RES.sub(lambda m: f'((MIPS_FN_{m.group(1)})(h_resolve{m.group(2) or ""}_{m.group(1)}(', src)
    src = RESIC.sub(lambda m: f'((MIPS_FN_{m.group(1)})(h_resolve{m.group(2) or m.group(3) or ""}_{m.group(1)}(', src)
    def rc(m):
        s_, a_ = sig(m.group(1), m.group(2)); w_ = bool(m.group(3) or m.group(4) or m.group(5))
        n_ = f'HR{"W" if w_ else ""}_{s_}'; tres[n_] = (m.group(1), a_, w_)
        return f'(({m.group(1)} (*)({m.group(2)}))({n_}('
    src = RESC.sub(rc, src)
    src, nf = FRAME.subn(lambda m: f'HFrame hf_({m.group(1)}); u8 *frame = hf_.p;', src)
    if nf != len(defs): raise SystemExit(f'm2cdiff_gen: {nf} frames for {len(defs)} functions')
    if S1:
        ls = src.split('\n')
        for k, l in enumerate(ls):
            if S1CALL.search(l) and l.rstrip().endswith(';') and not l.lstrip().startswith(('extern', '#', 'typedef')): ls[k] = l + ' S1_CLOBBER;'
        src = '\n'.join(ls)
    if S1 and os.environ.get('M2CDIFF_GIVEN'):   # an argument register outside a function's row holds a leftover on entry, not the C local's 0
        src = re.sub(r'^  r_a0=.*$', lambda m: re.sub(r'r_([at])([0-3])=0;', lambda q: f'r_{q[1]}{q[2]}=0x5A00000{int(q[2]) + 4 * (q[1] == "t")}u;', m[0]), src, flags=re.M)
        src = re.sub(r'^  f32 f0=0,.*$', lambda m: re.sub(r'f1([2-9])=0,', lambda q: f'f1{q[1]}=h_s1f({int(q[1]) - 2}),', m[0]), src, flags=re.M)
    body = src.split('#define ULD_R', 1)[-1]
    if re.search(r'mips_resolve(_w)?\(|mips_ic(_w)?\(&|mips_rs(_w)?\(', body): raise SystemExit('m2cdiff_gen: unrewritten mips_resolve call')
    for _, n, _ in defs:
        src = re.sub(r'&' + n + r'\b', '&HADDR_' + n, src); dummies.add('HADDR_' + n)
    decl = ''.join(f'extern "C" void HADDR_{n}(void);\n' for _, n, _ in defs)
    decl += ''.join(f'extern "C" void {n}(void);\n' for n in sorted(set(re.findall(r'&(H_[a-z]_[if]*_\w+)\)', src))))
    decl += ''.join(f'extern "C" void *{n}(unsigned{", unsigned, unsigned, unsigned" if n.startswith("HRW") else ""});\n'
                    for n in sorted(set(re.findall(r'\b(HRW?_[a-z]_[if]*)\(', src))))
    for n in re.findall(r'^extern "C" void (\w+)\(void\);$', src, re.M): dummies.add(n)
    return '#include "m2cdiff.h"\n' + (S1DEF if S1 else '') + decl + src, defs

def put(p, text):   # unchanged files keep their mtime (run_m2cdiff.sh recompiles only what changed)
    if not os.path.exists(p) or open(p).read() != text: open(p, 'w').write(text)

units = sorted(u for u in os.listdir(adir) if u.endswith('.cpp') and os.path.exists(os.path.join(bdir, u)))
fns = []; skipped = 0; build = []; ident = 0
allu = os.environ.get('M2CDIFF_ALL') == '1'   # default: only units the two translators emit differently
os.makedirs(os.path.join(out, 'src'), exist_ok=True)
for u in units:
    sa, sb = (open(os.path.join(d, u)).read() for d in (adir, bdir))
    if sa.startswith('#error') or sb.startswith('#error') or '\n#error' in sa or '\n#error' in sb: skipped += 1; continue
    if sa == sb and not allu: ident += 1; continue   # byte-identical translation: nothing to compare
    # a translator that trims frame[] (mips2c B55-R) must not move the frame: both variants push the larger size,
    # so frame addresses (r_sp values stored, published, passed) stay identical
    fsz = iter(FRAME.findall(sa))
    sb = FRAME.sub(lambda m: f'u8 frame[{max(int(m.group(1)), int(next(fsz, 0)))}] __attribute__((aligned(16)));', sb)
    ra, da = rewrite(sa); rb, db = rewrite(sb)
    # same functions and return types; the parameter lists may differ by a class-wise prefix (a patch narrowing a
    # definition to its argument mask): both variants then get the same argument vectors, each its own prefix
    if [(r, n) for r, n, _ in da] != [(r, n) for r, n, _ in db]: raise SystemExit(f'm2cdiff_gen: {u}: function definitions differ between A and B')
    for v, r in (('A', ra), ('B', rb)):
        h = hashlib.md5(r.encode()).hexdigest(); put(os.path.join(out, 'src', h + '.cpp'), r)
        build.append(f'{v} {u} {h} {",".join(n for _, n, _ in da)}')
    # type of each parameter; top-level qualifiers dropped (b18's stack-argument guard declares t0-t3 `volatile u32`:
    # not part of the function type, the run wrappers declare the plain types)
    def plist(params): return [[w for w in x.split() if w not in ('volatile', 'const')][0] for x in params.split(',')] if params.strip() != 'void' else []
    for (rt, n, pa), (_, _, pb) in zip(da, db):
        fns.append((u, n, rt, plist(pa), plist(pb)))

def cid(n): return zlib.crc32(n.encode()) & 0xFFFFFFFF
def tstub(n, rt, a, callee):   # transparent stub of an inlinable callee (M2CDIFF_INLINE)
    tgt, core = INL[callee]
    ii = [k for k, t in enumerate(a) if t == 'u32']; fi = [k for k, t in enumerate(a) if t == 'f32']
    sl = next((x for x in (M.gcc_slots(M.ARGI[:k], M.WIDE.get(callee, set())) for k in range(9)) if len(x) == len(ii)), None)
    if sl is None: raise SystemExit(f'm2cdiff_gen: {n}: {len(ii)} int slots match no argument count of {callee}')
    ps = ', '.join(f'{t} a{k}' for k, t in enumerate(a)) or 'void'
    L = [f'extern "C" {rt} {n}({ps}) {{', '  u64 ' + ', '.join(f'r_{r} = {M.x_entry_val(r)}' for r in M.REGS if r != 'zero') + ';',   # gp: the game's gp (gp-base loads in a core)
         '  u64 hi = 0, lo = 0, hi1 = 0, lo1 = 0; int fcc = 0; f32 acc = 0; (void)hi; (void)lo; (void)hi1; (void)lo1; (void)fcc; (void)acc;',
         '  f32 ' + ', '.join(f'f{k} = 0' for k in range(32)) + ';']
    for (kd, r), k in zip(sl, ii):
        L.append({'one': f'  r_{r} = (u64)(s64)(s32)a{k};', 'lo': f'  r_{r} = (r_{r} & ~0xFFFFFFFFull) | a{k};',
                  'hi': f'  r_{r} = (r_{r} & 0xFFFFFFFFull) | ((u64)a{k} << 32);', 'pad': ''}[kd])
    L += [f'  f{12 + j} = a{k};' for j, k in enumerate(fi)]
    M.KNOWN.clear()
    tgt, core = chain(callee)   # chained thunks: the translator splices them pass by pass; follow to the end
    hi = {}; pre = []
    for mn, o in core:   # lui + addiu/ori of a function start -> &func_X, as the translator folds it (address dummy)
        v = None
        if mn in ('addiu', 'ori') and len(o) == 3 and o[1].strip() in hi and M.FUNCS:
            v = ((hi[o[1].strip()] << 16) + (M.num(o[2]) if mn == 'addiu' else M.num(o[2]) & 0xFFFF)) & 0xFFFFFFFF
        if v in M.FUNCS:
            f = f'func_{v:08X}'; dummies.add(f); pre.append(f'extern "C" void {f}(void);')
            L.append(f'  r_{o[0].strip()} = (u64)(s64)(s32)(u32)(uintptr_t)&{f};')
        else: L.append('  ' + M.simple(mn, list(o)))
        if o: hi.pop(o[0].strip(), None)
        if mn == 'lui': hi[o[0].strip()] = M.num(o[1]) & 0xFFFF
    if tgt:
        # the inlining caller calls G with G's row cut like x_trunc at its site: trailing arguments that are leftovers
        # drop; defined there = what this call passed to F (its non-stale prefix) and what the core writes
        mk = M.MASKS.get(tgt, (8, 8, 1)); wg = M.WIDE.get(tgt, ())
        dn = {r for kd, r in sl} | {f'f{12 + j}' for j in range(len(fi))} | {o[1 if mn == 'mtc1' else 0] for mn, o in core if o and mn not in M.INL_MEM - {'lw', 'lh', 'lhu', 'lb', 'lbu', 'ld', 'lwc1'}}
        gi, gf = mk[0], mk[1]
        while gi > 0 and M.ARGI[gi - 1] not in dn and M.ARGI[gi - 1] not in wg: gi -= 1
        while gf > 0 and f'f{11 + gf}' not in dn: gf -= 1
        mk = (gi, gf); slg = M.gcc_slots(M.ARGI[:gi], wg)
        iv = [{'one': f'(u32)r_{r}', 'lo': f'(u32)r_{r}', 'hi': f'(u32)(r_{r} >> 32)', 'pad': '0u'}[kd] for kd, r in slg]
        fv = [f'f{12 + j}' for j in range(mk[1])]
        if tgt in VIEW: iv, fv = iv[:VIEW[tgt][0]], fv[:VIEW[tgt][1]]
        ap = VIEW[tgt][2] if tgt in VIEW else 1
        L.append(f'  u32 i_[] = {{{", ".join(iv) or "0"}}}; f32 f_[] = {{{", ".join(fv) or "0"}}};')
        call = f'h_call_v(0x{cid(tgt):08X}u, \'{rt[0]}\', i_, {len(iv)}, f_, {len(fv)}, {ap})'
        if tgt in M.KEEPV0 and rt != 'f32':   # G never writes v0: F's v0 is what the core left (MIPS)
            L.append(f'  {call}; return {"(u32)" if rt == "u32" else ""}r_v0;')
        else: L.append({'u32': f'  return (u32){call};', 'u64': f'  return {call};', 'f32': f'  return h_f32({call});'}[rt])
    else: L.append({'u32': '  return (u32)r_v0;', 'u64': '  return r_v0;', 'f32': '  return f0;'}[rt])
    return '\n'.join(pre + L + ['}'])
ARGI8 = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
def slot_regs(wide):   # mips2c.gcc_slots: None = the pad slot before a 64-bit argument that would start at r7
    out = []
    for r in ARGI8:
        if r in wide:
            if len(out) == 3: out.append(None)
            out += [r, r]
        else: out.append(r)
    return out
S = ['#include "m2cdiff_rt.h"', 'extern "C" u64 h_icall_typed(char rt, const u32 *i, int ni, const f32 *f, int nf);', 'extern "C" void *h_resolve_I(unsigned); extern "C" void *h_resolve_F(unsigned); extern "C" void *h_resolve_w_I(unsigned, unsigned, unsigned, unsigned); extern "C" void *h_resolve_w_F(unsigned, unsigned, unsigned, unsigned);']; S_T = set()
if INL: S.append('typedef int8_t s8; typedef uint8_t u8; typedef int16_t s16; typedef uint16_t u16; typedef int32_t s32; typedef int64_t s64;')
for n, (rt, a, callee) in sorted(stubs.items()):
    if callee in INL: S.append(tstub(n, rt, a, callee)); continue
    ii = [f'a{k}' for k, t in enumerate(a) if t == 'u32']; ff = [f'a{k}' for k, t in enumerate(a) if t == 'f32']
    sr = slot_regs(WIDEV.get(callee, ()))   # register of each int parameter slot (a 64-bit argument takes two)
    if S1:   # E1: a site drops trailing leftovers (x_trunc): unspecified there, as an XGI / XGF argument
        ii += [XGIV] * (len(sr) - len(ii)); ff += [XGFV] * (8 - len(ff))
    c3 = COL3.get(VNAME.get(callee, callee))
    if c3 is not None:   # M2CDIFF_MAYDEF: only what the callee (or a call it forwards to) reads, within its VIEW row
        vi, vf = VIEW[callee][:2] if callee in VIEW else (8, 8)
        ii = [x for k, x in enumerate(ii) if k < len(sr) and sr[k] is not None and ARGI8.index(sr[k]) < vi and c3 >> ARGI8.index(sr[k]) & 1]
        ff = [x for k, x in enumerate(ff) if k < vf and c3 >> (8 + k) & 1]
    elif callee in VIEW: ii, ff = ii[:VIEW[callee][0]], ff[:VIEW[callee][1]]
    ps = ', '.join(f'{t} a{k}' for k, t in enumerate(a)) or 'void'
    iv = f'u32 i_[] = {{{", ".join(ii)}}};' if ii else 'u32 *i_ = 0;'
    fv = f'f32 f_[] = {{{", ".join(ff)}}};' if ff else 'f32 *f_ = 0;'
    ap = VIEW[callee][2] if callee in VIEW else 1
    call = f'h_call_v(0x{cid(callee):08X}u, \'{rt[0]}\', i_, {len(ii)}, f_, {len(ff)}, {ap})'
    ret = {'u32': f'return (u32){call};', 'u64': f'return {call};', 'f32': f'return h_f32({call});'}[rt]
    S.append(f'extern "C" {rt} {n}({ps}) {{ {iv} {fv} {ret} }}')
for n in sorted(dummies): S.append(f'extern "C" void {n}(void) {{ h_dummy(0x{cid(n):08X}u); }}')
for n, (rt, a, w) in sorted(tres.items()):   # typed computed-call thunks (h_icall_typed applies M2CDIFF_INDMASK)
    t = 'HT_' + n.split('_', 1)[1]
    ii = [f'a{k}' for k, x in enumerate(a) if x == 'u32']; ff = [f'a{k}' for k, x in enumerate(a) if x == 'f32']
    if S1: ii += [XGIV] * (8 - len(ii)); ff += [XGFV] * (8 - len(ff))   # dropped leftovers (E1), as the direct stubs
    ps = ', '.join(f'{x} a{k}' for k, x in enumerate(a)) or 'void'
    call = f"h_icall_typed('{rt[0]}', i_, {len(ii)}, f_, {len(ff)})"
    ret = {'u32': f'return (u32){call};', 'u64': f'return {call};', 'f32': f'return h_f32({call});'}[rt]
    if t not in S_T:
        S_T.add(t); S.append(f'extern "C" {rt} {t}({ps}) {{ u32 i_[] = {{{", ".join(ii) or "0"}}}; f32 f_[] = {{{", ".join(ff) or "0"}}}; {ret} }}')
    fk = 'F' if rt == 'f32' else 'I'
    if w: S.append(f'extern "C" void *{n}(unsigned a, unsigned x, unsigned y, unsigned z) {{ h_resolve_w_{fk}(a, x, y, z); return (void *){t}; }}')
    else: S.append(f'extern "C" void *{n}(unsigned a) {{ h_resolve_{fk}(a); return (void *){t}; }}')
put(os.path.join(out, 'stubs.cpp'), '\n'.join(S) + '\n')
put(os.path.join(out, 'build.txt'), '\n'.join(build) + '\n')
T = ['#include "m2cdiff_rt.h"']
for k, (u, n, rt, pa, pb) in enumerate(fns):
    for v, p in (('A', pa), ('B', pb)):
        args = []; ni = nf = 0
        for t in p:
            if t == 'u32': args.append(f'i[{ni}]'); ni += 1
            else: args.append(f'f[{nf}]'); nf += 1
        T.append(f'extern "C" {rt} {v}_{n}({", ".join(p) or "void"});')
        T.append(f'static void w{v}{k}(const u32 *i, const f32 *f) {{ (void)i; (void)f; h_ret({v}_{n}({", ".join(args)})); }}')
T.append('const HFn h_fns[] = {')
for k, (u, n, rt, pa, pb) in enumerate(fns):
    T.append(f'  {{"{u}:{n}", \'{rt[0]}\', {max(pa.count("u32"), pb.count("u32"))}, {max(pa.count("f32"), pb.count("f32"))}, wA{k}, wB{k}}},')
T.append('};')
T.append(f'const int h_nfns = {len(fns)};')
put(os.path.join(out, 'tab.cpp'), '\n'.join(T) + '\n')
same = sum(1 for k in range(0, len(build), 2) if build[k].split()[2] == build[k + 1].split()[2])
print(f'm2cdiff_gen: {len(units)} units: {ident} translated byte-identically (not run; M2CDIFF_ALL=1 runs them), '
      f'{skipped} #error; {len(build) // 2} units / {len(fns)} functions compared ({len(build) // 2 - same} differ after '
      f'the harness rewrite), {len(stubs)} call stubs ({sum(1 for v in stubs.values() if v[2] in VIEW)} callee-view), '
      f'{len(dummies)} address dummies')
