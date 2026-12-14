#!/usr/bin/env python3
"""Vectors and checks for tests/asm_c/test_di64.sh (libgcc2 DImode helpers, tools/argmask.py DI64).
usage: test_di64.py gen VECFILE | test_di64.py check VECFILE M2CDIFF_OUTPUT
Run whole in the harness (no calls): __muldi3 0x686360 (v0 = n * d mod 2^64) and the udivmoddi4 cores 0x6868C0,
0x6870B8, 0x687798, 0x687E80 (v0 = the 64-bit quotient, the 64-bit remainder stored through a2 when a2 != 0).
The wrappers' calls are recording stubs there: their first call must receive both halves of the operands
(__udivdi3 0x687780 / __umoddi3 0x687E60: n, d; __divdi3 0x686798 / __moddi3 0x686F88: |n|, |d|; __fixunsdfdi
0x686510 / __fixdfdi 0x686618: the double n compared with 0.0; __floatdidf 0x6863B0 / __floatdisf 0x686448: the high
word of n converted first) and v0 must be the whole 64-bit result: __udivdi3 the core's v0, __divdi3 it negated when
the signs differ, __umoddi3 / __moddi3 the slot the core's a2 points to (__moddi3 negates it in place); __fixunsdfdi /
__fixdfdi / __floatdidf build v0 from the stubs' results: their upper half must not be lost (some v0 >= 2^32)."""
import random, sys
M64 = (1 << 64) - 1
EDGE = [0, 1, 2, 3, 7, 10, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0x100000000, 0x100000001, 0x7FFFFFFFFFFFFFFF,
        0x8000000000000000, 0xFFFFFFFFFFFFFFFF, 1000000007, 0x123456789ABCDEF0, 0xFFFFFFFF00000000, 0x80000001]
CORES = ['func_006868C0', 'func_006870B8', 'func_00687798', 'func_00687E80']
WRAP = {'func_00687780': 'udiv', 'func_00687E60': 'umod', 'func_00686798': 'sdiv', 'func_00686F88': 'smod',
        'func_00686510': 'fixd', 'func_00686618': 'fixd', 'func_006863B0': 'float', 'func_00686448': 'float'}
WIDE_RET = ('func_00686510', 'func_00686618', 'func_006863B0')
REM = 0x20000000   # remainder slot in the harness' lazy memory


def pairs():
    r = random.Random(0xD164)
    ps = [(n, d) for n in EDGE for d in EDGE if d]
    for _ in range(300):
        k = r.randrange(4)
        n = r.getrandbits(64) if k else r.getrandbits(32)
        d = r.getrandbits(r.choice((8, 16, 31, 32, 33, 48, 64))) or 1
        ps.append((n, d))
    return ps


def words(n, d, a2):
    return [n & 0xFFFFFFFF, n >> 32, d & 0xFFFFFFFF, d >> 32, a2] + [0] * 11


def s64(x): return x - (1 << 64) if x >> 63 else x


def gen(path):
    with open(path, 'w') as f:
        for n, d in pairs():
            for c in CORES:
                for a2 in (0, REM):
                    f.write(f'{c} {" ".join(f"{w:x}" for w in words(n, d, a2))} {a2:x}\n')
            f.write(f'func_00686360 {" ".join(f"{w:x}" for w in words(n, d, 0))} 0\n')
            for w in WRAP: f.write(f'{w} {" ".join(f"{x:x}" for x in words(n, d, 0))} 1\n')   # ADDR 1: first call's a2


def check(vpath, opath):
    vec = [l.split() for l in open(vpath)]
    out = [l.split() for l in open(opath) if l.startswith('VEC ')]
    if len(vec) != len(out): print(f'test_di64: {len(out)} results for {len(vec)} vectors'); return 1
    bad = 0; n_ok = {}; hi_seen = {w: 0 for w in WIDE_RET}; nbad = {}
    def fail(msg):
        nonlocal bad
        if nbad.get(msg[:13], 0) < 3: print('test_di64: FAIL ' + msg)
        bad += 1; nbad[msg[:13]] = nbad.get(msg[:13], 0) + 1
    for v, o in zip(vec, out):
        name = v[0]; w = [int(x, 16) for x in v[1:17]]; a2 = int(v[17], 16)
        n = w[0] | w[1] << 32; d = w[2] | w[3] << 32
        if o[1] != name: fail(f'order {o[1]} vs {name}'); continue
        outcome, ret, mem, cret = o[2], int(o[3], 16), int(o[4], 16), int(o[5], 16)
        tr = [int(x, 16) for x in o[6:]]
        tag = f'{name} n={n:#x} d={d:#x}'
        if outcome != 'ok': fail(f'{tag}: outcome {outcome}'); continue
        if name == 'func_00686360':
            if ret != (n * d) & M64: fail(f'{tag}: v0 {ret:#x}, product {(n * d) & M64:#x}'); continue
        elif name in CORES:
            if ret != n // d: fail(f'{tag} a2={a2:#x}: v0 {ret:#x}, quotient {n // d:#x}'); continue
            if a2 and mem != n % d: fail(f'{tag}: remainder {mem:#x}, expected {n % d:#x}'); continue
        else:
            kind = WRAP[name]
            if len(tr) < 3: fail(f'{tag}: no call in the trace'); continue
            got = tr[2:2 + (tr[1] & 0xFF)]
            if kind in ('udiv', 'umod', 'sdiv', 'smod'):
                en, ed = (abs(s64(n)) & M64, abs(s64(d)) & M64) if kind[0] == 's' else (n, d)
                exp = [en & 0xFFFFFFFF, en >> 32, ed & 0xFFFFFFFF, ed >> 32]
                if got[:4] != exp: fail(f'{tag}: core arguments {[hex(x) for x in got[:4]]}, expected {[hex(x) for x in exp]}'); continue
                div = kind in ('udiv', 'sdiv')
                if (got[4] == 0) != div: fail(f'{tag}: core a2 {got[4]:#x}'); continue
                neg = (s64(n) < 0) != (s64(d) < 0) if kind == 'sdiv' else False   # __moddi3 stores -rem back first
                r0 = cret if div else mem
                exp_r = (-r0) & M64 if neg else r0
                if ret != exp_r: fail(f'{tag}: v0 {ret:#x}, expected {exp_r:#x} (64-bit result)'); continue
            elif kind == 'fixd':
                if got[:4] != [n & 0xFFFFFFFF, n >> 32, 0, 0]: fail(f'{tag}: compare arguments {[hex(x) for x in got[:4]]}'); continue
            else:
                if got[0] != n >> 32: fail(f'{tag}: first conversion of {got[0]:#x}, expected the high word {n >> 32:#x}'); continue
            if name in hi_seen and ret >> 32: hi_seen[name] += 1
        n_ok[name] = n_ok.get(name, 0) + 1
    for k, c in hi_seen.items():
        if not c: fail(f'{k}: v0 never above 2^32 (upper half of the 64-bit result lost)')
    print('test_di64: ok ' + ', '.join(f'{k[5:]} {v}' for k, v in sorted(n_ok.items())) + f'; {bad} failures'
          + (' (' + ', '.join(f'{k[5:]} {v}' for k, v in sorted(nbad.items())) + ')' if bad else '') + ('; FAIL' if bad else '; PASS'))
    return 1 if bad else 0


if __name__ == '__main__':
    if sys.argv[1] == 'gen': gen(sys.argv[2])
    else: sys.exit(check(sys.argv[2], sys.argv[3]))
