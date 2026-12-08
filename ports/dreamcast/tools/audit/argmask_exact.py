#!/usr/bin/env python3
"""Argument-register needs of every original function for the ABI audit: tools/argmask.py's whole-binary liveness
(its source is loaded read-only and patched in memory) with changes that make it 'reads the incoming register before
writing it' (direct paths):
  - syscall reads the arguments of its number (v1 from the wrapper's `addiu v1, zero, N`; ps2sdk kernel.h
    prototypes, default a0-a3), not all eight;
  - delay slots exact: a normal branch always executes its slot, a likely branch only when taken (argmask.py's
    superset edges let fall-through paths skip slot writes);
  - calls clobber the caller-saved argument registers on the RETURN edge (argmask.py assumes calls keep them, so a
    register read after any call counted as an incoming argument: t3 live in 9,246 functions); the delay slot still
    flows into the callee entry, so genuine pass-through to callees is kept;
  - no indirect-call unions (ARGMASK_NOINDIRECT) and no 'everything live' for unknown callees (ARGMASK_NOFULL);
  - variadic prologue spills (sd/sq of a run a_k..t3, swc1 of f_k..f19, to the stack in the first 40 instructions)
    are not reads: the varargs home area is filled whatever the caller passed, so a variadic callee does not make
    its callers 'need' t3 / f19 (argmask counts them, which cascades 8+8 through every printf-style caller).
Output: build-abi/argmask_exact.txt (argmask.py format) and build-abi/variadic.txt (detected variadic entries).
usage: ~/src/venv/bin/python tools/audit/argmask_exact.py"""
import os, sys, re
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(PORT, 'tools'))
os.environ['ARGMASK_NOFULL'] = '1'; os.environ['ARGMASK_NOINDIRECT'] = '1'
import types
SRC = os.path.join(PORT, 'tools', 'argmask.py')
_t = open(SRC).read()
for old, new in (
        ("use = [0] * total; dfn = [0] * total;", "RET = set(); use = [0] * total; dfn = [0] * total;"),
        ("succ[n] = (ds,); dss = tn + after\n", "succ[n] = (ds,); dss = tn + after; RET.update(ds << 32 | x for x in after)\n"),
        ("dss = ((SLOT0 + sl,) if sl is not None and sl < nslot else (CBNODE,)) + after\n",
         "dss = ((SLOT0 + sl,) if sl is not None and sl < nslot else (CBNODE,)) + after; RET.update(ds << 32 | x for x in after)\n"),
        # delay slots: a normal branch always runs its slot (argmask.py lets the fall-through skip it, so a write in the
        # slot did not kill: strlen 0x681AF0 `bnez ..; daddu a3,a0,zero` made a3 'incoming' for every strlen caller);
        # a likely branch runs it only when taken
        ("            succ[n] = (ds,) + after; dss = tn + after\n",
         "            if mn.endswith('l') or mn.endswith('all'): succ[n] = (ds,) + after; dss = tn\n            else: succ[n] = (ds,); dss = tn + after\n"),
        # EE syscalls take their arguments in a0-a3 (SetupThread 0x3C: a0-t0); argmask.py counts all eight, which made
        # every function reaching a syscall wrapper (0x6582B0) with t3 unset 'need' 8 int arguments
        ("if mn == 'syscall': return bits(ARGI), 0", "if mn == 'syscall': return bits(ARGI[:SYSCALL_ARGS.get(int(ops[0]) if ops else -1, 4)]), 0"),
        ("for s in succ[n]: o |= live[s]\n        v = use[n]", "for s in succ[n]: o |= live[s] & (~FULL if (n << 32 | s) in RET else -1)\n        v = use[n]"),
        ("nxt = [x for x in succ[n] if live[x] & bit]", "nxt = [x for x in succ[n] if live[x] & bit and (n << 32 | x) not in RET]"),
        ("for a in (0x000D18D0, 0x000D1950, 0x000D2090):", "for a in [int(x, 16) for x in os.environ.get('EXPLAIN', '').split(',') if x]:"),
        ("print(hex(a), 'f19:', explain(a, 0x8000)[-6:]); print('   t3:', explain(a, 0x80)[-6:])",
         "print(hex(a), 'f19:', explain(a, 0x8000)[-12:]); print('   t3:', explain(a, 0x80)[-12:]); print('   a1:', explain(a, 0x2)[-12:])")):
    assert _t.count(old) == 1, old
    _t = _t.replace(old, new)
A = types.ModuleType('argmask_x'); A.__file__ = SRC
exec(compile(_t, SRC, 'exec'), A.__dict__)
ABI = os.path.join(PORT, 'build-abi')
ARGI = A.ARGI; ARGF = A.ARGF
# EE kernel syscall register-argument counts (ps2sdk kernel.h); i-variants use the negated number
A.SYSCALL_ARGS = {k: n for n, ks in {
    0: (0x23, 0x24, 0x2F, 0x32, 0x3E, 0x70, 0x78, 0x7F),
    1: (0x04, 0x14, 0x15, 0x16, 0x17, 0x19, 0x1F, 0x20, 0x21, 0x25, 0x2B, 0x33, 0x37, 0x39, 0x40, 0x41, 0x42, 0x43, 0x44,
        0x45, 0x46, 0x64, 0x71, 0x76, 0x7A),
    2: (0x11, 0x13, 0x22, 0x29, 0x30, 0x3D, 0x47, 0x48, 0x73, 0x74, 0x77, 0x79, 0x7C),
    3: (0x02, 0x06, 0x10, 0x12, 0x18, 0x1E),
    5: (0x3C,)}.items() for k in ks}
A.SYSCALL_ARGS.update({-k: n for k, n in list(A.SYSCALL_ARGS.items())})


def spills(addrs):
    """-> set of instruction addresses that are variadic prologue spills, set of variadic function entries"""
    sp_ins = set(); va = set()
    for a in addrs:
        if not (A.B.BASE <= a < A.TEXT_END - 160): continue
        ints = {}; flts = {}; last = None
        for pc in range(a, a + 160, 4):
            try: mn, ops, t = A.decode(pc)
            except Exception: break
            if mn in ('sd', 'sq') and len(ops) == 2 and ops[0] in ARGI and ops[1].endswith('(sp)'): ints[ops[0]] = pc
            if mn in ('swc1', 'sdc1') and len(ops) == 2 and ops[0] in ARGF and ops[1].endswith('(sp)'): flts[ops[0]] = pc
            if pc == last: break   # delay slot of the first transfer (0x27F6BC: sd t3 in a bnez slot) included
            if mn in ('jr', 'jal', 'jalr', 'j') or t is not None: last = pc + 4
        st = sorted(ARGI.index(r) for r in ints)
        if len(st) >= 2 and st == list(range(st[0], 8)):
            sp_ins |= set(ints.values()); va.add(a)
            sf = sorted(ARGF.index(r) for r in flts)
            if sf and sf == list(range(sf[0], 8)): sp_ins |= set(flts.values())
    return sp_ins, va


def main():
    """EXPLAIN=ADDR[,ADDR] env: print the path that makes t3 / f19 / a1 live at those entries (argmask debug output)"""
    if os.environ.get('EXPLAIN'): os.environ['ARGMASK_DEBUG'] = '1'
    fa = os.path.join(ABI, 'funcaddrs.txt')
    addrs = sorted({int(l, 16) for l in open(fa) if l.strip()})
    sp_ins, va = spills(addrs)
    orig = A.decode
    def dec2(a):
        if a in sp_ins: return ('nop', [], None)
        r = orig(a)
        if r[0] == 'syscall':   # syscall number from the preceding `addiu v1, zero, N`
            mn, ops, t = orig(a - 4)
            if mn == 'addiu' and ops[:2] == ['v1', 'zero']: return ('syscall', [str(A.M.num(ops[2]))], None)
        return r
    A.decode = dec2
    open(os.path.join(ABI, 'variadic.txt'), 'w').write(''.join(f'{a:08X}\n' for a in sorted(va)))
    print(f'argmask_exact: {len(va)} variadic entries, {len(sp_ins)} spill stores ignored')
    sys.argv = ['argmask.py', os.path.join(ABI, 'argmask_exact.txt'), os.path.join(PORT, 'src', 'game', 'sdk_map.txt'), fa]
    A.main()


if __name__ == '__main__':
    main()
