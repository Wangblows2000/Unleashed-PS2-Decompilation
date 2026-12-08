#!/usr/bin/env python3
"""Class 1b (callee side): linked decomp / family functions whose C signature has fewer argument registers than the
ORIGINAL MIPS body reads (a0-a3/t0-t3, f12-f19 live at entry: build-abi/argmask_exact.txt = exact liveness incl.
delay slots, likely branches, tail jumps and calls into callees that read them). Matched MW code never reads an
undeclared register explicitly, so every such read is a pass-through into a call / tail jump; compiled by GCC the
register is whatever the register allocator left there (e.g. w3_call1_return_arg 0xE9C00: `void *f(void *a)`
forwarding a1 to 0xE9C30).
Per lost function: how the current link handles it (force_bin.txt / passthru_scan -> translated from the binary,
or OPEN), the forwarding path in the GCC TU (abidump call records: short direct call, indirect call, none) and the
GCC object's treatment of each lost register (written before the first call = clobbered; SH stack slot = always
garbage; untouched to the first call = preserved by accident). Fix class: force_bin (always valid: bin2asm + mips2c
keep the MIPS register semantics) and whether a signature correction (add the parameters, forward them) is
mechanical (register args only, one short forwarding call).
Output: build-abi/sig_short.tsv, build-abi/sig_short_forcebin.txt (OPEN addresses, force_bin.txt format).
usage: . ./env.sh; ~/src/venv/bin/python tools/audit/sig_short.py"""
import os, re, sys, subprocess, collections
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import abi_link as L

FREG = lambda i: f'fr{4 + (i ^ 1)}'   # SH-4 little-endian GCC: 1st float arg fr5, 2nd fr4, 3rd fr7 ...


def sig_regs(cls):
    """decomp parameter class string -> (MIPS int regs, MIPS float regs) the MW signature occupies"""
    return L.mips_regs(cls)


def lost(cls, mask):
    """(class string, argmask (ni, nf, stack, wide)) -> list of lost MIPS registers ('a1', 'f13', 'stack')"""
    si, sf = sig_regs(cls); ni, nf, stk, wide = mask
    out = L.ARGI[si:ni] + [f'f{12 + k}' for k in range(sf, nf)]
    # argmask's stack flag is conservative (set for every function without a `jr ra` in its extent); incoming stack
    # arguments only exist past 8 integer registers, so it counts only for signatures that fill all eight
    if stk and si == 8: out.append('stack')
    return out


def is_dtor(sym):
    return bool(re.search(r'D[012]Ev$', sym)) or sym.startswith('__dt__')


def sh_location(reg, mask):
    """MIPS arg register -> SH-4 GCC location under the callee's full (needed) signature"""
    ni, nf, stk, wide = mask
    if reg.startswith('f'): k = int(reg[1:]) - 12; return FREG(k) if k < 8 else 'stack'
    if reg == 'stack': return 'stack'
    slots = L.gcc_slots(L.ARGI[:max(ni, L.ARGI.index(reg) + 1)], wide)
    i = next(j for j, s in enumerate(slots) if s[1] == reg)
    return f'r{4 + i}' if i < 4 else 'stack'


WRITE_SKIP = re.compile(r'^(cmp/|tst|jsr|jmp|bsr|bra|bt|bf|rts|nop|ldc|lds|fcmp|ftst|pref|ocb|clrt|sett|clrmac)')
def gcc_treatment(obj, sym, locs):
    """GCC object: for each SH location, 'clobbered' (written before the first call / tail branch in address order),
    'preserved' (untouched up to it), 'stack', or 'nofunc'"""
    d = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', obj], capture_output=True, text=True).stdout
    m = re.search(r'^[0-9a-f]+ <' + re.escape('_' + sym) + r'>:\n(.*?)(?:\n\n|\Z)', d, re.S | re.M)
    if not m:   # alias (C1/C2, D1/D2 share code): find the label at the symbol's address
        nm = subprocess.run(['sh-elf-nm', obj], capture_output=True, text=True).stdout.split('\n')
        v = next((l.split()[0] for l in nm if l.endswith(' _' + sym) and len(l.split()) == 3), None)
        if v: m = re.search(r'^' + v + r' <[^>]+>:\n(.*?)(?:\n\n|\Z)', d, re.S | re.M)
    if not m: return {l: 'nofunc' for l in locs}
    out = {}
    body = [x.split('\t', 1)[1].strip() for x in m.group(1).splitlines() if '\t' in x]
    for loc in locs:
        if loc == 'stack': out[loc] = 'stack'; continue
        names = {loc} | ({f'dr{int(loc[2:]) & ~1}'} if loc.startswith('fr') else set())
        v = 'preserved'
        for ins in body:
            mn = ins.split()[0]
            ops = ins[len(mn):].split('!')[0].strip()
            last = ops.split(',')[-1].strip() if ops else ''
            if not WRITE_SKIP.match(mn) and last in names: v = 'clobbered'; break
            if mn in ('jsr', 'bsr', 'bsrf', 'jmp', 'braf') or mn == 'rts': break
        out[loc] = v
    return out


def explain(f, reg):
    """ORIGINAL function f: where its incoming `reg` is consumed on paths from entry (first use before any write):
    set of 'call:G' / 'tail:G' (live into jal/j G = pass-through), 'indirect' (jalr / jr), 'merge:<mn>' (ldl/ldr/lwl/lwr
    merge loads, movn/movz), 'explicit:<mn>' (read by f itself)"""
    import sitecls as S, argmask as A
    lo, hi, preds, calls = S.cfg(f)
    succ = collections.defaultdict(list)
    for b, ps in preds.items():
        for a, ret in ps:
            if not ret: succ[a].append(b)
    callds = {pc + 4: (mn, t) for pc, mn, t in calls}
    for pc in range(lo, hi, 4):
        mn = S.dec(pc)[0]
        if mn in ('jalr', 'jr'): callds.setdefault(pc + 4, (mn, None))
    bit = A.BIT.get(reg, 0); out = set(); st = [lo]; seen = set()
    while st:
        pc = st.pop()
        if pc in seen or not (lo <= pc < hi): continue
        seen.add(pc)
        mn, ops, t, d = S.dec(pc)
        u = A.use_def(mn, ops)[0] if mn != '?' else 0
        if u & bit:
            out.add(('merge:' if mn in A.MERGE else 'indirect:' if mn in ('jr', 'jalr') else 'explicit:') + mn); continue
        if d & bit: continue
        if pc in callds:
            cm, ct = callds[pc]
            if cm == 'jr' and S.dec(pc - 4)[1][:1] == ['ra']: continue        # return: not consumed
            out.add('indirect' if ct is None else ('tail:' if cm == 'j' else 'call:') + f'{ct:08X}'); continue
        st.extend(succ.get(pc, ()))
    return out


LIBC = {'strcpy': 2, 'strncpy': 3, 'strcat': 2, 'strncat': 3, 'strlen': 1, 'strcmp': 2, 'strncmp': 3, 'strchr': 2,
        'memcpy': 3, 'memmove': 3, 'memset': 3, 'memcmp': 3, 'memchr': 3}
LIBM_F = {'asinf': 1, 'atan2f': 2, 'log10f': 1, 'powf': 2, 'sqrtf': 1, 'sinf': 1, 'cosf': 1}
_PROTO = None
def native_arity(name):
    """MIPS argument registers (int, float) a native replacement reads: libc / libm table, else its C prototype in
    the port sources (u64 = one MW register; float = one float register). None when unknown."""
    global _PROTO
    if name in LIBC: return LIBC[name], 0
    if name in LIBM_F: return 0, LIBM_F[name]
    if _PROTO is None:
        _PROTO = {}
        for root, _, fs in os.walk(os.path.join(L.PORT, 'src')):
            for fn in fs:
                if not fn.endswith(('.c', '.h')): continue
                t = open(os.path.join(root, fn), errors='replace').read()
                for m in re.finditer(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\(([^;{)]*)\)\s*\{', t, re.M):
                    _PROTO.setdefault(m.group(1), m.group(2))
    ps = _PROTO.get(name)
    if ps is None: return None
    ps = [x.strip() for x in ps.split(',') if x.strip() and x.strip() != 'void']
    nf = sum(1 for x in ps if re.match(r'(const\s+)?(float|f32)\b', x) and '*' not in x)
    return len(ps) - nf, nf


def routed(force_bin=None):
    """(force_bin.txt {addr: reason}, passthru_scan flagged set): what the current gamelink translates from the binary"""
    fb = {}
    for l in open(force_bin or os.path.join(L.PORT, 'src', 'game', 'force_bin.txt')):
        p = l.split()
        if p and re.fullmatch(r'[0-9A-Fa-f]{8}', p[0]): fb[int(p[0], 16)] = ' '.join(p[1:])[:60]
    sys.path.insert(0, os.path.join(L.PORT, 'tools'))
    try:
        import passthru_scan as P   # cache redirected out of build/ (as passthru_exact.py)
        P.OUT = L.ABI; P.CACHE = os.path.join(L.ABI, 'passthru.cache'); pts = P.flagged()
    except Exception as e:
        print('passthru_scan unavailable:', e); pts = set()
    return fb, pts


def build_form(lk, fb, pts):
    # linked form of every original address: translated (reads its argmask) / decomp (reads its signature)
    form = {}
    for o in lk.objs:
        k = lk.kind(o)
        if k == 'translated':
            for x in lk.unit_addrs(o): form.setdefault(x, ('translated', None))
        elif k == 'decomp':
            defd = {n[1:] for t, n in (lk.nmc.get(o) or (0, []))[1] if t in 'TW'}
            for sy, dd in lk.dump(o)['D'].items():
                x = L.addr_of(sy, lk.names)
                if x is not None and sy in defd and not sy.startswith('_ZZ'): form.setdefault(x, ('decomp', dd[2]))
    for x in set(fb) | pts: form[x] = ('translated', None)   # the current gamelink routes these to bin2asm
    return form


def assess(lk, a, mask, ls, form, lostset):
    """lost registers of original function a -> (ls, consumers, verdict): who consumes each incoming register in the
    ORIGINAL body (explain) and whether the LINKED consumer reads it (form: address -> (translated|decomp, params))"""
    cons, harm = [], set()
    for r in ls:
        if r == 'stack': cons.append('stack:?'); harm.add('possible'); continue
        ex = explain(a, r)
        for c in sorted(ex):
            kind, _, tgt = c.partition(':')
            if kind in ('call', 'tail'):
                g = int(tgt, 16); fk, gp = form.get(g, ('native', None))
                if fk == 'translated':
                    gm = lk.mask_def.get(g, (8, 8, 0, set()))
                    rd = (r.startswith('f') and int(r[1:]) - 12 < gm[1]) or (not r.startswith('f') and L.ARGI.index(r) < gm[0])
                    h = 'harmful' if rd else 'benign'
                elif fk == 'decomp':
                    si, sf = sig_regs(gp)
                    rd = (r.startswith('f') and int(r[1:]) - 12 < sf) or (not r.startswith('f') and L.ARGI.index(r) < si)
                    h = 'harmful' if rd else 'chain' if (g, r) in lostset else 'benign'
                else:
                    nat = lk.alias.get(f'func_{g:08X}')
                    ar = native_arity(nat) if nat else None
                    if ar is None: h = 'possible'
                    else:
                        fk = 'native:' + nat
                        rd = (r.startswith('f') and int(r[1:]) - 12 < ar[1]) or (not r.startswith('f') and L.ARGI.index(r) < ar[0])
                        h = 'harmful' if rd else 'benign'
                cons.append(f'{r}>{kind}:{tgt}({fk if fk.startswith("native:") else fk[0]}:{h})'); harm.add(h)
            elif kind == 'merge' and tgt in ('ldl', 'ldr', 'lwl', 'lwr'): cons.append(f'{r}>{tgt}'); harm.add('merge-load')
            elif kind == 'indirect': cons.append(f'{r}>indirect'); harm.add('possible')
            else: cons.append(f'{r}>{c}'); harm.add('harmful')
        if not ex: cons.append(f'{r}>none'); harm.add('benign')
    verdict = ('harmful' if harm & {'harmful', 'chain'} else 'possible' if 'possible' in harm else
               'false-positive' if harm == {'merge-load'} or harm == {'merge-load', 'benign'} else 'benign')
    return ls, cons, verdict


def main():
    lk = L.Link()
    fb, pts = routed()
    form = build_form(lk, fb, pts)
    cand = []; cnt = collections.Counter()
    for o in lk.objs:
        if lk.kind(o) != 'decomp': continue
        defd = {n[1:] for t, n in (lk.nmc.get(o) or (0, []))[1] if t in 'TW'}
        for s, (pub, ret, params, va) in lk.dump(o)['D'].items():
            if s.startswith('_ZZ') or s not in defd: continue   # local classes / inline copies not emitted here
            a = L.addr_of(s, lk.names)
            if a is None or a not in lk.mask_def: continue
            cnt['functions'] += 1
            if va or a in lk.variadic: cnt['variadic (skipped)'] += 1; continue
            mask = lk.mask_def[a]; ls = lost(params, mask)
            if not ls: continue
            if is_dtor(s) and ls == ['a1']:   # MW destructor flag: consumed by gamelink's MW dtor wrapper (stubs.c)
                cnt['dtor flag a1 (gamelink dtor wrapper)'] += 1; continue
            cand.append((a, s, o, params, mask, ls))
    lostset = {(c[0], r) for c in cand for r in c[5]}
    rows = []
    for a, s, o, params, mask, ls in cand:
        status = 'force_bin' if a in fb else 'passthru_scan' if a in pts else 'OPEN'
        ls, cons, verdict = assess(lk, a, mask, ls, form, lostset)
        locs = [sh_location(r, mask) for r in ls]
        gt = gcc_treatment(o, s, locs) if status == 'OPEN' else {}
        sev = '-' if status != 'OPEN' else ('garbage' if any(v in ('clobbered', 'stack') for v in gt.values()) else 'accidental')
        direct = [c for c in cons if '>call:' in c or '>tail:' in c]
        fix = '-' if status != 'OPEN' or verdict in ('benign', 'false-positive') else \
              'force_bin' + ('|sigfix' if 'stack' not in locs and len({c.split('>')[1].split('(')[0] for c in direct}) == 1 and len(direct) == len(cons) else '')
        rows.append((a, s, os.path.relpath(o, L.OBJROOT), params or '-', mask, ls, locs, status, ' '.join(cons),
                     verdict, ','.join(f'{k}={v}' for k, v in gt.items()) or '-', sev, fix))
        cnt[f'{status} {verdict}'] += 1
    rows.sort()
    with open(os.path.join(L.ABI, 'sig_short.tsv'), 'w') as f:
        f.write('addr\tsymbol\tobject\tsig\tneed(int,flt,stack,wide)\tlost\tsh_loc\tstatus\tconsumers(original)\tverdict\tgcc\tseverity\tfix\n')
        for r in rows:
            a, s, o, p, m, ls, locs, st, cons, v, gt, sev, fx = r
            f.write(f'{a:08X}\t{s}\t{o}\t{p}\t{m[0]},{m[1]},{m[2]},{",".join(sorted(m[3])) or "-"}\t{",".join(ls)}\t'
                    f'{",".join(locs)}\t{st}\t{cons}\t{v}\t{gt}\t{sev}\t{fx}\n')
    fixes = [r for r in rows if r[12].startswith('force_bin')]
    with open(os.path.join(L.ABI, 'sig_short_forcebin.txt'), 'w') as f:
        f.write('# ABI audit class 1b (tools/audit/sig_short.py): decomp signature drops argument registers the original\n'
                '# body passes on / reads; translate from the binary. Format: ADDRESS  reason\n')
        seen = set()
        for r in fixes:
            if r[0] in seen: continue
            seen.add(r[0])
            f.write(f'{r[0]:08X}  ABI 1b: sig ({r[3]}) drops {",".join(r[5])} [{r[9]}, GCC {r[11]}] {r[8]}\n')
    print(f'sig_short: {cnt["functions"]} linked decomp functions with an exact mask; '
          + ', '.join(f'{k} {v}' for k, v in sorted(cnt.items()) if k != 'functions'))
    print(f'  rows {len(rows)}; force_bin proposals -> build-abi/sig_short_forcebin.txt ({len({r[0] for r in fixes})})')


if __name__ == '__main__':
    main()
