#!/usr/bin/env python3
"""Resolve the link closure of retained decomp functions for the SH-4 build.
usage: gamelink.py ROOT_SYMBOL... -> build/game/{obj/*.o, objs.list, syms.ld, stubs.c, report.txt}
Undefined func refs -> decomp file by address; D_XXXXXXXX -> absolute symbol (PS2 data window, see dc_psmem.h);
SDK refs -> src/game/sdk_map.txt aliases; anything unresolved -> trap stub (reported, prints and halts)."""
import array, functools, hashlib, os, pickle, re, subprocess, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mwmangle
import abiwidth, unitcc
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(HERE); REPO = os.path.dirname(os.path.dirname(PORT))
SRC = os.path.join(REPO, 'src'); OUT = os.path.join(PORT, 'build', 'game')
# Keys, stamps and caches spell paths relative to REPO, so a tree seeded with another tree's build/ (deck.sh DECK_TREE,
# a laptop worktree) hits its objects instead of recompiling everything (Deck w0: 24,872 compiles). OLD_ROOTS: the
# absolute spellings used before (this tree, and the main checkout a Claude worktree / Deck worktree tree is seeded
# from); keys and stamps in that form are migrated once without a compile. Remove with the next OBJ_RECIPE bump.
MAIN_REPO = REPO.split(os.sep + os.path.join('.claude', 'worktrees') + os.sep)[0]
OLD_ROOTS = sorted({REPO, MAIN_REPO})
def _rp(s, root=''):   # s with this tree's REPO prefix spelled relative ('') or as `root`
    return s.replace(REPO + os.sep, root + os.sep if root else '')
def _reroot(d):   # a path-keyed cache copied from another tree (seeded build/): keys respelled for this tree
    tag = os.sep + os.path.join('ports', 'dreamcast') + os.sep
    k0 = next((k for k in d if isinstance(k, str) and tag in k), None)
    root = k0[:k0.index(tag)] if k0 else REPO
    if root == REPO: return d
    return {(REPO + k[len(root):] if isinstance(k, str) and k.startswith(root + os.sep) else k): v for k, v in d.items()}
BIN2ASM = os.environ.get('GAMELINK_BIN2ASM', '1') == '1'
VTCSV = os.path.join(PORT, 'src', 'game', 'mw_vtables.csv')
ARGMASK = os.path.join(PORT, 'build', 'game', 'argmask.txt')
ARGMASK_EFF = os.path.join(PORT, 'build', 'game', 'argmask_eff.txt')   # argmask.txt + link decisions (mips2c input)
# Natively defined callees for argmask.py's ARGMASK_FIXED (i30): `func_X ni nf` = the effective row of every address the
# link defines by a decomp C/C++ function with a 32-bit scalar prototype (native_proto) or by an SDK alias with one
# (sdk_proto). What runs there reads only that row, so translated callers' liveness stops at it instead of following
# the MIPS body (computed jalr -> 8+8). Warm start: written from this link, read by the next argmask run; a row the
# current link no longer backs (address now linked otherwise, wider row) forces an immediate argmask rerun.
ARGMASK_FIXED_TXT = os.path.join(PORT, 'build', 'game', 'argmask_fixed.txt')
MAYDEF = os.path.join(PORT, 'build', 'game', 'maydef.txt')   # argmask may-def summaries: mips2c kills stale call arguments (build-xlate/REVIEW.md X3)
VSITES = os.path.join(PORT, 'build', 'game', 'vsites.txt')   # argmask vtable-slot jalr sites + slot members (B53-A)
NOSP = os.path.join(PORT, 'build', 'game', 'nosp.txt')       # slot jalr sites no member reads dc_mips_argsp at (mips2c)
DEVIRT = os.path.join(PORT, 'build', 'game', 'devirt.txt')   # slot jalr sites with a predicted target (mips2c, B55-D)
INLINE = os.path.join(PORT, 'build', 'game', 'inline.txt')   # tiny translated leaves / tail-call thunks (mips2c, B56-L)
HOTIND = os.path.join(PORT, 'src', 'game', 'hot_indirect.txt')   # functions with hot computed calls (mips2c, B56-I)
# decomp units compiled with -finline-stringops=memcpy (i27): their only memcpy calls are GCC block moves of aligned
# structs (-Os emits a libcall for any copy over 8 bytes on SH-4: memcpy wrap + newlib per 16-byte copy); the flag
# expands them inline. Listed only after checking the unit makes no explicit memcpy / memmove call (those would become
# inline byte loops). Format: unit basename per line, # comments.
INLINE_MEMCPY_TXT = os.path.join(PORT, 'src', 'game', 'inline_memcpy.txt')
INLINE_MEMCPY = {l.split('#')[0].strip() for l in open(INLINE_MEMCPY_TXT)} - {''} if os.path.exists(INLINE_MEMCPY_TXT) else set()
# EE 128-bit integer (quadword) types: no TImode on SH-4 -> 16-byte aligned value type (compile_one). Used only for
# zero-fill / copy of 16-byte GS/VIF packet words: same size, alignment and semantics. i27: assignment copies the two
# halves (inline 32-bit moves; the implicit one was a 16-byte block move, at -Os a memcpy call: g67 DR func_00537D40 /
# 00536A40 / 00523300 packet copies). Same bytes: two aligned 16-byte objects are the same or disjoint. Copy
# construction stays trivial (no change to how a value is passed or returned). Units carrying the rewrite depend on
# ti_stamp() (these texts), so a change here recompiles just them.
TI_Q128 = ('struct __attribute__((aligned(16))) dc_q128 { unsigned long long lo, hi; dc_q128() {} '
           'dc_q128(long long v) : lo(v), hi(v < 0 ? ~0ull : 0) {} '
           'dc_q128 &operator=(const dc_q128 &o) { lo = o.lo; hi = o.hi; return *this; } };\n')
TI_STRUCT = ('struct __attribute__((aligned(16))) {0} {{ unsigned long long lo, hi; {0}() {{}} '
             '{0}(long long v) : lo(v), hi(v < 0 ? ~0ull : 0) {{}} '
             '{0} &operator=(const {0} &o) {{ lo = o.lo; hi = o.hi; return *this; }} }};')
# Bump when compile flags / objcopy post-processing / source transforms change: all cached objects rebuild.
OBJ_RECIPE = '2026-12-20.3'   # .20.3: E1 guard (units holding an argument register across a call), ldr/ldl pair own-liveness; .20.2: E2 tail calls; .20.1: E1 call-leftover rule (may-def file column 3; every translated unit changes); .13.1: .13.1: full rebuild for the X1-X10 translator batch (unit cache key under audit); .1 08: -ffp-contract=off, mips2c units -fno-math-errno (EE float semantics: docs/ABI_AUDIT.md section 17), .2: -fno-optimize-sibling-calls (sibcalls wrote callers' unreserved stack-arg area: docs/COMPATIBILITY.md), .1: -Os (RAM: -18% translated code; 16 KiB I-cache), .2 06: hw register rewrite, sync barrier, __int128
JOBS = int(os.environ.get('GAMELINK_JOBS', '8'))   # parallel compile workers
CXX = os.environ.get('KOS_CCPLUS', 'kos-c++')
MWRET = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'build', 'mwret.so')
# units with a function in src/mem/blocks.txt: blocks no traced frame ran go behind the others (tools/gccplugin/blkpack.cc)
BLKPACK = os.path.join(PORT, 'build', 'blkpack.so'); BLOCKS = os.path.join(PORT, 'src', 'mem', 'blocks.txt')
def blk_idents(n):   # the identifiers of an nm name that the unit's source must spell (mangled names: every part)
    n = n[1:] if n[0] == '_' else n
    if not n.startswith('_Z'): return [re.sub(r'__gcc$', '', n)]
    r, i = [], 2
    while i < len(n):
        m = re.match(r'[1-9]\d*', n[i:])
        if not m: i += 1; continue
        i += len(m[0]); r.append(n[i:i + int(m[0])]); i += int(m[0])
    return [x for x in r if x.isidentifier()] or [n]
_BLK = {}
@functools.lru_cache(16)   # unit_input and unit_key ask for the same text, the instances of a family file too
def blk_lines(txt):
    """the lines of blocks.txt that can concern this unit: all identifiers of the name occur in its text"""
    if not _BLK:
        d = {}
        for l in open(BLOCKS):
            if l.strip() and l[0] != '#': ids = blk_idents(l.split()[0]); d.setdefault(ids[-1], []).append((ids, l.strip()))
        _BLK['d'] = d
    w = set(re.findall(r'[A-Za-z_]\w*', txt))
    return tuple(sorted(l for k in w & _BLK['d'].keys() for ids, l in _BLK['d'][k] if w.issuperset(ids)))
# blocks.txt changes with every trace, and each time all 24,800 units were read and rewritten to learn that a few hundred of them have
# other lines. blkwords.pickle: object -> (crc32 of every word of the text it was compiled from, digest of the lines they matched)
BLKW_PATH = os.path.join(PORT, 'build', 'game', 'blkwords.pickle'); _BLKW = None; _BLKC = [None]
def _crcs(txt): return {zlib.crc32(w.encode()) for w in set(re.findall(r'[A-Za-z_]\w*', txt))}
@functools.lru_cache(None)
def _prelude_crcs(): import mips2c; return _crcs(mips2c.PRELUDE)
def blk_words(txt):   # a translation: without the words of the prelude they all begin with (P)
    import mips2c; p = txt.startswith(mips2c.PRELUDE)
    return (b'P' if p else b'-') + array.array('I', sorted(_crcs(txt[len(mips2c.PRELUDE):]) - _prelude_crcs() if p else _crcs(txt))).tobytes()
def blk_digest(words):
    """of the lines of blocks.txt whose identifiers all have their crc among the words (blk_lines' lines, perhaps one more), and the plugin"""
    if _BLKC[0] is None:
        d = {}
        for l in open(BLOCKS):
            if l.strip() and l[0] != '#': ids = [zlib.crc32(x.encode()) for x in blk_idents(l.split()[0])]; d.setdefault(ids[-1], []).append((ids, l.strip()))
        _BLKC[0] = d, _files_sha([os.path.join(HERE, 'gccplugin', 'blkpack.cc')]) + str(os.path.exists(BLKPACK) and os.path.getsize(BLKPACK) > 0)
    d, plug = _BLKC[0]; w = set(array.array('I', words[1:])) | (_prelude_crcs() if words[:1] == b'P' else set())
    return hashlib.sha1('\n'.join([plug] + sorted(l for k in w & d.keys() for ids, l in d[k] if w.issuperset(ids))).encode()).digest()
def blkw():
    global _BLKW
    if _BLKW is None:
        try: _BLKW = pickle.load(open(BLKW_PATH, 'rb'))
        except Exception: _BLKW = {}
    return _BLKW
# port include dir first: src/game/include/common.h wraps the decomp header with PS2 EABI 64-bit alignment
XARGS_H = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'src', 'game', 'include', 'xargs.h')
COMMON_WRAP = os.path.join(PORT, 'src', 'game', 'include', 'common.h')
os.environ.setdefault('MWRET_LAYOUT_EXT', os.path.join(PORT, 'src', 'game', 'layout_extent.txt'))   # mwret layout check (ABI audit 12)
# mips2c build variables (Makefile TRACE / ARGSP): their output depends on them, so translated units key on this file
os.environ.setdefault('MIPS2C_TRACE', '1'); os.environ.setdefault('MIPS2C_ARGSP', 'sel')
M2C_CFG = os.path.join(PORT, 'build', 'game', 'mips2c_cfg.txt')
XARGS_MAP = dict(re.findall(r'^#define (\w+) (\w+__gcc)\b', open(XARGS_H).read(), re.M))
XARGS_NAMES = list(XARGS_MAP)   # func_X or the name a unit is linked under (ABI audit section 26)
DECOMP_FLAGS = ['-fsanitize=unreachable', '-fsanitize-trap=unreachable', '-fno-weak', '-fno-lifetime-dse', '-fno-delete-null-pointer-checks', '-fwrapv', '-fwrapv-pointer', '-fno-aggressive-loop-optimizations', '-fno-store-merging']   # -fno-weak: decomp TUs redeclare same-named inline helpers/classes with file-specific bodies and
# layouts (e.g. 8 different inline inst() singletons); weak/COMDAT linkage merged them across files (0xD8640 wrote a mode id
# into the TMainTask root list). Each TU keeps its own copy, as MW inlined them per function.   # decomp units only (see compile()); in rewrite.stamp
# -fwrapv / -fno-aggressive-loop-optimizations (2026-12-20, same class: GCC exploiting UB MW never exploited): signed
# overflow wraps as on the EE, and loops over the decomp's per-file padded arrays (often declared shorter than the
# original object, e.g. [1] tails) keep every exit test instead of being bounded by the declared array length.
# -fno-lifetime-dse: GCC treats an object's storage as dead before its constructor and after its destructor, so stores
# made there are removed. MW keeps them and the game relies on them: Havok's class operator new writes
# m_memSizeAndFlags into the block before the constructor (func_001FB590: `sh 0x14, 4(v0)` after func_00552A30; GCC
# dropped it when the constructor was inline, the phantom shape kept the block's stale word 0xF490 as its size and
# hkBaseObject's delete sent a 0x20-byte pool block to the game heap free: DR FAULT pc func_000D57A0+0x18 tea 0x14 at
# the first CEventCollision release); destructors write fields that are read after the object is freed
# (CPhantomUnit: `while (r->h6 > 0) rel(r)` re-reads the count of the just deleted object).
# -fno-delete-null-pointer-checks: MW keeps every null test, also after a dereference and on `this` (`beqz s2` at the
# top of each MW destructor); address 0 is readable on the PS2, so a deref before the test proves nothing there.
# -fwrapv-pointer: pointer arithmetic wraps too (`p + n < p` is a real test on the EE; GCC folds it to `n < 0`).
# -fno-store-merging: GCC fuses adjacent narrow stores into one wide store whenever the DECLARED type promises the wider
# alignment (`s->a = 1; s->b = 2;` on two u16 fields -> one mov.l). MW stores each field as written, so the original
# never needed more than each field's own alignment, and the per-file decomp layouts (fields widened or added by the
# decompiler) do not prove more (a 2-aligned object would take an SH-4 address error). Shift counts, bool bytes:
# tools/gccplugin/mwret.cc (MW semantics, docs/COMPATIBILITY.md); polling loads: tools/mips2c.py poll_loads.
# -ffp-contract=off: no FMAC (fused, one rounding) for a*b+c; the EE rounds the product first (MADD.S, MUL.S + ADD.S),
# as the VU code already is (Makefile VU_CFLAGS). docs/ABI_AUDIT.md section 17.
# Tail calls (jmp): only from a function without stack arguments (docs/COMPATIBILITY.md). Decomp units and natives: mwret.cc refuses
# the others; a translated unit has one function, whose stack parameters are the `volatile` ones (STACK_PARAM_RX): switched off whole.
STACK_PARAM_RX = re.compile(r'^extern "C" \w+ \w+\([^)\n]*\bvolatile [^)\n]*\) \{', re.M)
FLAGS = ['-c', '-Os', '-ffp-contract=off', '-fno-exceptions', '-fno-rtti', '-fno-strict-aliasing', '-w',
         '-I' + os.path.dirname(COMMON_WRAP), '-I' + os.path.join(REPO, 'include')]
# mips2c units only: -fno-math-errno inlines FSQRT for sqrt.s / vsqrt / dc_ee_rsqrtf instead of calling newlib's software
# sqrtf (~37.6 k calls per boot). mips2c always emits sqrtf(fabsf(x)), so errno was never set; the result is the same bit
# for bit under FPSCR RM=01 (tests/audit/fpsem sqrt_eq), except a denormal operand: FSQRT (DN=1) gives 0, as the EE.
# Decomp units keep the call: their sqrtf goes through __wrap_sqrtf (the fabsf), which an inline FSQRT would bypass.
# -mno-ieee: an EE compare has no unordered result (no NaN); -mieee only changes `<=` / `>=` on NaN operands (two fcmp
# + branch per c.le.s instead of one). The FPU probe (build-abi/fpsem b18 boot: cmp_nan 3,285 events at 2 pcs) found the
# only translated NaN compare in func_002896A0, whose compares are all `<` / `==` (identical code either way); the other
# is decomp (not compiled with these flags). build-xlate/REVIEW.md B53-F.
# -fno-caller-saves -fira-loop-pressure (B55-G): translated functions keep many MIPS registers live across calls; with
# caller-saves IRA parks them in call-clobbered registers and saves / restores them around every call (r15 traffic).
# 150 translated units: .text -1.1%, fewer r15 operands (build-xlate/REVIEW.md Round 4). Code generation only.
# -frename-registers: the last scheduling pass finds more pairs for the two pipes when neighbours do not reuse one register. 120 hot
# units, blocks weighted by the t18 traces: -2.0 % issue + latency cycles, .text -0.4 %. Code generation only. It changes the flow
# graph of one unit in eight (fewer merged tails): src/mem/blocks.txt has to be written from a build that has it.
M2C_FLAGS = ['-fno-math-errno', '-mno-ieee', '-fno-caller-saves', '-fira-loop-pressure', '-frename-registers']
# raw 64-bit types in decomp sources -> the 8-byte-aligned typedefs (struct layout = MW PS2 EABI; see COMMON_WRAP)
W64 = ((re.compile(r'\bunsigned\s+long\s+long(?:\s+int)?\b'), 'u64'), (re.compile(r'\b(?:signed\s+)?long\s+long(?:\s+int)?\b'), 's64'),
       (re.compile(r'\b(?<!long )double\b'), 'f64'))
# MWCC PS2 `long` is 64-bit, 8-aligned (measured with the matched compiler: sizeof(long) = 8, {long; long; int} = 0x18,
# long++ = ld/daddiu/sd; boost sp_counted_base: use @0, weak @8, vptr @0x10); GCC SH-4 long is 32-bit. Every `long` that
# names storage or a value of the program -> s64/u64: members, globals, locals (for / if / while declarations
# included), pointer and reference targets anywhere (`long*` parameters, `(long*)p`, `long&`), casts (`(long)x`,
# `static_cast<long>`), sizeof / alignof / decltype operands. Only BY-VALUE parameter and return declarators stay
# 32-bit: MW passes/returns a long in ONE register, the slot an int uses (per-file prototypes mix long and int), while
# GCC would give s64 two slots and shift every later argument (func_00288120(self, d, long a2, ...) regression).
# Casts and pointers used to stay 32-bit as well (every token inside parentheses was skipped): boost refcount stores
# `*(long*)c = 1; *(long*)(c + 8) = 1;` (0x33ED40, 0x40D3B0, 0x215E40, 0x481080, 0x4828A0; original `sd`) left the high
# words of use_count_ / weak_count_ as heap garbage -> counts never reach 0 (ABI audit 2026-12-20 F1-long-cast-refcount).
LONG_RX = re.compile(r'\b(unsigned\s+|signed\s+)?long(?:\s+int)?\b(?!\s+(?:long|double)\b)')
FNDECL_RX = re.compile(r'[\s*&]*(?:[A-Za-z_][\w:~]*\s*)\(')
LONG_STMT_KW = {'sizeof', 'alignof', '__alignof__', '_Alignof', 'decltype', 'typeof', '__typeof__', 'for', 'if', 'while', 'switch'}
LONG_EXPR_KW = {'return', 'case', 'else', 'do', 'throw', 'new', 'delete', 'sizeof', 'alignof', '__alignof__', '_Alignof'}
def long_kind(clean, m, depth, opens):
    """How long64() treats one `long` token: 'ret' / 'param' (by-value declarators: stay 32-bit), 'template' (a
    template argument other than a cast's: left alone), else the 64-bit context ('storage', 'ptr', 'cast', 'stmt')."""
    s, e = m.start(), m.end()
    if re.match(r'\s*[*&]', clean[e:e + 8]): return 'ptr'
    before = clean[max(0, s - 40):s]
    if re.search(r'_cast\s*<\s*$', before): return 'cast'
    if re.search(r'<\s*$', before): return 'template'
    if depth[s] == 0: return 'ret' if FNDECL_RX.match(clean, e) else 'storage'
    op = opens[s]                                   # innermost unclosed '(' before the token
    pm = re.search(r'([A-Za-z_@][\w@]*|[)\]>])\s*$', clean[max(0, op - 40):op])   # @: family template names
    prev = pm.group(1) if pm else ''
    if prev in LONG_STMT_KW: return 'stmt'
    fn = bool(prev) and prev not in LONG_EXPR_KW    # `f(long a)`, `(*fp)(long)`, `g<T>(long)`: a parameter list
    if not fn and not clean[op + 1:s].strip() and re.match(r'\s*\)', clean[e:e + 8]): return 'cast'   # `(long)x`
    return 'param' if fn else 'stmt'
def long64(txt):
    clean = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', lambda m: ' ' * len(m.group(0)), txt, flags=re.S)
    depth = [0] * (len(clean) + 1); opens = [-1] * (len(clean) + 1); d = 0; st = []
    for i, c in enumerate(clean):
        depth[i] = d; opens[i] = st[-1] if st else -1
        if c == '(': d += 1; st.append(i)
        elif c == ')': d -= 1; st and st.pop()
    out = []; last = 0; n = 0
    for m in LONG_RX.finditer(clean):
        if long_kind(clean, m, depth, opens) in ('ret', 'param', 'template'): continue
        out.append(txt[last:m.start()]); out.append('u64' if m.group(1) and m.group(1).startswith('unsigned') else 's64')
        last = m.end(); n += 1
    out.append(txt[last:])
    return ''.join(out), n
# MW base-class tail padding (docs/ABI_AUDIT.md section 13; tools/audit/tailpad.py measures it): GCC (Itanium ABI) starts a
# derived class's first own field at the non-POD base's data size (dsize), mwccps2 at sizeof(base). boost sp_counted_impl_p:
# base {s64 use, s64 weak, __mwvp} dsize 0x14 / sizeof 0x18 -> GCC px_ @0x14 + new(0x18), MW px_ @0x18 + new(0x20); the original
# dispose deletes the word past the GCC block. Each `struct|class N : B... {` gets an unnamed zero-width bit-field of a type
# aligned to alignof(B) (not a member: aggregates, emptiness, standard-layout unchanged) -> next field at sizeof(B).
TP_HEAD = re.compile(r'\b(struct|class)\s+((?:__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)\s*|alignas\s*\([^()]*\)\s*)*)'
                     r'([A-Za-z_]\w*)\s*(<(?:[^<>{};]|<(?:[^<>{};]|<[^<>{};]*>)*>)*>)?\s*(?:final\s*)?:(?!:)([^{};]*)\{')
TP_STRIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def tp_bases(clause):
    """base-clause text -> list of base type names, or None (virtual base / unparseable)."""
    out = []; d = 0; cur = ''
    for c in clause + ',':
        if c in '<(': d += 1
        elif c in '>)': d -= 1
        if c == ',' and d == 0:
            b = re.sub(r'\b(public|private|protected)\b', ' ', cur).strip()
            if not b or re.search(r'\bvirtual\b', b) or '...' in b: return None
            out.append(b); cur = ''
        else: cur += c
    return out if d == 0 else None


def tailpad(txt):
    """MW layout: a derived class's first own field at sizeof(base) (no Itanium tail-padding reuse); see module doc."""
    clean = TP_STRIP.sub(lambda m: ' ' * len(m.group(0)), txt)
    out = []; last = 0; n = 0
    for m in TP_HEAD.finditer(clean):
        if re.search(r'\benum\s*$', clean[max(0, m.start() - 12):m.start()]): continue
        if 'packed' in m.group(2) or 'packed' in m.group(5): continue
        bases = tp_bases(m.group(5))
        if not bases: continue
        al = [f'__alignof__({b})' for b in bases]
        ex = al[0]
        for a in al[1:]: ex = f'({ex} > {a} ? {ex} : {a})'
        out.append(txt[last:m.end()])
        out.append(f' typedef char __attribute__((aligned({ex}))) __mw_tpt; __mw_tpt : 0; ')
        last = m.end(); n += 1
    out.append(txt[last:])
    return ''.join(out), n
# MW record-layout rules besides tail padding (docs/ABI_AUDIT.md section 14; tools/audit/recdiff.py compares every
# linked unit's records under both compilers): mwccps2 ignores #pragma pack(push/pop) and record-level packed, gives
# a record of only zero-length arrays 1 byte, aligns long double to 8 and honours #pragma enumsalwaysint off.
RL_STRIP = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
RL_PRAGMA = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+pack[ \t]*\([ \t]*(?:push|pop)\b[^\n]*', re.M)   # push / pop forms only
RL_PACKED = re.compile(r'__attribute__\s*\(\(\s*(?:__packed__|packed)\s*\)\)')
RL_BODY = re.compile(r'\b(?:struct|union|class)\b[^;{}()]*\{([^{}]*)\}')
RL_ZFIELD = re.compile(r'^\s*[A-Za-z_][\w:]*(?:\s+[A-Za-z_][\w:]*)*[\s*]*\b\w+\s*\[\s*0(?:x0*)?\s*\]\s*$')
RL_LDBL = re.compile(r'\blong\s+double\b')   # MW: 8 bytes, 8-aligned; GCC SH-4: 8 bytes, 4-aligned
RL_EAI = re.compile(r'^[ \t]*#[ \t]*pragma[ \t]+enumsalwaysint[ \t]+(on|off|reset)\b', re.M)   # MW: off = smallest-type enums
RL_ENUM = re.compile(r'\benum\b[^;{}()]*\{[^{}]*\}')
RL_REC = re.compile(r'\b(struct|class|union)\s+(\w+)\s*(:[^;{}()]*)?\{([^{}]*)\}')   # named record definitions (no parens in the head)
RL_PUSH = re.compile(r'\bpush\s*,\s*(\d+)\s*\)')
RL_FTYPES = {**dict.fromkeys(('char', 'signed char', 'unsigned char', 'u8', 's8', 'bool'), 1),
             **dict.fromkeys(('short', 'short int', 'signed short', 'unsigned short', 'unsigned short int', 'u16', 's16'), 2),
             **dict.fromkeys(('int', 'signed', 'signed int', 'unsigned', 'unsigned int', 'u32', 's32', 'f32', 'float'), 4),
             **dict.fromkeys(('u64', 's64', 'f64', 'double'), 8)}   # GCC text after W64 / long64: every 64-bit type is 8-aligned
RL_FIELD = re.compile(r'^\s*((?:const\s+|volatile\s+)*[A-Za-z_]\w*(?:\s+[A-Za-z_]\w*)*?)\s*(\**)\s*\b(\w+)\s*((?:\[\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\]\s*)*)$')


def rl_layout(fields, pack):
    """[(size, align, member_packed)] -> (offsets, size) with fields aligned to min(align, pack) (pack None: natural)"""
    off = 0; al = 1; offs = []
    for sz, a, mp in fields:
        fa = 1 if mp else a
        if pack: fa = min(fa, pack)
        off = -(-off // fa) * fa; offs.append(off); off += sz; al = max(al, fa)
    return offs, -(-off // al) * al


def rl_invisible(clean, m, pack):
    """RL_REC match m: packing (pack N) leaves its offsets and size unchanged and the type is only used through pointers"""
    if m.group(1) == 'union' or m.group(3): return False
    fields = []
    for part in m.group(4).split(';')[:-1]:
        if not part.strip(): continue
        mp = bool(RL_PACKED.search(part)); f = RL_FIELD.match(RL_PACKED.sub(' ', part))
        if not f or re.search(r'\b(?:static|typedef|public|private|protected)\b', part): return False
        if f.group(2): sz = 4
        else:
            sz = RL_FTYPES.get(' '.join(re.sub(r'\b(?:const|volatile)\b', ' ', f.group(1)).split()))
            if sz is None: return False
        a = sz
        for d in re.findall(r'\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]', f.group(4)): sz *= int(d, 0)
        fields.append((sz, a, mp))
    if not fields or rl_layout(fields, None) != rl_layout(fields, pack): return False
    for u in re.finditer(r'\b' + m.group(2) + r'\b', clean):
        if m.start() <= u.start() < m.end(): continue
        if re.match(r'\s*\*', clean[u.end():]): continue   # pointer use
        if re.search(r'\b(?:struct|class)\s*$', clean[:u.start()]) and re.match(r'\s*;', clean[u.end():]): continue   # forward declaration
        return False
    return True


DSYM = re.compile(r'\bD_([0-9A-F]{8})\b')
DSYM_EXT = re.compile(r'\bextern\b(?!\s*"C"\s*\{)[^;{}]*;')
DSYM_NEUTRAL = re.compile(r'(?:\bextern\s*"C"|\bnamespace(?:\s+\w+)?)\s*$')
DSYM_KW = {'return', 'else', 'case', 'goto', 'delete', 'new', 'throw', 'sizeof', 'do', 'typeof', '__typeof__'}
def dsym_abs(txt):
    """Decomp data symbols D_XXXXXXXX -> accesses at their absolute address.

    Every D_ data symbol is an absolute address in the mapped PS2 data window (syms.ld), carved out of the original
    image wherever a matched function referred to it. The original objects are larger: `D_00872C90[8]` IS D_00872C98,
    a loop over `D_0076C440[i]` runs through D_0076C480. GCC treats two distinct declarations as two objects that can
    never overlap (no option or attribute turns that off: -fno-strict-aliasing is type-based only), so it forwards a
    store to one over a store through the other and caches loads (`D_B[0] = 1; D_A[1] = 2; return D_B[0];` returns 1).
    It also keeps a `const`-declared one cached across calls although the game writes it. MW compiled these as plain
    absolute loads and stores. After each `extern` declaration of such a symbol the name becomes
    `(*(__typeof__(D_X) *)0xXu)`: same type, same address, same initialiser-constant, but GCC sees the real addresses
    and disambiguates by offset. Left alone: code addresses (syms.ld binds those to SH-4 functions), addresses outside
    PS2 RAM (hardware: hw_rewrite), and a symbol the unit also declares without `extern` (its own definition, a local
    or class static: data_shadow). -> (text, number of symbols rewritten)"""
    if 'D_' not in txt or 'extern' not in txt: return txt, 0
    t = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), txt, flags=re.S)
    t = re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), t)
    t = re.sub(r'"(?:\\.|[^"\\\n])*"', lambda m: '"' + ' ' * (len(m.group(0)) - 2) + '"' if len(m.group(0)) > 3 else m.group(0), t)   # keep "C"
    exts = []
    for m in DSYM_EXT.finditer(t):
        if not DSYM.search(m.group(0)): continue
        ls = t.rfind('\n', 0, m.start()) + 1
        exts.append((m.start(), m.end(), t[ls:m.start()].lstrip().startswith('#') or t[max(0, ls - 2):ls - 1] == '\\'))
    if not exts: return txt, 0
    inext = bytearray(len(t))
    for s0, e0, _ in exts: inext[s0:e0] = b'\1' * (e0 - s0)
    depth = []; d = 0; neutral = []
    for i, c in enumerate(t):   # brace depth; `extern "C" {` / `namespace X {` do not count
        depth.append(d)
        if c == '{':
            if DSYM_NEUTRAL.search(t, max(0, i - 80), i): neutral.append(True)
            else: neutral.append(False); d += 1
        elif c == '}' and neutral:
            if not neutral.pop(): d -= 1
    bad = {m.group(0) for s0, e0, pp in exts if pp for m in DSYM.finditer(t, s0, e0)}
    for m in DSYM.finditer(t):
        a = int(m.group(1), 16)
        if not TEXT_END <= a < 0x02000000: bad.add(m.group(0)); continue
        if inext[m.start()]: continue
        st = max(t.rfind(';', 0, m.start()), t.rfind('{', 0, m.start()), t.rfind('}', 0, m.start()), t.rfind('\n#', 0, m.start())) + 1
        seg = t[st:m.start()]
        if '#' in seg and seg.lstrip().startswith(('define', 'if', 'elif', 'undef')): bad.add(m.group(0)); continue   # preprocessor line
        if depth[m.start()] == 0:
            if '=' not in seg and '(' not in seg: bad.add(m.group(0))   # the unit's own definition
        else:
            w = re.findall(r'[A-Za-z_]\w*', seg)
            if 'static' in w and re.fullmatch(r'[\w\s\*&:<>,]*', seg) and not (set(w) & DSYM_KW) and re.match(r'\s*(?:\[[^\]]*\]\s*)*[;=,]', t[m.end():m.end() + 40]):
                bad.add(m.group(0))   # a local (static) object of that name
    out = []; pos = 0; done = set()
    for s0, e0, pp in exts:
        names = []
        for m in DSYM.finditer(t, s0, e0):
            if m.group(0) not in bad and m.group(0) not in names: names.append(m.group(0))
        if not names: continue
        out.append(txt[pos:s0])
        out.append('\n' + ''.join(f'#undef {n}\n' for n in names) + txt[s0:e0] + '\n'
                   + ''.join(f'#define {n} (*(__typeof__({n}) *)0x{n[2:]}u)\n' for n in names))
        pos = e0; done.update(names)
    out.append(txt[pos:])
    return ''.join(out), len(done)


def reclayout(txt):
    """MW layout rules besides tail padding: ignored pack pragmas / record-level packed, 1-byte zero-size records,
    8-aligned long double, enumsalwaysint off enums."""
    clean = RL_STRIP.sub(lambda m: ' ' * len(m.group(0)), txt)
    edits = []   # (start, end, replacement)
    recs = list(RL_REC.finditer(clean))
    stack = []   # pack(push[, N]) ... pack(pop) regions: kept when the packing is invisible for every record inside
    for m in RL_PRAGMA.finditer(clean):
        if 'push' in m.group(0): stack.append(m); continue
        if not stack: edits.append((m.start(), m.end(), '')); continue
        p = stack.pop(); n = RL_PUSH.search(p.group(0))
        inside = [r for r in recs if p.end() <= r.start() < m.start()]
        if n and inside and all(rl_invisible(clean, r, int(n.group(1))) for r in inside): continue
        edits += [(p.start(), p.end(), ''), (m.start(), m.end(), '')]
    edits += [(p.start(), p.end(), '') for p in stack]
    for m in RL_PACKED.finditer(clean):
        # record level only: directly after a body's `}` or right after the struct / class / union keyword
        pre = clean[max(0, m.start() - 40):m.start()].rstrip()
        if pre.endswith('}'):
            r = [r for r in recs if r.end() == len(clean[:m.start()].rstrip())]
            if r and rl_invisible(clean, r[0], 1): continue
            edits.append((m.start(), m.end(), ''))
        elif re.search(r'\b(?:struct|class|union)$', pre): edits.append((m.start(), m.end(), ''))
    for m in RL_BODY.finditer(clean):
        parts = [p for p in m.group(1).split(';')]
        fields = [p for p in parts[:-1]]
        if fields and not parts[-1].strip() and all(RL_ZFIELD.match(p) for p in fields) and not re.search(r'\b(?:public|private|protected|static|typedef)\b', m.group(1)):
            edits.append((m.end(1), m.end(1), ' char __mw_z; '))
    for m in RL_LDBL.finditer(clean):
        w64 = re.search(r'#\s*include\s*[<"]common\.h[">]', txt)   # f64 = the 8-aligned double typedef (gamelink W64)
        edits.append((m.start(), m.end(), 'f64' if w64 else 'double __attribute__((__aligned__(8)))'))
    off = []; st = None   # `#pragma enumsalwaysint off` regions: enums get GCC's packed (smallest type), as MW does
    for m in RL_EAI.finditer(clean):
        if m.group(1) == 'off' and st is None: st = m.end()
        elif m.group(1) != 'off' and st is not None: off.append((st, m.start())); st = None
    if st is not None: off.append((st, len(clean)))
    if off:
        for m in RL_ENUM.finditer(clean):
            if any(a <= m.start() < b for a, b in off): edits.append((m.end(), m.end(), ' __attribute__((__packed__))'))
    if not edits: return txt, 0
    out = []; last = 0
    for s, e, r in sorted(edits):
        if s < last: continue
        out.append(txt[last:s]); out.append(r); last = e
    out.append(txt[last:])
    return ''.join(out), len(edits)
SYNC_RE = r'(?:__)?asm(?:__)?\s*(?:volatile\s*|__volatile__\s*)?\(\s*"sync(?:\.[lp])?"\s*\)\s*;'
MARK_RE = re.compile(r'^/\* SLUS_218\.46 0x([0-9A-F]{8})', re.M)
TEXT_LO, TEXT_END = 0x000D0000, 0x006FF200   # original MIPS .text [0xD0000, 0x6FF1E0): words there are code
ADDR_RE = re.compile(r'_([0-9A-F]{8})\.(cpp|c)$')

UNIT_ORDER = os.path.join(PORT, 'src', 'game', 'unit_order.txt')
def index():
    """by_addr: address -> candidate units [(path, family instance or None)], in the order the walk tries them (the
    first that compiles is linked). The walk is sorted and src/game/unit_order.txt fixes the order of the addresses
    with several candidates: os.walk's readdir order differs between filesystems (b56: the laptop and a Deck tree
    ordered 33 of 157 such addresses differently and linked different units at 4 of them)."""
    by_addr = {}
    for d, dirs, fs in os.walk(SRC):
        dirs.sort()
        if os.path.relpath(d, SRC).split(os.sep)[0] == 'templates': continue   # generator inputs (@A0@ placeholders), not units
        for f in sorted(fs):
            m = ADDR_RE.search(f)
            p = os.path.join(d, f)
            if m and '/families' in d and f.endswith('.cpp'):
                # A multi-instance family file is named after its template SEED, which need not be one of its
                # instances (w5_hk_152_008473F0.cpp holds 0x008415D0 and 0x008424B0). Compiled without
                # -DFAMILY_INSTANCE, `#if FAMILY_INSTANCE == 0` is true and the instance-0 body was linked as the seed
                # (0x008473F0: hkClass at 0x828280 never built -> NULL class name, docs/MEMORY_FIT.md section 7).
                t = open(p, errors='replace').read()
                if '#if FAMILY_INSTANCE' in t:
                    marks = [int(mm.group(1), 16) for mm in MARK_RE.finditer(t)]
                    a = int(m.group(1), 16)
                    if a in marks: by_addr.setdefault(a, []).append((p, marks.index(a)))
                    continue   # seed not an instance here: next unit for the address, else the binary translation
            if m: by_addr.setdefault(int(m.group(1), 16), []).append((p, None)); continue
            if '/families' in d and f.endswith('.cpp'):   # multi-instance family files
                t = open(p, errors='replace').read(); per = '#if FAMILY_INSTANCE' in t
                for k, mm in enumerate(MARK_RE.finditer(t)):
                    by_addr.setdefault(int(mm.group(1), 16), []).append((p, k if per else None))
    # unit_order.txt: `ADDR unit[:instance] ...` (paths relative to src/); listed candidates first in the listed order,
    # the others after them in sorted path order (a new multi-candidate address is reported: add it to the file)
    rank = {}
    if os.path.exists(UNIT_ORDER):
        for l in open(UNIT_ORDER):
            l = l.split('#')[0].split()
            if len(l) > 1: rank[int(l[0], 16)] = {c: i for i, c in enumerate(l[1:])}
    unlisted = []
    for a, v in by_addr.items():
        if len(v) < 2: continue
        r = rank.get(a)
        if r is None: unlisted.append(a); continue
        v.sort(key=lambda c: r.get(os.path.relpath(c[0], SRC) + ('' if c[1] is None else f':{c[1]}'), len(r)))   # stable
    if unlisted: print(f'index: {len(unlisted)} addresses with several units not in {os.path.relpath(UNIT_ORDER, PORT)} '
                       f'(sorted path order): ' + ' '.join(f'{a:08X}' for a in sorted(unlisted)[:12]))
    # Dreamcast-side C replacements (src/game/asm_c/<name>_<ADDR>.cpp) take priority over the decomp unit and the
    # binary translation for their address. Each is written to the translated ABI of its address (the prototype mips2c
    # emits) and proven equivalent by a host differential test against the translation of the original: the libgcc
    # fp-bit soft-double entry points (softfp_*: SH-4 double FPU + exact truncation, original fp-bit path outside the
    # middle range; tests/asm_c/run_softfp.sh, build-xlate/REVIEW.md X8).
    oc = os.path.join(PORT, 'src', 'game', 'asm_c')
    for f in sorted(os.listdir(oc)) if os.path.isdir(oc) else ():
        m = ADDR_RE.search(f)
        if m: by_addr.setdefault(int(m.group(1), 16), []).insert(0, (os.path.join(oc, f), None))
    names = {}
    for l in open(os.path.join(REPO, 'config', 'symbols.txt')):
        m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
        if m: names[m.group(1)] = int(m.group(2), 16)
    sdk = {}
    for l in open(os.path.join(PORT, 'src', 'game', 'sdk_map.txt')):
        l = l.split('#')[0].split()
        if len(l) == 2: sdk[int(l[0], 16)] = l[1]
    return by_addr, names, sdk

def addr_of(sym, names):
    m = re.match(r'^(?:func|sym)_([0-9A-F]{8})$', sym)
    return int(m.group(1), 16) if m else names.get(sym)

PMF_RE = re.compile(r'\w\s*::\s*\*')   # pointer-to-member declarator -> mwabi (MW 12-byte pmf layout)

# Build-stage accounting (summary at the end of report.txt): per-tool subprocess count and wall time, cache hits.
import time, threading, collections, json
STAT = collections.defaultdict(lambda: [0, 0.0]); STAT_LOCK = threading.Lock(); T_START = time.time()
_run = subprocess.run
def _timed_run(cmd, *a, **k):
    t = time.time(); r = _run(cmd, *a, **k); dt = time.time() - t
    b0 = os.path.basename(cmd[0]); key = os.path.basename(cmd[1]) if b0.startswith('python') else b0
    with STAT_LOCK: e = STAT[key]; e[0] += 1; e[1] += dt
    return r
subprocess.run = _timed_run
def stat_add(key, dt=0.0):
    with STAT_LOCK: e = STAT[key]; e[0] += 1; e[1] += dt
# Everything a unit costs in Python or starts as a process runs in persistent worker processes: the mips2c translation
# (~10 ms instead of ~200 ms per unit with one Python process each, byte-identical: mips2c.translate_file resets per-file
# state), the text rewrites and the content key (unit_input), the compiler, nm, objcopy. The JOBS threads of this process
# only wait for them. In the threads that work ran one unit at a time (Python's lock): the rewrites of a family file of
# 1.6 MB take 1.7 s, and compile_one asks for them once per instance, 209 times (c24 on the Deck: 1-2.5 units/s for
# 15 minutes with idle compilers). Created on first use, after main() has published MIPS2C_FUNCS / MIPS2C_MASKS in the environment.
_M2C = None; _M2C_LOCK = threading.Lock()
_VTK = [frozenset()]   # vtable addresses (main): obj_info reports the words of an object that are one
def _worker_init(vtk):
    import mips2c; mips2c.pool_init(); mips2c.track_begin(); _VTK[0] = vtk
def _worker_job(fn, a):
    STAT.clear(); r = fn(*a); return r, dict(STAT)
def in_worker(fn, *a):
    """fn(*a) in a worker process; its stage accounting is added to this one's"""
    r, st = m2c_pool().submit(_worker_job, fn, a).result()
    with STAT_LOCK:
        for k, (n, dt) in st.items(): e = STAT[k]; e[0] += n; e[1] += dt
    return r
def run_cmd(cmd):   # in_worker
    r = subprocess.run(cmd, capture_output=True, text=True); return r.returncode, r.stdout, r.stderr
def m2c_pool():   # spawn context: never fork this multi-threaded process
    global _M2C
    with _M2C_LOCK:
        if _M2C is None:
            import multiprocessing
            from concurrent.futures import ProcessPoolExecutor
            _M2C = ProcessPoolExecutor(JOBS, mp_context=multiprocessing.get_context('spawn'), initializer=_worker_init, initargs=(_VTK[0],))
        return _M2C
def reexec():
    """Run this script again in place. The worker pool is shut down first: exec keeps no Python state, so its processes
    (JOBS workers + the resource tracker, ~400 MB) would stay behind for good, waiting on a queue nobody writes."""
    if _M2C is not None: _M2C.shutdown(wait=True)
    from multiprocessing import resource_tracker as rt
    if rt._resource_tracker._pid is not None: rt._resource_tracker._stop()
    sys.stdout.flush(); sys.stderr.flush()
    os.execv(sys.executable, [sys.executable] + sys.argv)
def m2c_job(path, dst):
    import mips2c; return m2c_pool().submit(mips2c.track_job, path, dst)
# Translations kept from link to link. A unit's translation depends on its source, the translator with its fixed tables
# (m2c_static) and the rows of the link's tables it looked up (mips2c._READS). The tables change with every new native
# function and every argmask run, and with them all 11,970 units were translated again, for the same text in nearly all of
# them (c24: 1,558 s of worker time, then as much for the content keys). m2cdep.pickle: relative source path ->
# (source (mtime_ns, size), its sha1, output (mtime_ns, size), records, their digest).
M2CDEP_PATH = os.path.join(OUT, 'm2cdep.pickle'); _M2CDEP = None; _M2CDEP_LOCK = threading.Lock()
def m2c_static():
    """Everything else mips2c reads: its own text, symbols.txt, the hand-written lists, xargs.h, the options"""
    import hashlib
    fs = [os.path.join(HERE, 'mips2c.py'), os.path.join(REPO, 'config', 'symbols.txt'), XARGS_H] + [os.path.join(PORT, 'src', 'game', x) for x in ('wide_indirect.txt', 'fret.txt')]
    files = ('MASKS', 'MAYDEF', 'NOSP', 'DEVIRT', 'INLINE', 'HOTIND', 'FUNCS')   # tables: by row
    return _files_sha(fs) + repr(sorted((k, v) for k, v in os.environ.items() if k.startswith('MIPS2C_') and k[7:] not in files)) + str(mtime(os.path.join(REPO, 'orig', 'SLUS_218.46')) is not None)
def m2c_deps_load():
    """main, after the tables of this link are written: keep the records whose rows all have the values of now"""
    global _M2CDEP
    import pickle, importlib.util
    t = time.time(); st = m2c_static()
    try: k, d = pickle.load(open(M2CDEP_PATH, 'rb'))
    except Exception: k = None
    if k != st: d = {}
    if d:   # a second copy of the module: the tables as the workers load them (mips2c reads the may-def file at import)
        sp = importlib.util.spec_from_file_location('mips2c_rows', os.path.join(HERE, 'mips2c.py')); m = importlib.util.module_from_spec(sp)
        sp.loader.exec_module(m); m.load_tables(); tabs = m.plain_tables()
        val = functools.lru_cache(None)(lambda r: m.row_text(tabs, r)); n = len(d)
        d = {p: e for p, e in d.items() if m.reads_digest(e[3], val) == e[4]}
        print(f'translations: {len(d)} of {n} read no changed row')
    _M2CDEP = [st, d]; stat_add('mips2c records', time.time() - t)
def _stk(p): s = os.stat(p); return s.st_mtime_ns, s.st_size
def _sha(p):
    import hashlib
    with open(p, 'rb') as f: return hashlib.sha1(f.read()).hexdigest()
def m2c_current(path, gen):
    """gen is what mips2c would make of path now"""
    e = _M2CDEP and _M2CDEP[1].get(_rp(path))
    try: return bool(e) and _stk(gen) == e[2] and (_stk(path) == e[0] or _sha(path) == e[1])
    except OSError: return False
def m2c_record(path, gen, k, sha, reads, digest):
    if _M2CDEP is None: return
    with _M2CDEP_LOCK: _M2CDEP[1][_rp(path)] = (k, sha, _stk(gen), reads, digest)
def m2c_deps_save():
    if _M2CDEP is None: return
    import pickle
    with _M2CDEP_LOCK: pickle.dump(_M2CDEP, open(M2CDEP_PATH + '.tmp', 'wb'), 4)
    os.replace(M2CDEP_PATH + '.tmp', M2CDEP_PATH)
# Per-unit source classification, cached across runs keyed on (mtime_ns, size) of the source (saved with the nm cache).
FACTS_PATH = os.path.join(OUT, 'facts.pickle')   # abiwidth.fact: what the sources say
def facts_version():
    import hashlib, inspect
    fs = (native_ret64, scalar_proto, native_proto, argsp_reader, sdk_reads_argsp, fn_heads)
    return hashlib.sha1((_files_sha([abiwidth.__file__]) + ''.join(map(inspect.getsource, fs)) + RET64_RX + repr([sorted(x) for x in (PROTO_INT, PROTO_FLT, PROTO_DROP)]) + MARK_RE.pattern).encode()).hexdigest()
UCC = []   # tools/unitcc.UnitCC of this run (PCH for mips2c units, Steam Deck compile slots); empty: plain local compiles
UCL_PATH = os.path.join(OUT, 'unitclass.pickle'); _UCL = None; XARGS_KEY = '\0'.join(XARGS_NAMES)
FPB_RE = re.compile(rb'func_0068[6-9][0-9A-Fa-f]{3}\b')
FPB_PATH = os.path.join(OUT, 'fpbit_users.pickle')
def fpbit_users(by_addr):
    """Addresses whose first decomp unit (C/C++, not asm) names a function in [0x686000, 0x68A000). Cached per path
    on (mtime_ns, size)."""
    import pickle
    try: cache = pickle.load(open(FPB_PATH, 'rb'))
    except Exception: cache = {}
    out = set(); new = {}
    for a, lst in by_addr.items():
        path = lst[0][0]
        try: st = os.stat(path)
        except OSError: continue
        k = (st.st_mtime_ns, st.st_size); e = cache.get(path)
        if e and e[0] == k: hit = e[1]
        else:
            txt = open(path, 'rb').read()
            hit = '/asm/' not in path and not re.search(rb'^extern "C" asm ', txt, re.M) and any(
                0x686000 <= int(m.group(0)[5:], 16) < 0x68A000 for m in FPB_RE.finditer(txt))
        new[path] = (k, hit)
        if hit and not (0x686000 <= a < 0x68A000): out.add(a)
    if new != cache: pickle.dump(new, open(FPB_PATH + '.tmp', 'wb')); os.replace(FPB_PATH + '.tmp', FPB_PATH)
    return out
RET64_RX = r'\b(?:s64|u64|(?:unsigned\s+|signed\s+)?long\s+long(?:\s+int)?|u?int64_t)\s+'
def native_ret64(src, a, names):
    """The decomp definition of the function at `a` (unit src = (path, family instance)) returns a 64-bit integer:
    GCC SH-4 returns it in r0:r1, so argmask's 64-bit-v0 flag stays valid for it (docs/ABI_AUDIT.md section 11).
    `long` is not one: long64() leaves function return types 32-bit."""
    path, inst = src
    try: t = open(path, errors='replace').read()
    except OSError: return False
    if inst is not None:
        ms = list(MARK_RE.finditer(t))
        if inst < len(ms): t = t[ms[inst].start():ms[inst + 1].start() if inst + 1 < len(ms) else len(t)]
    nm = {f'func_{a:08X}'} | {n for n, v in names.items() if v == a}
    return any(re.search(RET64_RX + r'(?:\w+::)*' + re.escape(n) + r'\s*\(', t) for n in nm)
# Native-prototype argument masks (src/prof/patches/mips2c_codesize.md). argmask rows come from MIPS liveness of the
# ORIGINAL binary, so a decomp callee whose MIPS body reaches a computed jalr gets the full 8+8 row although the GCC
# definition linked for it reads only its declared parameters. The SH-4 ABI puts the k-th int / k-th float parameter
# of ANY declared order where the universal (u32 x8, f32 x8) list puts them (tests/asm_c/abi_prefix_check.py), so a
# translated caller passing min(row, prototype) per class fills every location the callee reads with the same value.
# Only valid while the link really uses that definition for the address: checked after the closure (proto_guard).
PROTO_MASKS = os.environ.get('GAMELINK_PROTO_MASKS', '1') == '1'
PROTO_EXCL = os.path.join(OUT, 'argmask_proto_excl.txt')   # addresses the guard found linked otherwise (persistent)
PROTO_INT = {'s8', 'u8', 's16', 'u16', 's32', 'u32', 'int', 'char', 'short', 'long', 'bool', 'size_t', 'uint', 'u_int'}
PROTO_FLT = {'f32', 'float'}
PROTO_DROP = {'const', 'volatile', 'signed', 'register', 'static', 'inline', '__inline', '__inline__'}
PROTO_INT |= {'uint32_t', 'int32_t', 'uint16_t', 'int16_t', 'uint8_t', 'int8_t', 'uintptr_t', 'intptr_t'}
def scalar_proto(ret, params):
    """(ni, nf) when the return type and every parameter are 32-bit scalars, else None (see native_proto)."""
    def cls(decl, isret):
        if re.search(r'\b(?:double|f64|s64|u64|__int128|u?int64_t)\b|\blong\s+long\b|\.\.\.', decl): return None
        if '*' in decl or '&' in decl or '[' in decl: return 'i'
        toks = [x for x in decl.split() if x not in PROTO_DROP]
        if isret and toks == ['void']: return 'v'
        if not toks: return None
        if toks[0] == 'unsigned': return 'i'
        return 'i' if toks[0] in PROTO_INT else 'f' if toks[0] in PROTO_FLT else None
    if cls(ret, True) is None: return None
    ps = params.strip(); ni = nf = 0
    for d in ([] if ps in ('', 'void') else ps.split(',')):
        c = cls(d, False)
        if c is None: return None
        ni += c == 'i'; nf += c == 'f'
    return (ni, nf) if ni <= 8 and nf <= 8 else None
def native_proto(path, a):
    """(ni, nf) of the one extern "C" definition of func_<a> in the decomp C++ unit `path`, or None unless its return
    type and every parameter are 32-bit scalars: integer types (long included: long64() keeps prototype longs 32-bit),
    pointers, references, arrays, f32 / float. Rejected: struct / class / enum / unknown typedef by value, aggregate
    returns (MW hidden result pointer = first argument), 64-bit types (long long, s64, u64, double, f64), varargs,
    function-pointer declarators, attributes, definitions inside `extern "C" { }` blocks (all simply unmatched)."""
    try: t = open(path, errors='replace').read()
    except OSError: return None
    t = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', t, flags=re.S)
    ms = list(re.finditer(r'extern\s+"C"\s+([\w\s\*&]+?)\bfunc_%08X\s*\(([^()]*)\)\s*\{' % a, t))
    return scalar_proto(ms[0].group(1), ms[0].group(2)) if len(ms) == 1 else None
# SDK aliases (sdk_map.txt) have no argmask row (argmask.py: the original's liveness does not bound the replacement),
# so translated calls to them use the universal 8+8 list. The replacement is native: libc (ISO C prototypes below) or
# a src/platform C definition (same scalar rule). Their rows: the prototype, column 4 = 1 (argsp_reader: an SDK alias
# may read dc_mips_argsp, e.g. dc_sceSifCallRpc arg 9).
PROTO_LIBC = {'strcmp': (2, 0), 'strncmp': (3, 0), 'strcpy': (2, 0), 'strncpy': (3, 0), 'strncat': (3, 0), 'strlen': (1, 0),
              'strchr': (2, 0), 'memset': (3, 0), 'memchr': (3, 0), 'memcmp': (3, 0), 'memcpy': (3, 0), 'memmove': (3, 0),
              'asinf': (0, 1), 'atan2f': (0, 2), 'log10f': (0, 1), 'powf': (0, 2), 'sqrtf': (0, 1), 'sinf': (0, 1), 'cosf': (0, 1)}
_PLAT = {}
def fn_heads(path):
    """(name, what stands before it, parameters) of the C function definitions of a file"""
    t = re.sub(r'/\*.*?\*/|//[^\n]*', ' ', open(path, errors='replace').read(), flags=re.S)
    return re.findall(r'(?m)^[ \t]*((?:[\w\*]+[ \t\*]+)+?)\b(\w+)\s*\(([^()]*)\)\s*\{', t)
def sdk_proto(name):
    if name in PROTO_LIBC: return PROTO_LIBC[name]
    if not _PLAT:
        pd = os.path.join(PORT, 'src', 'platform')
        for f in sorted(os.listdir(pd)):
            if f.endswith('.c'):
                for ret, n, ps in abiwidth.fact(os.path.join(pd, f), 'heads', lambda: fn_heads(os.path.join(pd, f))): _PLAT.setdefault(n, []).append((ret, ps))
    ms = _PLAT.get(name, ())
    if len(ms) != 1 or re.search(r'\bstatic\b', ms[0][0]): return None
    return scalar_proto(*ms[0])
def unit_class(path):
    global _UCL
    import pickle
    st = os.stat(path); k = (st.st_mtime_ns, st.st_size, XARGS_KEY)
    with _NMC_LOCK:
        if _UCL is None:
            try: _UCL = _reroot(pickle.load(open(UCL_PATH, 'rb')))
            except Exception: _UCL = {}
        e = _UCL.get(path)
    if e and e[0] == k: return e[1]
    txt0 = open(path, errors='replace').read()
    is_asm = '/asm/' in path or bool(re.search(r'^extern "C" asm ', txt0, re.M))
    is_mw = not is_asm and ('virtual' in txt0 or bool(PMF_RE.search(txt0)))
    uses_x = '/asm/' not in path and any(n in txt0 for n in XARGS_NAMES)
    with _NMC_LOCK: _UCL[path] = (k, (is_asm, is_mw, uses_x)); _NMC_DIRTY[0] = True
    return is_asm, is_mw, uses_x
def argsp_reader(a, ss, sdk):
    """True when the code linked for address `a` (unit list ss = srcs_for(a)) may read dc_mips_argsp, the caller sp a
    translated call publishes for the callee's EE stack args 9+:
      - SDK aliases: src/platform implementations (dc_sifrpc.c reads arg 9 of sceSifCallRpc through it);
      - no unit: a trap stub (conservative);
      - a native unit (decomp C/C++, asm_c) whose source names dc_mips_argsp.
    A translation reads it only in its entry copy, decided by its own column 4 (mips2c inoffs rule + callee guard).
    GCC-compiled decomp C/C++ never names it: tools/prof/argsp_readers.py checks every decomp / port game source and
    every linked object (readers: translated units and src/platform only). Decomp callers of translated stack-arg
    functions go through dc_xargs.c (xargs.h), which publishes a slot of its own."""
    if a in sdk: return sdk_reads_argsp(sdk[a])
    if not ss: return True
    p = ss[0][0]
    if p.startswith(os.path.join(OUT, 'bin2asm')) or unit_class(p)[0]: return False
    def names_it():
        try: return 'dc_mips_argsp' in open(p, errors='replace').read()
        except OSError: return True
    return abiwidth.fact(p, 'argsp', names_it)
_SDKR = {}
def sdk_reads_argsp(name):
    """An SDK alias's native implementation may read dc_mips_argsp (the translated caller's stack args 9+) only if the
    port source defining it names dc_mips_argsp (file level: dc_sifrpc.c reads arg 9 of sceSifCallRpc; its helpers
    are file-local). A name no port source defines is newlib / KOS code (strcmp, memset, powf, ...), which never names
    it. A port-style name (dc_ / ps2_ / sce / ADXF_) whose definition is not found stays a reader (conservative).
    build-xlate/REVIEW.md B53-A."""
    if not _SDKR:
        for root, _, fs in os.walk(os.path.join(PORT, 'src')):
            for f in fs:
                if not f.endswith(('.c', '.cpp')): continue
                def defs():   # definition headers
                    t = open(os.path.join(root, f), errors='replace').read()
                    return 'dc_mips_argsp' in t, sorted(set(re.findall(r'^(?![\s#/*])[^;\n=]*?\b(\w+)\s*\([^;\n]*$', t, re.M)))
                rd, ns = abiwidth.fact(os.path.join(root, f), 'defines', defs)
                for n in ns: _SDKR.setdefault(n, set()).add(rd)
        _SDKR.setdefault('', set())
    d = _SDKR.get(name)
    if d is None: return name.startswith(('dc_', 'ps2_', 'sce', 'ADXF_'))
    return any(d)
def psdata_img():
    """Raw PS2 data window image [0x600000, 0x9A6980) (tools/make_psdata.py); the disc copy is DCZ1, this one never is."""
    img = open(os.path.join(PORT, 'build', 'psdata.bin'), 'rb').read()
    if len(img) != 0x9A6980 - 0x600000: raise SystemExit(f'gamelink: build/psdata.bin is not the raw data window ({len(img)} bytes, {img[:4]!r})')
    return img
REWRITE_STAMP = os.path.join(OUT, 'rewrite.stamp'); _RW = [None]; _RW_LOCK = threading.Lock()
def rewrite_stamp():
    """File whose mtime changes only when the decomp source-rewrite rules (hw_rewrite, W64, sync) or compile flags change: decomp units
    depend on it, so a rule change re-keys every unit once but recompiles only units whose rewritten text differs."""
    with _RW_LOCK:   # compile workers call it concurrently: one writer
      if _RW[0] is None:
        import inspect, hashlib
        fpf = lambda root: hashlib.sha1((inspect.getsource(hw_rewrite) + inspect.getsource(long64) + inspect.getsource(long_kind) + inspect.getsource(tailpad) + inspect.getsource(reclayout) + inspect.getsource(dsym_abs) + RL_PACKED.pattern + RL_PRAGMA.pattern + RL_ZFIELD.pattern + RL_LDBL.pattern + RL_EAI.pattern + RL_ENUM.pattern + inspect.getsource(tp_bases) + TP_HEAD.pattern + repr([rx.pattern for rx, _ in W64]) + SYNC_RE + repr([_rp(f, root) for f in FLAGS + DECOMP_FLAGS + M2C_FLAGS])).encode()).hexdigest()
        _stamp_write(REWRITE_STAMP, fpf)
        _RW[0] = REWRITE_STAMP
      return _RW[0]
def _stamp_write(p, fpf):
    """Write fingerprint fpf('') to stamp p only when it changed. A stamp holding fpf(root) for an OLD_ROOTS spelling
    describes the same content: rewritten with its mtime kept, so the mtime fast paths stay valid."""
    os.makedirs(OUT, exist_ok=True)
    fp = fpf(''); old = open(p).read() if os.path.exists(p) else None
    if old == fp: return
    st = os.stat(p) if old is not None and any(old == fpf(r) for r in OLD_ROOTS) else None
    t = f'{p}.{threading.get_ident()}.tmp'; open(t, 'w').write(fp); os.replace(t, p)
    if st: os.utime(p, ns=(st.st_atime_ns, st.st_mtime_ns))
_CS = {}; _CS_LOCK = threading.Lock()
def content_stamp(name, files):
    """OUT/<name>.stamp, rewritten (new mtime) only when the CONTENT of `files` changes, like rewrite_stamp. The mtime
    fast paths (compile_one, bin2asm regeneration, vt_slice_changed) compare against it instead of a source file's own
    mtime: a synced source keeps its edit time (rsync -a, deck.sh sync), which can be older than outputs another tree
    built from the previous content (Deck d51 2026-12-13: bin2asm.py / mips2c.py edited 10:41 on the laptop, the Deck
    tree built at 13:08 from the 092f0d44 archive kept 213 pre-X1 bin2asm units and their objects: .cold +1.5 MB)."""
    with _CS_LOCK:
        if name not in _CS:
            p = os.path.join(OUT, name + '.stamp')
            _stamp_write(p, lambda root: _files_sha(files, root))
            _CS[name] = p
        return _CS[name]
def ti_stamp():
    """OUT/ti-rewrite.stamp: new only when the 128-bit rewrite texts (TI_Q128 / TI_STRUCT) change"""
    import hashlib
    with _CS_LOCK:
        if 'ti-rewrite' not in _CS:
            p = os.path.join(OUT, 'ti-rewrite.stamp')
            _stamp_write(p, lambda root: hashlib.sha1((TI_Q128 + TI_STRUCT).encode()).hexdigest())
            _CS['ti-rewrite'] = p
        return _CS['ti-rewrite']
def argmask_fixed_next(fixed_used, fx_used, nat_fix, nat_pr):
    """ARGMASK_FIXED (i30) after a link's eff rows: -> (text to write to argmask_fixed.txt or None, unbacked rows).
    Unbacked: a row the argmask run cut at that this link no longer defines natively, or narrower than the row this
    link passes (nat_fix = min(MIPS row, prototype)): its callers' masks are too narrow, argmask must rerun. The rerun
    gets the PROTOTYPES (nat_pr), not nat_fix: nat_fix never exceeds them, whatever rows argmask computes with them, so
    one rerun converges. Taking nat_fix instead let a seeded tree's foreign rows (another tree's natives) widen one
    native per rerun along call chains (Deck ws-mem: 17, then 4 rows still unbacked after 3 reruns). After that the
    warm start writes nat_fix: rows only shrink when the fixed rows do (liveness is monotone), so nat_fix stays
    within the rows used and no further rerun follows."""
    fbad = sorted(a for a, (ni, nf) in fixed_used.items() if a not in nat_fix or nat_fix[a][0] > ni or nat_fix[a][1] > nf)
    rows = nat_pr if fbad else nat_fix
    fx = ''.join(f'func_{a:08X} {ni} {nf}\n' for a, (ni, nf) in sorted(rows.items()))
    return (fx if fx != fx_used else None), fbad
_VTI = [None]; _VTI_LOCK = threading.Lock(); _IDENT = re.compile(r'[A-Za-z_]\w*')
def vt_index():
    """mw_vtables.csv rows by the class's own (last) name component: __vt__10C_0084A660 -> C_0084A660,
    __vt__Q23Foo3Bar -> Bar (MW length-prefixed names)"""
    with _VTI_LOCK:
        if _VTI[0] is None:
            idx = {}
            for l in (open(VTCSV).read().splitlines()[1:] if os.path.exists(VTCSV) else ()):
                m = l.split(',')[0][6:]; i = 0; last = None
                if m.startswith('Q') and len(m) > 1 and m[1].isdigit(): i = 2
                while i < len(m) and m[i].isdigit():
                    j = i
                    while j < len(m) and m[j].isdigit(): j += 1
                    n = int(m[i:j]); last = m[j:j + n]; i = j + n
                idx.setdefault(last or m, []).append(l)
            _VTI[0] = idx
    return _VTI[0]
def vt_slice_changed(path, out):
    """Per-unit vtable key: the mw_vtables.csv rows whose class name occurs in the unit (decomp TUs declare their own
    classes; common.h has none). Checked only when the CSV is newer than the unit's key file. Returns the new key when
    it differs from the one recorded for the mwabi output `out` (mwabi must re-run), else None."""
    kf = out + '.vtkey'; km = mtime(kf); vm = mtime(content_stamp('vtcsv', [VTCSV]), True)   # CSV content, not its mtime
    if vm is None or (km is not None and km >= vm): return None
    idx = vt_index(); ids = set(_IDENT.findall(open(path, errors='replace').read()))
    ids |= {i[3:] for i in ids if i.startswith('CC_')}   # stand-in CC_X: mwabi checks its uses against X's row
    key = __import__('hashlib').sha1('\n'.join(sorted(r for n in ids & idx.keys() for r in idx[n])).encode()).hexdigest()
    old = open(kf).read() if km is not None else None
    om = mtime(out)
    if old == key or (old is None and om is not None and om >= vm):   # unchanged, or an output already built from this CSV
        with open(kf, 'w') as fh: fh.write(key)   # mark checked (mtime) for this CSV
        stat_add('cache: vtable slice unchanged'); return None
    stat_add('vtable slice changed'); return key
_MT = {}
def mtime(p, shared=False):   # shared tool/header files: stat once per run
    if shared and p in _MT: return _MT[p]
    try: m = os.stat(p).st_mtime
    except OSError: m = None
    if shared: _MT[p] = m
    return m
# Resident hot code at -O2 (docs/MEMORY_FIT.md section 19.23): the units of the measured hot set (src/mem/hot.txt minus
# src/mem/demote.txt: never paged; ~4.3 ms/frame of game self time in g67 DR + night, 99.9% of the resident game samples)
# compile at -O2, every other unit (.cold, pinned-only: no samples) stays -Os. Same C at another optimisation level (the
# behaviour flags after it still apply); +11.2 KiB resident text (267 units, 77.8 -> 89.0 KiB). By unit address; named
# entries through config/symbols.txt. <obj>.o2 marks an object built at -O2 (the up-to-date check below sees a set change).
_HOT_O2 = None
def hot_o2():
    global _HOT_O2
    if _HOT_O2 is None:
        def rd(f): return {l.strip() for l in open(f) if l.strip() and not l.startswith('#')} if os.path.exists(f) else set()
        mem = os.path.join(PORT, 'src', 'mem')
        hot = rd(os.path.join(mem, 'hot.txt')) - rd(os.path.join(mem, 'demote.txt'))
        names, sy = {}, os.path.join(REPO, 'config', 'symbols.txt')
        for l in open(sy) if os.path.exists(sy) else ():
            m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)', l)
            if m: names[m.group(1)] = int(m.group(2), 16)
        _HOT_O2 = set()
        for n in hot:
            m = re.match(r'_func_([0-9A-Fa-f]{8})$', n)
            if m: _HOT_O2.add(int(m.group(1), 16))
            elif n[1:] in names: _HOT_O2.add(names[n[1:]])
    return _HOT_O2
def o2_mark(obj, o2):
    if o2: open(obj + '.o2', 'w').close()
    elif os.path.exists(obj + '.o2'): os.remove(obj + '.o2')

def compile_one(path, inst, addr=None):
    rel = os.path.relpath(path, SRC) if path.startswith(SRC) else os.path.relpath(path, OUT); tag = '' if inst is None else f'.{inst}'
    obj = os.path.join(OUT, 'obj', rel + tag + '.o')
    o2 = addr is not None and addr in hot_o2()
    defs = [f'-DFAMILY_INSTANCE={inst}'] if inst is not None else (['-DFAMILY_INSTANCE=-1'] if '/families/' in path else [])   # never the instance-0 body by default
    # cache key: object newer than its source AND the translator that produced it (deterministic regen on change)
    deps = [path]
    is_asm, is_mw, uses_x = unit_class(path)
    # synced sources enter as content stamps (content_stamp); ARGMASK_EFF / M2C_CFG / MWRET are generated in this tree
    gen = os.path.join(OUT, 'mips2c', os.path.basename(path)) if is_asm else None
    m2c_ok = is_asm and m2c_current(path, gen)
    if m2c_ok: deps += [gen]
    elif is_asm: deps += [content_stamp('m2c-src', [os.path.join(HERE, 'mips2c.py'), os.path.join(REPO, 'config', 'symbols.txt'),   # names -> argmask rows
                                                  os.path.join(PORT, 'src', 'game', 'wide_indirect.txt'),   # jalr sites -> mips_resolve_w (ABI audit class 2)
                                                  os.path.join(PORT, 'src', 'game', 'fret.txt')]),   # f32 returns (ABI audit section 11)
                        ARGMASK_EFF, MAYDEF, ARGMASK_FIXED_TXT, NOSP, DEVIRT, INLINE, content_stamp('hot-ind', [HOTIND]), M2C_CFG]
        # MAYDEF (column 3) and ARGMASK_FIXED_TXT (this link's natives: mips2c NATNEW, docs/ABI_AUDIT.md section 43) are
        # rewritten only on change: a unit re-translates in the link where the native set changes, not one link later
    elif is_mw: deps += [content_stamp('mwabi-src', [os.path.join(HERE, 'mwabi.py')])]   # vtable rows: per-unit slice key (vt_slice_changed), not the whole CSV
    bw = blkw().get(rel + tag)   # built before there were records: the list as a whole
    if bw is None: deps.append(content_stamp('blocks', [BLOCKS, os.path.join(HERE, 'gccplugin', 'blkpack.cc')]))
    deps += [rewrite_stamp()] + ([] if is_asm else [MWRET, content_stamp('common-h', [COMMON_WRAP])])   # rewrite.stamp hashes FLAGS: mips2c units too
    if not is_asm and os.path.basename(path) in INLINE_MEMCPY: deps.append(content_stamp('inline-memcpy', [INLINE_MEMCPY_TXT]))
    if not is_asm and os.path.exists(os.path.join(OUT, 'ti', rel + tag + os.path.splitext(path)[1])): deps.append(ti_stamp())
    loc = []   # headers next to an asm_c unit (softfp.h): neither in INC_DIRS nor forced, so named here
    if '/asm_c/' in path:
        loc = [p for n in re.findall(r'^#include "([^"]+)"', open(path, errors='surrogateescape').read(), re.M) if os.path.exists(p := os.path.join(os.path.dirname(path), n))]
        if loc: deps.append(content_stamp('loc-' + os.path.basename(loc[0]), loc))
    if uses_x: deps.append(content_stamp('xargs-h', [XARGS_H]))
    om = mtime(obj)
    vt_src = os.path.join(OUT, 'mwabi', rel.replace('.cpp', tag + '.cpp')) if is_mw and not is_asm else None
    if vt_src and not os.path.exists(vt_src + '.mwkey') and os.path.exists(vt_src):   # output made before content keys:
        ma = mtime(vt_src); dm = [mtime(x) for x in (path, os.path.join(HERE, 'mwabi.py'))]   # the old mtime rule, once
        if ma >= max(m for m in dm if m is not None): put_text(vt_src + '.mwkey', mwabi_key(path, defs))
    vt_new = vt_slice_changed(path, vt_src) if vt_src else None   # None: slice unchanged; else the new key to record
    if vt_new is None and om is not None and om >= max(m for m in (mtime(d, d != path) for d in deps) if m is not None) \
            and (bw is None or blk_digest(bw[0]) == bw[1]) and os.path.exists(obj + '.o2') == o2 and (not vt_src or os.path.exists(vt_src + '.diag')):
        stat_add('cache: object up to date')
        if vt_src and (bad := mwabi_bad(vt_src)): return None, bad
    else:
        os.makedirs(os.path.dirname(obj), exist_ok=True)
        src = path
        if is_asm:   # MIPS asm -> C (tools/mips2c.py)
            src = gen
            os.makedirs(os.path.dirname(src), exist_ok=True)
            # content-based cache: re-translate (cheap); when the generated C is unchanged the object is still valid
            if m2c_ok: stat_add('cache: translation kept')
            else:
                k0, sha0 = _stk(path), _sha(path)
                t = time.time(); rc, msg, reads, digest = m2c_job(path, src + '.new').result(); stat_add('mips2c (in-process pool)', time.time() - t)
                if rc: return None, 'mips2c: ' + msg[-160:]
                if os.path.exists(src) and open(src, 'rb').read() == open(src + '.new', 'rb').read():   # the content key
                    os.remove(src + '.new'); stat_add('cache: mips2c output unchanged')   # below still checks flags
                else: os.replace(src + '.new', src)
                m2c_record(path, src, k0, sha0, reads, digest)
        elif is_mw:   # MWCC C++ ABI rewrite incl. 12-byte pmfs (tools/mwabi.py)
            src = os.path.join(OUT, 'mwabi', rel.replace('.cpp', tag + '.cpp'))
            os.makedirs(os.path.dirname(src), exist_ok=True)
            # per-unit cache: mwabi output depends only on the source, mwabi.py and the vtable table (not on compile
            # flags / rewrite stamps), so a flag change recompiles without re-running mwabi (~0.16 s per unit).
            # Content key (<out>.mwkey): source bytes, mwabi.py, its arguments; a synced or checked-out source with
            # a new mtime but the same bytes keeps the output (Deck w0: 9,562 mwabi runs on a seeded tree).
            mk = mwabi_key(path, defs); mko = open(src + '.mwkey').read() if os.path.exists(src + '.mwkey') else None
            if vt_new is None and mko == mk and os.path.exists(src) and os.path.exists(src + '.diag'):
                stat_add('cache: mwabi output')
            else:
                t = time.time()
                rc, _, err = in_worker(run_cmd, [os.path.expanduser('~/src/venv/bin/python'), os.path.join(HERE, 'mwabi.py'), path, src + '.new'] + defs + [f'--vtables={VTCSV}'] * os.path.exists(VTCSV))
                stat_add('mwabi.py', time.time() - t)
                if rc: return None, 'mwabi: ' + err.strip()[-160:]
                if os.path.exists(src) and open(src, 'rb').read() == open(src + '.new', 'rb').read():
                    os.remove(src + '.new'); stat_add('cache: mwabi output unchanged')
                else: os.replace(src + '.new', src)
                put_text(src + '.diag', ''.join(l + '\n' for l in err.splitlines() if l.startswith('mwabi: ')))
                put_text(src + '.mwkey', mk)
            if vt_new is not None:   # record the slice only once the output matches it (an interrupted run re-checks)
                with open(src + '.vtkey', 'w') as fh: fh.write(vt_new)
            if (bad := mwabi_bad(src)): return None, bad
        blkw().pop(rel + tag, None); cmd, key, state, words = in_worker(unit_input, path, src, rel, tag, obj, o2, uses_x, defs, loc)
        def built(): blkw()[rel + tag] = (words, blk_digest(words)); return obj, None
        if state == 'moved': open(obj + '.key', 'w').write(key); stat_add('cache: absolute-path key migrated')   # only .key: obj carries the walk's fixups
        if state:
            st0 = os.stat(obj); os.utime(obj); nm_carry(obj, st0)   # same bytes: the nm cache entry stays valid
            o2_mark(obj, o2); stat_add('cache: content key unchanged'); return built()
        if ocache_get(key, obj):   # these exact inputs were compiled before (flag / plugin / header revert); restores reports
            if os.path.exists(obj + '.layout') and os.path.getsize(obj + '.layout'): print(open(obj + '.layout').read(), end='', flush=True)
            open(obj + '.key', 'w').write(key); o2_mark(obj, o2); stat_add('cache: object store hit'); return built()
        fail = obj + '.fail'   # deterministic error for exactly these inputs: not recompiled on every run
        if os.path.exists(fail) and open(fail).read().split('\n', 1)[0] == key:
            stat_add('cache: known compile failure'); return None, open(fail).read().split('\n', 1)[1]
        r = UCC[0].compile(cmd, open(cmd[-3], errors='replace').read() if '/mips2c/' in cmd[-3] else '') if UCC else unitcc.Done(*in_worker(run_cmd, cmd)[::2])   # tools/unitcc.py
        if r.returncode:
            el = [l for l in r.stderr.splitlines() if 'error:' in l]
            err = el[0].split('error:', 1)[1].strip() if el else (r.stderr.strip().splitlines() or ['error'])[-1]
            open(fail, 'w').write(key + '\n' + err); return None, err
        lw = [l for l in r.stderr.splitlines() if l.startswith('mwret-layout:')]   # write past a GCC local (docs/ABI_AUDIT.md 12)
        if lw: print('\n'.join(lw), flush=True)
        if lw or os.path.exists(obj + '.layout'): open(obj + '.layout', 'w').write(''.join(l + '\n' for l in lw))
        un = [l for l in r.stderr.splitlines() if l.startswith('mwret-uninit:')]   # uninitialised locals (tools/audit/mwsem.py uninit)
        if un or os.path.exists(obj + '.uninit'): open(obj + '.uninit', 'w').write(''.join(l + '\n' for l in un))
        if os.path.exists(obj + '.noside'): os.remove(obj + '.noside')   # reports are current again
        in_worker(finish_obj, obj, addr)
        open(obj + '.key', 'w').write(key); ocache_put(key, obj); o2_mark(obj, o2)
        if os.path.exists(obj + '.fail'): os.remove(obj + '.fail')
        return built()
    return obj, None

def decomp_text(txt, cpp):
    """the source rewrites of a decomp unit -> (text, number of changes)"""
    txt2, nhw = hw_rewrite(txt)
    if re.search(r'#\s*include\s*[<"]common\.h[">]', txt2):   # 64-bit members: EABI alignment (COMMON_WRAP)
        for rx, ty in W64:
            txt2, k = rx.subn(ty, txt2); nhw += k
        txt2, k = long64(txt2); nhw += k
    # EE `sync` barriers in inline asm: not SH-4 assembly; a compiler/memory barrier keeps the ordering intent
    txt2, nsy = re.subn(SYNC_RE, '__sync_synchronize();', txt2)
    nhw += nsy
    if cpp:   # MW layout: derived fields start at sizeof(base), no tail-padding reuse
        txt2, ntp = tailpad(txt2); nhw += ntp
    txt2, nrl = reclayout(txt2); nhw += nrl   # MW: pack(push) / record packed ignored, 1-byte zero-size records
    txt2, nds = dsym_abs(txt2); nhw += nds   # D_ data symbols: absolute-address accesses (overlapping carved objects)
    return txt2, nhw
shared_text = functools.lru_cache(16)(decomp_text)   # a family file: one text for all its instances (mwabi output differs per instance)
def unit_input(path, src, rel, tag, obj, o2, uses_x, defs, loc):
    """in_worker: from a unit's source (src: mips2c / mwabi output, or path itself) to what the compiler gets. Writes the
    rewritten source. -> (command line, content key, state of the object in the tree: 'same' = built from exactly this,
    'moved' = so, under a key that spells the tree's absolute path, '' = another one or none, blk_words of the text)"""
    txt = open(src, errors='replace').read()
    # translation-derived asm_c (src/game/asm_c/m2c_*: mips2c output, hand-tightened and m2cdiff-proven) compiles
    # exactly like a translation: no decomp rewrites, mips2c flags (build-xlate/REVIEW.md B57-C)
    m2c = '/mips2c/' in src or os.path.basename(path).startswith('m2c_')
    if not m2c:
        txt2, nhw = (shared_text if src == path and '/families/' in path else decomp_text)(txt, src.endswith('.cpp'))
        if nhw:   # literal PS2 hardware register accesses -> dc_ps2hw.c
            # one file per unit + instance: basenames repeat across directories (overlays, 2,815 in src/)
            src2 = os.path.join(OUT, 'hw', rel + tag + os.path.splitext(src)[1]); os.makedirs(os.path.dirname(src2), exist_ok=True)
            put_text(src2, txt2); src = src2; txt = txt2
    if '__int128' in txt:   # same EE quadword type spelled __int128: value type with identical size/alignment
        txt = (TI_Q128 + re.sub(r'(?:unsigned\s+|signed\s+)?__int128(?:_t)?', 'dc_q128', txt))
        src2 = os.path.join(OUT, 'ti', rel + tag + os.path.splitext(src)[1]); os.makedirs(os.path.dirname(src2), exist_ok=True)
        put_text(src2, txt); src = src2
    if 'mode(TI)' in txt:   # EE 128-bit integer (quadword): TI_STRUCT
        src2 = os.path.join(OUT, 'ti', rel + tag + os.path.splitext(src)[1]); os.makedirs(os.path.dirname(src2), exist_ok=True)
        txt = re.sub(r'typedef\s+(?:unsigned\s+)?int\s+(\w+)\s+__attribute__\(\(mode\(TI\)\)\);',
                     lambda m: TI_STRUCT.format(m.group(1)), txt)
        put_text(src2, txt); src = src2
    # decomp C/C++: MW aggregate-return ABI (hidden result pointer = first argument; tools/gccplugin/mwret.cc)
    # MW returns normally when a non-void function flows off its end (matched decomp relies on it: v0 = whatever);
    # GCC C++ marks that path __builtin_unreachable and merges it into unrelated code (0x1F5A30: a failed sq_call
    # looped back into sq_call -> unbounded script recursion). -fsanitize=unreachable suppresses the inserted
    # unreachable (cp_maybe_instrument_return); trap mode needs no runtime and turns explicit ones into traps.
    xinc = ['-include', XARGS_H] if uses_x else []   # GCC-ABI renames for translated callees with stack args
    abi = M2C_FLAGS if m2c else ['-fpcc-struct-return', '-fplugin=' + MWRET] + DECOMP_FLAGS
    lang = ['-x', 'c'] if src.endswith('.c') else []   # decomp C units keep C linkage (g++ would mangle them)
    cmd = [CXX] + ([('-O2' if f == '-Os' else f) for f in FLAGS] if o2 else FLAGS) + abi + ([] if m2c else xinc) + defs + lang + [src, '-o', obj]
    if m2c and STACK_PARAM_RX.search(txt): cmd[1:1] = ['-fno-optimize-sibling-calls']
    if not m2c and os.path.basename(path) in INLINE_MEMCPY: cmd[1:1] = ['-finline-stringops=memcpy']
    blk = blk_lines(txt)
    if blk and os.path.exists(BLKPACK) and os.path.getsize(BLKPACK): cmd[1:1] = ['-fplugin=' + BLKPACK, '-fplugin-arg-blkpack-list=' + BLOCKS]
    # content key: the exact compiler input (generated source text), command line, shared headers/plugin/compiler
    # identity and the post-processing recipe. A dependency touched without a content change (tool edit that does
    # not alter this unit's output, header re-saved) costs only the cheap source generation, never a recompile.
    key = unit_key(cmd, txt)   # txt == contents of src on every path above
    if loc: key = __import__('hashlib').sha1((key + _files_sha(loc, '')).encode()).hexdigest()
    old = open(obj + '.key').read() if os.path.exists(obj) and os.path.exists(obj + '.key') else None
    if old is not None and old != key and not loc and any(old == unit_key(cmd, txt, r) for r in OLD_ROOTS):
        return cmd, key, 'moved', blk_words(txt)
    return cmd, key, 'same' if old == key else '', blk_words(txt)
def finish_obj(obj, addr):
    """in_worker: symbol and section changes to a fresh object"""
    # decomp files may each define the game's operator new/delete (identical bodies): keep one
    # D_XXXXXXXX storage lives in the mapped PS2 data window (syms.ld absolute symbols win over weak defs)
    # one listing for both uses below (defined = 3 fields, as --defined-only): the objcopy in between only weakens
    # symbols and drops .ctors/.init_array/.dtors/.fini_array, which define no named symbol (one nm per unit fewer)
    syms = [l.split() for l in subprocess.run(['sh-elf-nm', obj], capture_output=True, text=True).stdout.splitlines() if l.split()]
    dsyms = [p[-1] for p in syms if len(p) == 3 and re.match(r'^_D_[0-9A-F]{8}$', p[-1])]
    subprocess.run(['sh-elf-objcopy'] + [f'--weaken-symbol={w}' for w in ('__Znwj', '__Znaj', '__ZdlPv', '__ZdaPv', '__ZdlPvj')]
                   + [f'--weaken-symbol={w}' for w in dsyms]
                   # static construction is done by the ORIGINAL sinit table (run by game main via
                   # func_00539FB0); GCC's own constructors for decomp globals must not also run at boot
                   + ['--remove-section=.ctors', '--remove-section=.init_array', '--remove-section=.dtors',
                      '--remove-section=.fini_array'] + [obj])
    # a static-initializer unit (src/sinit, sinit families): GCC's local __GLOBAL__sub_I_* function IS the
    # original __sinit at `addr` -> export it as func_<addr> so the original sinit table calls it
    if addr is not None:
        loc = [p[-1] for p in syms if p[-1].startswith('__GLOBAL__sub_I_')]
        if len(loc) == 1:
            subprocess.run(['sh-elf-objcopy', f'--redefine-sym={loc[0]}=_func_{addr:08X}', f'--globalize-symbol=_func_{addr:08X}', obj])
# Content keys scoped to what a unit's compile reads (docs/BUILD_PERF.md "Game objects"). Every unit: command line,
# generated source text, OBJ_RECIPE (post-processing), compiler identity. Decomp units (-fplugin= on the command
# line): the plugin's bytes and the project headers (src/game/include, include/; xargs.h only where -include'd).
# mips2c units include system headers only: a plugin, common.h or xargs.h change does not re-key them; for the names
# they #include, the project include dirs are checked so a header added there (shadowing) still re-keys them.
INC_DIRS = (os.path.dirname(COMMON_WRAP), os.path.join(REPO, 'include'))   # -I order of FLAGS
_KP = {}
def _kpart(name, fn):   # per-run key parts, computed once (a racing duplicate computes the same value)
    if name not in _KP: _KP[name] = fn()
    return _KP[name]
def _files_sha(paths, root=''):   # names spelled tree-relative (root '') or with an OLD_ROOTS prefix
    import hashlib
    h = hashlib.sha1()
    for p in paths: h.update(_rp(p, root).encode() + b'\0' + (open(p, 'rb').read() if os.path.isfile(p) else b'\1-'))
    return h.hexdigest()
# mips2c units start with the fixed mips2c.PRELUDE (typedefs, extern declarations, static inline helpers, macros).
# A prelude edit changed every unit's text, so every mips2c unit recompiled (9,387 units in build b4), yet only the
# prelude items a unit references can change its object: measured on the b4 edit, 120 of 120 sampled units whose
# body does not use the added helpers compiled to byte-identical objects. The key therefore covers the body plus the
# prelude items it references (transitively); items that are not declarations / typedefs / macros / static inline
# functions, and anything not recognised, are always kept.
_PITEMS = []
def prelude_items():
    if not _PITEMS:
        import mips2c
        pre = mips2c.PRELUDE; code = re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: ' ' * len(m.group(0)), pre, flags=re.S)
        items = []; i = 0; n = len(code)
        while i < n:
            if code[i].isspace(): i += 1; continue
            if code[i] == '#':   # preprocessor line incl. continuations
                e = i
                while True:
                    e = code.find('\n', e); e = n if e < 0 else e
                    if code[e - 1] != '\\': break
                    e += 1
            else:   # declaration: to ';' at depth 0; definition: to its closing brace
                d = 0; e = i
                while e < n:
                    c = code[e]; e += 1
                    if c in '([{': d += 1
                    elif c in ')]}':
                        d -= 1
                        if d == 0 and c == '}': break
                    elif c == ';' and d == 0: break
                    elif c in '"\'':
                        while e < n and code[e] != c: e += 2 if code[e] == '\\' else 1
                        e += 1
            items.append((pre_names(code[i:e]), pre[i:e])); i = e
        _PITEMS.extend([pre, items])
    return _PITEMS[0], _PITEMS[1]
def pre_names(t):
    """Names a prelude item declares, or None (always kept)."""
    t = ' '.join(t.split())
    if t.startswith('#'):
        m = re.match(r'#\s*define\s+(\w+)', t); return {m.group(1)} if m else None
    if t.startswith('typedef '):
        m = re.search(r'\(\s*\*\s*(\w+)\s*\)', t)
        return {m.group(1)} if m else ({re.findall(r'[A-Za-z_]\w*', t)[-1]} if t.endswith(';') else None)
    t2 = re.sub(r'^extern\s+"C"\s+', '', t)
    if t2 == t and not t.startswith('static inline '): return None
    if '(*' in t2 or 'operator' in t2 or '=' in t2.split('(')[0] or not (t2.endswith(';') or t2.endswith('}')): return None
    m = re.match(r'(?:static\s+|inline\s+|const\s+|volatile\s+|unsigned\s+|signed\s+)*\w+[\s*]+(\w+)\s*\(', t2)
    if m: return {m.group(1)}   # function declaration / definition
    if t2.endswith('}'): return None
    decl = re.sub(r'^(?:volatile\s+|const\s+|unsigned\s+|signed\s+)*\w+[\s*]+', '', t2[:-1])   # drop the type
    names = {m.group(1) for m in (re.match(r'\s*\**\s*(\w+)', d) for d in decl.split(',')) if m}
    return names or None
def m2c_key_text(text):
    """mips2c unit text reduced to its body plus the prelude items it references (see prelude_items)."""
    if not isinstance(text, str): return text
    try: pre, items = prelude_items()
    except Exception: return text
    if not text.startswith(pre): return text
    body = text[len(pre):]; ids = set(re.findall(r'[A-Za-z_]\w*', body))
    keep = [names is None for names, _ in items]; grew = True
    while grew:
        grew = False
        for k, (names, t) in enumerate(items):
            if not keep[k] and names & ids:
                keep[k] = grew = True; ids |= set(re.findall(r'[A-Za-z_]\w*', t))
    return '\0'.join(t for k, (_, t) in enumerate(items) if keep[k]) + '\0\0' + body
def unit_key(cmd, text, root=''):
    """sha1 over everything that determines this unit's object bytes (see compile_one), and nothing else. Paths (command
    line, header / plugin names) are spelled relative to REPO: objects carry no tree path (no debug info, no __FILE__), so
    equal keys in two trees mean equal objects. root: an OLD_ROOTS spelling (keys written before, migrated once)."""
    import hashlib
    base = _kpart('base', lambda: hashlib.sha1((OBJ_RECIPE + '\0' + subprocess.run(
        [CXX, '--version'], capture_output=True, text=True).stdout).encode()).hexdigest())
    h = hashlib.sha1(base.encode()); h.update('\0'.join(_rp(c, root) for c in cmd).encode())
    blk = '-fplugin=' + BLKPACK in cmd   # its source and the lines of blocks.txt this unit can match; not the header rule below
    if blk: h.update(_kpart(('blk', root), lambda: _files_sha([os.path.join(HERE, 'gccplugin', 'blkpack.cc')], root)).encode() + '\n'.join(blk_lines(text)).encode())
    plug = [c[len('-fplugin='):] for c in cmd if c.startswith('-fplugin=') and c != '-fplugin=' + BLKPACK]
    if not plug: text = m2c_key_text(text)
    h.update(text.encode(errors='surrogateescape') if isinstance(text, str) else text)
    forced = [cmd[i + 1] for i, c in enumerate(cmd[:-1]) if c == '-include']
    if plug:
        h.update(_kpart(('plugin', root) + tuple(plug), lambda: _files_sha(plug, root)).encode())
        xa = os.path.normpath(XARGS_H)
        hdrs = _kpart('hdrs', lambda: [os.path.join(r, f) for d in INC_DIRS for r, _, fs in sorted(os.walk(d)) for f in sorted(fs)])
        h.update(_kpart(('dhdrs', root), lambda: _files_sha([p for p in hdrs if p != xa], root)).encode())
        if 'xargs.h' in text: forced.append(xa)   # named directly instead of -include
    else:
        names = sorted(set(re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', text, re.M)))
        h.update(_kpart(('inc', root) + tuple(names), lambda: _files_sha([os.path.join(d, n) for n in names for d in INC_DIRS], root)).encode())
    if forced: h.update(_files_sha(forced, root).encode())
    return h.hexdigest()
def mwabi_bad(out):
    """mwabi diagnostics (<out>.diag) that make the GCC object wrong: a constructor (user-declared or injected implicit)
    of a polymorphic class without its MW vtable address (mw_vtables.csv row), or an embedded MI vtable that does not
    check out in the original image (stand-in base with too few virtuals). The object would construct with the base
    class's vptr (F1-grindpath 0x232960: abstract sp_counted_base dispose slot 0 -> exit at the first grind rail).
    Also any virtual call / delete / explicit destructor through a vtable word that a redeclared base class shifted
    away from the original (VTABLE_LAYOUT_MISMATCH: mwabi check_word()).
    -> error text (the unit fails: one-function units are translated from the binary instead), or None.
    Destructor-only diagnostics, and implicit constructors of classes constructed here only as a base subobject (the
    derived constructor stores its own vptr: Bv under SquirrelObject), do not fail the unit."""
    try: d = open(out + '.diag').read().splitlines()
    except OSError: return None
    bad = [l for l in d if (l.startswith(('mwabi: NO_VTABLE_ADDR', 'mwabi: MI_VTABLE_MISMATCH')) and re.search(r'\((?:implicit )?constructor\)', l))
           or l.startswith('mwabi: VTABLE_LAYOUT_MISMATCH')]
    return f'{bad[0][7:].split(" at ")[0]} ({len(bad)} vtable store(s) / slot call(s) not where the original has them)' if bad else None
def mwabi_key(path, defs):
    """Content key of a mwabi output: source bytes, mwabi.py, the arguments (tree-relative). The vtable rows have their
    own per-unit key (vt_slice_changed)."""
    import hashlib
    tool = _kpart('mwabi.py', lambda: _files_sha([os.path.join(HERE, 'mwabi.py')]))
    h = hashlib.sha1((tool + '\0' + '\0'.join(defs) + '\0' + _rp(VTCSV) * os.path.exists(VTCSV) + '\0').encode())
    h.update(open(path, 'rb').read()); return h.hexdigest()
def py_slice(path, roots):
    """Source text of the top-level statements of module `path` that the names `roots` can reach (definitions,
    assignments, imports; transitively through every name they mention), plus every statement that runs at import
    (except an `if __name__ == '__main__'` block). Python scoping is lexical and mips2c.py reads no global dynamically
    (no globals() / getattr / eval), so code outside the slice cannot change what the roots compute."""
    import ast
    src = open(path).read(); body = ast.parse(src).body
    def defined(st):
        if isinstance(st, (ast.FunctionDef, ast.AsyncFunctionDef, ast.ClassDef)): return {st.name}
        if isinstance(st, (ast.Assign, ast.AugAssign, ast.AnnAssign)):
            return {n.id for t in (st.targets if isinstance(st, ast.Assign) else [st.target]) for n in ast.walk(t) if isinstance(n, ast.Name)}
        if isinstance(st, (ast.Import, ast.ImportFrom)): return {(a.asname or a.name).split('.')[0] for a in st.names}
        return None
    def used(st): return {n.id for n in ast.walk(st) if isinstance(n, ast.Name)}
    def main_guard(st): return isinstance(st, ast.If) and ast.unparse(st.test).replace('"', "'") == "__name__ == '__main__'"
    keep = [defined(st) is None and not main_guard(st) for st in body]; want = set(roots)
    for i, st in enumerate(body):
        if keep[i]: want |= used(st)
    grew = True
    while grew:
        grew = False
        for i, st in enumerate(body):
            d = defined(st)
            if not keep[i] and d and d & want: keep[i] = grew = True; want |= used(st)
    return '\0'.join(ast.get_source_segment(src, st) for i, st in enumerate(body) if keep[i])
def argmask_m2c_part(argmask_py, mips2c_py):
    """The bytes of mips2c.py argmask.py depends on: the slice its `M.<name>` uses reach; the whole file when argmask
    reaches mips2c any other way."""
    a = open(argmask_py).read()
    if re.search(r'^import mips2c as M$', a, re.M) and len(re.findall(r'\bmips2c\b', re.sub(r'#[^\n]*|"""[\s\S]*?"""', '', a))) == 1:
        return b'slice\0' + py_slice(mips2c_py, sorted(set(re.findall(r'\bM\.(\w+)', a)))).encode()
    return open(mips2c_py, 'rb').read()
# Content-addressed object store: key -> object as compile_one left it (before the walk's in-place symbol fixups,
# which are re-applied every run). One store per host (keys are tree-relative): every tree on the host (main checkout,
# worktrees, Deck DECK_TREE trees) reuses what any of them compiled; deck.sh fetch-store copies the Deck's into the
# laptop's. LRU by mtime, capped at GAMELINK_OCACHE_MB (0 disables); a file pruned by another tree's run is a miss.
OCACHE = os.path.join(os.path.expanduser('~'), '.cache', 'dcport', 'ocache'); OCACHE_MB = int(os.environ.get('GAMELINK_OCACHE_MB', '1024'))
def ocache_get(key, obj):
    if not OCACHE_MB: return False
    c = os.path.join(OCACHE, key[:2], key + '.o')
    import shutil
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    try: shutil.copyfile(c, obj + '.tmp')
    except OSError: return False   # not stored, or pruned meanwhile by another tree's run
    os.replace(obj + '.tmp', obj)
    try: os.utime(c)
    except OSError: pass
    # compile reports kept beside the object (<obj>.uninit, <obj>.layout: audits read them per object). A store hit
    # restores them from <key>.o.side (JSON: suffix -> text, {} = no reports); an entry stored before side files, or
    # whose side file was pruned, leaves <obj>.noside so the audits count the unit as not covered.
    try:
        side = json.load(open(c + '.side')); os.utime(c + '.side')
    except (OSError, ValueError): side = None
    for suf in OBJ_SIDE:
        if side and suf in side: put_text(obj + suf, side[suf])
        elif os.path.exists(obj + suf): os.remove(obj + suf)
    if side is None: open(obj + '.noside', 'w').close(); stat_add('object store: hit without reports')
    elif os.path.exists(obj + '.noside'): os.remove(obj + '.noside')
    return True
OBJ_SIDE = ('.uninit', '.layout')   # per-object compile reports (mwret plugin): stored with the object
def ocache_put(key, obj):
    if not OCACHE_MB: return
    import shutil
    c = os.path.join(OCACHE, key[:2], key + '.o'); os.makedirs(os.path.dirname(c), exist_ok=True)
    side = {suf: open(obj + suf).read() for suf in OBJ_SIDE if os.path.exists(obj + suf) and os.path.getsize(obj + suf)}
    t = f'{c}.{os.getpid()}.{threading.get_ident()}.tmp'
    open(t, 'w').write(json.dumps(side)); os.replace(t, c + '.side')   # before the object: a hit always finds it
    shutil.copyfile(obj, t); os.replace(t, c); stat_add('object store: stored')
def ocache_prune():   # only after a run that stored objects; other trees' in-flight .tmp files are left alone
    if os.path.isdir(os.path.join(OUT, 'ocache')):   # the per-tree store before the host store: absolute-path keys, never hit again
        import shutil; shutil.rmtree(os.path.join(OUT, 'ocache'), ignore_errors=True)
    if not OCACHE_MB or 'object store: stored' not in STAT or not os.path.isdir(OCACHE): return
    ents = []
    for r, _, fs in os.walk(OCACHE):
        for f in fs:
            if f.endswith('.tmp') or f.startswith('.'): continue   # in-flight copies (another tree's put, deck.sh store's rsync)
            try: st = os.stat(os.path.join(r, f))
            except OSError: continue
            ents.append((st.st_mtime, st.st_size, os.path.join(r, f)))
    total = sum(e[1] for e in ents); cap = OCACHE_MB << 20
    for _, sz, p in sorted(ents):
        if total <= cap: break
        try: os.remove(p); stat_add('object store: pruned')
        except OSError: pass
        total -= sz
def put_text(p, txt):   # generated source shared by family instances: identical text, never truncated under a reader
    try:
        if open(p, errors='replace').read() == txt: return
    except OSError: pass
    t = f'{p}.{os.getpid()}.{threading.get_ident()}.tmp'; open(t, 'w').write(txt); os.replace(t, p)
class UnitPool:
    """Compile workers for the closure walk. The walk needs units one at a time in DFS order, so an executor fed only
    by the prefetch window ran ~1-2 compiles at a time (docs/BUILD_PERF.md). The previous run's linked units are queued
    at start (warm start, link order) and keep every worker busy; a unit the walk asks for jumps the queue. Each unit
    is built once (one future per unit): the same build_unit calls as before, only their overlap changes."""
    def __init__(self, n):
        from concurrent.futures import Future
        self.Future = Future; self.cv = threading.Condition(); self.q = collections.deque(); self.futs = {}
        self.jobs = {}; self.stop = False
        self.threads = [threading.Thread(target=self._work, daemon=True) for _ in range(n)]
        for t in self.threads: t.start()
    def submit(self, key, fn, args, urgent=True):
        with self.cv:
            f = self.futs.get(key)
            if f is None:
                f = self.futs[key] = self.Future(); self.jobs[key] = (fn, args)
                (self.q.appendleft if urgent else self.q.append)(key); self.cv.notify()
            elif urgent and key in self.jobs: self.q.appendleft(key); self.cv.notify()   # queued: run next
            return f
    def _work(self):
        while True:
            with self.cv:
                while not self.q and not self.stop: self.cv.wait()
                if not self.q: return
                key = self.q.popleft(); job = self.jobs.pop(key, None)
            if job is None: continue   # already taken (a bumped duplicate entry)
            f = self.futs[key]
            if not f.set_running_or_notify_cancel(): continue
            try: f.set_result(job[0](*job[1]))
            except BaseException as e: f.set_exception(e)
    def close(self):   # drop warm-start units the walk never asked for; running compiles finish (no torn objects)
        with self.cv:
            for k in self.jobs: self.futs[k].cancel()
            self.jobs.clear(); self.q.clear(); self.stop = True; self.cv.notify_all()
        for t in self.threads: t.join()

LIBC = {'dc_GetTimerSystemTime', 'dc_TimerBusClock2USec', 'dc_InitTimer', 'dc_sceSifInitRpc', 'dc_sceCdInit', 'dc_sceSifRebootIop', 'dc_sceSifSyncIop', 'dc_sceSifInitIopHeap', 'dc_sceSifLoadFileInit', 'dc_sceCdMmode', 'dc_sceFsReset', 'dc_sceSifLoadModule', 'dc_kputs', 'dc_sceGsResetPath', 'dc_sceDmaReset', 'dc_sceGsResetGraph', 'mips_bad_jump', 'dc_trace', 'dc_trace_i', 'dc_mips_argsp', 'dc_mw_null_slot', 'dc_trace_dump', 'mips_trap_insn', 'mips_resolve', 'mips_resolve_w', 'ps2_syscall', 'ps2_cop0_status', 'ps2_cop0_set_status', 'ps2_cop0_count', 'ps2_di', 'ps2_ei', 'ps2_cpcond0', 'dc_ee_sa', 'dc_vu0_callms', 'dc_vu0_callmsr', '__register_global_object', 'abort', 'setjmp', 'memcpy', 'memset', 'memmove', 'strlen', 'strcmp', 'strcpy', 'malloc', 'free', 'sqrtf', 'fabsf', 'sinf', 'cosf', 'atan2f', 'printf', 'sprintf', 'vsprintf', 'dc_vu0_vf', 'dc_vu0_acc', 'dc_vu0_q', 'dc_vu0_i', 'dc_vu0_vi', 'dc_vu0_sink'}

# Symbol tables of objects, cached across runs keyed on (mtime_ns, size): one `sh-elf-nm` per changed object instead
# of three per object per run (measured: 72,041 nm runs = 168 s of a 298 s no-change gamelink stage).
NMC_PATH = os.path.join(OUT, 'nmcache.pickle'); _NMC = None; _NMC_LOCK = threading.Lock(); _NMC_DIRTY = [False]
_NMV = {}   # this run: object -> symbols, read once (stat-checked) and not rewritten since
def nm_forget(obj):   # call after anything rewrites obj during the run
    _NMV.pop(obj, None)
    with _NMC_LOCK:
        if _NMC is not None and _NMC.pop(obj, None) is not None: _NMC_DIRTY[0] = True
def _nmc_load():   # under _NMC_LOCK
    global _NMC
    import pickle
    if _NMC is None:
        try: _NMC = _reroot(pickle.load(open(NMC_PATH, 'rb')))
        except Exception: _NMC = {}
def nm_carry(obj, st0):
    """obj was only re-dated (os.utime, same bytes) after st0: a cache entry for exactly st0 moves to the new stat
    (a translator / argmask / cfg edit re-dates ~11.7k unchanged mips2c objects: no sh-elf-nm rerun for them)."""
    st = os.stat(obj)
    with _NMC_LOCK:
        _nmc_load(); e = _NMC.get(obj)
        if e and e[0] == (st0.st_mtime_ns, st0.st_size): _NMC[obj] = ((st.st_mtime_ns, st.st_size), *e[1:]); _NMC_DIRTY[0] = True
def nm_run(obj):
    out = subprocess.run(['sh-elf-nm', obj], capture_output=True, text=True).stdout
    return tuple((p[1] if len(p) == 3 else 'U', p[-1]) for p in (l.split() for l in out.splitlines()) if len(p) in (2, 3))
def obj_info(obj, k):
    """in_worker: (mtime_ns, size) of obj, its symbols (None when that equals k: the caller has them), its words that are
    vtable addresses"""
    st = os.stat(obj); k2 = (st.st_mtime_ns, st.st_size)
    return k2, None if k2 == k else nm_run(obj), obj_words(obj) & _VTK[0]
def nm_all(obj):
    import pickle
    v = _NMV.get(obj)
    if v is not None: stat_add('cache: nm'); return v
    st = os.stat(obj); k = (st.st_mtime_ns, st.st_size)
    with _NMC_LOCK:
        _nmc_load(); e = _NMC.get(obj)
    if e and e[0] == k: stat_add('cache: nm'); _NMV[obj] = e[1]; return e[1]
    syms = nm_run(obj)
    with _NMC_LOCK: _NMC[obj] = (k, syms); _NMC_DIRTY[0] = True
    _NMV[obj] = syms
    return syms
def nm_save():
    import pickle
    m2c_deps_save()
    if _BLKW: pickle.dump(dict(_BLKW), open(BLKW_PATH + '.tmp', 'wb'), 4); os.replace(BLKW_PATH + '.tmp', BLKW_PATH)
    if _NMC is not None and _NMC_DIRTY[0]:
        pickle.dump(_NMC, open(NMC_PATH + '.tmp', 'wb'), protocol=pickle.HIGHEST_PROTOCOL); os.replace(NMC_PATH + '.tmp', NMC_PATH)
    if _UCL is not None and _NMC_DIRTY[0]:
        pickle.dump(_UCL, open(UCL_PATH + '.tmp', 'wb'), protocol=pickle.HIGHEST_PROTOCOL); os.replace(UCL_PATH + '.tmp', UCL_PATH)

def tsyms(obj):
    return {n[1:] for t, n in nm_all(obj) if t == 'T'}

def nm(obj, flag):   # '--defined-only' (GLOBAL definitions) or '-u' (undefined incl. weak undefined); SH ELF: leading '_'
    # local symbols (lowercase nm types: static functions, -fno-weak inline copies) satisfy no other object's reference
    und = flag == '-u'
    return {n[1:] for t, n in nm_all(obj) if (t == 'U') == und and (und or t.isupper()) and n.startswith('_')}

def lsyms(obj):   # local text definitions
    return {n[1:] for t, n in nm_all(obj) if t == 't' and n.startswith('_')}

ZT_RE = re.compile(r'^_?_ZT[VTCIS]')
def fno_weak_fixup(objs, owner_obj, names, defined, undef):
    """-fno-weak link fixups (docs/COMPATIBILITY.md 'inline helpers'): (1) a function referenced by another object
    but defined only as a local -fno-weak inline copy gets that copy exported: the address owner's copy if linked,
    else the first in link order (the copy the weak linker used to pick); (2) GCC vtables/VTTs/typeinfo (virtual
    bases keep GCC vtables) are emitted strong in every TU: the first stays global, later identical copies go local."""
    g = set(defined); seen_zt = set(); loc_of = {}; zt_fix = {}
    for o in objs:
        for t, n in nm_all(o):
            if t == 't' and n.startswith('_'): loc_of.setdefault(n[1:], []).append(o)
            elif t in 'RDB' and ZT_RE.match(n):
                if n in seen_zt: zt_fix.setdefault(o, []).append(n)
                else: seen_zt.add(n)
    glob = {}
    for u in sorted(undef - g):
        if u not in loc_of: continue
        a = addr_of(u, names); o = owner_obj.get(a) if a is not None else None
        o = o if o in loc_of[u] else loc_of[u][0]
        glob.setdefault(o, []).append(u); defined.add(u)
        if o is not owner_obj.get(a): stat_add('fno-weak: non-owner local copy exported')
    for o in sorted(set(glob) | set(zt_fix)):
        subprocess.run(['sh-elf-objcopy'] + [f'--globalize-symbol=_{x}' for x in glob.get(o, ())]
                       + [f'--localize-symbol={x}' for x in zt_fix.get(o, ())] + [o], check=True); nm_forget(o)
    print(f'fno-weak fixups: {sum(map(len, glob.values()))} local copies exported, '
          f'{sum(map(len, zt_fix.values()))} duplicate GCC vtable/VTT/typeinfo copies localized')

DSHADOW_D = re.compile(r'(?:^|(?<=10))D_[0-9A-F]{8}')   # D_XXXXXXXX as a whole name or a mangled component (len 10)
def data_shadow(obj, names):
    """Data a decomp object defines that cannot bind to the original storage (docs/ABI_AUDIT.md class 7,
    tools/audit/dshadow.py, tests/audit/dshadow_link): a D_XXXXXXXX that is local or mangled (file static, function
    local, class static, namespace member: syms.ld cannot override it, the unit keeps a private copy = split state); a
    config/symbols.txt name of an original data address; a GCC vtable / VTT / construction vtable (virtual bases keep
    GCC vtables: the unit's ctors/dtors store GCC-layout vptrs over the MW vbase-pointer member and the D1 wrapper loses
    the MW dtor flag 0 = keep the virtual base). Plain global D_XXXXXXXX are fine (weakened in compile_one, syms.ld)."""
    out = []
    for t, n in nm_all(obj):
        if t not in 'VWDBRCGSvdbrgs' or not n.startswith('_'): continue
        x = n[1:]
        if DSHADOW_D.search(x):
            if not (t.isupper() and re.fullmatch(r'D_[0-9A-F]{8}', x)): out.append(x)
        elif t not in 'Ww' and x in names and TEXT_END <= names[x] < 0x00A00000: out.append(x)
        elif re.match(r'_ZT[VTC]', x): out.append(x)
    return out

HW_T = {'u8': 8, 's8': 8, 'u16': 16, 's16': 16, 'u32': 32, 's32': 32, 'int': 32, 'unsigned int': 32, 'unsigned': 32,
        'u64': 64, 's64': 64, 'long long': 64, 'unsigned long long': 64}
HW_P = (r'\*\s*\(\s*(?:volatile\s+)?(u8|s8|u16|s16|u32|s32|u64|s64|unsigned long long|long long|unsigned int|unsigned|int)'
        r'\s*(?:volatile\s*)?\*\s*\)\s*\(?\s*(0x1[0-2][0-9A-Fa-f]{6}|D_1[0-2][0-9A-F]{6})[uUlL]*\s*\)?')   # literal or D_ symbol
def hw_rewrite(txt):
    """Decomp C accesses to literal PS2 hardware addresses -> native device layer calls (dc_ps2hw.c), at build time."""
    if not re.search(HW_P, txt): return txt, 0
    n = [0]
    def asg(m):
        n[0] += 1; w = HW_T[m.group(1)]; a = m.group(2).replace('D_', '0x'); op = m.group(3); e = m.group(4)
        if op == '=': return f'dc_hw_w{w}({a}u, (unsigned long long)({e}));'
        return f'dc_hw_w{w}({a}u, (unsigned long long)(dc_hw_r{w}({a}u) {op[0]} ({e})));'
    txt = re.sub(HW_P + r'\s*(\|=|&=|\^=|=)(?!=)\s*([^;]+);', asg, txt)
    def rd(m):
        n[0] += 1; w = HW_T[m.group(1)]; t = m.group(1)
        return f'(({t})dc_hw_r{w}({m.group(2).replace("D_", "0x")}u))'
    txt = re.sub(HW_P, rd, txt)
    decl = ('extern "C" { void dc_hw_w8(unsigned, unsigned long long); void dc_hw_w16(unsigned, unsigned long long); '
            'void dc_hw_w32(unsigned, unsigned long long); void dc_hw_w64(unsigned, unsigned long long); '
            'unsigned dc_hw_r8(unsigned); unsigned dc_hw_r16(unsigned); unsigned dc_hw_r32(unsigned); '
            'unsigned long long dc_hw_r64(unsigned); }\n')
    return decl + txt, n[0]

def is_cstr(img, p):
    """p points into the data window at >= 3 printable ASCII bytes followed by NUL (a name string)."""
    o = p - 0x00600000
    if not (0 <= o < len(img) - 4): return False
    n = 0
    while o + n < len(img) and 32 <= img[o + n] < 127 and n < 128: n += 1
    return n >= 3 and o + n < len(img) and img[o + n] == 0

def named_table(img, e0, inv):
    """Function words of a {name, function, ...} array containing the entry at e0: stride = distance to the next
    entry of the same shape (8..32 bytes); walks both directions while entries keep the shape."""
    import struct
    W = lambda x: struct.unpack_from('<I', img, x - 0x00600000)[0] if 0x00600000 <= x <= 0x00600000 + len(img) - 4 else 0
    ok = lambda e: is_cstr(img, W(e)) and W(e + 4) in inv
    stride = next((k for k in range(8, 36, 4) if ok(e0 + k)), None)
    if stride is None: return [W(e0 + 4)]
    out = []; e = e0
    while ok(e - stride): e -= stride
    while ok(e): out.append(W(e + 4)); e += stride
    return out

def obj_words(obj):
    """All 4-byte-aligned words in an SH ELF object's PROGBITS sections (literal pools hold full constants)."""
    import struct
    d = open(obj, 'rb').read()
    shoff, = struct.unpack_from('<I', d, 0x20); shentsize, shnum = struct.unpack_from('<HH', d, 0x2E)
    out = set()
    for k in range(shnum):
        _, typ, _, _, off, size = struct.unpack_from('<IIIIII', d, shoff + k * shentsize)
        if typ == 1:   # SHT_PROGBITS
            for o in (off, off + 2):   # SH literals are 4-aligned in the section; 2 covers odd placement
                n = (off + size - o) // 4
                if n > 0: out.update(struct.unpack_from(f'<{n}I', d, o))
    return out

def mw_slot_addrs(img, a):
    """Addresses of the slot words of the MW vtable at a ({rtti, 0, slot0, ...}), followed by the secondary vtables
    MWCC emits right after it for multiple inheritance ({same rtti, negative this-offset, slots...}, e.g. CSDLIB::CScene
    0x00851FB0 -> 0x00851FC0): virtual calls through a base-class pointer use those slots."""
    import struct
    W = lambda x: struct.unpack_from('<I', img, x - 0x00600000)[0]
    ok = lambda x: 0x00600000 <= x and x + 4 <= 0x00600000 + len(img)
    if not ok(a + 4): return []
    rtti = W(a); o = a + 8; sl = []
    while True:
        while ok(o) and is_code(W(o)): sl.append(o); o += 4
        if rtti and ok(o + 8) and W(o) == rtti and W(o + 4) >= 0xFFFF0000 and is_code(W(o + 8)): o += 8; continue
        return sl

def mw_slots(img, a):
    """Slot function addresses of the MW vtable at a (its slot words: mw_slot_addrs)."""
    import struct
    return [struct.unpack_from('<I', img, o - 0x00600000)[0] for o in mw_slot_addrs(img, a)]

def vtable_slots(img, inv):
    """MW vtables (src/game/mw_vtables.csv) -> {vtable address: [slot function addresses]}: slot N at +8+4N,
    slots run while the word is a known function start."""
    import struct
    vt = {}
    if not os.path.exists(VTCSV): return vt
    for l in open(VTCSV).read().splitlines()[1:]:
        v = l.rsplit(',', 1)[1]
        if not v.startswith('0x'): continue   # CONFLICT: ambiguous recovery, skip
        a = int(v, 16)
        vt[a] = mw_slots(img, a)
    return vt

def mips_dest(w):
    """GPR an R5900 instruction writes (None: none / not a GPR). Constant trackers must drop exactly that register:
    `jal` writes ra (its target bits are NOT an rt field), R-type writes rd (rt is a source)."""
    op = w >> 26; rt = (w >> 16) & 31; rd = (w >> 11) & 31; fn = w & 0x3F
    if op == 0x00:
        if fn in (0x08, 0x0C, 0x0D, 0x0F, 0x11, 0x13) or 0x18 <= fn <= 0x1F: return None   # jr syscall break sync mthi mtlo mult/div
        return rd
    if op == 0x01: return 31 if 0x10 <= rt <= 0x13 else None                            # bltzal..bgezall
    if op == 0x03: return 31
    if op in (0x02, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17): return None           # j, branches
    if op in (0x10, 0x11, 0x12): return rt if (w >> 21) & 31 in (0, 1, 2) else None          # mfc/dmfc/cfc, qmfc2
    if op == 0x1C: return None if fn in (0x11, 0x13, 0x1A, 0x1B) else rd                     # MMI (mthi1/mtlo1/div1)
    if op in (0x1F, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x31, 0x33, 0x35, 0x36, 0x39, 0x3D, 0x3E, 0x3F):
        return None                                                                          # stores, FPU/VU loads, cache, pref
    return rt


def mips_vtables(elf, inv_sorted, img, a, cache):
    """Vtable-shaped data blocks addressed by the ORIGINAL MIPS code of the function at a (lui/addiu|ori pairs,
    gp-relative addiu): {rtti|0, 0, slot0, ...} with slots = consecutive known function starts. Catches vtables
    stored by sourceless/translated code that mw_vtables.csv (decomp-compiled ctors only) does not list."""
    import struct, bisect
    if a in cache: return cache[a]
    k = bisect.bisect_right(inv_sorted, a); end = min(inv_sorted[k] if k < len(inv_sorted) else a + 0x10000, a + 0x10000)
    hi = {}; consts = set()
    for pc in range(a, end, 4):
        off = pc - 0xD0000 + 0x200
        if off + 4 > len(elf): break
        w = struct.unpack_from('<I', elf, off)[0]; op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        if op == 0x0F: hi[rt] = imm << 16; continue
        if op in (0x09, 0x0D):   # addiu / ori
            if rs == 28: consts.add((0x00877F70 + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF)
            elif rs in hi: consts.add((hi[rs] + (imm if op == 0x0D else (imm - 0x10000 if imm & 0x8000 else imm))) & 0xFFFFFFFF)
        hi.pop(mips_dest(w), None)
    out = []
    W = lambda x: struct.unpack_from('<I', img, x - 0x00600000)[0]
    for c in sorted(consts):
        if not (0x00600000 <= c and c + 12 <= 0x00600000 + len(img)) or c & 3: continue
        r = W(c)
        if not (W(c + 4) == 0 or W(c + 4) >= 0xFFFF0000) or not is_code(W(c + 8)): continue   # 0 or MI this-offset
        if r and not (0x00600000 <= r < 0x00A00000): continue
        out.append((c, mw_slots(img, c)))
    cache[a] = out
    return out

def data_addrs(elf, inv_sorted, a, cache):
    """Data addresses the ORIGINAL MIPS function at a forms: lui+addiu/ori constants, lui base + load/store offset,
    gp-relative addiu/load/store. Used to link function pointers held in the data objects it touches (hooks)."""
    import struct, bisect
    if a in cache: return cache[a]
    k = bisect.bisect_right(inv_sorted, a); end = min(inv_sorted[k] if k < len(inv_sorted) else a + 0x4000, a + 0x4000)
    hi = {}; out = set(); loads = set()
    for pc in range(a, end, 4):
        off = pc - 0xD0000 + 0x200
        if off + 4 > len(elf): break
        w = struct.unpack_from('<I', elf, off)[0]; op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F: hi[rt] = imm << 16; continue
        mem = op in (0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x28, 0x29, 0x2B, 0x3F, 0x31, 0x39, 0x1E, 0x1F)
        if op in (0x09, 0x0D) or mem:
            base = 0x00877F70 if rs == 28 else hi.get(rs)
            if base is not None:
                out.add((base + (imm if op == 0x0D else simm)) & 0xFFFFFFFF)
                if op == 0x23: loads.add((base + simm) & 0xFFFFFFFF)
        hi.pop(mips_dest(w), None)
    cache[a] = out; cache[('L', a)] = loads
    return out

def walked_tables(elf, inv_sorted, a, cache):
    """Record arrays the ORIGINAL MIPS function at a walks with a pointer: (c, S) for a data address c formed
    (lui + addiu/ori) into register r where the function also advances r by `addiu r, r, S` (8 <= S <= 0x100).
    E.g. func_001F84C0 walks the gimmick type table 0x7BFE10 (145 records x 0x54, factory pointers at +0x48..+0x50)."""
    import struct, bisect, collections
    if a in cache: return cache[a]
    k = bisect.bisect_right(inv_sorted, a); end = min(inv_sorted[k] if k < len(inv_sorted) else a + 0x4000, a + 0x4000)
    hi = {}; formed = collections.defaultdict(set); step = collections.defaultdict(set)
    for pc in range(a, end, 4):
        off = pc - 0xD0000 + 0x200
        if off + 4 > len(elf): break
        w = struct.unpack_from('<I', elf, off)[0]; op = w >> 26; rs = (w >> 21) & 31; rt = (w >> 16) & 31; imm = w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F: hi[rt] = imm << 16; continue
        if op == 0x09 and rs == rt and rs not in hi and 8 <= simm <= 0x100 and not simm & 3: step[rt].add(simm)
        if op in (0x09, 0x0D) and rs in hi: formed[rt].add((hi[rs] + (imm if op == 0x0D else simm)) & 0xFFFFFFFF)
        hi.pop(mips_dest(w), None)
    out = sorted((c, s) for r in formed for c in formed[r] for s in step.get(r, ()))
    cache[a] = out
    return out

def strided_run(img, c, s, starts):
    """Function starts at a fixed offset of >= 3 consecutive records of stride s from c (one record's offsets).
    The dense walk of a column stops at its first word that is not a main-code start. The class table 0x7BFE58
    (stride 0x54, 145 records {create-info, Construct_New, optional callback}) breaks it twice (docs/COMPLETENESS.md):
    the optional callback at +8 is NULL in 22 classes, so 73 `return 0` callbacks after the first NULL were never
    linked, and records 101.. hold overlay code, so the three main-code classes after them (ENM_KILLERBEE 0x37C140 /
    0x37C1E0 / 0x37C220, ENM_EGG_TYPHOON_NIGHT 0x4A5540.., BOSS_EGGBEETLE 0x4D7790..) were never linked either: their
    table words stay raw MIPS addresses ('computed call to PS2 code ... not linked' when the class is created).
    So after the dense walk: the array's extent = its longest column of functions (main starts or overlay code); a
    column whose words over that extent are all NULL, a main start or overlay code, with >= 3 main starts, contributes
    every main start in it. The dense results come first, unchanged."""
    import struct
    def W(x): return struct.unpack_from('<I', img, x - 0x00600000)[0] if 0x00600000 <= x <= 0x00600000 + len(img) - 4 else None
    out = []; dense = set(); n = 0
    if not 0x00600000 <= c < 0x00600000 + len(img) or c & 3: return out
    for k in range(0, s, 4):
        if W(c + k) not in starts or W(c + k + s) not in starts or W(c + k + 2 * s) not in starts: continue
        i = 0; dense.add(k)
        while W(c + k + s * i) in starts: out.append(W(c + k + s * i)); i += 1
    code = lambda v: v in starts or (v is not None and 0x008CEA00 <= v < 0x009A6980 and not v & 3)   # main start / overlay code
    for k in dense:
        i = 0
        while i < 4096 and code(W(c + k + s * i)): i += 1
        n = max(n, i)
    for k in range(0, s, 4):
        if n < 3: break
        col = [W(c + k + s * i) for i in range(n)]
        if sum(1 for v in col if v in starts) >= 3 and all(v == 0 or code(v) for v in col):
            got = set(out) if k in dense else ()
            out += [v for v in col if v in starts and v not in got]
    return out

FN_TABLE_HOLE = 16   # NULL words a function table may hold between two entries
def fn_table_runs(img, starts, base=0x00600000):
    """Function-pointer tables in the data image: [lo, hi) runs holding >= 2 function starts (TEXT_LO and up), where
    up to FN_TABLE_HOLE NULL words between two starts do not end the run. CRI device interfaces leave unsupported
    operations NULL: DVCI 0x791278 {.., 0, 0x6B9DC0 (+0x38), 0, 0x6B96B0 (+0x40), 7 x 0, 0x6B9F58 (+0x60)} and MFCI
    0x796EA0 (+0x60 0x6BE640 after 9 NULLs); the linked cvFs dispatcher func_006B6D98 calls handle->dev->+0x60, so
    stopping at the first NULL left those entries raw MIPS addresses (docs/ABI_AUDIT.md section 29). MW abstract
    vtables (pure virtual = 0) follow the same shape. Returns (lo list, hi list), sorted; hi is past the last start."""
    import struct
    n_img = base + len(img) - 3
    def W(x): return struct.unpack_from('<I', img, x - base)[0]
    def isf(w): return w >= TEXT_LO and w in starts
    lo, hi = [], []
    o = base
    while o < n_img:
        st = o; n = 0; end = o
        while o < n_img:
            if isf(W(o)): o += 4; n += 1; end = o; continue
            z = o
            while n and z < n_img and z - o < 4 * FN_TABLE_HOLE and W(z) == 0: z += 4
            if z > o and z < n_img and isf(W(z)): o = z; continue
            break
        if n >= 2: lo.append(st); hi.append(end)
        o = max(end, st + 4)
    return lo, hi

_INVSET = {}
def inv_sorted_set(inv_sorted):
    k = id(inv_sorted)
    if k not in _INVSET: _INVSET[k] = set(inv_sorted)
    return _INVSET[k]
def is_code(w):
    """Vtable slot test: any 4-aligned address in the original text range. The function inventory misses some
    entries (e.g. CPadAttachBase slot0 0xE25C0), and stopping the slot walk there dropped the whole vtable."""
    return not w & 3 and any(lo <= w < hi for lo, hi in CODE_RANGES)

# Code in the original single RWX segment (0xD0000-0x872C00): main text ends at 0x6FF200 (Havok, CRI, newlib above
# 0x600000), plus two islands (0x77C000-0x77D600, sinit functions 0x83A000-0x849AF0). Measured from the last `jr ra`
# before each large data gap; the inventory has no function starts outside these ranges.
CODE_RANGES = ((0x000D0000, 0x006FF200), (0x0077C000, 0x0077D600), (0x0083A000, 0x00849AF0))
def in_code(a): return any(lo <= a < hi for lo, hi in CODE_RANGES)

def is_fragment(elf, a):
    """Frame fragments (shared tails / switch cases entered with the parent's frame live) pop a frame they never
    pushed: their first `addiu sp,sp,imm` (linear scan, jr-ra delay slot included) is positive. They are never
    callback targets, so a data word equal to one is not a code pointer (e.g. the string "hld\\0" at 0x7FDF68 ==
    0x00646C68, inside func_00646A40)."""
    import struct
    if not 0x000D0000 <= a < 0x006FF200: return False
    for k in range(512):
        w = struct.unpack_from('<I', elf, 0x200 + a + 4 * k - 0xD0000)[0]
        if w >> 16 == 0x27BD: return not w & 0x8000
        if w == 0x03E00008:
            d = struct.unpack_from('<I', elf, 0x200 + a + 4 * k + 4 - 0xD0000)[0]
            return d >> 16 == 0x27BD and not d & 0x8000
    return False

def jump_tables(elf, img):
    """Switch jump tables in the data window: {word address: case label}. Found from the code that uses them: a
    computed `jr R` (R != ra) with R = `lw R, k(B)`, B = `addu/daddu B, idx, base` and base a lui [+ addiu/ori]
    constant (MW `sll idx,2; addu; lw; jr`, the shape mips2c jt_target_labels translates): 235 of the 457 `jr R` in the
    code ranges (215 are tail calls through a loaded pointer, 7 gp-variable / PTMF / longjmp / island data). Extent: the `sltiu _, x, N` bound on the pre-shift index, else the run of code words within 64 KiB of
    the jr. Case labels are instructions inside the switching function, never call targets: translated switches
    compare the loaded word with the ORIGINAL label addresses, so a table word rewritten to an SH-4 address falls to
    the default case. Labels in leaf functions are no frame fragments and some are inventory starts (after a `jr ra`)."""
    import struct
    base0 = 0x00600000
    def E(a): return struct.unpack_from('<I', elf, 0x200 + a - 0xD0000)[0]
    def W(x): return struct.unpack_from('<I', img, x - base0)[0] if base0 <= x <= base0 + len(img) - 4 else None
    def last_def(r, pc, n):   # straight-line backward walk (body order, as mips2c)
        for q in range(pc - 4, max(pc - 4 * n, 0xD0000) - 4, -4):
            w = E(q)
            if mips_dest(w) == r: return q, w
        return None
    def simm(w): return (w & 0xFFFF) - ((w & 0x8000) << 1)
    out = {}
    for lo, hi in CODE_RANGES:
        for i, (w,) in enumerate(struct.iter_unpack('<I', elf[0x200 + lo - 0xD0000:0x200 + hi - 0xD0000])):
            if w & 0xFC1FFFFF != 0x8 or (w >> 21) & 31 == 31: continue             # jr R, R != ra
            pc = lo + 4 * i
            d = last_def((w >> 21) & 31, pc, 8)
            if not d or d[1] >> 26 != 0x23: continue                                # R = lw R, k(B)
            e = last_def((d[1] >> 21) & 31, d[0], 8)
            if not e or e[1] >> 26 or e[1] & 0x3F not in (0x21, 0x2D): continue        # B = addu/daddu (index + base)
            base = idx = None
            for s, o in (((e[1] >> 21) & 31, (e[1] >> 16) & 31), ((e[1] >> 16) & 31, (e[1] >> 21) & 31)):
                f = last_def(s, e[0], 64)
                if f and f[1] >> 26 == 0x0F: base, idx = (f[1] & 0xFFFF) << 16, o; break
                if f and f[1] >> 26 in (0x09, 0x0D):
                    g = last_def((f[1] >> 21) & 31, f[0], 64)
                    if g and g[1] >> 26 == 0x0F:
                        base, idx = ((g[1] & 0xFFFF) << 16) + (simm(f[1]) if f[1] >> 26 == 0x09 else f[1] & 0xFFFF), o; break
            if base is None: continue
            tb = (base + simm(d[1])) & 0xFFFFFFFF; n = None
            s = last_def(idx, e[0], 16)
            if s and s[1] and s[1] >> 26 == 0 and s[1] & 0x3F == 0 and (s[1] >> 6) & 31 == 2:   # idx = sll x, 2
                x = (s[1] >> 16) & 31
                sltiu = lambda u: u >> 26 == 0x0B and (u >> 21) & 31 == x                  # sltiu _, x, N
                for q in range(s[0] - 4, max(s[0] - 96, 0xD0000) - 4, -4):                # before the sll ...
                    if sltiu(E(q)): n = E(q) & 0xFFFF; break
                    if mips_dest(E(q)) == x: break
                for q in range(s[0] + 4, e[0], 4) if n is None else ():                   # ... or scheduled after it
                    if sltiu(E(q)): n = E(q) & 0xFFFF; break
            for k in range(min(n, 4096) if n else 4096):
                v = W(tb + 4 * k)
                if v is None or not is_code(v) or (not n and abs(v - pc) >= 0x10000): break
                out[tb + 4 * k] = v
    return out

def fnptr_select(img, elf, inv_sorted, addr_sym, cache):
    """Data-window words to rewrite at boot from the PS2 address of a linked function to its SH-4 address
    (build/game/fnptr.c, dc_psmem_patch). A word merely EQUAL to a function address may be an integer: the mode heap
    layouts (pointer table 0x753F90 -> 12 rows of s32[12] at 0x7A65E0..0x7A6820, func_000D61D0 /
    src/platform/dc_heapcfg.c) hold sizes 0x1A9000 and 0x2D5000 that are function addresses; patched, the MAdventure
    layout got TEMP_SMALL 0x40603C4C, every heap scaled x0.012: HEAP EXHAUSTED entering the first town scene after
    M0_06 (2026-12-10). So a word is patched only with code-pointer evidence:
      not in a code range, target in a code range, not a switch jump-table word (jump_tables), and
      K1 an MW vtable slot (mw_vtables.csv, secondary vtables included), or else, with an 8-aligned target (every jal
      target is), K2 a neighbour word is code (run of >= 2 pointers), K3 MW pointer-to-member {0, -1, fn},
      K4 the previous word is not a plain integer and >= 3 code words sit at a stride 8..64 through it (record
      column), K5 same guard and the original code loads the word (lw lui-hi/lo or gp: function-pointer variable).
    `code` = 8-aligned non-fragment inventory starts inside CODE_RANGES (not 0x6FF200 = TEXT_END, which the jr-ra scan
    adds; not jump-table labels) or 8-aligned overlay-area addresses. A plain integer is a positive word that is not
    code, not a data-window address and not a plausible float. The heap words follow 0x400 / 0x2EE000 / 0x177000.
    Returns (patches [(at, symbol)], skipped {reason: [at]}, fragment count)."""
    import struct, collections
    base0 = 0x00600000; top = base0 + len(img)
    def W(x): return struct.unpack_from('<I', img, x - base0)[0] if base0 <= x <= top - 4 else 0
    known = set(inv_sorted) | set(addr_sym)
    fr = {a for a in known if is_fragment(elf, a)}; frag = fr & set(addr_sym)
    jt = jump_tables(elf, img); labels = set(jt.values())
    entry = {a for a in known if not a & 7 and in_code(a) and a not in labels and a not in fr}
    def code(x): return x in entry or (0x008CEA00 <= x < 0x009A6980 and not x & 7)
    def plain_int(x): return 0 < x < 0x80000000 and not code(x) and not TEXT_END <= x < 0x009A6980 and not 0x50 <= x >> 23 <= 0xB0
    vts = set()
    for l in (open(VTCSV).read().splitlines()[1:] if os.path.exists(VTCSV) else ()):
        v = l.rsplit(',', 1)[1]
        if v.startswith('0x'): vts.update(mw_slot_addrs(img, int(v, 16)))
    loaded = set()
    for a in inv_sorted:
        if in_code(a): data_addrs(elf, inv_sorted, a, cache); loaded |= cache[('L', a)]
    def chain3(at):
        for s in range(8, 68, 4):
            n = 1; k = at - s
            while n < 3 and code(W(k)): n += 1; k -= s
            k = at + s
            while n < 3 and code(W(k)): n += 1; k += s
            if n >= 3: return True
        return False
    def why(at, v):   # None: code pointer
        if in_code(at): return 'in_code_range'
        if not in_code(v): return 'target_not_code'
        if at in jt: return 'jump_table'
        if at in vts: return None                                                        # K1
        if v & 7: return 'target_not_8_aligned'
        p = W(at - 4)
        if code(p) or code(W(at + 4)) or (p == 0xFFFFFFFF and W(at - 8) == 0): return None   # K2, K3
        if plain_int(p): return 'standalone_after_int'
        if chain3(at) or at in loaded: return None                                       # K4, K5
        return 'standalone_no_evidence'
    pats = []; skip = collections.defaultdict(list)
    for i, (v,) in enumerate(struct.iter_unpack('<I', img[TEXT_END - base0:(top - base0) & ~3])):
        if v not in addr_sym or v in frag: continue
        at = TEXT_END + 4 * i; r = why(at, v)
        if r: skip[r].append(at)
        else: pats.append((at, addr_sym[v]))
    return pats, dict(skip), len(frag)

def data_entries(img, word, known):
    """Function starts reached only through data, after a tail call (`j`) or computed jump (`jr rs`): the jal, jr-ra and
    lui+addiu rules never see them. A data-window word pointing at a code address whose preceding words end a function
    (jr / j + delay slot, nop padding skipped) is a start when (a) it is the function of a MW non-virtual
    pointer-to-member {s32 delta (4-aligned, |delta| < 64 KiB), -1, f} or (b) the target opens a frame (addiu sp, sp, -N).
    Jump-table case labels (also right after a `jr`) are neither. b18: CConverse_SqDispatch 0x356A00 -> __ptmf_scall
    0x53A030 -> 0x351C90, the 16-byte member thunk `j 0x3444B0` after the previous thunk's `j`, held only by the PMF
    {0, -1, 0x351C90} at 0x760370 -> 'computed call to PS2 code 00351c90 not linked'. Also MW virtual-call thunks
    (lw t9, 0x1C(a0); lw t9, N(t9); jr t9), this-adjusting thunks and task tables {0, id, create, ...} (0x7C0xxx)."""
    import struct
    n = len(img) // 4; W = struct.unpack_from(f'<{n}I', img); out = set()
    term = lambda x: x >> 26 == 2 or (x >> 26 == 0 and x & 0x3F == 8 and not (x >> 11) & 0x3FF)   # j / jr rs (incl. ra)
    def bound(v):
        p = v - 4
        while p > v - 72 and p > 0xD0004 and word(p) == 0: p -= 4
        return (term(word(p)) and v >= p + 8) or term(word(p - 4))
    for k in range(n):
        v = W[k]
        if v in known or v in out or not is_code(v) or v < 0xD0008: continue
        pmf = False
        if k >= 2 and W[k - 1] == 0xFFFFFFFF:
            d = W[k - 2] - (1 << 32) if W[k - 2] & 0x80000000 else W[k - 2]
            pmf = -0x10000 < d < 0x10000 and not d & 3
        f = word(v)
        if (pmf or (f >> 16 == 0x27BD and f & 0x8000)) and bound(v): out.add(v)
    return out
OVL_LO, OVL_HI = 0x008CEA00, 0x009A6980   # MWo3 overlay regions (tools/overlays.py); not in the SLUS image
def ovl_code(a): return OVL_LO <= a < OVL_HI   # overlay code: per-overlay SH-4 images (tools/overlays.py), not the main closure
# MWCC constructors return this; destructors take (this, short flag), delete the object when flag > 0 and return this. The GCC members
# do neither, so each address the game calls needs a wrapper. One body per kind, r1 = the member; a wrapper is 16 bytes (about 2,100
# of them, 44 and 60 bytes each when every one had its own body: 90 KB of resident code).
#   dc_mwdt: T = (r4 == 0) from the wrapper's delay slot. 12 bytes of stack, r5 kept over the member.
#   dc_mwct: the four stack words (arguments 5 to 8) are passed on, registers r4-r7 and fr4-fr11 as they came.
MW_BODIES = r"""__asm__(".section .text.dc_mwdt,\"ax\"\n.align 5\n.global _dc_mwdt\n.type _dc_mwdt,@function\n_dc_mwdt:\n"
"\tbt 1f\n\tsts.l pr,@-r15\n\tmov.l r4,@-r15\n\tjsr @r1\n\tmov.l r5,@-r15\n"
"\tmov.l @r15+,r5\n\texts.w r5,r5\n\tcmp/pl r5\n\tbf 2f\n\tmov.l 3f,r1\n\tjsr @r1\n\tmov.l @r15,r4\n"
"2:\tmov.l @r15+,r0\n\tlds.l @r15+,pr\n\trts\n\tnop\n1:\trts\n\tmov r4,r0\n"
".align 2\n3:\t.long _func_000D6BF0\n.size _dc_mwdt,.-_dc_mwdt\n"
".section .text.dc_mwct,\"ax\"\n.align 5\n.global _dc_mwct\n.type _dc_mwct,@function\n_dc_mwct:\n"
"\tsts.l pr,@-r15\n\tmov.l r4,@-r15\n"
"\tmov.l @(20,r15),r0\n\tmov.l r0,@-r15\n\tmov.l @(20,r15),r0\n\tmov.l r0,@-r15\n"
"\tmov.l @(20,r15),r0\n\tmov.l r0,@-r15\n\tmov.l @(20,r15),r0\n\tjsr @r1\n\tmov.l r0,@-r15\n"
"\tadd #16,r15\n\tmov.l @r15+,r0\n\tlds.l @r15+,pr\n\trts\n\tnop\n.size _dc_mwct,.-_dc_mwct\n.text\n");
"""
def mw_stub_asm(u, x, kind):
    """wrapper _u of the GCC member _x"""
    b = '_dc_mwct' if kind == 'ctor' else '_dc_mwdt'
    return (f'__asm__(".section .text.{u},\\"ax\\"\\n.align 2\\n.global _{u}\\n.type _{u},@function\\n_{u}:\\n'
            f'\\tmov.l 1f,r1\\n\\tmov.l 2f,r0\\n\\tjmp @r0\\n\\ttst r4,r4\\n1:\\t.long _{x}\\n2:\\t.long {b}\\n'
            f'.size _{u},.-_{u}\\n.text\\n");\n')

def ovl_thunk_asm(k, s, a):
    """stubs.c thunk for overlay function s (PS2 address a) named by main code: r1 = a, jump to dc_ovl_tramp
    (src/platform/dc_overlay.c), which enters the resident overlay's SH-4 function with the caller's arguments and PR"""
    return (f'__asm__(".section .text.ovlthunk{k},\\"ax\\"\\n.align 2\\n.global _{s}\\n_{s}:\\n\\tmov.l 1f, r1\\n\\tmov.l 2f, r0\\n'
            f'\\tjmp @r0\\n\\tnop\\n.align 2\\n1: .long 0x{a:08X}\\n2: .long _dc_ovl_tramp\\n.text\\n");\n')
# Link-level translation-failure classes (docs/ABI_AUDIT.md section 18, tools/audit/xlfail.py):
# a func_/lbl_ name whose address is neither code nor overlay region is DATA (s32_func_0031D500 passes the
# destructor-chain node func_008867F0 to __register_global_object; func_0053B9D0 / 0053B610 pass lbl_0086FF30 ==
# D_0086FF30 as the exception-table end): an absolute symbol at the PS2 address, never a unit / trap function.
DATA_NAME_RE = re.compile(r'(?:func|lbl)_([0-9A-F]{8})')
# C++-mangled reference to a free function declared without extern "C" (p5_func_00272F40: `void func_002676B0(void*,
# s32, void*)` -> _Z13func_002676B0PviS_): same SH-4 calling convention as the C-linkage definition for pointer /
# integer parameters, so it aliases func_ADDR. Floating, 64-bit and class-by-value parameters stay unresolved.
CFREE_RE = re.compile(r'_Z13(func_[0-9A-F]{8})((?:[PRK]*(?:[vcahstijlmb]|S\d*_))+)')
# family placeholder members the family table does not define (w10_pmf2_distinct_dispatch instances 0x325670 /
# 0x325710 / 0x3F1CC0 call W10PmfObj::W10PMF_T1_<addr>): the instance cannot link; translate it from the binary
PMF_PH_RE = re.compile(r'_ZN\d+W\d+Pmf')

def expand_roots(roots):
    """'table:LO:HI' -> func_XXXXXXXX for every code pointer word in the data window range (e.g. the
    static-initializer table 0x849AF0-0x84A0F0 run by func_00539FB0)."""
    import struct
    out = []
    img = None
    for r in roots:
        if r.startswith('table:'):
            if img is None: img = psdata_img()
            lo, hi = (int(x, 16) for x in r.split(':')[1:])
            out += [f'func_{struct.unpack_from("<I", img, a - 0x00600000)[0]:08X}' for a in range(lo, hi, 4)]
        else: out.append(r)
    return out

def main(roots):
    roots = expand_roots(roots)
    stamp = os.path.join(OUT, 'obj', 'RECIPE')
    if not os.path.exists(stamp) or open(stamp).read() != OBJ_RECIPE:
        import shutil
        shutil.rmtree(os.path.join(OUT, 'obj'), ignore_errors=True); shutil.rmtree(os.path.join(OUT, 'mips2c'), ignore_errors=True)
        os.makedirs(os.path.join(OUT, 'obj')); open(stamp, 'w').write(OBJ_RECIPE)
    by_addr, names, sdk = index()
    os.makedirs(OUT, exist_ok=True)
    fa = os.path.join(OUT, 'funcaddrs.txt')
    # function-start discovery over the original binary + data window (pure function of the inputs below): cached
    import struct, pickle, hashlib
    elf = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
    img = psdata_img()
    def w32(a): return struct.unpack_from('<I', elf, 0x200 + a - 0xD0000)[0]
    pk = hashlib.sha1(elf + img + open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv'), 'rb').read()
                      + open(__file__, 'rb').read() + repr(sorted(by_addr)).encode() + repr(sorted(roots)).encode()).hexdigest()
    pf = os.path.join(OUT, 'discovery.pickle'); t_disc = time.time()
    try: pk0, inv, built = pickle.load(open(pf, 'rb'))
    except Exception: pk0 = None
    if pk0 == pk: stat_add('cache: function discovery')
    else:
        inv = set(by_addr)
        for l in open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv')):
            c = l.split('\t')
            if c[0] == 'SLUS_218.46': inv.add(int(c[1], 16))
        inv |= {int(r[5:], 16) for r in roots if r.startswith('func_')}
        # plus every jal target and every address right after a `jr ra` + delay slot (leaf functions such as
        # trivial constructors are missing from the inventory but are referenced by address from code)
        for off in range(0x200, 0x200 + 0x700000 - 0xD0000, 4):
            w = struct.unpack_from('<I', elf, off)[0]
            if w >> 26 == 3: inv.add((w & 0x3FFFFFF) << 2)
            if w == 0x03E00008:   # function start = first non-nop word after the delay slot (alignment padding)
                o2 = off + 8
                while o2 < len(elf) - 4 and struct.unpack_from('<I', elf, o2)[0] == 0 and o2 < off + 72: o2 += 4
                inv.add(o2 - 0x200 + 0xD0000)
        # plus code addresses built by lui + addiu/ori (function pointers stored at run time, e.g. newlib's FILE
        # write hook __swrite 0x681428) when they start a function: `addiu sp,sp,-N` prologue or right after jr ra
        hi = {}; built = []   # (instruction address, code address it materialises)
        for a in range(0xD0000, 0x6FF1E4, 4):
            w = w32(a); op = w >> 26
            if op == 0x0F: hi[(w >> 16) & 31] = ((w & 0xFFFF) << 16, a)
            elif op in (0x09, 0x0D) and (w >> 21) & 31 in hi and a - hi[(w >> 21) & 31][1] <= 32:
                imm = w & 0xFFFF
                v = (hi[(w >> 21) & 31][0] + (imm - 0x10000 if op == 0x09 and imm & 0x8000 else imm)) & 0xFFFFFFFF
                if 0xD0008 <= v < 0x6FF1E4 and not v & 3 and v in inv: built.append((a, v))
                elif 0xD0008 <= v < 0x6FF1E4 and not v & 3:
                    f = w32(v)
                    # previous terminator, skipping nop alignment padding: jr ra / jr reg / j (tail call) + delay slot
                    p = v - 4
                    while p > v - 72 and w32(p) == 0: p -= 4
                    term = lambda t: (t >> 26 == 0 and t & 0x3F == 8) or t >> 26 == 2   # jr (incl. jr ra) / j
                    if ((f >> 16) == 0x27BD and f & 0x8000) or term(w32(p - 4)) or term(w32(p)): inv.add(v); built.append((a, v))
        pre = {}; inv_sorted = sorted(inv); extra = set()
        for a0 in inv_sorted:
            if is_code(a0):
                for _, sl in mips_vtables(elf, inv_sorted, img, a0, pre): extra |= set(sl)
        for sl in vtable_slots(img, inv).values(): extra |= set(sl)
        inv |= extra
        inv |= data_entries(img, w32, inv)   # PMF member thunks, frame-opening table entries after j / jr
        pickle.dump((pk, inv, built), open(pf + '.tmp', 'wb')); os.replace(pf + '.tmp', pf)
        stat_add('function discovery (scan)', time.time() - t_disc)
    open(fa, 'w').write(''.join(f'{a:08X}\n' for a in sorted(inv) if 0x000D0000 <= a < 0x008CEA00))
    os.environ['MIPS2C_FUNCS'] = fa
    vtabs = vtable_slots(img, inv); vt_done = set(); inv_sorted = sorted(inv); mvt_cache = {}; scanned = set()
    want = list(roots); seen = set(); objs = []; addr_sym = {}; done_src = set(); defined = set(); undef = set(); fails = []; aliases = {}; mwref = {}; defmw = {}; owner_obj = {}
    absdata = {}; cfree = {}   # data-address func_/lbl_ names -> address; C++ free-function refs -> func_ADDR
    ovlref = {}   # overlay-region code (tools/overlays.py images, not the main image): symbol -> PS2 address
    # Parallel build: the closure walk below stays serial (deterministic link order and duplicate handling);
    # a pool compiles the units of pending symbols ahead of it. Each unit is built once (futures keyed by unit).
    import mips2c
    UCC.append(unitcc.UnitCC(OUT, JOBS, CXX, INC_DIRS, mips2c.PRELUDE, stat_add, run=lambda cmd: in_worker(run_cmd, cmd)[::2]))
    pool = UnitPool(JOBS + UCC[0].extra_threads()); unit_addr = {}; linked_units = []   # (path, inst) -> address its build was given
    import bisect
    inv_sorted2 = sorted(inv); builds_in = {}; dref_cache = {}; walk_cache = {}; inv_set2 = set(inv)
    # function-pointer tables in the data window: [lo, hi) runs of >= 2 starts (game + library), NULL holes included
    run_lo, run_hi = fn_table_runs(img, inv_set2)
    for ia, v in built:
        k = bisect.bisect_right(inv_sorted2, ia) - 1
        if k >= 0: builds_in.setdefault(inv_sorted2[k], set()).add(v)
    def gen_path(a): return os.path.join(OUT, 'bin2asm', 'asm', f'func_{a:08X}.cpp')
    def build_unit(path, inst, a):
        if path.startswith(os.path.join(OUT, 'bin2asm')):   # no decomp source: translate the original binary
            if not os.path.exists(path) or os.path.getmtime(path) < os.path.getmtime(content_stamp('bin2asm-src', [os.path.join(HERE, 'bin2asm.py')])):
                os.makedirs(os.path.dirname(path), exist_ok=True)
                rc, out, err = in_worker(run_cmd, [os.path.expanduser('~/src/venv/bin/python'), os.path.join(HERE, 'bin2asm.py'), f'{a:08X}'])
                if rc: return None, 'bin2asm: ' + err.strip()[-160:]
                open(path, 'w').write(out)
        r = compile_one(path, inst, a)
        if r[0]: _NMV.pop(r[0], None); unit_post(r[0])   # memo only: an up-to-date object keeps its nm cache entry
        return r
    VTK = _VTK[0] = frozenset(vtabs); vtk_id = hashlib.sha1(repr(sorted(vtabs)).encode()).hexdigest()[:8]; vtw = {}   # object -> ((mtime_ns, size), its words that are vtable addresses)
    def unit_post(obj):   # in the thread that built the unit
        try:
            with _NMC_LOCK: _nmc_load(); e = _NMC.get(obj)
            st = os.stat(obj)   # the entry: (mtime_ns, size), symbols, (vtable set, words)
            if e and e[0] == (st.st_mtime_ns, st.st_size) and len(e) == 3 and e[2][0] == vtk_id: k, syms, (_, w) = e; stat_add('cache: nm')
            else:
                k, syms, w = in_worker(obj_info, obj, e and e[0])
                if syms is None: syms = e[1]; stat_add('cache: nm')
                with _NMC_LOCK: _NMC[obj] = (k, syms, (vtk_id, w)); _NMC_DIRTY[0] = True
            _NMV[obj] = syms; vtw[obj] = (k, w)
        except Exception: pass   # the walk reads it itself (and fails there as before)
    def unit(path, inst, a, urgent=True):
        k = (path, inst); unit_addr.setdefault(k, a)   # first request's address, as before
        return pool.submit(k, build_unit, (path, inst, unit_addr[k]), urgent)
    def peek_addr(s):   # side-effect-free version of the address resolution below (prefetch only)
        a = addr_of(s, names)
        if a is None and s.startswith('_Z'):
            cv = mwmangle.convert(s)
            if cv and cv[0] in names: return names[cv[0]]
            m = re.search(r'\d+func_([0-9A-F]{8})E', s) or re.search(r'N\d+C[CD]_([0-9A-F]{8})(C[12]|D[012])E', s)
            mo = re.search(r'N\d+CO_([0-9A-F]{8})_([0-9A-F]{8})(C[12]|D[012])E', s)
            if mo and cv: return int(mo.group(1 if mo.group(3)[0] == 'C' else 2), 16)
            if m and cv: return int(m.group(1), 16)
        return a
    force_bin = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt'))
                 if l.strip() and not l.startswith('#')}
    # decomp callers that rely on MIPS argument-register pass-through (tools/passthru_scan.py): GCC would pass
    # garbage, the original binary translated keeps the register semantics exactly
    import passthru_scan
    t = time.time(); pt = passthru_scan.flagged(); stat_add('passthru_scan', time.time() - t)
    force_bin |= pt; print(f'passthru: {len(pt)} decomp callers translated from the binary instead')
    # decomp C/C++ units calling the libgcc fp-bit soft-double routines (0x686000-0x68A000): MW passes a double in ONE
    # 64-bit GPR and returns it in a 64-bit v0, which no GCC declaration reproduces (double -> SH-4 FP registers,
    # s32 -> high word lost). Translated from the binary instead (src/prof/patches/softfp_abi.md).
    t = time.time(); fpb = fpbit_users(by_addr); stat_add('fp-bit user scan', time.time() - t)
    force_bin |= fpb; print(f'fp-bit: {len(fpb)} decomp units calling soft-double routines translated from the binary')
    # register forwarders (docs/ABI_AUDIT.md section 21): the original ends a path in a computed tail call that passes
    # its incoming a0-t3 / f12-f19 on (`lw R, k(B); jr R`, not a jump table): the particle allocator trampolines
    # 0x108500 / 0x1084F0 (`lw v0, -0x7540(gp); jr v0`), MW virtual-call tail thunks. Their decomp C++ calls the pointer
    # with fewer arguments than it forwards (`void func_00108500() { D_00870A30(); }`): GCC passes the rest only by not
    # touching r4-r7 / fr4-fr11, and native-prototype narrowing cut the 0x108500 row to 0 0, so translated callers passed
    # no size (HEAP_ALLOC BAD 0x125A300). Translated from the binary, mips2c forwards every argument explicitly.
    def ind_forwarder(a):
        """True when the original function at a ends a path in `lw R, k(B); jr R` (R != ra) whose base B is not a jump
        table address (`addu B, index, table` right before the load): a computed tail call that forwards a0-t3 / f12-f19."""
        k = bisect.bisect_right(inv_sorted2, a); end = min(inv_sorted2[k] if k < len(inv_sorted2) else a + 0x800, a + 0x800)
        word = lambda pc: struct.unpack_from('<I', elf, pc - 0xD0000 + 0x200)[0] if pc >= a else 0
        for pc in range(a + 4, end, 4):
            w = word(pc)
            if w & 0xFC1FF83F != 0x8 or (w >> 21) & 31 == 31: continue          # jr R, R != ra
            r = (w >> 21) & 31; q = pc - 4
            if word(q) == 0 and q > a: q -= 4                                     # one nop between load and jump
            lw = word(q)
            if lw >> 26 != 0x23 or (lw >> 16) & 31 != r: continue                # R loaded just before the jump
            b, t = (lw >> 21) & 31, word(q - 4)
            if t >> 26 == 0 and t & 0x3F in (0x21, 0x2D) and (t >> 11) & 31 == b and (t >> 16) & 31 and (t >> 21) & 31:
                continue                                                          # jump table: lw R, k(index + table)
            return True
        return False
    t = time.time()
    fwd = {a for a, lst in by_addr.items() if lst and 0xD0000 <= a < 0x6FF1E4 and not unit_class(lst[0][0])[0] and ind_forwarder(a)}
    stat_add('register forwarder scan', time.time() - t)
    force_bin |= fwd; print(f'register forwarders: {len(fwd)} decomp units translated from the binary: {" ".join(f"{x:06X}" for x in sorted(fwd))}')
    # a port replacement (src/game/asm_c) stands for the original by its own proof: the scans above read the decomp unit it replaces
    # (0x1F9590 / 0x1F9600 / 0x1F9670 kept their translations); only a line in force_bin.txt switches one off
    listed = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
    force_bin -= {a for a, lst in by_addr.items() if lst and '/asm_c/' in lst[0][0]} - listed
    bin_fallback = set()   # one-function decomp units that define no entry symbol for their own address
    custom_del = set()     # MW destructors with a class-specific delete (translated from the binary)
    def custom_delete(a):
        """True when the original function at a never calls the global operator delete 0x000D6BF0 (jal / j)."""
        k = bisect.bisect_right(inv_sorted2, a); end = min(inv_sorted2[k] if k < len(inv_sorted2) else a + 0x800, a + 0x800)
        for pc in range(a, end, 4):
            w = struct.unpack_from('<I', elf, pc - 0xD0000 + 0x200)[0]
            if w >> 26 in (2, 3) and (w & 0x3FFFFFF) << 2 == 0x000D6BF0: return False
        return True
    def srcs_for(a):
        if (a in force_bin or a in bin_fallback) and BIN2ASM:   # decomp source not layout-faithful
            return [(gen_path(a), None)] if in_code(a) else []     # bin2asm reads the SLUS image: no overlay / data
        srcs = by_addr.get(a, [])
        if not srcs and in_code(a) and BIN2ASM: srcs = [(gen_path(a), None)]
        return srcs[:1]
    abiwidth.facts_load(FACTS_PATH, facts_version(), _reroot)
    if PROTO_MASKS and os.path.exists(PROTO_EXCL): proto_excl = {int(x, 16) for x in open(PROTO_EXCL).read().split()}
    else: proto_excl = set()
    def native_row(p):
        """a mask row a native's prototype can narrow. A 0 0 row narrows nothing; it is still evaluated when the argmask run used
        it as a fixed row (re-check below)"""
        return PROTO_MASKS and len(p) >= 5 and p[4] == '-' and (p[1] != '0' or p[2] != '0' or int(p[0][5:], 16) in fixed_used)
    def native_pr(a):
        """the declared prototype of the decomp C++ unit this link takes for address a, or None"""
        ss = srcs_for(a)
        return (a not in sdk and a not in proto_excl and ss and ss[0][1] is None and ss[0][0].startswith(SRC + os.sep)
                and ss[0][0].endswith('.cpp') and '/families/' not in ss[0][0] and unit_class(ss[0][0])[:2] == (False, False)
                and f'func_{a:08X}' not in XARGS_NAMES and abiwidth.fact(ss[0][0], ('proto', a), lambda: native_proto(ss[0][0], a))) or None
    # argument-register masks (tools/argmask.py): rerun when its inputs' content changes; argmask.txt is rewritten
    # only when the masks change, so unchanged masks keep every translated unit cached
    # mips2c.py enters as the part argmask can observe (py_slice): a translator edit outside it (most rounds) no
    # longer re-runs argmask (serial: laptop 231 s in b56, 985 s in b53; Deck 273-389 s)
    ins = [fa, os.path.join(PORT, 'src', 'game', 'sdk_map.txt'), VTCSV] + [os.path.join(HERE, x) for x in ('argmask.py', 'bin2asm.py', 'mips2c.py')]
    fx_used = open(ARGMASK_FIXED_TXT).read() if PROTO_MASKS and os.path.exists(ARGMASK_FIXED_TXT) else ''
    fixed_used = {int(q[0][5:], 16): (int(q[1]), int(q[2])) for q in (x.split() for x in fx_used.splitlines()) if len(q) >= 3}
    # a fixed row whose function this link does not define natively any more would make the run below worthless (the check after
    # the eff rows finds it and starts again): what that second run would get is written before the first
    if fixed_used and os.path.exists(ARGMASK):
        pr0 = {a2: (pr[0], pr[1]) for a2, n2 in sdk.items() if (pr := sdk_proto(n2))}; fix0 = dict(pr0)   # the last run's rows
        for l in open(ARGMASK):
            p = l.split()
            if native_row(p) and (pr := native_pr(a := int(p[0][5:], 16))): pr0[a] = (pr[0], pr[1]); fix0[a] = (min(int(p[1]), pr[0]), min(int(p[2]), pr[1]))
        fx_new, gone = argmask_fixed_next(fixed_used, fx_used, fix0, pr0)
        if gone and fx_new is not None:
            fx_used = fx_new; fixed_used = pr0
            open(ARGMASK_FIXED_TXT + '.tmp', 'w').write(fx_used); os.replace(ARGMASK_FIXED_TXT + '.tmp', ARGMASK_FIXED_TXT)
            print(f'gamelink: ARGMASK_FIXED: {len(gone)} rows this link does not back ({", ".join(f"{x:08X}" for x in gone[:8])}): written anew before argmask')
    base = b''.join(open(x, 'rb').read() for x in ins[:5]) + argmask_m2c_part(ins[3], ins[5])
    key = hashlib.sha1(base + (b'FIXED\n' + fx_used.encode() if fx_used else b'')).hexdigest()
    kf = ARGMASK + '.key'
    if not all(os.path.exists(x) for x in (ARGMASK, MAYDEF, VSITES, kf)) or open(kf).read() != key:
        aenv = dict(os.environ, ARGMASK_MAYDEF_OUT=MAYDEF + '.tmp', ARGMASK_VSITES_OUT=VSITES + '.tmp')
        # what the natives cannot change (most of the time) comes from the host's store, one file for all trees
        aenv['ARGMASK_STATIC'] = os.path.join(os.path.dirname(OCACHE), 'argmask', hashlib.sha1(base + sys.version.encode()).hexdigest() + '.bin')
        aenv.pop('ARGMASK_FIXED', None)
        if fx_used: aenv['ARGMASK_FIXED'] = ARGMASK_FIXED_TXT
        r = subprocess.run([os.path.expanduser('~/src/venv/bin/python'), os.path.join(HERE, 'argmask.py'), ARGMASK, ins[1], fa],
                           capture_output=True, text=True, env=aenv)
        for x in (MAYDEF, VSITES):   # rewritten only on change: unchanged summaries keep units cached
            if not r.returncode and (not os.path.exists(x) or open(x).read() != open(x + '.tmp').read()): os.replace(x + '.tmp', x)
        print(r.stdout.strip() or r.stderr.strip()[-300:])
        if r.returncode: raise SystemExit('argmask failed')
        open(kf, 'w').write(key)
    os.environ['MIPS2C_MASKS'] = ARGMASK; os.environ['MIPS2C_MAYDEF'] = MAYDEF
    # 64-bit returns (argmask column 6 'w', src/prof/patches/softfp_abi.md) apply only to callees linked as
    # translations: a decomp C/C++ callee returns its declared type (a 32-bit int leaves r1 undefined), so the flag is
    # dropped where the link uses a C/C++ unit. Written only when changed (asm units depend on this file).
    # Column 4 (callee reads incoming stack args) drives selective dc_mips_argsp publication (MIPS2C_ARGSP=sel: mips2c
    # skips `dc_mips_argsp = sp` before direct calls to rows with 0). For a translated callee it is mips2c's own inoffs
    # rule (the mips2c callee guard enforces it); a native callee can only consume the store by naming dc_mips_argsp,
    # so rows get 1 exactly where the linked code may read it (argsp_reader).
    # Native callees with a full-arity row get min(row, declared prototype) per class (native_proto; PROTO_EXCL lists
    # addresses an earlier link resolved to another definition).
    eff, nat, pub = [], 0, 0
    width_rows = []; rev_names = collections.defaultdict(set)   # native 64-bit argument widths (abiwidth.eff_row)
    for n2, v2 in names.items(): rev_names[v2].add(n2)
    proto_rows = {}; proto_sdk = 0
    nat_fix = {}; nat_path = {}   # ARGMASK_FIXED rows of this link (natives with a scalar prototype, SDK aliases)
    nat_pr = {}   # their declared prototypes: upper bounds of nat_fix whatever the argmask rows (argmask_fixed_next)
    for l in open(ARGMASK):
        p = l.split()
        if native_row(p):
            a = int(p[0][5:], 16); ss = srcs_for(a)
            if pr := native_pr(a):
                ni, nf = min(int(p[1]), pr[0]), min(int(p[2]), pr[1])
                nat_fix[a] = (ni, nf); nat_path[a] = ss[0][0]; nat_pr[a] = (pr[0], pr[1])
                if (ni, nf) != (int(p[1]), int(p[2])):
                    l = ' '.join([p[0], str(ni), str(nf)] + p[3:]) + '\n'; proto_rows[a] = ss[0][0]
            p = l.split()
        if len(p) >= 5 and int(p[1]) > 0:   # 64-bit integer arguments of a native callee (tools/abiwidth.py, F1-u64)
            a = int(p[0][5:], 16); ss = srcs_for(a)
            if (a not in sdk and ss and ss[0][0].endswith((".cpp", ".c")) and not ss[0][0].startswith(os.path.join(OUT, "bin2asm"))
                    and '/asm_c/' not in ss[0][0] and not unit_class(ss[0][0])[0]
                    and (p[4] != '-' or abiwidth.fact(ss[0][0], 'wide', lambda: abiwidth.has_wide(abiwidth._file(ss[0][0])[0])))):
                ns = {f'func_{a:08X}'} | rev_names[a]
                r = abiwidth.fact(ss[0][0], ('regs', ss[0][1], *sorted(ns)), lambda: next((abiwidth.regs(ret2, ps2) for _, ret2, ps2, k2 in abiwidth.sigs(abiwidth.unit_text(*ss[0]), ns) if k2 == 'def'), None))
                nw = abiwidth.eff_row(p, r)
                if nw is not None:   # translated callers pass what the linked native definition reads
                    width_rows.append(f'{p[0]} {p[4]} -> {nw} ({os.path.relpath(ss[0][0], REPO)})')
                    l = ' '.join(p[:4] + [nw] + p[5:]) + '\n'
            p = l.split()
        if len(p) >= 6 and p[5] == 'w':
            ss = srcs_for(a := int(p[0][5:], 16))
            if ss and not ss[0][0].startswith(os.path.join(OUT, 'bin2asm')) and not unit_class(ss[0][0])[0] \
                    and not abiwidth.fact(ss[0][0], ('ret64', ss[0][1], a, *sorted(rev_names[a])), lambda: native_ret64(ss[0], a, names)):   # a 64-bit native return keeps r0:r1
                l = ' '.join(p[:5]) + '\n'; nat += 1
        p = l.split()
        if len(p) >= 4 and int(p[0][5:], 16) in sdk:   # SDK alias: native code, column 4 = whether it names dc_mips_argsp
            c4 = '1' if sdk_reads_argsp(sdk[int(p[0][5:], 16)]) else '0'
            if c4 != p[3]: l = ' '.join(p[:3] + [c4] + p[4:]) + '\n'; pub += c4 == '1'
        elif len(p) >= 4 and p[3] == '0' and argsp_reader(int(p[0][5:], 16), srcs_for(int(p[0][5:], 16)), sdk):
            l = ' '.join(p[:3] + ['1'] + p[4:]) + '\n'; pub += 1
        eff.append(l)
    if PROTO_MASKS:   # SDK aliases: rows from the replacement's prototype (sdk_proto)
        have = {e.split()[0] for e in eff if e.split()}
        for a2, n2 in sorted(sdk.items()):
            if f'func_{a2:08X}' not in have and (pr := sdk_proto(n2)):
                eff.append(f'func_{a2:08X} {pr[0]} {pr[1]} {1 if sdk_reads_argsp(n2) else 0} -\n'); proto_sdk += 1
                nat_fix[a2] = (pr[0], pr[1]); nat_pr[a2] = (pr[0], pr[1])
    if PROTO_MASKS:   # ARGMASK_FIXED (i30): the rows the argmask run cut at must still be native and no wider here
        fx_write, fbad = argmask_fixed_next(fixed_used, fx_used, nat_fix, nat_pr)
        if fx_write is not None:   # warm start (the next argmask run's key and rows), or the rerun's upper bounds
            open(ARGMASK_FIXED_TXT + '.tmp', 'w').write(fx_write); os.replace(ARGMASK_FIXED_TXT + '.tmp', ARGMASK_FIXED_TXT)
        if fbad:   # translations would pass a fixed callee more than its callers' masks assumed: rerun argmask now
            print(f'gamelink: ARGMASK_FIXED: {len(fbad)} rows not backed by a native definition of this link or narrower '
                  f'than it ({", ".join(f"{x:08X}" for x in fbad[:8])}): {os.path.relpath(ARGMASK_FIXED_TXT, PORT)} '
                  f'rewritten with the prototypes, rerunning')
            nm_save()
            k = int(os.environ.get('GAMELINK_PROTO_RERUN', '0'))
            if k >= 3: raise SystemExit('gamelink: ARGMASK_FIXED rows still unbacked after 3 reruns')
            os.environ['GAMELINK_PROTO_RERUN'] = str(k + 1); sys.stdout.flush(); sys.stderr.flush()
            reexec()
    # tail calls (B56-S, argmask `T F G` / `R F` lines): a translation leaving through `j G` at its entry sp hands G its
    # caller's dc_mips_argsp (mips2c pubsp), so its callers must publish when G may read stack args (effective column 4,
    # no row = reader) or the jump is computed; fixpoint over thunk chains. Only functions linked as translations
    tl = [l.split() for l in open(VSITES) if l.startswith(('T ', 'R '))]
    if tl:
        row = {q[0]: k for k, q in enumerate(x.split() for x in eff) if len(q) >= 4 and q[0].startswith('func_')}
        rd = lambda f: f not in row or eff[row[f]].split()[3] == '1'
        def tr_(f):
            ss = srcs_for(int(f[5:], 16))
            return bool(ss) and (ss[0][0].startswith(os.path.join(OUT, 'bin2asm')) or unit_class(ss[0][0])[0])
        nfw = 0; ch = True
        while ch:
            ch = False
            for q in tl:
                f = f'func_{q[1]}'
                if f in row and not rd(f) and (q[0] == 'R' or rd(f'func_{q[2]}')) and tr_(f):
                    p = eff[row[f]].split(); eff[row[f]] = ' '.join(p[:3] + ['1'] + p[4:]) + '\n'; nfw += 1; ch = True
        print(f'argsp: {nfw} functions forward their caller\'s dc_mips_argsp at a tail call (column 4 -> 1)')
    eff = ''.join(eff)
    if not os.path.exists(ARGMASK_EFF) or open(ARGMASK_EFF).read() != eff: open(ARGMASK_EFF, 'w').write(eff)
    os.environ['MIPS2C_MASKS'] = ARGMASK_EFF
    # vtable-slot jalr sites where no slot member's linked code reads dc_mips_argsp (effective column 4; a member
    # without a row or a slot with overlay members counts as a reader): mips2c skips the store there (B53-A)
    c4 = {int(q[0][5:], 16): q[3] == '1' for q in (x.split() for x in eff.splitlines()) if len(q) >= 4 and q[0].startswith('func_')}
    need = {}; sites = []; dv = []
    for l in open(VSITES):
        q = l.split()
        if q and q[0] == 'S': need[int(q[1])] = q[2] == '1' or any(c4.get(int(x, 16), True) for x in q[3:])
        elif q and q[0] == 'J': sites.append((q[1], int(q[2])))
        elif q and q[0] == 'D' and int(q[2], 16) in c4 and int(q[2], 16) not in (0x0053A030, 0x0053A070): dv.append(f'{q[1]} func_{q[2]}\n')
    nosp = ''.join(f'{a}\n' for a, k in sites if not need.get(k, True))
    if not os.path.exists(NOSP) or open(NOSP).read() != nosp: open(NOSP, 'w').write(nosp)
    os.environ['MIPS2C_NOSP'] = NOSP
    # predicted vtable targets (B55-D): mips2c calls the function directly (narrowed arguments, no mips_resolve) when the
    # loaded slot word equals func_<target>, which resolves like any translated direct call (aliases / C-name wrappers
    # below) to the symbol the vtable word is patched to (addr_sym, fnptr.c); a target outside the link is pulled in
    dv = ''.join(dv)
    if not os.path.exists(DEVIRT) or open(DEVIRT).read() != dv: open(DEVIRT, 'w').write(dv)
    os.environ['MIPS2C_DEVIRT'] = DEVIRT
    print(f'devirt: {dv.count(chr(10))} vtable call sites with a predicted target')
    # inline candidates (B56-L, argmask `I` lines: tiny leaves / tail-call thunks, mips2c.inline_core) whose linked code
    # is the translation of those very words (a bin2asm unit or a decomp asm unit) or a matched decomp C/C++ unit of
    # the decomp tree (ws-cg 2026-12-21: MWCC compiles that source to exactly these words, so the core IS its original
    # behaviour; 11.9k call sites in translated code, b196 DR). Not: asm_c or any other port-side source, a family
    # instance, an SDK alias, overlay code, a PTMF helper, an xargs.h GCC-ABI entry, or a function the link wraps
    # (Makefile GAME_WRAPS / WATCH_WRAPS, any build variant). mips2c replaces direct calls to them by their core (+ the
    # call to the target) where the core reads only registers of the callee's mask row (mips2c.inline_row_ok: a
    # native callee's row is its ARGMASK_FIXED prototype)
    wraps = set()
    for l in open(os.path.join(PORT, 'Makefile'), errors='replace'):
        if re.match(r'\s*(GAME_WRAPS|WATCH_WRAPS)\s*[+:]?=', l):
            for t in re.findall(r'[A-Za-z_]\w*', l.split('=', 1)[1].split('#')[0]):
                a2 = addr_of(t, names)
                if a2 is not None: wraps.add(a2)
    wn = collections.defaultdict(set)   # 64-bit arguments / results of wrapped functions: the native must declare them 64-bit
    for a2 in wraps: wn[f'func_{a2:08X}'] |= {f'func_{a2:08X}'} | rev_names[a2]
    nat_c = [os.path.join(d, f) for sub in ('platform', 'pvr', 'prof') for d, _, fs in os.walk(os.path.join(PORT, 'src', sub)) for f in sorted(fs) if f.endswith('.c')]
    if wm := abiwidth.wrap_mismatches([l.split() for l in eff.splitlines()], wn, nat_c):
        sys.exit('64-bit arguments / results of wrapped functions (argmask columns 5, 6) that their natives do not take so:\n'
                 + '\n'.join(f'  {n}: row `{r}`, native {d}' for n, r, d in wm))
    il = []
    for l in open(VSITES):
        if not l.startswith('I '): continue
        _, a2, g2, core = l.rstrip('\n').split(' ', 3)
        a2 = int(a2, 16)
        if a2 in sdk or ovl_code(a2) or a2 in wraps or a2 in (0x0053A030, 0x0053A070) or f'func_{a2:08X}' in XARGS_NAMES: continue
        ss = srcs_for(a2)
        if not ss or not (ss[0][0].startswith(os.path.join(OUT, 'bin2asm')) or unit_class(ss[0][0])[0]
                          or (ss[0][0].startswith(SRC + os.sep) and ss[0][1] is None and '/families/' not in ss[0][0])): continue
        il.append(f'func_{a2:08X}\t{"-" if g2 == "-" else "func_" + g2}\t{core}\n')
    il = ''.join(il)
    if not os.path.exists(INLINE) or open(INLINE).read() != il: open(INLINE, 'w').write(il)
    os.environ['MIPS2C_INLINE'] = INLINE
    os.environ['MIPS2C_HOTIND'] = HOTIND
    print(f'inline: {il.count(chr(10))} tiny translated leaves / tail-call thunks; hot computed-call functions: '
          f'{sum(1 for l in open(HOTIND) if l.split("#")[0].split()) if os.path.exists(HOTIND) else 0}')
    print(f'argsp: {nosp.count(chr(10))} of {len(sites)} vtable-slot call sites skip dc_mips_argsp (no slot member reads it)')
    cfg = f'TRACE={os.environ["MIPS2C_TRACE"]} ARGSP={os.environ["MIPS2C_ARGSP"]}\n'
    if not os.path.exists(M2C_CFG) or open(M2C_CFG).read() != cfg: open(M2C_CFG, 'w').write(cfg)
    for w in width_rows: print(f'argwidth: {w}')
    print(f'wide returns: {eff.count(" w\n")} translated, {nat} dropped (C/C++ callee); '
          f'stack-arg rows forced to publish (linked code may read dc_mips_argsp): {pub}; '
          f'native-prototype masks narrowed: {len(proto_rows)} ({len(proto_excl)} excluded), SDK alias rows: {proto_sdk}, '
          f'ARGMASK_FIXED rows: {len(fixed_used)} used, {len(nat_fix)} for the next run')
    abiwidth.facts_save(FACTS_PATH, facts_version())   # not lost with a link that fails
    m2c_deps_load()
    # warm start: queue the units the previous run linked (link order). A source basename shared by two units (e.g. a
    # decomp func_X.cpp and the bin2asm func_X.cpp) maps to one generated mips2c/hw path: those stay walk-ordered.
    UL = os.path.join(OUT, 'units.list')
    if os.path.exists(UL) and os.environ.get('GAMELINK_WARM', '1') == '1':
        prev = [r for r in (l.rstrip('\n').split('\t') for l in open(UL)) if len(r) == 3 and re.fullmatch(r'-|\d+', r[1]) and re.fullmatch(r'[0-9A-F]{8}', r[2])]
        o = dict.fromkeys(r[0] for r in prev); o = dict(zip(o, _reroot(o))); prev = [[o[p], i, a] for p, i, a in prev]   # a copied tree: its own paths
        bn = collections.Counter(os.path.basename(p) for p in {p for v in by_addr.values() for p, _ in v} | {r[0] for r in prev})
        b2a = os.path.join(OUT, 'bin2asm')
        for p, i, a in prev:
            b = os.path.basename(p)
            if bn[b] == 1 and (p.startswith(b2a) or not re.fullmatch(r'func_[0-9A-F]{8}\.cpp', b)):
                unit(p, None if i == '-' else int(i), int(a, 16), urgent=False)
    while want:
        for s2 in want[-4 * JOBS:]:   # prefetch: start compiling units of upcoming symbols
            if s2 in seen: continue
            a2 = peek_addr(s2)
            if a2 is None or a2 in sdk or ovl_code(a2): continue
            for path2, inst2 in srcs_for(a2):
                if (path2, inst2) not in done_src: unit(path2, inst2, a2)
        s = want.pop()
        if s in seen: continue
        seen.add(s)
        md = DATA_NAME_RE.fullmatch(s)
        if md and not in_code(int(md.group(1), 16)) and not OVL_LO <= int(md.group(1), 16) < OVL_HI:
            absdata[s] = int(md.group(1), 16); continue
        mf = CFREE_RE.fullmatch(s)
        if mf: cfree[s] = mf.group(1); want.append(mf.group(1)); continue
        a = addr_of(s, names)
        if a is None and s.startswith('_Z'):     # GCC-mangled member -> MW name -> original address
            cv = mwmangle.convert(s)
            if cv and cv[0] in names: a = names[cv[0]]; mwref[s] = (a, cv[1])
            else:   # placeholder names carry the address: method func_XXXXXXXX, class CC_/CD_<addr> ctor/dtor
                m = re.search(r'\d+func_([0-9A-F]{8})E', s) or re.search(r'N\d+C[CD]_([0-9A-F]{8})(C[12]|D[012])E', s)
                mo = re.search(r'N\d+CO_([0-9A-F]{8})_([0-9A-F]{8})(C[12]|D[012])E', s)   # CO_<ctor>_<dtor>
                if mo and cv: a = int(mo.group(1 if mo.group(3)[0] == 'C' else 2), 16); mwref[s] = (a, cv[1])
                elif m and cv: a = int(m.group(1), 16); mwref[s] = (a, cv[1])
                elif m and 'func_' in m.group(0):   # const / substitution forms mwmangle does not parse: still a method
                    a = int(m.group(1), 16); mwref[s] = (a, 'method')
        if a is None: continue
        if ovl_code(a): ovlref[s] = a; continue   # per-overlay SH-4 image; main code reaches it through a thunk
        if a in sdk: aliases[s] = sdk[a]; continue
        failed_now = False
        for path, inst in srcs_for(a):
            if (path, inst) in done_src: continue
            done_src.add((path, inst))
            obj, err = unit(path, inst, a).result()
            if not obj and BIN2ASM and not path.startswith(os.path.join(OUT, 'bin2asm')) and 0x000D0000 <= a < 0x006FF1E4 \
                    and (gen_path(a), None) not in done_src:
                # decomp source does not compile for SH-4 (missing declarations, EE-only constructs): translate the
                # ORIGINAL function from the binary instead (same semantics as the matched source)
                fails.append((s, os.path.relpath(path, REPO), err + ' [-> bin2asm fallback]'))
                path, inst = gen_path(a), None; done_src.add((path, inst))
                obj, err = unit(path, inst, a).result()
            if not obj: fails.append((s, os.path.relpath(path, REPO), err)); failed_now = True; continue
            ph = sorted(x for x in nm(obj, '-u') if PMF_PH_RE.match(x) and not ((lambda cv: cv and cv[0] in names)(mwmangle.convert(x)))) \
                if inst is not None and BIN2ASM and in_code(a) and (gen_path(a), None) not in done_src else []
            if ph:
                fails.append((s, os.path.relpath(path, REPO), f'references {ph[0]} (family placeholder not in the family table) [-> bin2asm fallback]'))
                path, inst = gen_path(a), None; done_src.add((path, inst))
                obj, err = unit(path, inst, a).result()
                if not obj: fails.append((s, os.path.relpath(path, REPO), err)); failed_now = True; continue
            shadow = data_shadow(obj, names) if not path.startswith(os.path.join(OUT, 'bin2asm')) else []
            if shadow and BIN2ASM and (inst is not None or ADDR_RE.search(path)) and 0x000D0000 <= a < 0x006FF1E4 \
                    and (gen_path(a), None) not in done_src:
                # one-function decomp unit defining data that cannot bind to the original storage (data_shadow): the
                # ORIGINAL function translated from the binary uses the absolute objects / MW vtables exactly
                fails.append((s, os.path.relpath(path, REPO), f'defines {shadow[0]} (data shadow) [-> bin2asm fallback]'))
                path, inst = gen_path(a), None; done_src.add((path, inst))
                obj, err = unit(path, inst, a).result()
                if not obj: fails.append((s, os.path.relpath(path, REPO), err)); failed_now = True; continue
            elif shadow:   # multi-function unit: cannot be swapped per address; reported for a source fix
                fails.append((s, os.path.relpath(path, REPO), f'defines {", ".join(shadow[:3])} (data shadow, multi-function unit: linked as is)'))
            # -fno-weak (DECOMP_FLAGS): an inline definition of the unit's OWN function is emitted as a local copy.
            # The owner unit's copy is the canonical definition -> export it (idempotent on cached objects).
            own = sorted(x for x in lsyms(obj) if x == s or addr_of(x, names) == a)
            if own: subprocess.run(['sh-elf-objcopy'] + [f'--globalize-symbol=_{x}' for x in own] + [obj]); nm_forget(obj); stat_add('fno-weak: own export globalized')
            owner_obj.setdefault(a, obj)
            dd = nm(obj, '--defined-only')
            dup = sorted(x for x in (dd & defined) & tsyms(obj) if not x.startswith('_Z'))
            if dup:   # same function also defined by an earlier unit (family copy / bin2asm): first one wins
                subprocess.run(['sh-elf-objcopy'] + [f'--weaken-symbol=_{x}' for x in dup] + [obj]); nm_forget(obj)
            objs.append(obj); defined |= dd; linked_units.append((path, inst))
            if s in dd: addr_sym[a] = s
            elif inst is not None or ADDR_RE.search(path):   # one-function unit defining a differently named symbol
                ts = sorted(x for x in tsyms(obj) if not x.startswith('_Z'))
                if len(ts) == 1:
                    addr_sym.setdefault(a, ts[0])
                    if re.match(r'^func_[0-9A-F]{8}$', s): aliases[s] = ts[0]
            for x in sorted(dd):
                b = addr_of(x, names)
                if b == a: addr_sym.setdefault(a, x)
                # every OTHER original function this object defines under its own name (multi-instance family files
                # compiled as one unit, SYMBOL-named instances): without the address -> name entry fnptr.c leaves data
                # words that point at it raw (b25 0x3C: vtable 0x8510F0 slot 1 = 0x255A30, linked as
                # CMessageProcess_..._MsgResetForRestartStageBeforeSet_vfunc01, reached message dispatch 0x10C1A0 as
                # a MIPS address; 681 such functions in b25). force_bin / bin2asm addresses keep their translation.
                elif (b is not None and TEXT_LO <= b < TEXT_END and b not in force_bin and b not in bin_fallback
                      and x in tsyms(obj)): addr_sym.setdefault(b, x)
                cv = mwmangle.convert(x) if x.startswith('_Z') else None
                if cv and cv[0] in names: defmw.setdefault(names[cv[0]], (x, cv[1]))
            if '/families/' in path and inst is None:
                ft = open(path, errors='replace').read()
                sym2addr = {mm.group(2): int(mm.group(1), 16) for mm in
                            re.finditer(r'/\* SLUS_218\.46 0x([0-9A-F]{8}).*?\n(?:.*\n){0,12}?// SYMBOL: (\S+)', ft)}
                for x in sorted(dd):
                    cv = mwmangle.convert(x) if x.startswith('_Z') else None
                    if cv and cv[0] in sym2addr: defmw.setdefault(sym2addr[cv[0]], (x, cv[1]))
            if a not in defmw and (inst is not None or ADDR_RE.search(path)):   # one-function unit: by position
                cands = [(x, mwmangle.convert(x)) for x in sorted(dd) if x.startswith('_Z') and x in tsyms(obj)]
                cands = [(x, c[1]) for x, c in cands if c]
                pick = [c for c in cands if re.search(r'(C1|D1)E', c[0])] or [c for c in cands if c[1] == 'method']
                if len(pick) == 1: defmw[a] = pick[0]
            if (a not in addr_sym and a not in defmw and s not in aliases and (inst is not None or ADDR_RE.search(path))
                    and BIN2ASM and not path.startswith(os.path.join(OUT, 'bin2asm')) and 0x000D0000 <= a < 0x006FF1E4
                    and (gen_path(a), None) not in done_src):
                # the unit compiles but provides no symbol for its own function (matching shims such as
                # `g_t88_00144870(p) { delete p; }` for an MW deleting destructor): vtable slots / calls would keep the
                # MIPS address. Translate the ORIGINAL function from the binary instead (exact semantics).
                fails.append((s, os.path.relpath(path, REPO), 'no entry symbol for its address [-> bin2asm fallback]'))
                bin_fallback.add(a); seen.discard(s); want.append(s)
            if (a in defmw and defmw[a][1] == 'dtor' and a not in bin_fallback and BIN2ASM and 0x000D0000 <= a < 0x006FF1E4
                    and not path.startswith(os.path.join(OUT, 'bin2asm')) and custom_delete(a)):
                # MW destructor whose flag>0 path frees through a class operator delete (Havok pools 0x552AF0 /
                # 0x552630, virtual delete, array thunks), not the global 0xD6BF0 the generated wrappers assume.
                # Run the ORIGINAL destructor (translated) for every MW-flag call; the decomp D1 stays for GCC callers.
                bin_fallback.add(a); custom_del.add(a); seen.discard(f'func_{a:08X}'); want.append(f'func_{a:08X}')
            for u in sorted(nm(obj, '-u')):   # sorted: link order independent of set hashing
                if (xm := re.fullmatch(r'(func_[0-9A-F]{8})__gcc', u)):   # GCC-ABI entry (src/platform/dc_xargs.c,
                    want.append(xm.group(1)); continue                      # common.h renames): needs the translated body
                undef.add(u)
                if not u.startswith('D_'): want.append(u)
                elif TEXT_LO <= int(u[2:], 16) < TEXT_END:   # D_<code address>: a function pointer (decomp templates)
                    want.append(f'func_{u[2:]}')
            # a linked function that references a vtable (ctor/dtor vptr store) makes its virtual slots reachable:
            # link them so the vtable words get patched to SH-4 code (virtual calls go straight through the slot)
            e = vtw.pop(obj, None); st = os.stat(obj)
            for w in sorted((e[1] if e and e[0] == (st.st_mtime_ns, st.st_size) else obj_words(obj) & VTK) - vt_done):
                vt_done.add(w); want += [f'func_{x:08X}' for x in vtabs[w]]
        # per-ADDRESS scans of the original code (not per unit: a family file defining several addresses is
        # compiled once, but each address forms its own constants / vtable stores)
        if a not in scanned and not failed_now:
            scanned.add(a)
            for v in builds_in.get(a, ()): want.append(f'func_{v:08X}')   # lui/addiu-built fn pointers (runtime calls)
            # function pointers stored in the data objects this function addresses (hook fields, callback structs):
            # exact inventory starts within 32 bytes of each address it forms (library targets)
            # function-pointer VARIABLES: a word loaded (lw) from an exact fixed address that holds a function start
            # (e.g. allocator hook D_008711D8 = 0x1F0C30, called by func_001F0C60), game range included
            for c in (data_addrs(elf, inv_sorted2, a, dref_cache), dref_cache[('L', a)])[1]:
                if 0x00600000 <= c < 0x00600000 + len(img) - 3 and not c & 3:
                    w = struct.unpack_from('<I', img, c - 0x00600000)[0]
                    if w in inv_set2 and w not in sdk: want.append(f'func_{w:08X}')
            # record arrays this function walks with a pointer (formed base, `addiu r, r, stride`): every function
            # start at a fixed record offset (gimmick factory table 0x7BFE10 walked by func_001F84C0: b25 Dragon Road
            # called the unlinked GIM_SONIC_SPRING factory 0x3FD670 through its raw MIPS address)
            for c, s in walked_tables(elf, inv_sorted2, a, walk_cache):
                want += [f'func_{x:08X}' for x in strided_run(img, c, s, inv_set2) if x not in sdk]
            for c in data_addrs(elf, inv_sorted2, a, dref_cache):
                # {name, function, ...} record arrays (Squirrel SQRegFunction: name, f, nparams, typemask; 16-byte
                # stride, zero-terminated), e.g. the thread delegate 0x75A680 {"call", 0x120810}: link every entry
                o = c
                while 0x00600000 <= o and o + 16 <= 0x00600000 + len(img) and not c & 3:
                    nm_, fn_ = struct.unpack_from('<II', img, o - 0x00600000)
                    # an entry whose function is code but not an inventory start (sqstd base lib "dummy" 0x11C880,
                    # `jr ra; v0 = 0` after a tail call) does not end the array: "collectgarbage" 0x11C890 follows it
                    if not (0x00600000 <= nm_ < 0x00600000 + len(img) and (fn_ in inv_set2 or (o != c and is_code(fn_)))): break
                    if fn_ in inv_set2 and fn_ not in sdk: want.append(f'func_{fn_:08X}')
                    o += 16
                # whole function tables (runs of >= 2 consecutive library function starts, e.g. CRI SJ interface
                # 0x7A099C) at or up to 256 bytes after the formed address, or containing it
                k = bisect.bisect_right(run_lo, c + 0x100) - 1
                while k >= 0 and run_hi[k] > c - 4 and run_lo[k] >= c - 0x1000:
                    if run_lo[k] <= c + 0x100 and run_hi[k] > c:
                        for o in range(run_lo[k], run_hi[k], 4):
                            w = struct.unpack_from("<I", img, o - 0x00600000)[0]
                            if w: want.append(f'func_{w:08X}')   # a NULL hole is no function
                    k -= 1
                for o in range(c & ~3, (c & ~3) + 32, 4):
                    if 0x00600000 <= o < 0x00600000 + len(img) - 3:
                        w = struct.unpack_from('<I', img, o - 0x00600000)[0]
                        # library range only (CRI/newlib/SDK hook structs); game-side pointers are vtables (linked
                        # with their classes) - following them all costs ~2 MB of code the RAM budget cannot hold
                        if w >= 0x00640000 and w in inv_set2 and w not in sdk: want.append(f'func_{w:08X}')
                        # named native-function table {C-string name, function, ...} (Squirrel SQRegFunction arrays
                        # e.g. sqstd 0x75A9D0, command tables): walk the whole array at its stride
                        elif w in inv_set2 and w not in sdk and o >= 0x00600004 and is_cstr(img, struct.unpack_from('<I', img, o - 4 - 0x00600000)[0]):
                            want += [f'func_{x:08X}' for x in named_table(img, o - 4, inv_set2) if x not in sdk]
                        # MW non-virtual pointer-to-member constant {delta, -1, function} (e.g. CAnalysisPad state
                        # handlers 0x7688C0): a real call target through __ptmf_scall, game range included
                        elif w in inv_set2 and w not in sdk and o >= 0x00600008 and \
                                struct.unpack_from('<I', img, o - 4 - 0x00600000)[0] == 0xFFFFFFFF:
                            want.append(f'func_{w:08X}')
            for w, sl in mips_vtables(elf, inv_sorted, img, a, mvt_cache):   # same, from the original code's constants
                if w not in vt_done: vt_done.add(w); want += [f'func_{x:08X}' for x in sl]
    print(f'custom-delete MW destructors translated from the binary: {len(custom_del)}')
    pool.close(); UCC[0].close(); ocache_prune()
    # decomp declarations vs the linked native definition: 64-bit integer arguments must agree in width (the caller's
    # GCC code fills one slot per 32-bit argument, two per 64-bit one; tools/abiwidth.py). F1-u64: 0x2A6520 declared
    # func_001FF660(void*, s32) against `u64 m`: r6 = whatever its caller left -> mask applied to a 128-bit flag key.
    dec = [(p2, i2) for p2, i2 in linked_units if p2.endswith(('.cpp', '.c')) and not p2.startswith(OUT)
           and '/asm_c/' not in p2 and not unit_class(p2)[0]]
    nat_names = {}
    for p2, i2 in dec:
        a2 = unit_addr[(p2, i2)]
        for n2 in {f'func_{a2:08X}'} | rev_names[a2]: nat_names.setdefault(n2, (p2, i2))
    wm = abiwidth.decl_def_mismatches(dec, nat_names)
    abiwidth.facts_save(FACTS_PATH, facts_version(), True)
    if wm:
        raise SystemExit('gamelink: 64-bit argument width mismatch between a decomp declaration and the linked definition '
                         '(declare the same width on both sides; tools/abiwidth.py):\n' + '\n'.join(
                             f'  {os.path.relpath(u[0], REPO)}{"" if u[1] is None else f" [{u[1]}]"}: {n2} {g} declared {x}, defined {y}'
                             for u, n2, g, x, y in wm))
    with open(UL + '.tmp', 'w') as f:
        for p, i in linked_units: f.write(f'{p}\t{"-" if i is None else i}\t{unit_addr[(p, i)]:08X}\n')
    os.replace(UL + '.tmp', UL)
    fno_weak_fixup(objs, owner_obj, names, defined, undef)
    proto_rows.update({a: nat_path[a] for a in fixed_used if a in nat_path})   # i30: callers cut at these natives too
    if proto_rows:   # proto_guard: a narrowed row is exact only where the link uses the native definition it was read from
        first = {}   # symbol -> object holding its strong definition (duplicates were weakened: first unit wins)
        for o in objs:
            for x in tsyms(o): first.setdefault(x, o)
        rev = collections.defaultdict(set)
        for n, v in names.items(): rev[v].add(n)
        bad = []
        for a, path in sorted(proto_rows.items()):
            # another object holds the definition (bin2asm fallback for a data shadow / missing entry symbol, an
            # earlier duplicate): its callers were narrowed for the wrong code. Undefined: trap stub, args unread.
            ob = os.path.join(OUT, 'obj', os.path.relpath(path, SRC) + '.o')
            if any(first.get(x, ob) != ob for x in {f'func_{a:08X}'} | rev[a]): bad.append(a)
        if bad:   # persist the exclusions and rerun (translations depend on argmask_eff.txt); the set only grows
            open(PROTO_EXCL, 'w').write(''.join(f'{x:08X}\n' for x in sorted(proto_excl | set(bad))))
            if PROTO_MASKS:   # ARGMASK_FIXED: drop the excluded rows, the rest at their prototypes (one rerun: argmask_fixed_next)
                fx = ''.join(f'func_{x:08X} {ni} {nf}\n' for x, (ni, nf) in sorted(nat_pr.items()) if x not in bad)
                open(ARGMASK_FIXED_TXT + '.tmp', 'w').write(fx); os.replace(ARGMASK_FIXED_TXT + '.tmp', ARGMASK_FIXED_TXT)
            print(f'gamelink: native-prototype masks: {len(bad)} addresses linked to another definition '
                  f'({", ".join(f"{x:08X}" for x in bad[:8])}): excluded in {os.path.relpath(PROTO_EXCL, PORT)}, relinking')
            nm_save()
            k = int(os.environ.get('GAMELINK_PROTO_RERUN', '0'))
            if k >= 3: raise SystemExit('gamelink: native-prototype guard still failing after 3 reruns')
            os.environ['GAMELINK_PROTO_RERUN'] = str(k + 1); sys.stdout.flush(); sys.stderr.flush()
            reexec()
    undef |= {r for r in roots if r.startswith('func_')}   # unresolved roots get trap stubs (and fnptr patches)
    undef -= defined
    wrappers = []   # MW destructors take (this, short flag): flag>0 -> operator delete (docs/COMPATIBILITY.md)
    for g, (a, kind) in mwref.items():
        if g in defined: continue
        if a not in addr_sym and a in defmw:
            x, k2 = defmw[a]   # target defines the member under its own GCC name: same C++ ABI on both sides
            if (k2 == 'ctor') == (kind == 'ctor') and (k2.startswith('dtor')) == (kind.startswith('dtor')):
                if kind == 'dtor0' and k2 != 'dtor0': wrappers.append((g, None, x))
                else: aliases[g] = x
            continue
        if a not in addr_sym: continue
        if kind.startswith('dtor'): wrappers.append((g, addr_sym[a], 1 if kind == 'dtor0' else 0))
        else: aliases[g] = addr_sym[a]
    # func_ADDR references to a function defined under another plain name (e.g. __construct_array)
    for u in sorted(undef - defined - set(aliases)):
        au = addr_of(u, names)   # func_ADDR or a symbols.txt name
        if au is not None and au in addr_sym and addr_sym[au] in defined and addr_sym[au] != u:
            aliases[u] = addr_sym[au]
    # extern "C" references (X_Construct / X_Destruct / func_ADDR) to members GCC defined under C++ names
    cwrap = []
    for u in sorted(undef - defined - set(aliases)):
        a = addr_of(u, names)
        if a is None or a not in defmw: continue
        x, kind = defmw[a]
        if kind == 'method': aliases[u] = x
        else: cwrap.append((u, x, kind))
    # vtable / callback words in the data window must reach the member with the MW calling convention: a member
    # linked only under its GCC name (no C-name unit) gets a func_ADDR entry (ctor returns this, dtor takes the MW
    # flag); C-name wrappers above serve their own address. Without this the word keeps its MIPS address.
    data_words = set(struct.unpack_from(f'<{(len(img) - (TEXT_END - 0x00600000)) // 4}I', img, TEXT_END - 0x00600000))
    for u, x, kind in cwrap:
        au = addr_of(u, names)
        if au is not None: addr_sym.setdefault(au, u)
    for a, (x, kind) in sorted(defmw.items()):
        if a in addr_sym or a not in data_words or kind == 'dtor0': continue   # D0 already deletes: no MW flag form
        if kind == 'method': addr_sym[a] = x
        else:
            u = f'func_{a:08X}'
            if u not in defined: cwrap.append((u, x, kind)); addr_sym[a] = u
    for s, f in cfree.items():
        if f in defined: aliases[s] = f
    othunk = sorted((s, a) for s, a in ovlref.items() if s in undef and s not in defined)   # named by linked code
    undef -= set(aliases) | {w[0] for w in wrappers} | {w[0] for w in cwrap} | set(absdata) | set(ovlref)
    data = sorted({u for u in undef | defined if re.match(r'^D_[0-9A-F]{8}$', u)})
    # GCC sized deallocation (C++14): provided by src/platform/dc_cxxrt.c, forwarding to the game's operator delete
    PROVIDED = {'_ZdlPvj', '_ZdaPvj', '_ZdaPv', '_ZnwjSt11align_val_t'}
    missing = sorted(u for u in undef if u not in data and u not in aliases and u not in PROVIDED)
    # the names stubs.c traps (below); the rest of `missing` (libc, dc_ platform code, toolchain helpers such as
    # __sdivsi3_i4i) is resolved by the final link. One list for stubs.c and closure.txt, so native_closure.py's T
    # ("only a trap stub") is exactly what the stub writer emits (2026-12-21: memcpy/dc_ic_miss were reported as T).
    trapped = [m for m in missing if m.startswith('_Z') or (re.match(r'^[A-Za-z_]\w*$', m) and (not m.startswith('_') or m in names)
                                                         and m not in LIBC and not m.startswith('dc_'))]
    # the closure as native code sees it, for tools/native_closure.py before the final link: D = defined by the game
    # link (objects, aliases incl. SDK, MW wrappers, overlay thunks, absolute data names), T = only a trap stub
    with open(os.path.join(OUT, 'closure.txt'), 'w') as f:
        res = (defined | set(aliases) | {w[0] for w in wrappers} | {w[0] for w in cwrap} | {s for s, _ in othunk}
               | set(absdata) | set(data)) - set(missing)
        f.write(''.join(f'D {n}\n' for n in sorted(res)) + ''.join(f'T {m}\n' for m in trapped))
    with open(os.path.join(OUT, 'mwref_unresolved.txt'), 'w') as f:   # why each C++ member ref stayed unresolved
        for m in missing:
            if not m.startswith('_Z'): continue
            cv = mwmangle.convert(m); r = mwref.get(m)
            f.write(f'{m} mw={cv} ref={r and hex(r[0])} {r and r[1]} addr_sym={r and addr_sym.get(r[0])} '
                    f'defmw={r and defmw.get(r[0])}\n')
    os.makedirs(OUT, exist_ok=True)
    open(os.path.join(OUT, 'objs.list'), 'w').write('\n'.join(objs) + '\n')
    rawcode = []
    with open(os.path.join(OUT, 'syms.ld'), 'w') as f:
        for d in data:
            a = int(d[2:], 16)
            t = addr_sym.get(a) or (f'func_{d[2:]}' if f'func_{d[2:]}' in undef else None)
            # a code address whose unit defines it only under its GCC C++ name (family destructors `__dt__11CD_<addr>Fv`
            # passed as data: func_00539F80(obj, D_<dtor>, node), __construct_array(p, D_<ctor>, D_<dtor>, size, n)):
            # that member, not the raw PS2 number (mips_resolve cannot resolve it: no game_funcs entry), and the
            # reference keeps the member in the link (docs/COMPLETENESS.md section 5.2: D_000E2FD0, D_001FF440,
            # D_001FF4C0, D_0034DEF0, D_0034E050)
            if not t and TEXT_LO <= a < TEXT_END and a in defmw: t = defmw[a][0]
            if TEXT_LO <= a < TEXT_END and t: f.write(f'_{d} = _{t};\n')   # code address -> the SH-4 function
            else:
                f.write(f'_{d} = 0x{d[2:]};\n')
                if TEXT_LO <= a < TEXT_END and a in inv_set2: rawcode.append(d)   # a known function start left as a PS2 number
        # an alias (C++ ctor / method name) of a translated callee with stack args 9+ goes to its GCC-ABI entry
        # (src/platform/dc_xargs.c): GCC callers pass those args on the SH-4 stack, never in dc_mips_argsp
        for s, t in sorted(aliases.items()): f.write(f'_{s} = _{XARGS_MAP.get(t, t) if s.startswith("_Z") else t};\n')
        for s, a in sorted(absdata.items()): f.write(f'_{s} = 0x{a:08X};\n')   # data address under a func_/lbl_ name
    with open(os.path.join(OUT, 'stubs.c'), 'w') as f:
        f.write('/* generated by tools/gamelink.py: unresolved symbols trap */\n#include <stdio.h>\n#include <arch/arch.h>\n')
        for g, t, fl in wrappers:
            if t is None:   # D0 over a GCC D1: destroy then game operator delete (0x000D6BF0)
                c = re.sub(r'\W', '_', g)
                f.write(f'extern void d1_{c}(void *) __asm__("_{fl}");\nextern void func_000D6BF0(void *);\n'
                        f'void d0_{c}(void *p) __asm__("_{g}");\nvoid d0_{c}(void *p) {{ d1_{c}(p); func_000D6BF0(p); }}\n')
                continue
            c = re.sub(r'\W', '_', g)   # wrapper named after the GCC symbol it defines (unique per symbol)
            f.write(f'extern void *{t}(void *, int);\nvoid __mwdt_{c}(void *p) __asm__("_{g}");\n'
                    f'void __mwdt_{c}(void *p) {{ {t}(p, {fl}); }}\n')
        if cwrap: f.write(MW_BODIES)
        for u, x, kind in cwrap: f.write(mw_stub_asm(u, x, kind))
        f.write('void dc_trace_dump(void);\nstatic void trap(const char *n) { dc_trace_dump(); printf("GAME: MISSING %s\\n", n); arch_exit(); }\n')
        for k, (s, a) in enumerate(othunk): f.write(ovl_thunk_asm(k, s, a))   # overlay functions named by main code
        for m in trapped:
            if m.startswith('_Z'):   # unresolved C++ member: trap under its exact mangled name
                c = re.sub(r'\W', '_', m)
                f.write(f'void trap_{c}(void) __asm__("_{m}");\nvoid trap_{c}(void) {{ trap("{m}"); }}\n')
            else:
                f.write(f'void {m}(void) {{ trap("{m}"); }}\n')
    # Code pointers inside the original data window (vtables, callback tables): words equal to the PS2 address
    # of a linked function are rewritten at boot to the SH-4 address (dc_psmem_patch). Only words with code-pointer
    # evidence (fnptr_select): integer tables that hold function-address values, such as the mode heap layouts at
    # 0x7A65E0 (HEAP EXHAUSTED freeze, 2026-12-10), stay unpatched.
    img = psdata_img()
    for m in undef - defined:
        if re.match(r'^func_[0-9A-F]{8}$', m) and m not in aliases: addr_sym.setdefault(int(m[5:], 16), m)
    t = time.time(); pats, fnskip, nfrag = fnptr_select(img, elf, inv_sorted2, addr_sym, dref_cache); stat_add('fnptr select', time.time() - t)
    # a wide function (src/game/wide_indirect.txt) is reached through its adapter (tools/audit/gen_wide_ind.py): the word names it
    wide = {int(l.split()[0][5:], 16) for l in open(os.path.join(PORT, 'src', 'game', 'wide_indirect.txt')) if l.startswith('func_')}
    wname = {addr_sym[a]: f'W_func_{a:08X}' for a in wide if a in addr_sym}
    pats = [(at, wname.get(n, n)) for at, n in pats]
    # SDK aliases named by code (lui/addiu-built pointers such as the CRI ADXPS2 lock callbacks, direct calls): their
    # PS2 address -> the native function in game_funcs, so mips_resolve knows the SH-4 address as an entry point (else
    # its call+delay-slot return-address test reads whatever the linker put before the native function) and the raw
    # PS2 address resolves. Added after the data-word selection: fnptr patches are unchanged.
    for s in aliases:
        if re.match(r'^func_[0-9A-F]{8}$', s) and int(s[5:], 16) in sdk: addr_sym.setdefault(int(s[5:], 16), s)
    with open(os.path.join(OUT, 'fnptr.c'), 'w') as f:
        f.write('/* generated by tools/gamelink.py: PS2 code pointers in the data window -> SH-4 functions */\n#include <stdint.h>\n')
        for n in sorted({n for _, n in pats}): f.write(f'extern void {n}(void);\n')
        f.write('const struct { uint32_t at; void (*fn)(void); } game_fnptr[] = {\n')
        for at, n in pats: f.write(f'  {{0x{at:08X}u, {n}}},\n')
        f.write('  {0, 0}};\n')
        tab = sorted(addr_sym.items()); pat_names = {x for _, x in pats}   # built once (per entry: ~70 CPU-s a run)
        for a2, n in tab:
            if n not in pat_names: f.write(f'extern void {n}(void);\n')
        # read only when a raw PS2 address is called and mips_resolve's memo misses: paged (coldsplit.py puts .coldro at the end of
        # .cold), 8,192 rows a page, with the first key of each page resident
        f.write('const struct { uint32_t ps2; void (*fn)(void); } game_funcs[] __attribute__((section(".coldro.game_funcs"), aligned(65536))) = {\n')
        for a2, n in tab: f.write(f'  {{0x{a2:08X}u, {n}}},\n')
        f.write('};\nconst unsigned game_funcs_count = sizeof game_funcs / sizeof game_funcs[0];\n')
        f.write('const uint32_t game_funcs_key[] = {' + ', '.join(f'0x{a:08X}u' for a, _ in tab[::8192]) + '};\n')
        f.write('const unsigned game_funcs_pages = sizeof game_funcs_key / sizeof game_funcs_key[0];\n')
    nm_save()
    with open(os.path.join(OUT, 'report.txt'), 'w') as f:
        f.write(f'fnptr_patches {len(pats)} fragments_skipped {nfrag} not_code_pointer {sum(map(len, fnskip.values()))}\n')
        for r, v in sorted(fnskip.items()): f.write(f'fnptr_skip {r} {len(v)}: ' + ' '.join(f'{x:08X}' for x in v[:16]) + '\n')
        f.write(f'objects {len(objs)} data_syms {len(data)} sdk_aliases {len(aliases)} missing {len(missing)} compile_fail {len(fails)}\n')
        for m in missing: f.write(f'missing {m}\n')
        for m in rawcode: f.write(f'rawcode {m}\n')   # data symbols of function starts with no linked function
        f.write(f'overlay_refs {len(ovlref)} thunks {len(othunk)}\n' + ''.join(f'ovlthunk {s} {a:08X}\n' for s, a in othunk))
        for s, p, e in fails: f.write(f'fail {s} {p}: {e}\n')
    with open(os.path.join(OUT, 'report.txt'), 'a') as f:
        f.write(f'stage wall {time.time() - T_START:.1f}s (gamelink total)\n')
        for k, (n, dt) in sorted(STAT.items(), key=lambda kv: -kv[1][1]): f.write(f'stage {k}: n={n} t={dt:.1f}s\n')
    print(open(os.path.join(OUT, 'report.txt')).read().splitlines()[0])
    print(''.join(l + '\n' for l in open(os.path.join(OUT, 'report.txt')).read().splitlines() if l.startswith('stage')).rstrip())

if __name__ == '__main__': main(sys.argv[1:])
