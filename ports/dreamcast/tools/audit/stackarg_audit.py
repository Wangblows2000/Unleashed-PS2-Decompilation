#!/usr/bin/env python3
"""Incoming stack-argument audit (docs/ABI_AUDIT.md section 15): joins the binary scan of the linked ELF
(tools/audit/stackarg_scan.py: every function's loads / stores / address computations at entry sp + k, k >= 0) with
the GCC facts of every linked decomp unit (tools/audit/stackarg_sweep.py + stackarg.cc: emulated incoming stack bytes
per definition, = crtl->args.size; outgoing area per function; stack bytes passed per call site and the call kind).
  1 writers: non-translated functions (decomp, platform, KOS/lib) that STORE into their incoming slots.
  2 sites: every call site of a function that reads or writes its incoming slots, where the caller passes fewer stack
    bytes than the callee touches: a store at k >= the caller's outgoing area = frame corruption; a load at k >= the
    bytes passed = garbage. Callers: decomp (exact, plugin C rows), translated (mips2c: argmask slots of the callee,
    universal 8+8 when unmasked; jalr to every address-taken function in fnptr.c: 16 bytes), mwabi vtable dispatch (slot
    word of the class's MW vtable -> callee). For a decomp
    caller the original MIPS call site says whether the register the SH-4 slot stands for was really set (sitecls):
    set = a lost argument, incoming / clobbered = garbage in the original too.
usage: ~/src/venv/bin/python tools/audit/stackarg_audit.py [SNAPDIR]   (default build-abi/stackarg/b11: game_b11.elf,
       scan.tsv, units.lst, nmcache.pickle, argmask_eff.txt; sweep: build-abi/stackarg/sweep.tsv)
Output: SNAPDIR/writers.tsv, SNAPDIR/sites.tsv, SNAPDIR/emul.tsv (emulation != crtl->args.size rows), counts on stdout."""
import os, re, sys, pickle, subprocess, struct
from collections import defaultdict, Counter
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [HERE, os.path.join(PORT, 'tools')]
import abi_link as L
SA = os.path.join(PORT, 'build-abi', 'stackarg')
SNAP = sys.argv[1] if len(sys.argv) > 1 else os.path.join(SA, 'b11')
ELFN = next((f for f in sorted(os.listdir(SNAP)) if f.startswith('game_') and f.endswith('.elf')), 'game_b11.elf') if os.path.isdir(SNAP) else 'game_b11.elf'
OBJROOT = os.path.join(PORT, 'build', 'game', 'obj') + os.sep


def sh4_slots(cls):
    """class string (abidump / stackarg letters, hidden result pointer 'R' first) -> (stack bytes, per-argument stack
    offset or None): SH-4 GCC -m4-single, r4-r7 / fr4-fr11; a 64-bit pair or 5..8-byte aggregate that no longer fits
    goes to the stack whole and leaves r7 for later words; doubles take even FP pairs."""
    gi = fi = off = 0; out = []
    for c in cls:
        if c in 'RiaA?':
            if gi < 4: out.append(None); gi += 1
            else: out.append(off); off += 4
        elif c in 'lW':
            if gi + 2 <= 4: out.append(None); gi += 2
            else: out.append(off); off += 8
        elif c == 'f':
            if fi < 8: out.append(None); fi += 1
            else: out.append(off); off += 4
        elif c == 'd':
            f2 = fi + (fi & 1)
            if f2 + 2 <= 8: out.append(None); fi = f2 + 2
            else: out.append(off); off += 8
        else: out.append(None)
    return off, out


def gcc_stack(ni, nf, wide=()):
    """mips2c call of a masked callee: (int slots incl. pads, floats) -> SH-4 stack bytes"""
    sl = L.gcc_slots(L.ARGI[:ni], wide)
    return 4 * max(0, len(sl) - 4) + 4 * max(0, nf - 8)


def main():
    # ---- ELF symbols: address -> names, kind by origin
    nm = subprocess.run(['sh-elf-nm', '--defined-only', os.path.join(SNAP, ELFN)], capture_output=True, text=True).stdout
    by_name = {}; names_at = defaultdict(list)
    for l in nm.splitlines():
        p = l.split()
        if len(p) == 3 and p[1] in 'TtWw':
            n = p[2][1:] if p[2].startswith('_') else p[2]; a = int(p[0], 16)
            by_name.setdefault(n, a); names_at[a].append(n)
    units = [l.strip() for l in open(os.path.join(SNAP, 'units.lst')) if l.strip()]
    nmc = pickle.load(open(os.path.join(SNAP, 'nmcache.pickle'), 'rb'))
    defobj = defaultdict(list)
    for o in units:
        e = nmc.get(o)
        if not e: continue
        for t, n in e[1]:
            if t in 'TtWw': defobj[n[1:] if n.startswith('_') else n].append(o)
    plat = set()
    B = os.path.join(PORT, 'build')   # platform objects: everything linked from build/ except game units and their caches
    objs = subprocess.run(['find', B, '-name', '*.o', '-not', '-path', B + '/game/obj/*', '-not', '-path', B + '/game/ocache/*',
                           '-not', '-path', B + '/mwabi/*', '-not', '-path', B + '/mips2c/*', '-not', '-path', B + '/test*'],
                          capture_output=True, text=True).stdout.split()
    for o in objs:
        if o.startswith(OBJROOT) or not os.path.exists(o): continue
        for l in subprocess.run(['sh-elf-nm', '--defined-only', o], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] in 'TtWw': plat.add(p[2][1:] if p[2].startswith('_') else p[2])

    # ---- binary scan
    scan = {}
    for l in open(os.path.join(SNAP, 'scan.tsv')):
        p = l.rstrip('\n').split('\t')
        if len(p) < 7: continue
        acc = []
        for x in filter(None, p[5].split(',')):
            k, o, rest = x.split(':', 2); s, at = rest.split('@')
            acc.append((k, int(o), int(s), at))
        scan[p[0]] = dict(addr=int(p[1], 16), frame=int(p[2]), tr=p[3] == '1', lost=p[4] == '1', acc=acc,
                          callees=[int(c, 16) for c in filter(None, p[6].split(','))])
    UC = pickle.load(open(os.path.join(SNAP, 'unitclass.pickle'), 'rb')) if os.path.exists(os.path.join(SNAP, 'unitclass.pickle')) else {}
    import abi_sweep as W
    def asm_obj(o):   # translated unit: bin2asm / asm dirs, or an `asm` source anywhere (gamelink unit class, first flag)
        if '/obj/bin2asm/' in o or '/obj/asm/' in o: return True
        try: src = W.unit_of(o)[0]
        except Exception: return False
        e = UC.get(src)
        if e: return bool(e[1][0])
        try: return bool(W.is_asm_unit(src)[0])
        except Exception: return False
    KIND = {}
    FUNC = set()   # STT_FUNC symbols; other labels in code sections are hand-written asm or data (KOS cache masks)
    for l in subprocess.run(['sh-elf-readelf', '-sW', os.path.join(SNAP, ELFN)], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) >= 8 and p[3] == 'FUNC': FUNC.add(p[7][1:] if p[7].startswith('_') else p[7])
    def kind(n):   # defining object first (the dc_trace_i flag of the scan misses long prologues), then platform objects
        if n in KIND: return KIND[n]
        os_ = defobj.get(n, [])
        if os_: k = 'translated' if asm_obj(os_[0]) else 'decomp'
        elif n not in FUNC: k = 'label'
        elif n in plat: k = 'platform'
        elif scan.get(n, {}).get('tr'): k = 'translated'
        else: k = 'lib'
        KIND[n] = k; return k

    # ---- GCC facts per name (static duplicates merged: max). Units compiled by the sweep (b11, exact: stackarg.cc) win;
    #      every other linked decomp unit comes from the b5 abidump records (build-abi/dumps.pickle: class strings) through
    #      sh4_slots, which equals the plugin's target-hook emulation on every swept definition, and the caller's outgoing
    #      area = the largest site (== crtl->outgoing_args_size on every swept function).
    D = {}; R = {}; Cs = []; Wp = defaultdict(set); src = {}
    def addD(n, b, ps, how):
        if n not in D or b > D[n][0]: D[n] = (b, ps); src[n] = how
    swept = set()
    for sw in ('sweep.tsv', 'sweep_only.tsv', 'sweep_vt.tsv'):
        if not os.path.exists(os.path.join(SA, sw)): continue
        for l in open(os.path.join(SA, sw)):
            p = l.rstrip('\n').split('\t')
            if len(p) < 5 or not p[3] or not os.path.exists(p[3]) or p[0] in swept: continue
            swept.add(p[0])
            for r in open(p[3]):
                q = r.rstrip('\n').split('\t')
                if q[0] == 'D': addD(q[1], int(q[2]), q[3], 'b11')
                elif q[0] == 'R':
                    a, o = int(q[2]), int(q[3]); R[q[1]] = (max(a, R.get(q[1], (0, 0))[0]), max(o, R.get(q[1], (0, 0))[1]))
                elif q[0] == 'C': Cs.append((q[1], q[2], int(q[3]), q[4], p[0]))
                elif q[0] == 'W': Wp[q[1]].add(q[2])
    b5 = pickle.load(open(os.path.join(PORT, 'build-abi', 'dumps.pickle'), 'rb'))
    linked = set(units)
    for o, d in b5.items():
        if o in swept or o not in linked: continue
        for n, (pub, ret, ps, va) in d['D'].items():
            if n in D and src.get(n) == 'b11': continue
            ps = '' if ps == '-' else ps
            b, sl = sh4_slots(ps)
            addD(n, b, ','.join(c + ('R' if x is None else f'S@{x}') for c, x in zip(ps, sl)), 'b5')
        outs = defaultdict(int)
        for caller, callee, ret, args, npro, va, df in d['C']:
            S = sh4_slots(args if args != '-' else '')[0]   # abidump: hidden result 'R' already leads the string
            Cs.append((caller, callee, S, 'd' if callee != '*' else 'fp?', o)); outs[caller] = max(outs[caller], S)
        for c, v in outs.items():
            if c not in R: R[c] = (0, v)
    emul = [(n, D[n][0], R[n][0]) for n in D if n in R and src.get(n) == 'b11' and D[n][0] != R[n][0]]
    with open(os.path.join(SNAP, 'emul.tsv'), 'w') as f:
        for r in emul: f.write('\t'.join(map(str, r)) + '\n')

    # ---- 1 writers
    wr = []
    for n, s in scan.items():
        if kind(n) == 'translated': continue
        w = [a for a in s['acc'] if a[0] == 'W']
        if not w: continue
        wr.append((n, s['addr'], kind(n), w, D.get(n, (None, ''))))
    with open(os.path.join(SNAP, 'writers.tsv'), 'w') as f:
        f.write('name\taddr\tkind\tstores (off:size@insn)\tdef stack bytes\tdef params\tsource-level writes\n')
        for n, a, k, w, d in sorted(wr, key=lambda r: (r[2], r[1])):
            f.write(f'{n}\t{a:x}\t{k}\t' + ','.join(f'{o}:{z}@{at}' for _, o, z, at in w) + f'\t{"" if d[0] is None else d[0]}\t{d[1]}\t{",".join(sorted(Wp.get(n, ())))}\n')

    # ---- 2 sites
    touch = {}; RD = {}   # callee -> (max read end, max write end, min read off, min write off); read slot offsets
    for n, s in scan.items():
        rd = [(o, z) for k, o, z, _ in s['acc'] if k == 'R']; wt = [(o, z) for k, o, z, _ in s['acc'] if k == 'W']
        if rd: RD[n] = sorted({o + i for o, z in rd for i in range(0, z, 4)})
        if rd or wt: touch[n] = (max((o + z for o, z in rd), default=0), max((o + z for o, z in wt), default=0),
                                 min((o for o, _ in rd), default=None), min((o for o, _ in wt), default=None))
    names = L.load_names()
    masks = L.load_argmask(os.path.join(SNAP, 'argmask_eff.txt'))
    rows = []
    def verdict(callee, S, out):
        t = touch[callee]; v = []
        if t[1] and t[3] is not None and t[1] > out: v.append('corrupt')     # a store reaches past the caller's area
        if t[0] and t[2] is not None and t[0] > S: v.append('garbage')       # a load past the passed bytes
        return '+'.join(v)
    label = {s['addr']: n for n, s in scan.items()}   # objdump label of each function address
    def resolve(sym):   # call target as linked: --wrap'ed game functions -> __wrap_X; aliases -> the defining label
        if '__wrap_' + sym in by_name: sym = '__wrap_' + sym
        a = by_name.get(sym)
        return label.get(a, sym) if a is not None else sym
    # decomp callers (exact)
    for caller, callee, S, ck, obj in Cs:
        tgt = resolve(callee)
        if ck.startswith('vt:'):   # MW vtable slot -> original callee -> SH-4 symbol
            _, rec, off = ck.split(':'); va = None
            for l in VT():
                if l[0] == f'__vt__{len(rec)}{rec}': va = l[1]; break
            if va is None: continue
            try: fa = L.word(va + int(off))
            except Exception: continue
            tgt = SH4().get(fa)
            if tgt is None: continue
            tgt = resolve(tgt)
        if tgt not in touch: continue
        out = R.get(caller, (0, S))[1]
        v = verdict(tgt, S, out)
        if v: rows.append((tgt, kind(tgt), caller, 'decomp', ck, S, out, v, obj))
    # mwabi vtable dispatch in units the sweep did not compile: the __mw_ dispatcher's declared parameters (the
    # caller's view, generated per file) vs the callee in that slot of the class's original MW vtable
    vtrows, nvt = vt_sites(units, swept, touch, resolve)
    for tgt, unit, rec, k, S, used in vtrows:
        if not used: continue
        out = S   # the dispatcher is inlined into the caller: its outgoing area is at least S (exact only from the plugin)
        v = verdict(tgt, S, out)
        if v: rows.append((tgt, kind(tgt), unit.split('/obj/')[-1], 'decomp', f'vt:{rec}:{4 * k}', S, out, v, unit))
    # translated callers (direct calls in the binary; argmask slots of the callee)
    for n, s in scan.items():
        if kind(n) != 'translated': continue
        outs = []
        for ca in s['callees']:
            tgt = label.get(ca)
            if tgt in touch and kind(tgt) != 'translated':
                for nm_ in names_at.get(ca, []):   # argmask row: any name of the target (func_X aliases, __wrap_X -> X)
                    a = L.addr_of(nm_[7:] if nm_.startswith('__wrap_') else nm_, names)
                    if a is not None: break
                mk = masks.get(a) if a is not None else None
                S = gcc_stack(mk[0], mk[1], mk[3]) if mk else 16
                if tgt.startswith('dc_ptmf_scall'): S = 20   # mips2c PTMF_DECL: &pmf + a0-t3 (9 words) + 8 floats
                outs.append((tgt, S))
        if not outs: continue
        out = max(16, max(S for _, S in outs))   # universal calls in the same function reserve 16: estimate
        for tgt, S in outs:
            v = verdict(tgt, S, out)
            if v: rows.append((tgt, kind(tgt), n, 'translated', 'd', S, out, v, ''))
    # indirect calls from translated code (jalr: universal 8+8 call = 16 stack bytes, the caller reserves at least 16) to
    # every function whose PS2 address is in the data window (fnptr.c: vtables, callback tables)
    fpf = os.path.join(SNAP, 'fnptr.c')
    fpt = open(fpf).read() if os.path.exists(fpf) else ''   # game_fnptr only (data slots); game_funcs lists every function
    fpt = fpt[fpt.find('game_fnptr[]'):]; fpt = fpt[:fpt.find('};')]
    fpn = set(re.findall(r'\{0x[0-9A-Fa-f]+u, (\w+)\}', fpt))
    nind = 0
    for n0 in sorted(fpn):
        tgt = resolve(n0)
        if tgt not in touch or kind(tgt) == 'translated': continue
        nind += 1
        v = verdict(tgt, 16, 16)
        if v: rows.append((tgt, kind(tgt), '*jalr*', 'translated', 'indirect', 16, 16, v, ''))
    # lost argument? The MIPS registers behind the slots the callee reads at >= the passed bytes: at the ORIGINAL call
    # site (sitecls: set / incoming / clobbered / nosite) and in the original callee (build-abi/argmask_exact.txt: the
    # register is inside the callee's exact argument mask). Lost = the original caller set it AND the callee reads it.
    import sitecls
    EX = L.load_argmask(os.path.join(PORT, 'build-abi', 'argmask_exact.txt'))
    def slot_regs(tgt, S):
        offs = [o for o in RD.get(tgt, ()) if o >= S]
        if not offs: return []
        k = kind(tgt); out = []
        if k == 'decomp' and tgt in D:   # MW EE: one GPR per integer-class argument (hidden result pointer first)
            gi = 0
            for p in filter(None, D[tgt][1].split(',')):
                c = p[0]; m = re.search(r'S@(\d+)', p)
                if c == 'f': continue
                if m:
                    off = int(m.group(1)); sz = 8 if c in 'lWd' else 4
                    if gi < 8 and any(off <= o < off + sz for o in offs): out.append(L.ARGI[gi])
                gi += 1
        elif k in ('translated', 'platform'):   # mips2c signature: argmask slots (wide pairs, pad), else universal
            a = L.addr_of(tgt[7:] if tgt.startswith('__wrap_') else tgt, names)   # a0-t3 (gamelink stubs, --wrap)
            if a is None: return []
            mk = masks.get(a) if k == 'translated' else None
            sl = L.gcc_slots(L.ARGI[:mk[0]], mk[3]) if mk else [('one', r) for r in L.ARGI]
            out = sorted({sl[4 + o // 4][1] for o in offs if 4 + o // 4 < len(sl) and sl[4 + o // 4][1]}, key=L.ARGI.index)
        return out
    res = []; confirm = set()
    for tgt, tk, caller, ck, how, S, out, v, obj in rows:
        mips = uses = '-'
        regs = slot_regs(tgt, S) if 'garbage' in v else []
        ga = L.addr_of(tgt[7:] if tgt.startswith('__wrap_') else tgt, names)
        if regs and ga is not None:
            ex = EX.get(ga)
            uses = ','.join(f'{r}={"mask" if ex and L.ARGI.index(r) < ex[0] else "unused"}' for r in regs) if ex else '?'
            fa = L.addr_of(caller, names) if how != 'indirect' else None
            if fa is not None:
                try: c = sitecls.classify(fa, ga, regs); mips = ','.join(f'{r}={c[r]}' for r in regs)
                except Exception: mips = 'err'
        how2 = how if ck != 'decomp' else how + ('' if obj in swept else ' (b5)')
        res.append((tgt, tk, caller, ck, how2, S, out, v, mips, uses))
        if ck == 'decomp' and obj: confirm.add(obj)
    with open(os.path.join(SNAP, 'sites.tsv'), 'w') as f:
        f.write('callee\tcallee kind\tcaller\tcaller kind\tcall (b5 = from the b5 class strings, not yet confirmed by the b11 '
                'sweep)\tstack bytes passed\tcaller outgoing\tverdict\tMIPS caller regs\tMIPS callee (argmask_exact)\n')
        for r in sorted(set(res)): f.write('\t'.join(map(str, r)) + '\n')
    # units to compile with the plugin (exact b11 facts): flagged decomp callers + decomp callee units of every accessor
    for n in touch:
        if kind(n) == 'decomp': confirm.update(o for o in defobj.get(n, []) if o.startswith(OBJROOT))
    open(os.path.join(SNAP, 'sweep_units.lst'), 'w').write(''.join(o + '\n' for o in sorted(confirm)))
    cu = {o for n in touch if kind(n) == 'decomp' for o in defobj.get(n, []) if o.startswith(OBJROOT)}
    open(os.path.join(SNAP, 'callee_units.lst'), 'w').write(''.join(o + '\n' for o in sorted(cu)))
    for n, (b, _) in D.items():   # + every linked decomp unit defining a function with stack-passed parameters (fix check)
        if b > 0 and kind(resolve(n)) == 'decomp': cu.update(o for o in defobj.get(resolve(n), []) if o.startswith(OBJROOT))
    open(os.path.join(SNAP, 'stackparam_units.lst'), 'w').write(''.join(o + '\n' for o in sorted(cu)))   # run_all fix sweep

    # ---- 3 class B: decomp definitions with MW EE stack arguments (EE EABI: integer-class args 9+ counting `this` and
    #      the hidden result pointer, one GPR each incl. 64-bit; float args 9+; variadic). A translated caller passes only
    #      a0-t3 / f12-f19 as SH-4 arguments (args 9+ via dc_mips_argsp), so a GCC body reading them gets garbage. Callers:
    #      translated direct (binary), indirect (address in fnptr.c: vtables, callback tables), decomp (plugin C rows).
    #      Fix = force_bin (the translated callee copies args 9+ from dc_mips_argsp); decomp callers then need an xargs.h
    #      entry (dc_xargs.c), unless they pass no args 9+.
    VA = {n for o, d in b5.items() if o in linked for n, (pub, ret, ps, va) in d['D'].items() if va}
    for o, d in b5.items():   # C++ `f(...)` with no named parameter: abidump's flag misses it (no prototype)
        if o not in linked: continue
        for n, (pub, ret, ps, va) in d['D'].items():
            if not va and ps in ('', '-') and n.startswith('func_'):
                try: src = W.unit_of(o)[0]; t = open(src, errors='replace').read()
                except Exception: continue
                if re.search(r'\b' + n + r'\s*\(\s*\.\.\.\s*\)', t): VA.add(n)
    fb = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if re.match(r'[0-9A-Fa-f]{8}\s', l)}
    xa = set(re.findall(r'^#define (func_[0-9A-F]{8}) ', open(os.path.join(PORT, 'src', 'game', 'include', 'xargs.h')).read(), re.M))
    tcall = defaultdict(set)   # SH-4 address -> translated direct callers
    for n, s in scan.items():
        if kind(n) == 'translated':
            for ca in s['callees']: tcall[ca].add(n)
    dcall = defaultdict(list)
    for caller, callee, S, ck, obj in Cs:
        if ck == 'd': dcall[resolve(callee)].append((caller, S))
    B = []
    for n, (b, ps) in D.items():
        pl = [p for p in ps.split(',') if p]
        gi = fi = 0; st9 = []   # SH-4 slots of the MW stack arguments
        for p in pl:
            c = p[0]; m = re.search(r'S@(\d+)', p)
            mw9 = (fi >= 8) if c == 'f' else (gi >= 8)
            if c == 'f': fi += 1
            else: gi += 1
            if mw9: st9.append((int(m.group(1)), 8 if c in 'lWd' else 4) if m else (None, 0))
        if not st9 and n not in VA: continue
        tgt = resolve(n)
        if tgt not in scan or kind(tgt) != 'decomp': continue
        sa = scan[tgt]['addr']
        rd9 = sorted({o for o in RD.get(tgt, ()) for off, z in st9 if off is not None and off <= o < off + z})
        if n in VA: rd9 = sorted(set(rd9) | {o for o in RD.get(tgt, ()) if o >= 0})
        tc = sorted(tcall.get(sa, ())); ind = n in fpn or tgt in fpn   # data slots holding its address
        dc = dcall.get(tgt, [])
        a = L.addr_of(tgt, names)
        if a is None:
            m = re.search(r'_([0-9A-F]{8})\.(?:c|cpp)\.', (defobj.get(tgt) or [''])[0] + '.')
            a = int(m.group(1), 16) if m else None
        forced = a in fb if a is not None else False
        ref = orig_refs(a) if a is not None and rd9 and not tc and not ind else {}
        if not rd9: v = 'safe: no read of a MIPS stack argument'
        elif not tc and not ind and not ref.get('addr'): v = 'safe: no translated caller, address never taken (original: ' + (
            ', '.join(f'{k} {x:X}' for k, x in ref.get('call', ())) or 'no call') + ')'
        elif forced: v = 'routed (force_bin)'
        elif any(S > 16 for _, S in dc) and tgt not in xa: v = 'ROUTE + xargs entry (decomp callers pass args 9+)'
        else: v = 'ROUTE (force_bin)'
        B.append((tgt, '' if a is None else f'{a:08X}', gi, fi, int(n in VA), ','.join(map(str, rd9)), ','.join(tc),
                  int(ind), ';'.join(f'{c}:{S}' for c, S in dc[:6]) + (f';+{len(dc) - 6}' if len(dc) > 6 else ''), v))
    with open(os.path.join(SNAP, 'args9.tsv'), 'w') as f:
        f.write('callee\toriginal\tMW int args\tMW float args\tvariadic\treads MIPS stack-arg slots (SH-4 in+k)\t'
                'translated direct callers\taddress-taken\tdecomp callers (caller:stack bytes)\tverdict\n')
        for r in sorted(set(B)): f.write('\t'.join(map(str, r)) + '\n')
    with open(os.path.join(SNAP, 'args9_forcebin.txt'), 'w') as f:
        for r in sorted(set(B)):
            if r[-1].startswith('ROUTE') and r[1]:
                f.write(f'{r[1]}  args9: {r[2]} int-class args (this / hidden result included), reads MIPS stack-arg slots '
                        f'in+{r[5].replace(",", "/")}; translated callers ' + (r[6].replace(',', ' ') or '-')
                        + (' + indirect (fnptr.c)' if r[7] else '') + ' (docs/ABI_AUDIT.md section 15)\n')

    # ---- counts
    kc = Counter(r[2] for r in wr)
    print(f'stackarg_audit: scan {len(scan)} functions; definitions {len(D)}, emulation != crtl->args.size: {len(emul)}')
    print(f'  writers (non-translated): {len(wr)} ' + ', '.join(f'{k} {v}' for k, v in kc.most_common())
          + f'; translated writers left: {sum(1 for n, s in scan.items() if kind(n) == "translated" and any(a[0] == "W" for a in s["acc"]))}')
    print(f'  readers/writers with a short call site: {len(set(r[0] for r in res))} callees, {len(set(res))} sites: '
          + ', '.join(f'{k} {v}' for k, v in Counter((r[3], r[7]) for r in set(res)).most_common()))
    print(f'  address-taken accessors checked against a translated jalr (16 bytes): {nind}; decomp function-pointer call sites '
          f'that pass stack bytes (target unknown statically): {sum(1 for c in Cs if c[3].startswith("fp") and c[2] > 0)}')
    print(f'  class B (MW stack args 9+, variadic): {len(set(B))} decomp definitions: ' + ', '.join(f'{k} {v}' for k, v in Counter(
          r[-1].split(':')[0].split(' (')[0] for r in set(B)).most_common()))
    lost = [r for r in set(res) if any(f'{x}=set' in r[8] and f'{x}=mask' in r[9] for x in L.ARGI)]
    print(f'  garbage reads by MIPS caller status: ' + ', '.join(f'{k} {v}' for k, v in Counter(
          x.split('=')[1] for r in set(res) for x in r[8].split(',') if '=' in x).most_common())
          + '; callee mask: ' + ', '.join(f'{k} {v}' for k, v in Counter(
          x.split('=')[1] for r in set(res) for x in r[9].split(',') if '=' in x).most_common()))
    print(f'  lost arguments (original caller set the register AND the original callee reads it): {len(lost)} sites, '
          f'{len(set(r[0] for r in lost))} callees')


SCAL = {'void', 'int', 'unsigned', 'signed', 'short', 'char', 'bool', 'long', 'u8', 'u16', 'u32', 's8', 's16', 's32',
        'size_t', 'uint', 'BOOL', 'wchar_t'}
def tcls(t):
    """declared parameter / return type text -> class letter (unknown names = aggregates: '?')"""
    t = re.sub(r'\b(const|volatile|register|struct|class|enum|unsigned|signed)\b', lambda m: '' if m.group(1) not in ('unsigned', 'signed') else 'int', t).strip()
    if '*' in t or '&' in t: return 'i'
    w = t.split()[0] if t.split() else 'int'
    if w in ('float', 'f32'): return 'f'
    if w in ('double', 'f64'): return 'd'
    if w in ('s64', 'u64') or 'long long' in t or '__int64' in t: return 'l'
    if w in SCAL or w.endswith('_t'): return 'i'
    return '?'


DISP = re.compile(r'([\w:<>,\*&\s]+?)\s*\b__mw_(\w+)\(([^)]*)\)\s*\{\s*void \*__f = \(\(void\*\*\)this->__mwvp\)\[(\d+)\];')
def vt_sites(units, swept, touch, resolve):
    """-> ([(callee, unit, record, slot word index, stack bytes, used)], dispatchers seen) for units not swept"""
    vt = {n: a for n, a in VT()}
    out = []; nd = 0
    mw = os.path.join(PORT, 'build', 'game', 'mwabi')
    for o in units:
        if o in swept or not o.startswith(OBJROOT) or '/obj/bin2asm/' in o or '/obj/asm/' in o: continue
        rel = o[len(OBJROOT):-2]
        rel0 = re.sub(r'\.\d+$', '', rel)
        f = os.path.join(mw, rel0)
        if not os.path.exists(f): continue
        txt = open(f, errors='replace').read()
        if '__mwvp)[' not in txt: continue
        for line in txt.splitlines():
            if '__mwvp)[' not in line: continue
            for m in DISP.finditer(line):
                nd += 1
                head = line[:m.start()]
                cm = list(re.finditer(r'\b(?:class|struct)\s+(\w+)\b[^;{()]*\{', head))
                if not cm: continue
                rec = cm[-1].group(1); k = int(m.group(4))
                va = vt.get(f'__vt__{len(rec)}{rec}')
                if va is None: continue
                try: fa = L.word(va + 4 * k)
                except Exception: continue
                tgt = SH4().get(fa)
                if tgt is None: continue
                tgt = resolve(tgt)
                if tgt not in touch: continue
                rt = m.group(1).split(';')[-1].split('}')[-1].split('{')[-1].strip()
                ps = [x.strip() for x in m.group(3).split(',') if x.strip() and x.strip() != 'void']
                cls = ('R' if tcls(rt) == '?' and rt != 'void' else '') + 'i' + ''.join(tcls(re.sub(r'\s*\w+$', '', x) or x) for x in ps)
                S = sh4_slots(cls)[0]
                used = txt.count('__mw_' + m.group(2) + '(') > txt.count(' __mw_' + m.group(2) + '(' + m.group(3) + ')')
                out.append((tgt, o, rec, k, S, used))
    return out, nd


_ORIG = None
def orig_refs(A):
    """original SLUS references to code address A: {'call': [(jal|j, site)], 'addr': [lui+addiu/ori builds, data words]}"""
    global _ORIG
    if _ORIG is None:
        E = L.ELF; n = (len(E) - 0x200) // 4
        _ORIG = struct.unpack_from('<%dI' % n, E, 0x200)
    ws = _ORIG; out = {'call': [], 'addr': []}
    hi, lo = (A + 0x8000) >> 16, A & 0xFFFF
    for i, w in enumerate(ws):
        op = w >> 26
        if op in (2, 3) and (w & 0x3FFFFFF) << 2 == A: out['call'].append(('jal' if op == 3 else 'j', 0xD0000 + 4 * i))
        elif w == A: out['addr'].append(0xD0000 + 4 * i)
        elif op == 0x0F and (w & 0xFFFF) == hi:
            rt = (w >> 16) & 31
            for j in range(i + 1, min(i + 12, len(ws))):
                if ws[j] >> 26 in (9, 13) and (ws[j] >> 21) & 31 == rt and ws[j] & 0xFFFF == lo:
                    out['addr'].append(0xD0000 + 4 * i); break
    return out


_VT = None
def VT():
    global _VT
    if _VT is None:
        _VT = []
        for l in open(os.path.join(PORT, 'src', 'game', 'mw_vtables.csv')):
            p = l.strip().split(',')
            if len(p) == 2 and p[1].startswith('0x'): _VT.append((p[0], int(p[1], 16)))
    return _VT


_SH4 = None
def SH4():
    """original address -> linked SH-4 symbol"""
    global _SH4
    if _SH4 is None:
        names = L.load_names(); _SH4 = {}
        nm = subprocess.run(['sh-elf-nm', '--defined-only', os.path.join(SNAP, ELFN)], capture_output=True, text=True).stdout
        for l in nm.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] in 'TtWw':
                n = p[2][1:] if p[2].startswith('_') else p[2]
                a = L.addr_of(n, names)
                if a is not None: _SH4.setdefault(a, n)
    return _SH4


if __name__ == '__main__':
    main()
