#!/usr/bin/env python3
"""Quadword-alignment audit (docs/ABI_AUDIT.md section 12; docs/COMPATIBILITY.md "Hidden aggregate result slots").
EE lq / sq / lqc2 / sqc2 ignore the low 4 address bits; translated code and the native replacements keep that
(`ea & ~15`), so every object such an access reaches must be 16-byte aligned, as MW's 16-aligned frames guarantee.
On the SH-4, GCC's sp is only 4-aligned: storage addressed straight off r15 (no `(sp + k) >> 4 << 4` realignment)
sits at a random 16-byte phase that depends on the call depth.

Original side (SLUS, tools/audit/layout_audit.analyse dataflow): Q(f, k) = the 16-byte accesses the ORIGINAL f makes
through argument GPR k (a0..a3), following addresses it passes on (3 levels), as offsets mod 16 (r / w).
SH-4 side (linked ELF): every direct call (jsr via a literal, bsr) whose target is a game function f with Q(f, k)
non-empty, where r(4+k) is r15 + constant at the call (backward walk over moves / adds / constants; a realigned base,
an incoming value, a load or another call's result is not sp-direct). Each such site passes storage that only the
current stack depth aligns: the masked access lands up to 12 bytes below it (b197p: func_0038C3F0 discarded the result
of func_001FA2C0 into GCC's sp+0 slot; the masked copy wrote the saved pr of 0x1FA2C0, FAULT pc = pr = 3F800000).
Arguments 5+ (stack slots) and indirect calls are not followed (counted); src/game/sdk_map.txt functions (native libc,
alignment-guarded EE fast paths) are not quadword users.

usage: ~/src/venv/bin/python tools/audit/qalign.py ELF [--tsv OUT]   (needs . ./env.sh; rabbitizer venv for bin2asm)
       prints `site  caller  callee  aK  sp+off  original 16-byte accesses` per flagged site; exit 1 if any.
API:   scan(elf) -> (rows, stats); quad(addr, k) -> {(off mod 16, 'r'|'w')}"""
import os, re, sys, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(PORT, 'tools'))
REPO = os.path.dirname(os.path.dirname(PORT))
TEXT_LO, TEXT_HI = 0xD0000, 0x6FF1E4

_LA = None
def _la():
    """layout_audit with exact function extents from analysis/functions/inventory.tsv"""
    global _LA
    if _LA is None:
        import layout_audit as LA
        starts = []
        for l in open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv')):
            c = l.split('\t')
            if len(c) > 2 and c[1].startswith('0x'): starts.append((int(c[1], 16), int(c[2])))
        starts.sort()
        for i, (a, n) in enumerate(starts):
            nxt = starts[i + 1][0] if i + 1 < len(starts) else a + n
            LA.FEND[a] = a + n if n > 0 else nxt
        _LA = LA
    return _LA


_SDK = None
def sdk():
    """addresses src/game/sdk_map.txt aliases to native libc / SDK code: their quadword accesses are alignment-guarded
    EE library fast paths (strcmp, strcpy, memcpy ...), and the native replacement makes none"""
    global _SDK
    if _SDK is None:
        _SDK = set()
        for l in open(os.path.join(PORT, 'src', 'game', 'sdk_map.txt')):
            m = re.match(r'\s*0x([0-9A-Fa-f]+)\s', l)
            if m: _SDK.add(int(m.group(1), 16))
    return _SDK


_Q = {}
def quad(a, k, depth=0):
    """{(off & 15, 'r'|'w')}: 16-byte accesses of the ORIGINAL function at a through argument GPR k"""
    key = (a, k)
    if key in _Q: return _Q[key]
    if depth > 3 or not (TEXT_LO <= a < TEXT_HI) or a in sdk(): return set()
    LA = _la()
    _Q[key] = set()   # recursion guard
    o = LA.orig_of(a)
    if not o: return set()
    out = set()
    for (bk, bid), off, w, rw in o[0]:
        if w == 16 and bid == k and bk in ('p', 'pv'): out.add((off & 15, rw))
    for x, j, bk, bid, off in o[3]:
        if bk == 'p' and bid == k and j < 4:
            out |= {((off + o2) & 15, rw) for o2, rw in quad(x, j, depth + 1)}
    _Q[key] = out
    return out


def callee_addr(sym, names):
    import abi_link as L
    s = sym[1:] if sym.startswith('_') else sym
    s = re.sub(r'^_?_wrap_', '', s)
    return L.addr_of(s, names)


HDR = re.compile(r'^([0-9a-f]{8}) <([^>]+)>:')
INS = re.compile(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)$')
LIT = re.compile(r'^[0-9a-f]+ <[^>]+>,(r\d+)\s*!\s*([0-9a-f]+)(?: <([^>]+)>)?')


def origin(L, i, reg, depth=0, skip=None):
    """value of reg just before instruction i (walking back in the listing; index `skip` = the call itself, whose
    delay slot i - 1 runs first): ('sp', off) | ('c', v) | ('al',) | ('?',)"""
    acc = 0; j = i - 1; n = 0
    while j >= 0 and n < 48 and depth < 4:
        n += 1
        if j == skip: j -= 1; continue
        a, op, args = L[j]
        ops = [x.strip() for x in args.split('!')[0].split(',')] if args else []
        if op in ('jsr', 'bsr', 'jmp', 'rts', 'bra', 'braf', 'bsrf'):   # an earlier call clobbers r0-r7
            if int(reg[1:]) <= 7 or op in ('rts', 'jmp', 'bra'): return ('?',)
        if not ops or ops[-1] != reg or op.startswith(('cmp', 'tst', 'fmov', 'flds', 'lds', 'bt', 'bf')) or '@-' in ops[-1]:
            j -= 1; continue
        if j > 0 and L[j - 1][1] in ('jsr', 'bsr', 'jmp', 'bsrf') and int(reg[1:]) <= 7: return ('?',)   # an earlier call's delay slot
        src = ops[0]
        if op == 'mov' and src == 'r15': return ('sp', acc)
        if op == 'mov' and re.fullmatch(r'r\d+', src): reg = src; j -= 1; continue
        if op == 'mov' and src.startswith('#'): return ('c', int(src[1:], 0) + acc)
        if op in ('mov.w', 'mov.l') and '!' in args:   # literal pool constant
            m = re.search(r'!\s*([0-9a-f]+)', args)
            if m and op == 'mov.w':
                v = int(m.group(1), 16); v = v - 0x10000 if v & 0x8000 else v
                return ('c', v + acc)
            if m: return ('c', int(m.group(1), 16) + acc)
            return ('?',)
        if op == 'add' and src.startswith('#'): acc += int(src[1:], 0); j -= 1; continue
        if op == 'add' and re.fullmatch(r'r\d+', src):
            o1 = ('sp', 0) if src == 'r15' else origin(L, j, src, depth + 1)
            o2 = origin(L, j, reg, depth + 1)
            if o1[0] == 'sp' and o2[0] == 'c': return ('sp', o1[1] + o2[1] + acc)
            if o2[0] == 'sp' and o1[0] == 'c': return ('sp', o2[1] + o1[1] + acc)
            if 'al' in (o1[0], o2[0]): return ('al',)
            return ('?',)
        if op in ('shll2', 'shlr2', 'shll', 'shlr', 'shll8', 'shll16') or (op == 'and' and src.startswith('#-')):
            return ('al',)   # realigned frame area: (sp + k) >> 4 << 4
        return ('?',)
    return ('?',)


def scan(elf):
    import abi_link as L
    names = L.load_names()
    dis = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', elf], capture_output=True, text=True).stdout
    rows = []; st = collections.Counter()
    cur = None; buf = []
    def flush(fn, Lst):
        reg = {}
        for i, (a, op, args) in enumerate(Lst):
            if op == 'mov.l' and '!' in args:
                m = LIT.match(args)
                if m and m.group(3): reg[m.group(1)] = (m.group(3).split('+')[0], i)
            if op not in ('jsr', 'bsr'): continue
            if op == 'jsr':
                r = args.strip('@ ')
                t = reg.get(r)
                if not t: st['indirect'] += 1; continue
                sym = t[0]
            else:
                m = re.search(r'<([^>+]+)>', args)
                if not m: continue
                sym = m.group(1)
            ca = callee_addr(sym, names)
            if ca is None or not (TEXT_LO <= ca < TEXT_HI): st['non-game'] += 1; continue
            st['calls'] += 1
            for k in range(4):
                q = quad(ca, k)
                if not q: continue
                st['quad-arg'] += 1
                # the delay slot runs before the callee: resolve from just after it
                o = origin(Lst, i + 2, f'r{4 + k}', skip=i) if i + 1 < len(Lst) else ('?',)
                st['origin-' + o[0]] += 1
                if o[0] == 'sp':
                    rows.append((a, fn, sym, ca, k, o[1], ' '.join(f'{rw}+{off}' for off, rw in sorted(q))))
    for line in dis.splitlines():
        m = HDR.match(line)
        if m:
            if cur: flush(cur, buf)
            cur = m.group(2); buf = []; continue
        m = INS.match(line)
        if m and cur: buf.append((int(m.group(1), 16), m.group(2), m.group(3)))
    if cur: flush(cur, buf)
    return rows, st


def main():
    if len(sys.argv) < 2: sys.exit(__doc__)
    rows, st = scan(sys.argv[1])
    out = [f'{a:08x}\t{fn}\t{sym}\t{ca:08X}\ta{k}\tsp+{off}\t{q}' for a, fn, sym, ca, k, off, q in rows]
    print('\n'.join(out))
    if '--tsv' in sys.argv:
        with open(sys.argv[sys.argv.index('--tsv') + 1], 'w') as fh:
            fh.write('site\tcaller\tcallee\tps2\targ\torigin\toriginal_16B\n' + ''.join(l + '\n' for l in out))
    print(f'qalign: {st["calls"]} direct game calls, {st["quad-arg"]} pass an argument the original reaches with 16-byte '
          f'accesses (aligned base {st["origin-al"]}, constant {st["origin-c"]}, other {st["origin-?"]}); '
          f'{len(rows)} sp-direct (unaligned) sites; {st["indirect"]} indirect calls not followed', file=sys.stderr)
    sys.exit(1 if rows else 0)


if __name__ == '__main__':
    main()
