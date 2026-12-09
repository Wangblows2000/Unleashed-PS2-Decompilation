#!/usr/bin/env python3
"""Register results across calls that the translated call ABI loses (docs/ABI_AUDIT.md section 35).

A translated call passes argument registers in and takes one value back (v0, or f0 for a float function); every other
register of the caller keeps its pre-call value (locals). The EE instead leaves the caller with whatever the callee
left in each register. Two classes differ:
  keepv0   the callee never writes v0 (transitively) and the caller reads v0 after the call before writing it: the
           translation overwrote it with the callee's zeroed r_v0 (b35 0x12: func_005B3F70 / func_005B6DE8). Fixed by
           argmask column 6 'k' + mips2c (no `r_v0 =` at such a call).
  outregs  the callee may write a caller-saved register other than v0 / f0 (v1, at, a0-a3, t0-t9, hi/lo, f1-f19) and the
           caller reads it after the call before writing it: the callee's value is lost (hand-written leaves returning
           results in t-/a-/f-registers).
Analysis over the ORIGINAL binary (SLUS_218.46 main text, inventory extents build/game/funcaddrs.txt):
  may-def(f) = registers any instruction of f's extent writes, plus may-def of every call / jump-out target (least
  fixed point); jalr / non-ra jr / out-of-text targets = everything. Callee-saved registers (s0-s7, fp, gp, sp, ra)
  are left out (saved and restored by MWCC prologues).
  Reads after a call: from the return point (call + 8) along the straight-line code (into a branch's delay slot, then
  both successors for conditional branches, the target for b / j, nothing after jr / jal / jalr: a later call starts
  its own site), up to 64 instructions per path, registers read before written.
usage: outregs.py [--keep ARGMASK]   (ARGMASK with column 6 'k': check that every keepv0 site's callee is flagged)
"""
import bisect, os, re, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
import bin2asm as B

TEXT_END = 0x006FF1E4
GPR = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
       's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
CSAVE = {'s0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 'fp', 'gp', 'sp', 'ra', 'zero', 'k0', 'k1'} | {f'f{i}' for i in range(20, 32)}
STORE = {'sw', 'sd', 'sb', 'sh', 'sq', 'swc1', 'sdc1', 'swl', 'swr', 'sdl', 'sdr', 'sqc2', 'cache', 'pref'}
COND = {'beq', 'bne', 'beqz', 'bnez', 'blez', 'bgtz', 'bltz', 'bgez', 'beql', 'bnel', 'blezl', 'bgtzl', 'bltzl',
        'bgezl', 'bc1t', 'bc1f', 'bc1tl', 'bc1fl', 'bc0t', 'bc0f', 'bc0tl', 'bc0fl', 'beqzl', 'bnezl'}
MERGE = {'ldl', 'ldr', 'lwl', 'lwr', 'movn', 'movz'}
PAIR = {'ldl': 'ldr', 'ldr': 'ldl', 'lwl': 'lwr', 'lwr': 'lwl'}
HILO_W = {'mult', 'multu', 'div', 'divu', 'mult1', 'multu1', 'div1', 'divu1', 'madd', 'maddu', 'madd1', 'maddu1',
          'mthi', 'mtlo', 'mthi1', 'mtlo1', 'dmult', 'dmultu', 'ddiv', 'ddivu'}
HILO_R = {'mfhi', 'mflo', 'mfhi1', 'mflo1', 'madd', 'maddu', 'madd1', 'maddu1'}

def regs(op):
    return re.findall(r'\b(?:' + '|'.join(GPR) + r'|f\d+)\b', op)

def decode(a):
    i = B.ins(a); txt = i.disassemble().replace('$', '')
    name = i.getOpcodeName()
    if '#' in txt and txt.split()[1:2] and txt.split()[1].startswith('0x'): txt = txt.split('#')[1].strip(); name = txt.split()[0]
    parts = txt.split(None, 1); ops = [o.strip() for o in parts[1].split(',')] if len(parts) > 1 else []
    t = None
    if i.isBranch() and not i.isJump(): t = a + i.getBranchOffset(); ops = ops[:-1]
    elif name in ('j', 'jal'): t = i.getInstrIndexAsVram(); ops = []
    return name, ops, t

def use_def(mn, ops):
    """-> (uses, defs) register name sets (GPR names, fN, 'hi', 'lo')"""
    u, d = set(), set()
    if mn in ('syscall',): return {'v1', 'a0', 'a1', 'a2', 'a3', 't0'}, {'v0'}
    if mn in HILO_R: u |= {'hi', 'lo'}
    if mn in HILO_W: d |= {'hi', 'lo'}
    if mn in ('mfhi', 'mfhi1'): u = {'hi'}
    if mn in ('mflo', 'mflo1'): u = {'lo'}
    if mn == 'mtc1' and len(ops) == 2: return set(regs(ops[0])), set(regs(ops[1]))
    if mn in ('jal', 'jalr', 'bal', 'bltzal', 'bgezal', 'bltzall', 'bgezall'):
        return set(r for o in ops for r in regs(o)) - {'ra'}, {'ra'}
    if mn in STORE or mn in COND or mn in ('b', 'j', 'jr') or mn.startswith('c.') or not ops \
            or (mn.startswith('v') and mn not in ('vnop',)) or (mn in HILO_W and len(ops) == 2):
        return u | set(r for o in ops for r in regs(o)), d
    dst = ops[0]
    if '(' in dst: return u | set(r for o in ops for r in regs(o)), d
    d |= set(regs(dst)); u |= set(r for o in ops[1:] for r in regs(o))
    if mn in MERGE: u |= set(regs(dst))
    return u - {'zero'}, d - {'zero'}

def main():
    keepf = sys.argv[sys.argv.index('--keep') + 1] if '--keep' in sys.argv else None
    port = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
    addrs = sorted(a for a in (int(l, 16) for l in open(os.path.join(port, 'build', 'game', 'funcaddrs.txt')) if l.strip())
                   if B.BASE <= a < TEXT_END)
    n = (TEXT_END - B.BASE) >> 2
    dec = [None] * n
    for k in range(n):
        try: dec[k] = decode(B.BASE + 4 * k)
        except Exception: dec[k] = ('?', [], None)
    ud = [use_def(*x[:2]) if x[0] != '?' else (set(), {'*'}) for x in dec]
    ix = lambda a: (a - B.BASE) >> 2
    fk = lambda a: bisect.bisect_right(addrs, a) - 1
    ok = lambda t: t is not None and B.BASE <= t < TEXT_END and not t & 3 and fk(t) >= 0
    md = [set() for _ in addrs]; cal = [set() for _ in addrs]; full = [False] * len(addrs)
    for k, a in enumerate(addrs):
        end = addrs[k + 1] if k + 1 < len(addrs) else TEXT_END
        for m in range(ix(a), ix(end)):
            mn, ops, t = dec[m]
            md[k] |= ud[m][1]
            if '*' in ud[m][1] or mn == 'jalr' or (mn == 'jr' and ops and regs(ops[0]) != ['ra']): full[k] = True
            if t is not None and (mn == 'jal' or not a <= t < end):
                if ok(t): cal[k].add(fk(t))
                else: full[k] = True
        e2 = ix(end) - 1
        while e2 > ix(a) and dec[e2][0] == 'nop': e2 -= 1   # alignment padding after the last delay slot
        if end < TEXT_END and dec[e2 - 1][0] not in ('j', 'jr', 'b'): cal[k].add(k + 1)
    ALL = set(GPR) | {f'f{i}' for i in range(32)} | {'hi', 'lo'}
    for k in range(len(addrs)):
        if full[k]: md[k] = set(ALL)
    ch = True
    while ch:
        ch = False
        for k in range(len(addrs)):
            if len(md[k]) == len(ALL): continue
            v = set(md[k])
            for c in cal[k]: v |= md[c]
            if v != md[k]: md[k] = v; ch = True
    def reads_after(p):
        """registers read before written from p along straight-line paths (<= 64 instructions)"""
        out = set(); work = [(p, frozenset(), 0)]; seen = set()
        while work:
            q, wr, c = work.pop()
            if not B.BASE <= q < TEXT_END or c > 64 or (q, wr) in seen: continue
            seen.add((q, wr))
            mn, ops, t = dec[ix(q)]
            u, d = ud[ix(q)]
            if mn in PAIR and ops and q + 4 < TEXT_END and dec[ix(q + 4)][0] == PAIR[mn] and dec[ix(q + 4)][1][:1] == ops[:1]:
                u = u - set(regs(ops[0]))   # an ldl/ldr (lwl/lwr) pair into one register: a full definition
            out |= u - wr; wr = wr | d
            if mn in COND or mn in ('b', 'j', 'jr', 'jal', 'jalr'):
                dmn, dops, _ = dec[ix(q + 4)]; du, dd = ud[ix(q + 4)]
                out |= du - wr; wr2 = wr | dd
                if mn in ('jr', 'jal', 'jalr', 'j') and not (mn == 'j' and t is not None and fk(t) == fk(q)): continue
                if t is not None: work.append((t, wr2, c + 2))
                if mn in COND: work.append((q + 8, wr2 if not mn.endswith('l') else wr, c + 2))
                continue
            work.append((q + 4, wr, c + 1))
        return out
    keep = set()
    if keepf:
        for l in open(keepf):
            p = l.split()
            if len(p) >= 6 and p[5] == 'k': keep.add(int(p[0][5:], 16))
    v0sites = []; outsites = []; flt = {f'f{i}' for i in range(32)}
    for k, a in enumerate(addrs):
        end = addrs[k + 1] if k + 1 < len(addrs) else TEXT_END
        for m in range(ix(a), ix(end)):
            mn, ops, t = dec[m]
            if mn != 'jal' or not ok(t): continue
            ce = fk(t); call = B.BASE + 4 * m
            r = reads_after(call + 8) - ud[m + 1][1]   # the delay slot runs before the callee
            mdc = md[ce]
            if 'v0' in r and 'v0' not in mdc: v0sites.append((call, a, addrs[ce]))
            lost = (r & mdc) - CSAVE - {'v0', 'f0'} - {'*'}
            if lost: outsites.append((call, a, addrs[ce], sorted(lost)))
    print(f'outregs: {len(addrs)} functions, {sum(full)} with unknown control flow (may-def = all)')
    print(f'keepv0 sites (callee never writes v0, caller reads v0 after): {len(v0sites)} in {len({s[1] for s in v0sites})} functions, '
          f'{len({s[2] for s in v0sites})} callees')
    for s in v0sites: print(f'  V0  call {s[0]:08X} in func_{s[1]:08X} -> func_{s[2]:08X}' + ('' if not keepf or s[2] in keep else '  NOT FLAGGED k'))
    exact = [s for s in outsites if len(md[fk(s[2])]) < len(ALL)]
    print(f'outregs sites (callee may write a caller-saved register the caller reads after the call): {len(outsites)} '
          f'({len(exact)} with a finite callee may-def), {len({s[2] for s in exact})} callees')
    for s in outsites:
        k = fk(s[2]); end = addrs[k + 1] if k + 1 < len(addrs) else TEXT_END
        own = set().union(*[ud[m][1] for m in range(ix(s[2]), ix(end))]) & set(s[3])   # written by the callee's own code
        print(f'  OUT call {s[0]:08X} in func_{s[1]:08X} -> func_{s[2]:08X}: {",".join(s[3])}'
              + ('' if s in exact else ' (callee control flow unknown)') + f'; written by the callee itself: {",".join(sorted(own)) or "none"}')
    bad = [s for s in v0sites if keepf and s[2] not in keep]
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
