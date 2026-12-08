#!/usr/bin/env python3
"""abi_prefix_check.py -- SH-4 GCC ABI property behind native-prototype argument masks (src/prof/patches/
argmask_proto.patch): a translated caller passes the class-wise prefix (ni u32, nf f32) of the universal 8+8 list,
in "all ints, then all floats" order; a native callee declares its scalar parameters in any interleaved order.
The narrowing is exact iff the k-th int / k-th float parameter of ANY declared order sits in the same place (register
or stack slot) as the k-th int / k-th float of the universal prototype (u32 x8, f32 x8).

Checked with the translated-unit compiler and flags (kos-c++ -Os, -m4-single -ml): for each tested prototype, one
function per parameter returns that parameter; the single instruction moving it into r0 / fr0 names its location.
Prototypes: every grouped (ni, nf) in 0..8 x 0..8, plus M random interleavings (default 400, seed 1).
usage (from ports/dreamcast): nice -n 10 tools/memguard.sh 600 python3 tests/asm_c/abi_prefix_check.py [M]"""
import os, random, re, subprocess, sys, tempfile

M = int(sys.argv[1]) if len(sys.argv) > 1 else 400
FLAGS = ['-c', '-Os', '-fno-optimize-sibling-calls', '-fno-exceptions', '-fno-rtti', '-fno-strict-aliasing', '-w']

def protos():
    out = [('i' * 8 + 'f' * 8)]   # universal: reference locations
    for ni in range(9):
        for nf in range(9): out.append('i' * ni + 'f' * nf)
    rnd = random.Random(1)
    for _ in range(M):
        ni, nf = rnd.randint(0, 8), rnd.randint(0, 8); s = list('i' * ni + 'f' * nf); rnd.shuffle(s); out.append(''.join(s))
    return out

def locations(ps):
    """{(proto index, param index): location} from one compile of all getter functions."""
    src = ['typedef unsigned int u32; typedef float f32;']
    for j, p in enumerate(ps):
        decl = ', '.join(f'{"u32" if c == "i" else "f32"} p{k}' for k, c in enumerate(p)) or 'void'
        for k, c in enumerate(p):
            src.append(f'extern "C" {"u32" if c == "i" else "f32"} g_{j}_{k}({decl}) {{ return p{k}; }}')
    d = tempfile.mkdtemp(dir=os.environ.get('TMPDIR'))
    open(f'{d}/t.cpp', 'w').write('\n'.join(src) + '\n')
    subprocess.run(['kos-c++'] + FLAGS + [f'{d}/t.cpp', '-o', f'{d}/t.o'], check=True)
    dis = subprocess.run(['sh-elf-objdump', '-d', f'{d}/t.o'], capture_output=True, text=True, check=True).stdout
    loc = {}
    for m in re.finditer(r'<_g_(\d+)_(\d+)>:\n((?:\s+[0-9a-f]+:.*\n)+)', dis):
        ins = [re.sub(r'\s+', ' ', l.split('\t', 2)[-1]).strip() for l in m.group(3).splitlines()]
        ins = [x for x in ins if not x.startswith(('rts', 'nop'))]
        if len(ins) != 1: raise SystemExit(f'abi_prefix_check: g_{m.group(1)}_{m.group(2)}: {ins}')
        x = ins[0]
        r = (re.fullmatch(r'mov (r\d+),r0', x) or re.fullmatch(r'fmov (fr\d+),fr0', x)
             or re.fullmatch(r'mov\.l (@r15|@\(\d+,r15\)),r0', x))
        if not r: raise SystemExit(f'abi_prefix_check: g_{m.group(1)}_{m.group(2)}: unparsed {x!r}')
        loc[int(m.group(1)), int(m.group(2))] = r.group(1).replace('@r15', '@(0,r15)')
    subprocess.run(['rm', '-rf', d])
    return loc

ps = protos(); loc = locations(ps)
ref = {}   # (class, class index) -> location in the universal prototype
for k, c in enumerate(ps[0]): ref[c, k if c == 'i' else k - 8] = loc[0, k]
bad = 0; nparam = 0
for j, p in enumerate(ps[1:], 1):
    ci = {'i': 0, 'f': 0}
    for k, c in enumerate(p):
        nparam += 1
        if (j, k) not in loc: raise SystemExit(f'abi_prefix_check: no getter for proto {p} param {k}')
        if loc[j, k] != ref[c, ci[c]]:
            bad += 1; print(f'abi_prefix_check: MISMATCH proto ({p}) param {k} ({c}{ci[c]}): {loc[j, k]} vs universal {ref[c, ci[c]]}')
        ci[c] += 1
print('abi_prefix_check: universal locations: ' + ' '.join(f'{c}{n}={v}' for (c, n), v in sorted(ref.items())))
print(f'abi_prefix_check: {len(ps) - 1} prototypes, {nparam} parameters: ' + ('PASS' if not bad else f'FAIL ({bad} mismatches)'))
sys.exit(1 if bad else 0)
