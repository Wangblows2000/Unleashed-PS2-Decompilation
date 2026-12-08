#!/usr/bin/env python3
"""Class 1 (pass-through / arity): every call made by GCC-compiled decomp code, checked against what the callee as
LINKED actually reads.

Caller side (exact): abidump records of the real compile (tools/audit/abi_sweep.py): argument classes GCC passes at
each call site, after the decomp TU's own prototype (C++ members, named functions, func_X alike).
Callee side: resolve the called symbol through syms.ld aliases to its defining object:
  translated (bin2asm / asm fallback): mips2c declares gcc_slots(a0..a[n-1], wide) + n floats from argmask.txt
      (superset liveness) -> it reads exactly those slots; build-abi/argmask_def.txt (direct paths only, no
      indirect-call unions) is the lower bound used for 'definite'.
  decomp: the callee's own GCC definition (abidump D record).
Rows where the caller supplies fewer integer slots / float registers than the callee reads (or a 64-bit / 8-byte
aggregate where the callee expects one slot, or vice versa) are listed. A fixed point then treats every caller that
would be routed to binary translation as translated (its own callers must then supply its argmask needs), exactly
like passthru_scan's trampoline propagation.

Owner = original address whose unit must be translated from the binary (gamelink force_bin) to restore the MIPS
register semantics. Output:
  build-abi/passthru_exact.tsv   one row per short call site
  build-abi/passthru_exact.txt   owner addresses (definite rows), new vs tools/passthru_scan.py
Each short row is checked against the ORIGINAL caller (tools/audit/sitecls.py): the missing registers must hold a
value the original passes (set by the caller, or the caller's own incoming register = true pass-through). When every
path to the original call crosses an earlier call the register is garbage on the PS2 too: the row stays listed with
orig_site 'clobbered' but is not definite and does not route its owner.
usage: ~/src/venv/bin/python tools/audit/passthru_exact.py"""
import os, sys, re, collections
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import abi_link as L
import sitecls as S   # original-binary call-site classifier (rabbitizer)


def slot_kinds(cls):
    """GCC SH-4 integer slot layout of a class string: one / lo / hi / pad (l and W are the same two-slot layout)"""
    out = []
    for c in cls:
        if c in 'RiaA?': out.append('one')
        elif c in 'lW':
            if len(out) == 3: out.append('pad')
            out += ['lo', 'hi']
    return out


def fp_kinds(cls):
    return [k for c in cls for k in (('s',) if c == 'f' else ('dlo', 'dhi') if c == 'd' else ())]


def caller_regs(args):
    """caller class string -> list of MIPS-register kinds in order: 'w' 64-bit/8-byte (one MW GPR), 'n' normal,
    'd' double (GCC: FP regs; MW: GPR)"""
    return ['w' if c in 'lW' else 'd' if c == 'd' else 'n' for c in args if c != 'f']


def main():
    lk = L.Link()
    import passthru_scan as P   # existing regex scanner, cache redirected out of build/
    P.OUT = L.ABI; P.CACHE = os.path.join(L.ABI, 'passthru.cache')
    old = P.flagged()
    dec = [o for o in lk.objs if lk.kind(o) == 'decomp']
    # address -> defining kind as linked (for the fixed point)
    routed = {}   # owner address -> fixed-point iteration that routed it
    # linked form by ADDRESS (fallback for symbols the link resolves through stubs.c wrappers / mwmangle)
    byaddr = {}
    for o in lk.objs:
        k = lk.kind(o)
        if k == 'translated':
            for a in lk.unit_addrs(o): byaddr.setdefault(a, ('translated', o, None))
        elif k == 'decomp':
            for s, dd in lk.dump(o)['D'].items():
                a = L.addr_of(s, lk.names) if dd[0] else None
                if a is not None: byaddr.setdefault(a, ('decomp', o, s))
    def dlookup(oc, s2):
        d = lk.dump(oc)['D']
        for alt in (s2, s2.replace('C1E', 'C2E', 1), s2.replace('C2E', 'C1E', 1), s2.replace('D1E', 'D2E', 1), s2.replace('D2E', 'D1E', 1)):
            if alt in d: return d[alt]
        return None
    def callee_info(sym):
        s2, oc = lk.resolve(sym); k = lk.kind(oc)
        a = L.addr_of(s2, lk.names)
        if a is None and oc is not None and k == 'translated':
            ua = lk.unit_addrs(oc); a = ua[0] if ua else None
        if k in ('undef', 'unknown') and a is not None and a in byaddr:
            k, oc, s3 = byaddr[a]
            if s3: s2 = s3
        if k == 'decomp' and a is not None and a in routed: k = 'translated*'
        return s2, oc, k, a
    def owners(obj, caller):
        d = lk.dump(obj)['D']
        a = L.addr_of(caller, lk.names)
        if a is not None and caller in d and d[caller][0]: return [a]
        # TU-local helper: the public functions of the unit that reach it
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
                fa = L.addr_of(f, lk.names)
                if fa is not None: res.append(fa)
        return sorted(set(res)) or lk.unit_addrs(obj)
    vcache = {}
    it = 0
    while True:
        it += 1; rows = []; stats = collections.Counter()
        for o in dec:
            for caller, callee, ret, args, nproto, va, defd in lk.dump(o)['C']:
                if callee == '*' or defd: continue
                s2, oc, k, a = callee_info(callee)
                stats['call ' + k] += 1
                if va or (a is not None and a in lk.variadic):
                    stats['variadic call (skipped)'] += 1; continue
                sc, fc = L.gcc_int_slots(args), L.n_float(args)
                if k == 'decomp':
                    dd = dlookup(oc, s2)
                    if not dd: stats['decomp callee without D'] += 1; continue
                    params = dd[2]; st, ft = L.gcc_int_slots(params), L.n_float(params)
                    sa, sp_ = slot_kinds(args), slot_kinds(params); fa_, fp_ = fp_kinds(args), fp_kinds(params)
                    shape = sa[:len(sp_)] != sp_[:len(sa)] or fa_[:len(fp_)] != fp_[:len(fa_)]
                    if dd[1] != ret and (dd[1] in 'ld' or ret in 'ld'): shape = True   # 64-bit / double return disagreement
                    short = sc < st or fc < ft
                    pi, pf = L.mips_regs(params); ai, af = L.mips_regs(args)
                    missing = L.ARGI[ai:pi] + [f'f{12 + k}' for k in range(af, pf)]
                    need = f'def({params})'
                elif k.startswith('translated'):
                    if a is None or a not in lk.mask: stats['translated callee without mask'] += 1; continue
                    ni, nf, stk, wide = lk.mask[a]
                    st, ft = len(L.gcc_slots(L.ARGI[:ni], wide)), nf
                    nd, nfd, _, _ = lk.mask_def.get(a, (ni, nf, 0, wide))
                    std = len(L.gcc_slots(L.ARGI[:nd], wide))
                    cr = caller_regs(args)
                    shape = any((cr[i] == 'w') != (L.ARGI[i] in wide) or cr[i] == 'd' for i in range(min(len(cr), nd, 8)))
                    shape = shape or ret in 'ld'   # translated callees return 32 bits (u32 / f32): upper half lost
                    short = sc < std or fc < nfd   # direct-path reads (argmask_exact); the superset mask is informational
                    ai, af = L.mips_regs(args)
                    missing = L.ARGI[ai:nd] + [f'f{12 + k}' for k in range(af, nfd)]
                    need = f'mask({ni},{nf},{",".join(sorted(wide)) or "-"};def {nd},{nfd})'
                else: continue
                if short or shape:
                    for ow in owners(o, caller) or [None]:
                        verdict = '-'
                        if short and missing and ow is not None and a is not None:
                            key = (ow, a, tuple(missing))
                            if key not in vcache:
                                cl = S.classify(ow, a, missing)
                                vs = set(cl.values())
                                vcache[key] = ('set' if 'set' in vs else 'incoming' if 'incoming' in vs else
                                               'nosite' if 'nosite' in vs else 'clobbered') + ':' + ','.join(f'{r}={v[0]}' for r, v in cl.items())
                            verdict = vcache[key]
                        definite = int(short and not verdict.startswith('clobbered'))
                        rows.append((ow, os.path.relpath(o, L.OBJROOT), caller, s2, a, k, args or '-', need, sc, st, fc, ft,
                                     definite, int(shape), routed.get(ow, it), verdict))
        if it == 1: stats1 = dict(stats)
        new = {r[0] for r in rows if r[0] is not None and (r[12] or r[13])} - set(routed)
        if not new or it > 30: break
        for a in new: routed[a] = it
    os.makedirs(L.ABI, exist_ok=True)
    with open(os.path.join(L.ABI, 'passthru_exact.tsv'), 'w') as f:
        f.write('owner\tobject\tcaller\tcallee\tcallee_addr\tcallee_kind\tpassed\tcallee_reads\tint_passed\tint_read\t'
                'flt_passed\tflt_read\tdefinite\tshape\titeration\torig_site\n')
        for r in sorted(rows, key=lambda r: (r[0] or 0, r[1], r[2], r[3])):
            f.write('\t'.join('' if x is None else (f'{x:08X}' if i in (0, 4) and isinstance(x, int) else str(x)) for i, x in enumerate(r)) + '\n')
    defo = {r[0] for r in rows if r[0] is not None and (r[12] or r[13])}
    poss = {r[0] for r in rows if r[0] is not None} - defo
    with open(os.path.join(L.ABI, 'passthru_exact.txt'), 'w') as f:
        f.write('# owner addresses to translate from the binary (definite short / shape-mismatched call sites)\n')
        for a in sorted(defo): f.write(f'{a:08X}{"" if a not in old else "  # already flagged by passthru_scan"}\n')
    kc = collections.Counter(r[5] for r in rows if r[12] or r[13])
    print(f'passthru_exact: {len(dec)} decomp objects; calls: ' + ', '.join(f'{k} {v}' for k, v in sorted(stats.items())))
    print(f'  short/shape sites {len(rows)} (definite {sum(1 for r in rows if r[12])}, shape {sum(1 for r in rows if r[13])}); '
          f'by callee kind {dict(kc)}; fixed-point iterations {it}')
    first = {a for a, i in routed.items() if i == 1}
    print(f'  owners: definite {len(defo)} (first order {len(first)}, via cascade {len(defo) - len(first)}; new vs passthru_scan '
          f'{len(defo - old)}), possible-only {len(poss)}; passthru_scan flags {len(old)}')
    print('  first iteration: ' + ', '.join(f'{k} {v}' for k, v in sorted(stats1.items())))


if __name__ == '__main__':
    main()
