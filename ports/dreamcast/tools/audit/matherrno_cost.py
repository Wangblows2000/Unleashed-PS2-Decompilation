#!/usr/bin/env python3
"""Measurement only: -fno-math-errno for decomp units (DECOMP_FLAGS). Every linked decomp unit (build-abi/units.tsv,
prepared text in build-abi/src, exact gamelink compile command) whose comment/string-stripped text names a libm
function is compiled four ways with the patched plugin build-abi/eediv/mwret.so (tests/audit/eediv/run.py):
  v0 -fplugin-arg-mwret-no-eediv            = today's build (the patch only adds the eediv callback)
  v1 v0 + -fno-math-errno
  v2 eediv                                  = after mwret_eediv.patch
  v3 v2 + -fno-math-errno
Per object: .text size, fsqrt / fabs instructions, relocations to sqrtf and to other libm entry points (call sites).
Output: build-abi/matherrno/cost.tsv + summary.  usage: . ./env.sh; ~/src/venv/bin/python tools/audit/matherrno_cost.py [-j 2]"""
import os, re, sys, subprocess, time, collections
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(PORT, 'tools'))
import gamelink as G
ABI = os.path.join(PORT, 'build-abi'); OUT = os.path.join(ABI, 'matherrno'); SO = os.path.join(ABI, 'eediv', 'mwret.so')
OBJROOT = os.path.join(G.OUT, 'obj') + os.sep
MG = [os.path.join(PORT, 'tools', 'memguard.sh'), '1000']
OBJDUMP = G.CXX.replace('g++', 'objdump'); SIZE = G.CXX.replace('g++', 'size')
STRIP = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', re.S)
LIBM = ('sqrt sin cos tan asin acos atan atan2 sinh cosh tanh asinh acosh atanh exp exp2 expm1 log log10 log2 log1p pow '
        'fmod remainder hypot cbrt floor ceil round trunc rint nearbyint lrint llrint lround llround ldexp frexp modf '
        'scalbn ilogb logb erf erfc lgamma tgamma fma fdim fmin fmax copysign nan').split()
CALLRX = re.compile(r'\b(?:__builtin_)?(?:' + '|'.join(LIBM) + r')[fl]?\s*\(')
RELRX = re.compile(r'R_SH_DIR32\s+_(' + '|'.join(LIBM) + r')([fl]?)$')
VARIANTS = (('v0', ['-fplugin-arg-mwret-no-eediv']), ('v1', ['-fplugin-arg-mwret-no-eediv', '-fno-math-errno']),
            ('v2', []), ('v3', ['-fno-math-errno']))

def measure(obj):
    t = subprocess.run([SIZE, obj], capture_output=True, text=True).stdout.splitlines()
    d = subprocess.run([OBJDUMP, '-dr', obj], capture_output=True, text=True).stdout.splitlines()
    ins = [l.split('\t')[2].split()[0] for l in d if re.match(r'^\s+[0-9a-f]+:\t', l) and len(l.split('\t')) > 2 and l.split('\t')[2].strip()]
    rel = collections.Counter(m.group(1) + m.group(2) for l in d for m in [RELRX.search(l.strip())] if m)
    return (int(t[1].split()[0]) if len(t) > 1 else -1, ins.count('fsqrt'), ins.count('fabs'), rel.get('sqrtf', 0),
            sum(v for k, v in rel.items() if k != 'sqrtf'))

def one(row):
    obj, src, inst = row
    rel = obj[len(OBJROOT):-2]; ext = '.c' if src.endswith('.c') else '.cpp'
    gsrc = os.path.join(ABI, 'src', rel + ext)
    if not os.path.exists(gsrc): return rel, None
    txt = open(gsrc, errors='replace').read()
    if not CALLRX.search(STRIP.sub(' ', txt)): return rel, ()
    xinc = ['-include', G.XARGS_H] if any(n in txt for n in G.XARGS_NAMES) else []
    defs = [] if not inst else [f'-DFAMILY_INSTANCE={inst}']
    lang = ['-x', 'c'] if ext == '.c' else []
    tmp = os.path.join(OUT, 'tmp', rel.replace('/', '_')); os.makedirs(os.path.dirname(tmp), exist_ok=True)
    res = []
    for v, extra in VARIANTS:
        o = f'{tmp}.{v}.o'
        cmd = [G.CXX] + G.FLAGS + ['-fpcc-struct-return', '-fplugin=' + SO] + extra + G.DECOMP_FLAGS + xinc + defs + lang + \
              ['-iquote', os.path.dirname(src), gsrc, '-o', o]
        r = subprocess.run(MG + cmd, capture_output=True, text=True)
        if r.returncode: return rel, None
        res.append(measure(o)); os.remove(o)
    return rel, tuple(res)

def main():
    a = sys.argv; jobs = min(2, int(a[a.index('-j') + 1]) if '-j' in a else 2)
    os.makedirs(OUT, exist_ok=True)
    rows = []
    for l in open(os.path.join(ABI, 'units.tsv')):
        p = l.rstrip('\n').split('\t')
        if len(p) >= 5 and p[4].split(':')[0] in ('ok', 'cached'): rows.append((p[0], p[1], p[2]))
    t = time.time()
    with ThreadPoolExecutor(jobs) as ex: res = list(ex.map(one, rows))
    hit = [(r, v) for r, v in res if v]; fail = [r for r, v in res if v is None]
    with open(os.path.join(OUT, 'cost.tsv'), 'w') as f:
        f.write('unit\t' + '\t'.join(f'{v}_{k}' for v, _ in VARIANTS for k in ('text', 'fsqrt', 'fabs', 'sqrtf_rel', 'libm_rel')) + '\n')
        for r, v in hit: f.write(r + '\t' + '\t'.join(str(x) for m in v for x in m) + '\n')
        for r in fail: f.write(r + '\tFAIL\n')
    tot = [[sum(v[i][k] for _, v in hit) for k in range(5)] for i in range(4)]
    print(f'matherrno_cost: {len(rows)} units, {len(hit)} name a libm function, {len(fail)} failed, {time.time() - t:.0f}s')
    for i, (v, _) in enumerate(VARIANTS):
        print(f'  {v}: text {tot[i][0]}  fsqrt {tot[i][1]}  fabs {tot[i][2]}  sqrtf relocs {tot[i][3]}  other libm relocs {tot[i][4]}')
    print(f'  -fno-math-errno delta: today {tot[1][0] - tot[0][0]:+d} B, with eediv {tot[3][0] - tot[2][0]:+d} B')

if __name__ == '__main__':
    main()
