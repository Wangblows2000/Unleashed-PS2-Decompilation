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
FRAME = re.compile(r'u8 frame\[(\d+)\] __attribute__\(\(aligned\((?:16|4)\)\)\);')   # 4: no 128-bit frame access (mips2c B55-R)
U8F8 = ', '.join(['u32'] * 8 + ['f32'] * 8)
stubs = {}     # stub name -> (rt, [arg types], callee)
dummies = set()
# callee view (M2CDIFF_VIEW=file of `callee ni nf [argsp]`): such a callee's stubs record only its first ni int / nf
# float arguments, the ones it reads (native prototype or mask row: src/prof/patches/argmask_proto.patch,
# mips2c_named.patch), and dc_mips_argsp only when argsp = 1 (mask column 4; default 1)
# M2CDIFF_S1=1 (src/prof/patches/argmask_clobber.patch): both variants get `S1_CLOBBER;` after every jal / jalr call
# line, which sets the caller-saved argument registers (a0-a3, t0-t3, f12-f19) to fixed poison values: the MIPS
# calling convention leaves them undefined after a call, so the comparison then proves a mask narrowing exact under
# that convention (values the translation would carry over a call are the same poison in both variants)
S1 = os.environ.get('M2CDIFF_S1') == '1'
S1CALL = re.compile(r'&H_[a-z]_[if]*_\w+\)+\(|h_resolve(?:_w)?_[IF]\(')
S1DEF = ('#define S1_CLOBBER (r_a0 = r_a1 = r_a2 = r_a3 = r_t0 = r_t1 = r_t2 = r_t3 = 0x5A5A00005A5A0001ull, '
         'f12 = f13 = f14 = f15 = f16 = f17 = f18 = f19 = -1.25e-3f)\n')
VIEW = {}
if os.environ.get('M2CDIFF_VIEW'):
    for l in open(os.environ['M2CDIFF_VIEW']):
        q = l.split()
        if q: VIEW[q[0]] = (int(q[1]), int(q[2]), int(q[3]) if len(q) > 3 else 1)   # [3]: reads dc_mips_argsp

def sig(rt, args):
    a = [x.strip() for x in args.split(',')] if args.strip() not in ('', 'void') else []
    if any(x not in ('u32', 'f32') for x in a): raise SystemExit(f'm2cdiff_gen: arg type {args}')
    return rt[0] + '_' + ''.join('i' if x == 'u32' else 'f' for x in a), a

def stub(rt, args, callee):
    s, a = sig(rt, args); n = f'H_{s}_{callee}'
    stubs.setdefault(n, (rt, a, callee)); return n

def rewrite(src):
    defs = DEF.findall(src)
    src = CAST.sub(lambda m: f'(({m.group(1)} (*)({m.group(2)}))&{stub(m.group(1), m.group(2), m.group(3))})(', src)
    src = FNP.sub(lambda m: f'((MIPS_FN_{m.group(1)})(&{stub("u32" if m.group(1) == "I" else "f32", U8F8, m.group(2))}))(', src)
    src = RES.sub(lambda m: f'((MIPS_FN_{m.group(1)})(h_resolve{m.group(2) or ""}_{m.group(1)}(', src)
    src, nf = FRAME.subn(lambda m: f'HFrame hf_({m.group(1)}); u8 *frame = hf_.p;', src)
    if nf != len(defs): raise SystemExit(f'm2cdiff_gen: {nf} frames for {len(defs)} functions')
    if S1:
        ls = src.split('\n')
        for k, l in enumerate(ls):
            if S1CALL.search(l) and l.rstrip().endswith(';') and not l.lstrip().startswith(('extern', '#', 'typedef')): ls[k] = l + ' S1_CLOBBER;'
        src = '\n'.join(ls)
    body = src.split('#define ULD_R', 1)[-1]
    if re.search(r'mips_resolve(_w)?\(', body): raise SystemExit('m2cdiff_gen: unrewritten mips_resolve call')
    for _, n, _ in defs:
        src = re.sub(r'&' + n + r'\b', '&HADDR_' + n, src); dummies.add('HADDR_' + n)
    decl = ''.join(f'extern "C" void HADDR_{n}(void);\n' for _, n, _ in defs)
    decl += ''.join(f'extern "C" void {n}(void);\n' for n in sorted(set(re.findall(r'&(H_[a-z]_[if]*_\w+)\)', src))))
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
S = ['#include "m2cdiff_rt.h"']
for n, (rt, a, callee) in sorted(stubs.items()):
    ii = [f'a{k}' for k, t in enumerate(a) if t == 'u32']; ff = [f'a{k}' for k, t in enumerate(a) if t == 'f32']
    if callee in VIEW: ii, ff = ii[:VIEW[callee][0]], ff[:VIEW[callee][1]]
    ps = ', '.join(f'{t} a{k}' for k, t in enumerate(a)) or 'void'
    iv = f'u32 i_[] = {{{", ".join(ii)}}};' if ii else 'u32 *i_ = 0;'
    fv = f'f32 f_[] = {{{", ".join(ff)}}};' if ff else 'f32 *f_ = 0;'
    ap = VIEW[callee][2] if callee in VIEW else 1
    call = f'h_call_v(0x{cid(callee):08X}u, \'{rt[0]}\', i_, {len(ii)}, f_, {len(ff)}, {ap})'
    ret = {'u32': f'return (u32){call};', 'u64': f'return {call};', 'f32': f'return h_f32({call});'}[rt]
    S.append(f'extern "C" {rt} {n}({ps}) {{ {iv} {fv} {ret} }}')
for n in sorted(dummies): S.append(f'extern "C" void {n}(void) {{ h_dummy(0x{cid(n):08X}u); }}')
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
