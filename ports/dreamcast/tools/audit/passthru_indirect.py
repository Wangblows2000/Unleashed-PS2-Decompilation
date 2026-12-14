#!/usr/bin/env python3
"""Class 1i (pass-through through an INDIRECT call): decomp functions whose original jalr passes an argument register the
decomp's GCC indirect call does not, while a possible target reads it.

passthru_exact.py (class 1) checks direct calls only (abidump C records with a named callee). An indirect call drops
registers the same way: e.g. func_003ED1E0 (w15 autodc) calls `this->v2()` with `this` only, but the original jalr passes
its incoming a1 untouched to slot 2 (NNObject 0x000DBE10 Load(data) reads a1). GCC leaves r5 = the vptr it just loaded,
the NSIF check of func_0029E220 fails, NNObject+4 stays 0 and the next read is null+0x34 (MORAY 0x3A / DRAGOON 0x57 FAULT).
Caller side: abidump `C <caller> * ...` records (the TU-local mwabi slot dispatchers `Class::__mw_<f>` included); the
integer registers GCC passes = MW EABI registers of the class string, the largest over the owner's indirect calls (sites
and calls are not paired); owner = the public function(s) of the unit reaching the record.
Original side: every jalr in the owner's extent. A register past that count is 'set' when the original writes it for the
call (its last write on some path is not read again before the jalr: a write read first is a temporary, as in
fwd_scan.py) or 'incoming' when the entry value reaches the jalr untouched (true pass-through).
Callee side (exact original reads, build-abi/argmask_exact.txt), candidates per site, most precise first:
  class   MW vcall on the function's own object (vptr from entry a0 or its s-register copy): slot N of the vtables that
          hold the function (fwd_scan.py section 25);
  static  slot N of the vtables the decomp call's static receiver type can have: the dispatcher's class -> MW vtable
          (mw_vtables.csv) -> that class and every class whose RTTI base chain reaches it (typeinfo {name, bases});
          a decomp-local type with no MW name maps by its declaration in the unit source: the boost shared_count
          body (use_count_, weak_count_, dispose) -> sp_counted_base; Squirrel's release after the 0x08000000
          (SQOBJECT_REF_COUNTED) test -> SQRefCounted;
  union   slot N over every vtable (receiver type without an MW vtable, or the slot is beyond it); other jalr: every
          address-taken function.
A row counts when some candidate reads the register. Verdict (fwd_scan.py rule): DATA when the owner sets it, or a jal
caller of the owner sets it for the call (real data reaches the target only through the forwarded register); junk when
no jal caller sets it; indirect when the owner has no jal caller. DATA owners go to force_bin (translated from the
binary: mips2c passes every register at a jalr, so the original register flow is kept).
Output: build-abi/passthru_indirect.tsv (rows), build-abi/passthru_indirect.txt (DATA owner addresses).
usage: ~/src/venv/bin/python tools/audit/passthru_indirect.py"""
import os, sys, re, bisect, collections
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import abi_link as L
import sitecls as S
sys.path.insert(0, os.path.join(L.PORT, 'tools'))
import bin2asm as B
import argmask as A

TEXT_END, DATA_END = 0x006FF1E4, 0x00872C00
ARGI = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']


def mw_int_regs(cls):
    """MW EABI integer argument registers a class string occupies (l / W: one 64-bit GPR; f / d: none counted)"""
    return sum(1 for c in cls if c not in 'fd')


def main():
    lk = L.Link()
    fa = sorted(int(l, 16) for l in open(os.path.join(L.ABI, 'funcaddrs.txt')) if l.strip()); fset = set(fa)
    w = L.word
    need = {}   # address -> integer argument registers the ORIGINAL code reads (build-abi/argmask_exact.txt)
    for l in open(os.path.join(L.ABI, 'argmask_exact.txt')):
        f = l.split()
        if len(f) >= 2 and f[0].startswith('func_'): need[int(f[0][5:], 16)] = int(f[1])
    linked = {}
    for o in lk.objs:
        k = lk.kind(o)
        if k == 'translated':
            for a in lk.unit_addrs(o):
                m = lk.mask.get(a)
                if m: linked.setdefault(a, m[0])
        elif k == 'decomp':
            d = lk.dump(o)['D']; ua = lk.unit_addrs(o)
            for s, (pub, ret, params, va) in d.items():
                if not pub: continue
                a = L.addr_of(s, lk.names)
                if a is None and len(ua) == 1 and len([x for x in d.values() if x[0]]) == 1: a = ua[0]
                if a is not None: linked.setdefault(a, 8 if va else mw_int_regs(params))
    starts = set()
    for l in open(os.path.join(L.PORT, 'src', 'game', 'mw_vtables.csv')):
        m = re.search(r',(0x[0-9A-Fa-f]+)', l)
        if m: starts.add(int(m.group(1), 16))
    for a in range(TEXT_END & ~3, DATA_END - 8, 4):
        if (w(a + 4) == 0 or (w(a + 4) >= 0xFFFF0000 and TEXT_END <= w(a) < DATA_END)) and w(a + 8) in fset: starts.add(a)
    slotf = collections.defaultdict(set); vt = {}; holders = collections.defaultdict(set)
    for v in starts:
        k = 0; vt[v] = []
        while v + 8 + 4 * k < DATA_END and w(v + 8 + 4 * k) in fset:
            slotf[k].add(w(v + 8 + 4 * k)); vt[v].append(w(v + 8 + 4 * k)); holders[w(v + 8 + 4 * k)].add(v); k += 1
    taken = {w(a) for a in range(TEXT_END & ~3, DATA_END, 4)} & fset

    def dec(a):
        t = B.ins(a).disassemble().replace('$', '')
        if '#' in t: t = t.split('#')[1].strip()
        p = t.split(None, 1); return p[0], [x.strip() for x in p[1].split(',')] if len(p) > 1 else []

    def slot_of(f, pc):
        """(vtable slot N, this-based) of a MW vcall `lw Y,0(T); lw R,8+4N(Y); jalr R` (T = entry a0 or its s-register
        copy: the receiver is the function's own object), or (None, False)"""
        reg = dec(pc)[1][-1] if dec(pc)[1] else ''
        for q in range(pc - 4, max(f, pc - 64) - 4, -4):
            m2, o2 = dec(q)
            if m2 in ('jal', 'jalr', 'jr', 'j', 'b') or m2.startswith('b'): break
            if o2 and o2[0] == reg:
                mm = re.fullmatch(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)', o2[1]) if m2 == 'lw' and len(o2) > 1 else None
                if mm:
                    off = int(mm.group(1), 0)
                    if off >= 8 and not (off - 8) % 4:
                        y = mm.group(2); on_this = False
                        for q2 in range(q - 4, max(f, q - 64) - 4, -4):
                            m3, o3 = dec(q2)
                            if m3 in ('jal', 'jalr', 'jr', 'j', 'b') or m3.startswith('b'): break
                            if o3 and o3[0] == y:
                                m4 = re.fullmatch(r'(?:0x0|0)\((\w+)\)', o3[1]) if m3 == 'lw' and len(o3) > 1 else None
                                on_this = bool(m4) and (m4.group(1) == 'a0' or this_copy(f, m4.group(1)))
                                break
                        return (off - 8) // 4, on_this
                break
        return None, False

    def this_copy(f, r):
        """r is an s-register the function sets from its entry a0 (daddu/move r, a0) and never writes again"""
        if not r.startswith('s'): return False
        lo, hi = S.extent(f); sets = 0; copy = False
        for x in range(lo, hi, 4):
            m, o = dec(x)
            if o and o[0] == r and m not in ('sw', 'sd', 'sq', 'sb', 'sh', 'swc1', 'sdc1'):
                sets += 1; copy = copy or (m in ('daddu', 'addu', 'move', 'or') and o[1:] in (['a0', 'zero'], ['a0']))
        return copy and sets == 1

    def reads(pc, r):
        mn, ops = S.dec(pc)[:2]
        try: return bool(A.use_def(mn, ops)[0] & A.BIT[r])
        except Exception: return True
    def at_site(f, site, preds, lo, r):
        """set: the original writes r for the call (the last write on some path is not read again before the call; a
        write that is read first is a temporary, as fwd_scan.py); incoming: the entry value reaches the call"""
        if S.writes(site + 4, r): return 'set'
        res = set(); st = [(site, False)]; seen = set()
        while st:
            x, rd = st.pop()
            for p, ret in preds.get(x, ()):
                if ret: res.add('clobbered'); continue
                if (p, rd) in seen: continue
                seen.add((p, rd))
                if S.writes(p, r): res.add('temp' if rd or reads(p, r) else 'set'); continue
                st.append((p, rd or reads(p, r)))
            if x == lo: res.add('incoming')
        for k in ('set', 'incoming'):
            if k in res: return k
        return 'clobbered'

    def owners(obj, caller):
        d = lk.dump(obj)['D']
        a = L.addr_of(caller, lk.names)
        if a is not None and caller in d and d[caller][0]: return [a]
        g = collections.defaultdict(set)
        for c in lk.dump(obj)['C']:
            if c[6]: g[c[0]].add(c[1])
        res = []
        for f, (pub, *_r) in d.items():
            if not pub: continue
            st = [f]; seen = {f}
            while st:
                x = st.pop()
                if x == caller: break
                for y in g.get(x, ()):
                    if y not in seen: seen.add(y); st.append(y)
            if caller in seen:
                fa_ = L.addr_of(f, lk.names)
                if fa_ is not None: res.append(fa_)
        return sorted(set(res)) or lk.unit_addrs(obj)

    # Static receiver types: mwabi turns every decomp virtual call into a slot dispatcher `Class::__mw_<f>` (abidump C
    # record `<dispatcher> * ...`): its class -> MW vtable (mw_vtables.csv __vt__ symbol) -> that class and every class
    # whose RTTI base chain reaches it (MW typeinfo {name, bases: (rtti, offset)... 0}) = the vtables the receiver can have.
    vtsym = {}
    for l in open(os.path.join(L.PORT, 'src', 'game', 'mw_vtables.csv')):
        m = re.match(r'__vt__(\S+?),(0x[0-9A-Fa-f]+)', l)
        if m: vtsym[m.group(1)] = int(m.group(2), 16)
    def inw(a): return TEXT_END <= a < DATA_END and not a & 3
    def bases(rt):
        out = []
        if inw(rt) and inw(rt + 4) and inw(w(rt + 4)):
            b = w(rt + 4)
            for k in range(16):
                x = w(b + 8 * k) if inw(b + 8 * k) else 0
                if not x: break
                out.append(x)
        return out
    anc = {}
    def ancestors(rt):
        if rt not in anc:
            anc[rt] = set(); st = list(bases(rt))
            while st:
                x = st.pop()
                if x not in anc[rt]: anc[rt].add(x); st += bases(x)
        return anc[rt]
    byrtti = collections.defaultdict(set)   # rtti -> vtables of that class and of every class deriving from it
    for v in vt:
        if inw(v) and inw(w(v)):
            rt = w(v); byrtti[rt].add(v)
            for b in ancestors(rt): byrtti[b].add(v)
    srcmemo = {}
    def shape_alias(obj, cls):
        """MW class a decomp-local receiver type stands for, from its declaration in the unit's source: the boost
        shared_count body (use_count_, weak_count_, dispose / destroy) is boost::detail::sp_counted_base (0x84A720)"""
        src = lk.units.get(obj, (None,))[0]
        if not src: return None
        if src not in srcmemo:
            try: srcmemo[src] = open(src, errors='replace').read()
            except OSError: srcmemo[src] = ''
        t = srcmemo[src]; m = re.search(rf'\b(?:struct|class)\s+{re.escape(cls)}\s*[{{:]', t)
        if not m: return None
        body = t[m.start():t.find('};', m.start())]
        if 'use_count_' in body and 'weak_count_' in body and 'dispose' in body: return '28boost_detail_sp_counted_base'
        # Squirrel: an object whose type has SQOBJECT_REF_COUNTED (0x08000000) holds an SQRefCounted*; the decomp
        # releases it through the class's slot 1 right after that flag test
        # (the class itself is named in that release, or declares the SQRefCounted shape: ref count + slot-1 Release)
        sq = re.compile(r'virtual[^;{]*\b(v1|release|Release)\s*\(\s*\)')
        shape = len(re.findall(r'\bvirtual\b', body)) >= 2 and sq.search(body) and re.search(r'\b(rc|_uiRef|ref)\s*;', body)
        for m in re.finditer(r'0x0?8000000\b', t):
            w = t[m.end():m.end() + 240]
            if re.search(r'->\s*(v1|release|Release)\s*\(', w) and (shape or re.search(rf'\b{re.escape(cls)}\s*\*', w)):
                return '12SQRefCounted'
        return None
    def gcc_class(sym, obj=None):
        """MW vtable of the class of a mwabi dispatcher symbol (_ZN...<Class>...__mw_<f>E...), None if not a dispatcher,
        -1 if the class has no MW vtable (decomp-local / synthetic receiver type)"""
        if not sym.startswith('_ZN'): return None
        i = 3; comps = []
        while i < len(sym) and sym[i].isdigit():
            j = i
            while sym[j].isdigit(): j += 1
            n = int(sym[i:j]); comps.append(sym[j:j + n]); i = j + n
        if len(comps) < 2 or not comps[-1].startswith('__mw_'): return None
        c = comps[:-1]
        mw = f'{len(c[0])}{c[0]}' if len(c) == 1 else f'Q{len(c)}_' + ''.join(f'{len(x)}{x}' for x in c)
        if mw in vtsym: return vtsym[mw]
        al = shape_alias(obj, c[-1]) if obj is not None and len(c) == 1 else None
        return vtsym.get(al, -1) if al else -1
    gcc = collections.defaultdict(list)   # owner address -> integer registers GCC passes at each indirect call it reaches
    rcls = collections.defaultdict(set)   # owner address -> receiver vtables of its decomp virtual calls (-1: unknown type)
    for o in lk.objs:
        if lk.kind(o) != 'decomp': continue
        for caller, callee, ret, args, nproto, va, defd in lk.dump(o)['C']:
            if callee != '*': continue
            gc = gcc_class(caller, o)
            for a in owners(o, caller):
                gcc[a].append(8 if va else mw_int_regs(args))
                if gc is not None: rcls[a].add(gc)
    rows = []
    for f in sorted(gcc):
        if f >= TEXT_END: continue
        g = max(gcc[f])   # sites and GCC indirect calls are not paired: only registers past every GCC indirect call count
        lo, hi, preds, calls = S.cfg(f)
        for pc, mn, t in calls:
            if mn != 'jalr': continue
            sl, on_this = slot_of(f, pc)
            if sl is not None and on_this and holders.get(f):   # member call on its own object: the classes holding f
                cands = {vt[v][sl] for v in holders[f] if sl < len(vt[v])}; kind = 'class'
            elif sl is not None and rcls.get(f) and -1 not in rcls[f] and any(
                    sl < len(vt[v]) for c in rcls[f] for v in byrtti.get(w(c), {c})):   # the decomp calls' static types
                cands = {vt[v][sl] for c in rcls[f] for v in byrtti.get(w(c), {c}) if sl < len(vt[v])}; kind = 'static'
            else:
                cands = slotf.get(sl, set()) if sl is not None else taken
                kind = ('union:callback' if sl is None else 'union:untyped' if not rcls.get(f) else
                        'union:unknown-class' if -1 in rcls[f] else 'union:slot-mismatch')
            nmax = max((need.get(c, 0) for c in cands), default=0)
            for i in range(max(g, 1), min(nmax, 8)):
                r = ARGI[i]; c = at_site(f, pc, preds, lo, r)
                if c in ('set', 'incoming'):
                    readers = sum(1 for x in cands if need.get(x, 0) > i)
                    rows.append((f, pc, r, c, g, ('slot %d ' % sl if sl is not None else 'callback ') + kind, len(cands), readers))
    # Caller side (fwd_scan.py rule): a pass-through register carries data only where some jal caller of the owner sets it
    # for the call (written in the straight-line block before the jal, delay slot included, not read again before it).
    # DATA rows route the owner to force_bin; owners without a jal caller (pointer / vtable only) are 'indirect' (listed).
    targets = {r[0] for r in rows}; setby = collections.defaultdict(set); ncall = collections.Counter()
    for pc in range(B.BASE, TEXT_END, 4):
        x = w(pc)
        if x >> 26 != 3 or ((x & 0x3FFFFFF) << 2) not in targets: continue
        t = (x & 0x3FFFFFF) << 2; ncall[t] += 1; blk = []
        for q in range(pc - 4, max(B.BASE, pc - 100), -4):
            mn, ops, tq = A.decode(q)
            if tq is not None or mn in ('jr', 'jalr', 'jal', 'j') or q in fset: break
            pm = A.decode(q - 4)
            if pm[2] is not None or pm[0] in ('jr', 'jalr', 'jal', 'j'):
                if pm[0] in A.COND and not pm[0].endswith('l'): blk.append((mn, ops))
                break
            blk.append((mn, ops))
        m = 0
        for mn, ops in blk[::-1] + [A.decode(pc + 4)[:2]]:
            u, d = A.use_def(mn, ops); m = (m & ~u) | d
        setby[t] |= {r for r in ARGI if m & A.BIT[r]}
    rows = [r + (('DATA' if r[2] in setby[r[0]] else 'junk') if ncall[r[0]] or r[3] == 'set' else 'indirect',) for r in rows]
    rows = [r[:-1] + ('DATA',) if r[3] == 'set' else r for r in rows]   # the owner itself writes it: real data
    own = sorted({r[0] for r in rows if r[-1] == 'DATA'})
    with open(os.path.join(L.ABI, 'passthru_indirect.tsv'), 'w') as f:
        f.write('owner\tjalr_pc\treg\toriginal\tgcc_int_regs\ttargets\tcandidates\treaders\tverdict\n')
        for r in rows: f.write('%08X\t%08X\t%s\t%s\t%d\t%s\t%d\t%d\t%s\n' % r)
    with open(os.path.join(L.ABI, 'passthru_indirect.txt'), 'w') as f:
        for a in own: f.write('%08X\n' % a)
    v = collections.Counter(r[-1] for r in rows)
    print(f'passthru_indirect: {len(gcc)} decomp functions reach an indirect call; {len(rows)} short register rows at '
          f'{len({r[1] for r in rows})} jalr sites (DATA {v["DATA"]}, junk {v["junk"]}, indirect {v["indirect"]}); '
          f'DATA owners {len(own)}')


if __name__ == '__main__': main()
