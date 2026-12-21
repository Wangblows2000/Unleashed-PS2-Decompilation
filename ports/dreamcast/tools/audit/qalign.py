#!/usr/bin/env python3
"""Quadword-alignment audit (docs/ABI_AUDIT.md section 12; docs/COMPATIBILITY.md "Hidden aggregate result slots").
EE lq / sq / lqc2 / sqc2 ignore the low 4 address bits; translated code and the native replacements keep that
(`ea & ~15`), so every object such an access reaches must be 16-byte aligned, as MW's 16-aligned frames guarantee.
On the SH-4, GCC's sp is only 4-aligned: storage addressed straight off r15 (no `(sp + k) >> 4 << 4` realignment)
sits at a random 16-byte phase that depends on the call depth.

Original side (SLUS, tools/audit/layout_audit.analyse dataflow): Q(f, k) = the 16-byte accesses the ORIGINAL f makes
through argument GPR k (a0..a3), following addresses it passes on (3 levels), as offsets mod 16 (r / w).
SH-4 side (linked ELF): every call to a game function f with Q(f, k) non-empty where argument k is r15 + constant at
the call (backward walk over moves / adds / constants; a realigned base, an incoming value, a load or another call's
result is not sp-direct). Each such site passes storage that only the current stack depth aligns: the masked access
lands up to 12 bytes below it (b197p: func_0038C3F0 discarded the result of func_001FA2C0 into GCC's sp+0 slot; the
masked copy wrote the saved pr of 0x1FA2C0, FAULT pc = pr = 3F800000).
  arguments: a0-a3 = r4-r7; t0-t3 (MW arguments 5-8) = the SH-4 outgoing stack words @(0..12, r15) stored for the call.
  call targets: the jsr register's definitions on every control-flow path (Cfg / defs: branches, register moves, r15
    spill slots, literal-pool words skipped) -> one literal symbol = a direct call (also hoisted / spilled addresses);
    else a vtable slot load (`mov.l @(d, vptr)`) -> that word of every MW vtable (src/game/mw_vtables.csv); else, from
    game code or from a native dispatching a resolved MIPS address, every function whose address is stored in the data
    window; native callback pointers (KOS, newlib, platform) are counted only.
  translated jalr (a pointer from mips_resolve* / the inline cache, in game code) are counted only: tools/mips2c.py
    frame_plan gives frame[] 16-byte alignment whenever an sp-derived address leaves the function, with r_sp at the
    original's phase (frame and inarg rounded to 16), so every pointer a translation passes keeps the original's
    alignment; an r15 + k register at such a call is GCC scratch, not a MIPS value (the ARGS call passes all of a0-t3).
src/game/sdk_map.txt functions (native libc, alignment-guarded EE fast paths) are not quadword users.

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
        if bk == 'p' and bid == k and j < 8:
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


_VT = None; _FN = None
def targets():
    """(vtables [(start, end)], address-taken functions): MW vtable starts (src/game/mw_vtables.csv, each ending at the
    next one) and every original function start stored in the data window (code pointers: vtable slots, callback tables)"""
    global _VT, _FN
    if _VT is None:
        import abi_link as L
        vt = sorted(int(l.split(',')[1], 16) for l in open(os.path.join(PORT, 'src', 'game', 'mw_vtables.csv'))
                    if ',0x' in l)
        _VT = [(a, vt[i + 1] if i + 1 < len(vt) else a + 0x400) for i, a in enumerate(vt)]
        starts = set(_la().FEND)
        _FN = set()
        for a in range(0x600000, 0x9A6980, 4):
            try: w = L.word(a)
            except Exception: break
            if w in starts: _FN.add(w)
    return _VT, _FN


def vslot(L, i, reg):
    """the jsr register at call i loaded as vtable word: `mov.l @(d, rV), reg` (or @(r0, rV) with r0 constant) with rV
    itself loaded from memory (the object's vptr) -> slot offset d, else None"""
    j = i - 1; n = 0; spill = None
    while j >= 0 and n < 80:
        a, op, args = L[j]; n += 1
        ops = [x.strip() for x in args.split('!')[0].split(',')] if args else []
        if spill is not None:   # the pointer was spilled: find the store to that stack word
            if op == 'mov.l' and len(ops) >= 2 and re.fullmatch(r'r\d+', ops[0]) and \
                    (','.join(ops[1:]) == '@r15' and spill == 0 or ','.join(ops[1:]) == f'@({spill},r15)'):
                reg = ops[0]; spill = None
            j -= 1; continue
        if len(ops) < 2 or ops[-1] != reg or op.startswith(('tst', 'cmp', 'bt', 'bf')): j -= 1; continue
        src = ','.join(ops[:-1])
        if op == 'mov' and re.fullmatch(r'r\d+', src): reg = src; j -= 1; continue
        if op != 'mov.l': return None
        ms = re.fullmatch(r'@\((\d+),r15\)', src)
        if ms or src == '@r15':   # reload of a spill slot
            spill = int(ms.group(1)) if ms else 0; j -= 1; continue
        m1 = re.fullmatch(r'@\((\d+),(r\d+)\)', src); m2 = re.fullmatch(r'@(r\d+)', src); m3 = re.fullmatch(r'@\(r0,(r\d+)\)', src)
        if m1: d, rv = int(m1.group(1)), m1.group(2)
        elif m2: d, rv = 0, m2.group(1)
        elif m3:
            o = origin(L, j, 'r0')
            if o[0] != 'c': return None
            d, rv = o[1], m3.group(1)
        else: return None
        k = j - 1
        while k >= 0 and k > j - 32:   # rV = the vptr: a load, possibly + constant (`mov rP, rV; add #k, rV`)
            a2, op2, args2 = L[k]
            o2 = [x.strip() for x in args2.split('!')[0].split(',')] if args2 else []
            if len(o2) >= 2 and o2[-1] == rv and not op2.startswith(('tst', 'cmp', 'bt', 'bf')):
                if op2 == 'add' and o2[0].startswith('#'): d += int(o2[0][1:], 0); k -= 1; continue
                if op2 == 'mov' and re.fullmatch(r'r\d+', o2[0]): rv = o2[0]; k -= 1; continue
                return d if op2 == 'mov.l' and o2[0].startswith('@') and d >= 8 else None
            k -= 1
        return None
    return None


DELAYED = ('bra', 'braf', 'jmp', 'rts', 'rte', 'bt.s', 'bf.s', 'jsr', 'bsr', 'bsrf')   # objdump spells bt/s as bt.s
UNCOND = ('bra', 'braf', 'jmp', 'rts', 'rte')
CALLS = ('jsr', 'bsr', 'bsrf')
CALLER_SAVED = {f'r{n}' for n in range(8)}


class Cfg:
    """one function's listing: preds = {branch target address: [index of each branch to it]}; data = addresses of
    literal-pool words (PC-relative mov.w / mov.l / mova operands), which objdump decodes as instructions"""
    def __init__(self, L):
        self.data = set()
        for _ in range(3):   # pool words decoded as PC-relative loads reference real code: drop refs made from data
            d = set()
            for a, op, args in L:
                m = re.match(r'([0-9a-f]+) <', args) if op in ('mov.l', 'mov.w', 'mova') and a not in self.data else None
                if m: x = int(m.group(1), 16); d.update((x, x + 2) if op != 'mov.w' else (x,))
            if d == self.data: break
            self.data = d
        self.preds = collections.defaultdict(list)
        for j, (a, op, args) in enumerate(L):
            if op in ('bra', 'bt', 'bf', 'bt.s', 'bf.s') and a not in self.data:
                m = re.match(r'([0-9a-f]+)', args)
                if m: self.preds[int(m.group(1), 16)].append(j)
    def get(self, a, d=()): return self.preds.get(a, d)
cfg_preds = Cfg


def defs(L, P, i, reg, depth=0):
    """{definition reaching `reg` just before instruction i, on every control-flow path (backward over the listing's
    branches, register moves and r15 spill slots)}: ('sym', name) literal-pool symbol, ('ret', callee) call result,
    ('ld',) memory load, ('?',) anything else / unresolved"""
    res = set(); seen = set(); work = [(i, reg, None)]
    while work and len(seen) < 600:
        p, r, spill = work.pop()
        if p <= 0: res.add(('?',)); continue
        qs = [] if p >= 2 and L[p - 2][1] in UNCOND or L[p - 1][0] in P.data else [p - 1]   # fall-through, unless after an
        # unconditional branch's delay slot or a literal-pool word
        for b in P.get(L[p][0], ()):
            qs.append(b + 1 if L[b][1] in DELAYED else b)        # a delayed branch runs its delay slot first
        for q in qs:
            if q < 0 or (q, r, spill) in seen: continue
            seen.add((q, r, spill))
            a, op, args = L[q]
            if q >= 1 and L[q - 1][1] in CALLS and r in CALLER_SAVED and spill is None:
                res.add(('ret', callee_of(L, P, q - 1, depth)) if r == 'r0' else ('?',)); continue   # call after its slot
            if op in CALLS: work.append((q, r, spill)); continue   # from its own delay slot: not yet called
            ops = [x.strip() for x in args.split('!')[0].split(',')] if args else []
            if spill is not None:   # find the store to the spill word
                if op == 'mov.l' and len(ops) >= 2 and re.fullmatch(r'r\d+', ops[0]) and \
                        (','.join(ops[1:]) == '@r15' and spill == 0 or ','.join(ops[1:]) == f'@({spill},r15)'):
                    work.append((q, ops[0], None))
                else: work.append((q, r, spill))
                continue
            if len(ops) < 2 or ops[-1] != r or op.startswith(('tst', 'cmp', 'b')): work.append((q, r, spill)); continue
            src = ','.join(ops[:-1])
            if op == 'mov.l' and '!' in args:
                m = LIT.match(args)
                res.add(('sym', m.group(3).split('+')[0]) if m and m.group(3) else ('?',)); continue
            if op == 'mov' and re.fullmatch(r'r\d+', src): work.append((q, src, None)); continue
            ms = re.fullmatch(r'@\((\d+),r15\)', src)
            if op == 'mov.l' and (ms or src == '@r15'): work.append((q, None, int(ms.group(1)) if ms else 0)); continue
            res.add(('ld',) if op.startswith('mov') and src.startswith('@') else ('?',))
    if work or not res: res.add(('?',))
    return res


def callee_of(L, P, c, depth):
    """symbol called by the call at index c (bsr target or the jsr register's literal), else None"""
    a, op, args = L[c]
    if op == 'bsr':
        m = re.search(r'<([^>+]+)>', args); return m.group(1) if m else None
    if op != 'jsr' or depth > 1: return None
    d = defs(L, P, c, args.strip('@ '), depth + 1)
    return next(iter(d))[1] if len(d) == 1 and next(iter(d))[0] == 'sym' else None


def stack_args(L, i):
    """{k: (index, reg)}: MW argument GPRs t0-t3 (k = 4..7) = SH-4 outgoing stack words @(0..12, r15) stored for call i
    (its delay slot first, then back to the previous call)"""
    out = {}
    for j in [i + 1] + list(range(i - 1, max(-1, i - 48), -1)):
        if j >= len(L): continue
        a, op, args = L[j]
        if j != i + 1 and op in ('jsr', 'bsr', 'jmp', 'bsrf', 'rts'): break
        if op != 'mov.l': continue
        m = re.fullmatch(r'(r\d+),@\((\d+),r15\)', args.split('!')[0].strip()) or re.fullmatch(r'(r\d+),@r15', args.split('!')[0].strip())
        if not m: continue
        d = int(m.group(2)) if m.lastindex == 2 else 0
        if d in (0, 4, 8, 12) and 4 + d // 4 not in out: out[4 + d // 4] = (j, m.group(1))
    return out


RESOLVERS = ('mips_resolve', 'mips_ic', 'dc_ic_miss', 'dc_rmemo', 'dc_ic_fill')   # natives that turn a MIPS address into game code


def scan(elf):
    import abi_link as L
    names = L.load_names()
    VT, FN = targets()
    nm = subprocess.run(['sh-elf-nm', elf], capture_output=True, text=True).stdout
    gt = {p[2]: int(p[0], 16) for p in (l.split() for l in nm.splitlines()) if len(p) == 3 and 'dc_gametext_' in p[2]}
    GT = (gt.get('_dc_gametext_begin', 0), gt.get('_dc_gametext_end', 0))
    def game_code(a, fn): return (GT[0] <= a < GT[1] or 0x40000000 <= a < 0x60000000) and not fn.startswith(('_vu0c_', '_vu1c_'))   # decomp + translated units (hot / .cold); vu*c_ = generated VU microcode (native)
    dis = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', elf], capture_output=True, text=True).stdout
    rows = []; st = collections.Counter()
    cur = None; buf = []
    def cand_quad(cands, k):
        q = set(); hit = []
        for c in sorted(cands):
            qc = quad(c, k)
            if qc: q |= qc; hit.append(c)
        return q, hit
    def flush(fn, Lst):
        reg = {}; P = cfg_preds(Lst)
        for i, (a, op, args) in enumerate(Lst):
            if a in P.data: continue   # literal-pool word decoded as an instruction
            m = LIT.match(args) if op == 'mov.l' and '!' in args else None
            if m and m.group(3): reg[m.group(1)] = (m.group(3).split('+')[0], i)
            elif args and op not in ('jsr', 'bsr', 'jmp') and not op.startswith(('cmp', 'tst', 'b')) and '@r15+' not in args:
                reg.pop(args.split('!')[0].split(',')[-1].strip(), None)   # any other write (not an epilogue pop: return paths)
            if op not in ('jsr', 'bsr'): continue
            kind = 'direct'; cands = None
            if op == 'jsr':
                r = args.strip('@ ')
                t = reg.get(r)
                D = None
                if not (t and t[1] < i):
                    D = defs(Lst, P, i, r)
                    t = (next(iter(D))[1], i - 1) if len(D) == 1 and next(iter(D))[0] == 'sym' else None
                if t:
                    sym = t[0]
                elif game_code(a, fn) and any(d[0] == 'ret' and d[1] and any(x in d[1] for x in RESOLVERS) for d in D):
                    st['indirect-xlate'] += 1; continue   # mips2c jalr: pointer from mips_resolve / inline cache (see doc)
                else:
                    d = vslot(Lst, i, r)
                    if d is not None:
                        kind = f'vslot+0x{d:X}'; sym = '(virtual)'
                        cands = {L.word(v + d) for v, e in VT if v + d + 4 <= e} & set(_la().FEND)
                    elif game_code(a, fn) or any(d[0] == 'ret' and d[1] and any(x in d[1] for x in RESOLVERS) for d in D):
                        kind = 'fnptr'; sym = '(pointer)'; cands = FN   # game code, or a native dispatching a resolved MIPS address
                    else:
                        st['indirect-native'] += 1; continue          # native callback pointer: not game code
                    st['indirect-' + kind.split('+')[0]] += 1
            else:
                m = re.search(r'<([^>+]+)>', args)
                if not m: continue
                sym = m.group(1)
            if cands is None:
                ca = callee_addr(sym, names)
                if ca is None or not (TEXT_LO <= ca < TEXT_HI): st['non-game'] += 1; continue
                cands = {ca}
                st['calls'] += 1
            sa = stack_args(Lst, i)
            for k in range(8):
                if k < 4:
                    o = origin(Lst, i + 2, f'r{4 + k}', skip=i) if i + 1 < len(Lst) else ('?',)
                elif k in sa:
                    j, rr = sa[k]
                    o = origin(Lst, j, rr, skip=i if j == i + 1 else None)
                else: continue
                if o[0] != 'sp': continue
                st[f'sp-arg-{kind.split("+")[0]}'] += 1
                q, hit = cand_quad(cands, k)
                if not q: continue
                callee = sym if kind == 'direct' else f'{sym} {kind} -> ' + ','.join(f'{h:08X}' for h in hit[:6]) + ('...' if len(hit) > 6 else '')
                rows.append((a, fn, callee, min(hit), k, o[1], ' '.join(f'{rw}+{off}' for off, rw in sorted(q))))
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
    out = [f'{a:08x}\t{fn}\t{sym}\t{ca:08X}\t{"a" if k < 4 else "t"}{k % 4}\tsp+{off}\t{q}' for a, fn, sym, ca, k, off, q in rows]
    print('\n'.join(out))
    if '--tsv' in sys.argv:
        with open(sys.argv[sys.argv.index('--tsv') + 1], 'w') as fh:
            fh.write('site\tcaller\tcallee\tps2\targ\torigin\toriginal_16B\n' + ''.join(l + '\n' for l in out))
    print(f'qalign: {st["calls"]} direct game calls; indirect: {st["indirect-vslot"]} vtable-slot (candidates: that word of every MW '
          f'vtable), {st["indirect-fnptr"]} other (candidates: every address-taken function), {st["indirect-xlate"]} translated jalr (mips2c frame rule), {st["indirect-native"]} native callback pointers (not game code); sp-direct arguments a0-t3: '
          f'{st["sp-arg-direct"]} direct, {st["sp-arg-vslot"]} vtable, {st["sp-arg-fnptr"]} pointer; '
          f'{len(rows)} reach an original 16-byte access', file=sys.stderr)
    sys.exit(1 if rows else 0)


if __name__ == '__main__':
    main()
