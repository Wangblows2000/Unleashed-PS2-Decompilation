#!/usr/bin/env python3
"""Decomp layout fidelity (docs/ABI_AUDIT.md section 12): every linked decomp C/C++ function's memory-access signature
under GCC/SH-4 (tools/audit/memdump.cc via layout_sweep.py: GIMPLE after "optimized", base + constant offset) against
the ORIGINAL MIPS function from SLUS_218.46 (bin2asm text, forward dataflow of argument / sp / constant registers to
loads and stores, merged by intersection at joins).

Bases compared:
  argument   GCC parameter (pointer value p, by-reference aggregate P, hidden <retval> r) mapped to the MW argument GPR
             (a0..a3, t0..t3; R = hidden result first; float params in f12+ take no GPR)
  global     GCC D_XXXXXXXX / syms.ld symbol + offset = absolute address vs original lui/addiu / gp-relative addresses
  local      GCC local aggregate size (memset/memcpy sizes and constant-offset accesses beyond it)
A GCC access is "covered" when every byte lies in the union of the original function's accesses (and its mem* call
ranges) on the same base. Uncovered bytes = the GCC layout reaches storage the original never touches there.
Classes (build-abi/layout.tsv, one row per function and base):
  memcall-overflow  mem* call with a constant size larger than the GCC object (definite: 0x504B80)
  local-overflow    constant-offset access past the end of a GCC local
  memsize           mem* size differs from the original call on the same argument / global
  field-write / field-read   uncovered argument bytes (beyond = outside the original's extent on that argument)
  global-write / global-read uncovered absolute addresses
  noorig / inlined  uncovered, but the original never touches that argument / the access comes from a GCC-inlined body
usage: . ./env.sh; ~/src/venv/bin/python tools/audit/layout_audit.py   (after layout_sweep.py)"""
import os, re, sys, collections, pickle, hashlib
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(PORT, 'tools'))
import abi_link as L
import bin2asm as B
import mips2c as M
import ret_abi as RA
ABI = L.ABI
VERSION = '9'
LOADS = {'lb': 1, 'lbu': 1, 'lh': 2, 'lhu': 2, 'lw': 4, 'lwu': 4, 'ld': 8, 'lq': 16, 'lwc1': 4, 'ldc1': 8, 'lqc2': 16,
         'lwl': 4, 'lwr': 4, 'ldl': 8, 'ldr': 8}
STORES = {'sb': 1, 'sh': 2, 'sw': 4, 'sd': 8, 'sq': 16, 'swc1': 4, 'sdc1': 8, 'sqc2': 16, 'swl': 4, 'swr': 4, 'sdl': 8, 'sdr': 8}
LEFT = {'lwl': 3, 'ldl': 7, 'swl': 3, 'sdl': 7}   # left-part ops address the high end of the unaligned word
NOGPR_DST = {'lwc1', 'ldc1', 'lqc2'}
ARGR = ['a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3']
CALLER_SAVED = {'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7', 't8', 't9', 'ra'}
LIKELY = {'beql', 'bnel', 'blezl', 'bgtzl', 'bltzl', 'bgezl', 'bc1tl', 'bc1fl', 'bc0tl', 'bc0fl'}
MEMF = {0x67ECC8: 'memset', 0x67EB10: 'memcpy', 0x67EBC0: 'memmove'}
MEMOP = re.compile(r'(-?(?:0x[0-9A-Fa-f]+|\d+))\((\w+)\)$')
DATA_LO, DATA_HI = 0x600000, 0x9A6980


def sx32(v): v &= 0xFFFFFFFF; return v - (1 << 32) if v & 0x80000000 else v


def _add(v, k):
    """value + constant (None offset = varying: argument / frame pointer plus an unknown index)"""
    return (v[0], v[1], None if v[2] is None or k is None else v[2] + k)


def transfer(st, mn, ops, rec=None):
    """one instruction on the register state {reg: (kind, id, off)}; kinds p (argument k), sp (entry sp), c (constant)
    rec(base value, disp, width, rw) for loads / stores"""
    if mn in LOADS or mn in STORES:
        m = MEMOP.match(ops[1]) if len(ops) > 1 else None
        b = None; w = LOADS.get(mn) or STORES[mn]
        if m:
            b = st.get(m.group(2)); d = M.num(m.group(1)) - LEFT.get(mn, 0)
            if m.group(2) == 'zero': b = ('c', 0, 0)
            if b and rec is not None: rec(b, d, w, 'r' if mn in LOADS else 'w')
        # memory slots: values stored in the frame (spills) or in an argument's object (`sw v1,0x8C(s3); lw s0,0x8C(s3)`)
        slot = ('m', b[0], b[1], b[2] + d, w) if b and b[0] in ('sp', 'p') and b[2] is not None else None
        if mn in STORES:
            if slot:
                for k in [k for k in st if isinstance(k, tuple) and k[1:3] == slot[1:3] and k[3] < slot[3] + w and k[3] + k[4] > slot[3]]: del st[k]
                if w >= 4 and mn not in LEFT and ops[0] in st and mn not in ('swc1', 'sdc1', 'sqc2'): st[slot] = st[ops[0]]
            elif not (b and b[0] == 'sp'):   # unknown target may alias an argument object
                for k in [k for k in st if isinstance(k, tuple) and k[1] == 'p']: del st[k]
            return
        if mn not in NOGPR_DST and ops:
            st.pop(ops[0], None)
            if slot and w >= 4 and slot in st and mn not in LEFT and mn not in ('lwr', 'ldr'): st[ops[0]] = st[slot]
        return
    r, w = RA.gpr_rw(mn, ops)
    if not w: return
    d = next(iter(w)); v = None
    def val(x):
        return ('c', 0, 0) if x == 'zero' else st.get(x)
    if mn in ('addiu', 'daddiu') and len(ops) == 3:
        b = val(ops[1])
        if b: v = _add(b, M.num(ops[2]))
    elif mn in ('addu', 'daddu', 'or', 'add', 'dadd') and len(ops) == 3:
        a, b = val(ops[1]), val(ops[2])
        if ops[2] == 'zero': v = a
        elif ops[1] == 'zero': v = b
        elif mn != 'or':
            if a and b and b[0] == 'c' and a[0] != 'c': v = _add(a, b[2])
            elif a and b and a[0] == 'c' and b[0] != 'c': v = _add(b, a[2])
            elif a and b and a[0] == b[0] == 'c': v = ('c', 0, None if a[2] is None or b[2] is None else a[2] + b[2])
            elif a and a[0] in ('p', 'sp', 'g') and not (b and b[0] != 'c'): v = (a[0], a[1], None)   # base + index
            elif b and b[0] in ('p', 'sp', 'g') and not (a and a[0] != 'c'): v = (b[0], b[1], None)
            elif a and a[0] == 'c' and a[2] is not None and DATA_LO <= a[2] < DATA_HI and not b: v = ('g', a[2], None)   # global array + index
            elif b and b[0] == 'c' and b[2] is not None and DATA_LO <= b[2] < DATA_HI and not a: v = ('g', b[2], None)
    elif mn in ('subu', 'dsubu') and len(ops) == 3:
        a, b = val(ops[1]), val(ops[2])
        if a and b and b[0] == 'c': v = _add(a, None if b[2] is None else -b[2])
    elif mn == 'lui' and len(ops) == 2: v = ('c', 0, sx32(M.num(ops[1]) << 16))
    elif mn == 'ori' and len(ops) == 3:
        a = val(ops[1])
        if a and a[0] == 'c' and a[2] is not None: v = ('c', 0, a[2] | M.num(ops[2]))
    for x in w: st.pop(x, None)
    if v is not None and d != 'zero': st[d] = v


def analyse(a, size):
    """original function at a -> (accesses [(base, off, size, rw)], memcalls [(callee, argno, base, off, n)], frame)
    base = ('p', k) | ('sp', 0) | ('c', 0) (absolute)"""
    body = M.parse(B.asm_text(a, size))[0][1]
    ins = []; lab = {}
    for b in body:
        if b[0] == 'label': lab[b[1]] = len(ins)
        elif b[0] == 'ins': ins.append((b[1], b[2]))
        else: ins.append(('.word', []))
    n = len(ins)
    entry = {r: ('p', k, 0) for k, r in enumerate(ARGR)}
    entry['sp'] = ('sp', 0, 0); entry['gp'] = ('c', 0, M.GP)
    IN = [None] * n; IN[0] = entry
    isds = [False] * n
    for i, (mn, ops) in enumerate(ins):
        if mn in M.BRANCH and i + 1 < n: isds[i + 1] = True
    def succ(i, st):
        """-> [(j, state)] after instruction i (a branch includes its delay slot)"""
        mn, ops = ins[i]
        if mn not in M.BRANCH:
            s2 = dict(st); transfer(s2, mn, ops); return [(i + 1, s2)] if i + 1 < n else []
        pre = dict(st); post = dict(st)
        if i + 1 < n and ins[i + 1][0] not in M.BRANCH: transfer(post, *ins[i + 1])
        t = ops[-1] if ops else None
        if mn in ('jal', 'jalr', 'bal', 'bgezal', 'bltzal'):
            for r in CALLER_SAVED: post.pop(r, None)
            for k in [k for k in post if isinstance(k, tuple) and k[1] == 'p']: del post[k]   # callee may write them
            return [(i + 2, post)] if i + 2 < n else []
        if mn == 'j': return [(lab[t], post)] if t in lab else []
        if mn == 'jr':   # computed jump (switch table): any later instruction may be a target, as mips2c assumes
            return [] if ops and ops[0] == 'ra' else [(j, post) for j in set(lab.values()) | set(range(i + 2, n))]
        out = [(lab[t], post)] if t in lab else []
        if mn != 'b' and i + 2 < n: out.append((i + 2, pre if mn in LIKELY else post))
        return out
    work = [0]; seen = 0
    while work and seen < 20000:
        seen += 1
        i = work.pop()
        for j, s2 in succ(i, IN[i]):
            if j >= n: continue
            if IN[j] is None: IN[j] = s2; work.append(j)
            else:
                m2 = {}
                for k, v in IN[j].items():
                    u = s2.get(k)
                    if u == v: m2[k] = v
                    elif u and u[0] == v[0] and u[1] == v[1] and v[0] in ('p', 'sp'): m2[k] = (v[0], v[1], None)
                    elif u and {u[0], v[0]} <= {'c', 'g'}:   # pointer walking a global: same 64 KiB region -> varying
                        ga, gb = (x[1] if x[0] == 'g' else x[2] for x in (u, v))
                        if None not in (ga, gb) and DATA_LO <= ga < DATA_HI and abs(ga - gb) < 0x10000: m2[k] = ('g', min(ga, gb), None)
                if m2 != IN[j]: IN[j] = m2; work.append(j)
    acc = set(); calls = []
    def rec(b, d, w, rw):
        if b[2] is None:   # varying offset (loop / array index): displacement only
            if b[0] == 'p': acc.add((('pv', b[1]), d, w, rw))
            elif b[0] == 'g': acc.add((('gv', 0), b[1] + d, w, rw))
        else: acc.add(((b[0], b[1]), b[2] + d, w, rw))
    frame = 0
    for i, (mn, ops) in enumerate(ins):
        if IN[i] is None: continue
        st = dict(IN[i])
        if mn in ('addiu', 'daddiu') and ops[:2] == ['sp', 'sp'] and M.num(ops[2]) < 0: frame = max(frame, -M.num(ops[2]))
        if mn in M.BRANCH:
            if i + 1 < n and ins[i + 1][0] not in M.BRANCH:
                transfer(st, *ins[i + 1], rec)
            if mn in ('jal', 'j') and ops and ops[0].startswith('func_'):
                x = int(ops[0][5:], 16)
                if x in MEMF:
                    nv = st.get('a2'); nb = nv[2] if nv and nv[0] == 'c' else None
                    for k in ((0, 1) if MEMF[x] != 'memset' else (0,)):
                        b = st.get(ARGR[k])
                        if b and b[2] is not None: calls.append((MEMF[x], k, (b[0], b[1]), b[2], nb))
            continue
        if isds[i] and IN[i - 1] is not None and ins[i - 1][0] in M.BRANCH:
            pass   # recorded with its branch (state before the slot); also reached directly: same accesses
        transfer(st, mn, ops, rec)
    return sorted(acc), calls, frame


def load_dump(path):
    """mdump file -> {fn: {'ps': str, 'ret': c, 'L': {id: (size, align)}, 'A': [...], 'K': [...]}}"""
    out = {}
    for l in open(path, errors='replace'):
        p = l.rstrip('\n').split('\t')
        if p[0] == 'D': out[p[1]] = {'ret': p[2], 'ps': '' if p[3] == '-' else p[3], 'L': {}, 'A': [], 'K': []}
        elif p[0] in ('A', 'K', 'L') and p[1] in out:
            f = out[p[1]]
            if p[0] == 'L': f['L'][p[2]] = (int(p[3]), int(p[4]))
            elif p[0] == 'A': f['A'].append((p[2], p[3], int(p[4]), int(p[5]), p[6], p[7]))
            else: f['K'].append((p[2], int(p[3]), p[4], p[5], int(p[6]), None if p[7] == '-' else int(p[7])))
    return out


def argmap(ps):
    """GCC parameter index -> MW argument GPR index (None: stack / float); 'r' -> 0 when the result is hidden"""
    m = {}; g = 0
    if ps.startswith('R'): m['r'] = 0; g = 1; ps = ps[1:]
    for i, c in enumerate(ps):
        if c == 'f': continue
        m[i] = g if g < 8 else None; g += 1
    return m, ps


def syms():
    s = {}
    p = os.path.join(ABI, 'syms.ld')
    if os.path.exists(p):
        for l in open(p):
            m = re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;', l)
            if m: s[m.group(1)] = int(m.group(2), 16)
    return s


def gaddr(name, sy):
    m = re.fullmatch(r'D_([0-9A-F]{8})', name)
    if m: return int(m.group(1), 16)
    return sy.get(name)


def compare(fn, f, orig, ocalls):
    """-> rows [(class, base, detail, n_uncovered_bytes, write)] for one function"""
    rows = []
    am, ps = argmap(f['ps'])
    ob = collections.defaultdict(set); oext = {}
    ovar = collections.defaultdict(set)   # argument -> displacements of varying-offset (indexed) original accesses
    for (bk, bid), off, w, rw in orig:
        if bk == 'pv': ovar[bid].add(off); continue
        if bk == 'gv': ovar['g'].add(off); continue
        key = ('arg', bid) if bk == 'p' else ('abs', 0) if bk == 'c' else ('sp', 0)
        ob[key].update(range(off, off + w))
    for cal, k, (bk, bid), off, nb in ocalls:
        if nb and nb > 0:
            key = ('arg', bid) if bk == 'p' else ('abs', 0) if bk == 'c' else ('sp', 0)
            ob[key].update(range(off, off + min(nb, 0x10000)))
    for key, s in ob.items():
        if s: oext[key] = (min(s), max(s) + 1)
    unc = collections.defaultdict(list)
    def key_of(bk, bid):
        if bk == 'p' or (bk == 'P' and int(bid) < len(ps) and ps[int(bid)] == 'A'):
            g = am.get(int(bid)); return ('arg', g) if g is not None else None
        if bk == 'r': g = am.get('r'); return ('arg', g) if g is not None else None
        if bk in ('g', 'a'): return 'glob'
        return None
    for bk, bid, off, size, rw, fl in f['A']:
        if bk == 'l':
            ls = f['L'].get(bid)
            if ls and ls[0] > 0 and (off + size > ls[0] or off < 0):
                rows.append(('local-overflow', f'local {bid}', f'{rw} [{off},{off + size}) past size {ls[0]}', off + size - ls[0], rw == 'w'))
            continue
        k = key_of(bk, bid)
        if k is None: continue
        if k == 'glob':
            ga = gaddr(bid, SY) if bk == 'g' else 0
            if ga is None: continue
            lo = ga + off
            if not (DATA_LO <= lo < DATA_HI): continue
            miss = [b for b in range(lo, lo + size) if b not in ob[('abs', 0)]]
            if miss: unc[('glob', bid)].append((off, size, rw, fl, len(miss), lo))
            continue
        miss = [b for b in range(off, off + size) if b not in ob[k]]
        if miss: unc[k].append((off, size, rw, fl, len(miss)))
    for kk, k, bk, bid, boff, n in f['K']:
        if n is None: continue
        if bk == 'l':
            ls = f['L'].get(bid)
            if ls and ls[0] >= 0 and boff + n > ls[0]:
                rows.append(('memcall-overflow', f'local {bid}', f'{kk}(arg{k}) [{boff},{boff + n}) over a {ls[0]}-byte GCC object', boff + n - ls[0], k == 0))
            continue
        key = key_of(bk, bid)
        if key is None or key == 'glob': continue
        oc = [c for c in ocalls if c[2] == ('p', key[1]) and c[1] == k]
        if oc and all(c[4] is not None and c[4] != n for c in oc) and any(c[3] == boff for c in oc):
            rows.append(('memsize', f'arg{key[1]}', f'{kk}(arg{k}) size {n} vs original {",".join(str(c[4]) for c in oc)}', abs(n - oc[0][4]), k == 0))
        elif not oc:
            miss = [b for b in range(boff, boff + n) if b not in ob[key]]
            if miss: unc[key].append((boff, n, 'w' if k == 0 else 'r', 'K', len(miss)))
    for key, lst in unc.items():
        if key[0] == 'glob':
            cl = 'global-write' if any(x[2] == 'w' for x in lst) else 'global-read'
            if all('i' in x[3] for x in lst): cl = 'inlined'
            elif any(0 <= x[5] - g < 0x1000 for x in lst for g in ovar['g']): cl = 'varidx'
            elif all(x[4] < x[1] for x in lst): cl = 'partial'
            rows.append((cl, key[1], '; '.join(f'{x[2]}+{x[0]:#x}/{x[1]}{"(" + x[3] + ")" if x[3] != "-" else ""}' for x in lst[:6]),
                         sum(x[4] for x in lst), any(x[2] == 'w' for x in lst)))
            continue
        if not ob[key] and not ovar[key[1]]: cl = 'noorig'
        elif all('i' in x[3] for x in lst): cl = 'inlined'
        elif ovar[key[1]]: cl = 'varidx'   # the original reaches this argument through an index too (loops, arrays)
        elif all(x[4] < x[1] for x in lst): cl = 'partial'   # wider GCC access over covered bytes + padding (store merging)
        else:
            wr = any(x[2] == 'w' and 'i' not in x[3] for x in lst)
            cl = 'field-write' if wr else 'field-read'
        lo, hi = oext.get(key, (0, 0))
        beyond = any(x[0] < lo or x[0] + x[1] > hi for x in lst)
        rows.append((cl + ('-beyond' if beyond and cl.startswith('field') else ''), f'arg{key[1]}',
                     '; '.join(f'{x[2]}+{x[0]:#x}/{x[1]}{"(" + x[3] + ")" if x[3] != "-" else ""}' for x in lst[:6])
                     + f' | orig extent [{lo:#x},{hi:#x}) {len(ob[key])} B', sum(x[4] for x in lst), any(x[2] == 'w' for x in lst)))
    return rows


SY = {}


def main():
    global SY
    SY = syms()
    import gamelink as G
    funcs = sorted(int(l.split()[0], 16) for l in open(os.path.join(ABI, 'funcaddrs.txt')) if l.strip())
    fend = {a: (funcs[k + 1] if k + 1 < len(funcs) else a + 4) for k, a in enumerate(funcs)}
    names = L.load_names()
    exe = RA.load_exec()
    by_addr, gnames, sdk = G.index()
    rset, fbset, pts, fpb = RA.routed(by_addr)
    tsv = sys.argv[sys.argv.index('--tsv') + 1] if '--tsv' in sys.argv else os.path.join(ABI, 'mdump.tsv')
    units = [l.rstrip('\n').split('\t') for l in open(tsv)]
    cache_p = os.path.join(ABI, 'layout_orig.pickle')
    key = hashlib.sha1((open(os.path.join(ABI, 'funcaddrs.txt')).read() + VERSION).encode()).hexdigest()
    cache = pickle.load(open(cache_p, 'rb')) if os.path.exists(cache_p) else {}
    if cache.get('key') != key: cache = {'key': key, 'f': {}}
    rows = []; nfun = 0; nskip = collections.Counter(); objs_lnk = {l.strip() for l in open(os.path.join(ABI, 'objs.list'))}
    for obj, src, inst, dump, st in units:
        if not dump or not os.path.exists(dump): continue
        for fn, f in load_dump(dump).items():
            a = L.addr_of(fn, names)
            if a is None: nskip['noaddr'] += 1; continue
            if not (0xD0000 <= a < 0x6FF1E4) or a not in fend: nskip['range'] += 1; continue
            if a not in cache['f']:
                try: cache['f'][a] = analyse(a, fend[a] - a)
                except Exception as e: cache['f'][a] = None
            o = cache['f'][a]
            if o is None: nskip['orig-fail'] += 1; continue
            nfun += 1
            routed = a in rset
            lnk = obj in objs_lnk and not routed
            for cl, base, det, nb, wr in compare(fn, f, o[0], o[1]):
                rows.append((cl, f'{a:08X}', fn, base, int(a in exe), 'w' if wr else 'r', nb, 'linked' if lnk else 'routed' if routed else 'calib',
                             os.path.relpath(src, G.SRC) + ('' if not inst else f'#{inst}'), det))
    pickle.dump(cache, open(cache_p + '.tmp', 'wb')); os.replace(cache_p + '.tmp', cache_p)
    order = ['memcall-overflow', 'local-overflow', 'memsize', 'field-write-beyond', 'field-write', 'global-write',
             'field-read-beyond', 'field-read', 'global-read', 'partial', 'varidx', 'noorig', 'inlined']
    rows.sort(key=lambda r: (r[7] != 'linked', order.index(r[0]) if r[0] in order else 99, -r[4], r[5] != 'w', r[1]))
    if '--tsv' in sys.argv:
        for r in rows: print('\t'.join(map(str, r)))
        return
    with open(os.path.join(ABI, 'layout.tsv'), 'w') as fh:
        fh.write('class\taddr\tfunction\tbase\texecuted\trw\tbytes\tform\tsource\tdetail\n')
        for r in rows: fh.write('\t'.join(map(str, r)) + '\n')
    c = collections.Counter((r[0], r[7]) for r in rows)
    fset = collections.defaultdict(set)
    for r in rows: fset[(r[0], r[7])].add(r[1])
    print(f'layout_audit: {nfun} decomp functions compared (skipped {dict(nskip)})')
    for cl in order:
        ln = len(fset[(cl, 'linked')]); le = len({x for x in fset[(cl, 'linked')] if int(x, 16) in exe})
        print(f'  {cl:20s} linked functions {ln:5d} (executed {le:4d}); routed {len(fset[(cl, "routed")])}, calib {len(fset[(cl, "calib")])}')


if __name__ == '__main__':
    main()
