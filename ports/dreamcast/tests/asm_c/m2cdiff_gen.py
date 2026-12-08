#!/usr/bin/env python3
"""m2cdiff_gen.py ADIR BDIR OUT -- prepare the byte-exact differential test of two mips2c translations of the same
units (tests/asm_c/run_m2cdiff.sh): A = reference translator, B = patched translator.

Every unit present in both dirs (and translated without #error) is rewritten IDENTICALLY for the host harness
(tests/asm_c/m2cdiff.cpp), so the only difference between OUT/A/u and OUT/B/u is what the translators emitted:
  * definitions renamed A_<name> / B_<name> (both variants link into one binary); `void <name>(void)` declared so
    address-of references (&func_X built by lui/addiu folding) resolve to one shared dummy in both variants
  * every call site `((T (*)(ARGS))&callee)(` / `((MIPS_FN_x)(&callee))(` -> a generated recording stub of exactly
    that prototype (H_<sig>_<callee>): the call, its arguments and dc_mips_argsp go to the trace, the return value is
    a deterministic hash; indirect calls `mips_resolve[_w](r_jt)` -> h_resolve[_w]_I/F (record the address, return a
    recording 8+8 thunk)
  * the MIPS stack frame `u8 frame[N]` -> a deterministic bump allocation (HFrame): r_sp values (stored to memory,
    published in dc_mips_argsp, passed to callees) are then identical in both variants
Writes OUT/A/*.cpp, OUT/B/*.cpp, OUT/stubs.cpp (stubs, dummies) and OUT/tab.cpp (per function: run wrappers of both
variants taking the argument vector of its prototype)."""
import os, re, sys, zlib

adir, bdir, out = sys.argv[1:4]
DEF = re.compile(r'^extern "C" (u32|u64|f32) (\w+)\((.*)\) \{$', re.M)
CAST = re.compile(r'\(\((u32|f32|u64) \(\*\)\(([^()]*)\)\)&(\w+)\)\(')
FNP = re.compile(r'\(\(MIPS_FN_([IF])\)\(&(\w+)\)\)\(')
RES = re.compile(r'\(\(MIPS_FN_([IF])\)\(mips_resolve(_w)?\(')
FRAME = re.compile(r'u8 frame\[(\d+)\] __attribute__\(\(aligned\(16\)\)\);')
U8F8 = ', '.join(['u32'] * 8 + ['f32'] * 8)
stubs = {}     # stub name -> (rt, [arg types], callee)
dummies = set()

def sig(rt, args):
    a = [x.strip() for x in args.split(',')] if args.strip() not in ('', 'void') else []
    if any(x not in ('u32', 'f32') for x in a): raise SystemExit(f'm2cdiff_gen: arg type {args}')
    return rt[0] + '_' + ''.join('i' if x == 'u32' else 'f' for x in a), a

def stub(rt, args, callee):
    s, a = sig(rt, args); n = f'H_{s}_{callee}'
    stubs.setdefault(n, (rt, a, callee)); return n

def rewrite(src, v):
    defs = DEF.findall(src)
    src = DEF.sub(lambda m: f'extern "C" {m.group(1)} {v}_{m.group(2)}({m.group(3)}) {{', src)
    src = CAST.sub(lambda m: f'(({m.group(1)} (*)({m.group(2)}))&{stub(m.group(1), m.group(2), m.group(3))})(', src)
    src = FNP.sub(lambda m: f'((MIPS_FN_{m.group(1)})(&{stub("u32" if m.group(1) == "I" else "f32", U8F8, m.group(2))}))(', src)
    src = RES.sub(lambda m: f'((MIPS_FN_{m.group(1)})(h_resolve{m.group(2) or ""}_{m.group(1)}(', src)
    src, nf = FRAME.subn(lambda m: f'HFrame hf_({m.group(1)}); u8 *frame = hf_.p;', src)
    if nf != len(defs): raise SystemExit(f'm2cdiff_gen: {nf} frames for {len(defs)} functions')
    body = src.split('#define ULD_R', 1)[-1]
    if re.search(r'mips_resolve(_w)?\(', body): raise SystemExit('m2cdiff_gen: unrewritten mips_resolve call')
    decl = ''.join(f'extern "C" void {n}(void);\n' for _, n, _ in defs)
    for n in re.findall(r'^extern "C" void (\w+)\(void\);$', src, re.M): dummies.add(n)
    for _, n, _ in defs: dummies.add(n)
    return '#include "m2cdiff.h"\n' + decl + src, defs

def put(p, text):   # unchanged files keep their mtime (run_m2cdiff.sh recompiles only what changed)
    if not os.path.exists(p) or open(p).read() != text: open(p, 'w').write(text)

units = sorted(u for u in os.listdir(adir) if u.endswith('.cpp') and os.path.exists(os.path.join(bdir, u)))
fns = []; skipped = 0
for v in ('A', 'B'): os.makedirs(os.path.join(out, v), exist_ok=True)
for u in units:
    sa, sb = (open(os.path.join(d, u)).read() for d in (adir, bdir))
    if sa.startswith('#error') or sb.startswith('#error') or '\n#error' in sa or '\n#error' in sb: skipped += 1; continue
    ra, da = rewrite(sa, 'A'); rb, db = rewrite(sb, 'B')
    if da != db: raise SystemExit(f'm2cdiff_gen: {u}: function definitions differ between A and B')
    put(os.path.join(out, 'A', u), ra); put(os.path.join(out, 'B', u), rb)
    for rt, n, params in da:
        p = [x.strip().split()[0] for x in params.split(',')] if params.strip() != 'void' else []
        fns.append((u, n, rt, p))

def cid(n): return zlib.crc32(n.encode()) & 0xFFFFFFFF
S = ['#include "m2cdiff_rt.h"']
for n, (rt, a, callee) in sorted(stubs.items()):
    ii = [f'a{k}' for k, t in enumerate(a) if t == 'u32']; ff = [f'a{k}' for k, t in enumerate(a) if t == 'f32']
    ps = ', '.join(f'{t} a{k}' for k, t in enumerate(a)) or 'void'
    iv = f'u32 i_[] = {{{", ".join(ii)}}};' if ii else 'u32 *i_ = 0;'
    fv = f'f32 f_[] = {{{", ".join(ff)}}};' if ff else 'f32 *f_ = 0;'
    call = f'h_call(0x{cid(callee):08X}u, \'{rt[0]}\', i_, {len(ii)}, f_, {len(ff)})'
    ret = {'u32': f'return (u32){call};', 'u64': f'return {call};', 'f32': f'return h_f32({call});'}[rt]
    S.append(f'extern "C" {rt} {n}({ps}) {{ {iv} {fv} {ret} }}')
for n in sorted(dummies): S.append(f'extern "C" void {n}(void) {{ h_dummy(0x{cid(n):08X}u); }}')
put(os.path.join(out, 'stubs.cpp'), '\n'.join(S) + '\n')
T = ['#include "m2cdiff_rt.h"']
for k, (u, n, rt, p) in enumerate(fns):
    args = []; ni = nf = 0
    for t in p:
        if t == 'u32': args.append(f'i[{ni}]'); ni += 1
        else: args.append(f'f[{nf}]'); nf += 1
    for v in ('A', 'B'):
        T.append(f'extern "C" {rt} {v}_{n}({", ".join(p) or "void"});')
        T.append(f'static void w{v}{k}(const u32 *i, const f32 *f) {{ (void)i; (void)f; h_ret({v}_{n}({", ".join(args)})); }}')
T.append('const HFn h_fns[] = {')
for k, (u, n, rt, p) in enumerate(fns):
    T.append(f'  {{"{u}:{n}", \'{rt[0]}\', {p.count("u32")}, {p.count("f32")}, wA{k}, wB{k}}},')
T.append('};')
T.append(f'const int h_nfns = {len(fns)};')
put(os.path.join(out, 'tab.cpp'), '\n'.join(T) + '\n')
print(f'm2cdiff_gen: {len(units)} units ({skipped} skipped: #error), {len(fns)} functions, {len(stubs)} call stubs, '
      f'{len(dummies)} address dummies')
