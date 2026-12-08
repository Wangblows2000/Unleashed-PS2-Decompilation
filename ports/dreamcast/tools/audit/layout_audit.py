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
VERSION = '15'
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
            if b and b[0] == 'g' and mn in ('lw', 'lwu'): st[ops[0]] = ('jt', b[1] + d, None)   # switch-table entry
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
    jt_targets = set(lab.values()) | {i + 2 for i, (mn, ops) in enumerate(ins)
                                      if i + 2 < n and (mn in ('b', 'j') or (mn == 'jr' and ops and ops[0] != 'ra') or (mn == 'jr'))}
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
        if mn == 'jr':   # computed jump: read the switch table when the target came from one, else every block start
            if ops and ops[0] == 'ra': return []
            v = pre.get(ops[0]) if ops else None
            if v and v[0] == 'jt':
                tg = []; t = v[1]
                while DATA_LO <= t < DATA_HI and len(tg) < 1024:
                    x = B.word(t)
                    if not (a <= x < a + 4 * n) or x & 3: break
                    tg.append((x - a) // 4); t += 4
                if tg: return [(j, post) for j in sorted(set(tg))]
            return [(j, post) for j in jt_targets]
        out = [(lab[t], post)] if t in lab else []
        if mn != 'b' and i + 2 < n: out.append((i + 2, pre if mn in LIKELY else post))
        return out
    work = [0]; seen = 0
    while work and seen < 400000:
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
    acc = set(); calls = []; fwd = []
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
                else:   # addresses passed on: argument + offset, frame slot, global constant
                    for j, r in enumerate(ARGR):
                        b = st.get(r)
                        if b and b[2] is not None and (b[0] in ('p', 'sp') or (b[0] == 'c' and DATA_LO <= b[2] < DATA_HI)):
                            fwd.append((x, j, b[0], b[1], b[2]))
                        elif j < 4 and (not b or b[2] is None):   # unknown here (loaded from a table, varying): no constant to compare
                            fwd.append((x, j, '?', 0, 0))
                        elif j < 5 and b and b[2] is not None and b[0] == 'c':   # integer constant (allocation sizes, element sizes)
                            fwd.append((x, j, 'n', 0, b[2]))
            continue
        if isds[i] and IN[i - 1] is not None and ins[i - 1][0] in M.BRANCH:
            pass   # recorded with its branch (state before the slot); also reached directly: same accesses
        transfer(st, mn, ops, rec)
    return sorted(acc), calls, frame, fwd


ALLOC_SEED = {0x0D6550: 1, 0x0D6BD0: 1, 0x0D6BE0: 1, 0x0D66E0: 1, 0x0D6690: 2,   # Heap_Alloc, __nw, __nwa, heap variants, calloc (a0*a1)
              0x552A30: 3}   # Havok pool allocator (allocator, size, class): size in a1; inlined class operator new (Hd)


def alloc_set():
    """original allocators {addr: 1 (size = a0) | 2 (a0 * a1)}: the SLUS heap entry points plus every short function
    (<= 0x40 bytes, no other call) that reaches one by j/jal without writing a0 first (heap-id wrappers)"""
    fa = sorted(int(l.split()[0], 16) for l in open(os.path.join(ABI, 'funcaddrs.txt')) if l.strip())
    out = dict(ALLOC_SEED); small = {}
    for k, a in enumerate(fa):
        n = (fa[k + 1] if k + 1 < len(fa) else a + 4) - a
        if 0 < n <= 0x40 and 0xD0000 <= a < 0x6FF1E4:
            small[a] = [B.ins(a + i).disassemble() for i in range(0, n, 4)]
    ch = True
    while ch:
        ch = False
        for a, ins in small.items():
            if a in out: continue
            for i, t in enumerate(ins):
                m = re.match(r'(jal|j)\s+func_([0-9A-F]+)', t)
                if m:
                    x = int(m.group(2), 16)
                    pre = ins[:i + 2]   # the delay slot runs before the callee
                    if x in out and out[x] == 1 and not any(re.match(r'\S+\s+\$a0,', u) for u in pre if not u.startswith(('sw', 'sd', 'sq', 'sb', 'sh'))):
                        out[a] = 1; ch = True
                    break
                if t.startswith(('jalr', 'jr')): break
    return out


def write_alloc_names(path=None):
    """build-abi/alloc_names.txt for memdump ($MEMDUMP_ALLOC): func_ADDR and C names of every allocator"""
    path = path or os.path.join(ABI, 'alloc_names.txt')
    al = alloc_set(); names = L.load_names(); inv = collections.defaultdict(list)
    for nm, x in names.items():
        if re.match(r'^[A-Za-z_]\w*$', nm) and not nm.startswith('_Z') and '__' not in nm: inv[x].append(nm)
    txt = '# heap allocators (tools/audit/layout_audit.alloc_set): NAME [mul]\n' + ''.join(
        f'{nm}{" mul" if k == 2 else ""}\n' for a, k in sorted(al.items()) if k != 3 for nm in [f'func_{a:08X}'] + sorted(inv.get(a, [])))
    if not os.path.exists(path) or open(path).read() != txt: open(path, 'w').write(txt)
    return path, al


def load_dump(path):
    """mdump file -> {fn: {'ps': str, 'ret': c, 'L': {id: (size, align)}, 'A': [...], 'K': [...]}}"""
    out = {}
    for l in open(path, errors='replace'):
        p = l.rstrip('\n').split('\t')
        if p[0] == 'D': out[p[1]] = {'ret': p[2], 'ps': '' if p[3] == '-' else p[3], 'L': {}, 'A': [], 'K': []}
        elif p[0] in ('A', 'K', 'L', 'E', 'H', 'N') and p[1] in out:
            f = out[p[1]]
            if p[0] == 'E': f.setdefault('E', []).append((p[2], int(p[3]), p[4], p[5], int(p[6]))); continue
            if p[0] == 'H': f.setdefault('H', []).append((p[2], p[3], p[4])); continue   # id, callee, size (c<N> | m<M>+<B> | ?)
            if p[0] == 'N': f.setdefault('N', []).append((p[2], int(p[3]), int(p[4]))); continue   # callee, gpr, value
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


ORIG = {}   # address -> analyse() result (layout_orig.pickle)
DEALLOC = {0x0D6BF0}   # game operator delete (gamelink dtor wrappers); SDK free aliases added in main()
ARGN = {}   # exact int-argument count per function (build-abi/argmask_exact.txt; main)
SDKF = set()   # SDK addresses (main): their read extents are not object reads (MW str* read whole words / quadwords)
FEND = {}


def orig_of(a):
    if a not in ORIG:
        try: ORIG[a] = analyse(a, FEND[a] - a) if a in FEND and 0xD0000 <= a < 0x6FF1E4 else None
        except Exception: ORIG[a] = None
    return ORIG[a]


_EXT = {}
def extent(a, k, depth=0):
    """bytes the ORIGINAL function at a writes / reads through argument GPR k: (write end, read end, varying)
    following addresses it passes on to its own callees (3 levels); memcalls included"""
    key = (a, k)
    if key in _EXT: return _EXT[key]
    if a in ARGN and k >= ARGN[a]: return (0, 0, False)   # not an argument of a (exact arity): a stale register
    if depth > 3: return (0, 0, False)
    _EXT[key] = (0, 0, False)   # recursion guard
    o = orig_of(a)
    if not o: return (0, 0, True)
    we = re_ = 0; var = False
    for (bk, bid), off, w, rw in o[0]:
        if bid != k: continue
        if bk == 'p':
            if rw == 'w': we = max(we, off + w)
            else: re_ = max(re_, off + w)
        elif bk == 'pv': var = True
    for cal, j, (bk, bid), off, nb in o[1]:
        if bk == 'p' and bid == k:
            if nb is None: var = True
            elif j == 0: we = max(we, off + nb)
            else: re_ = max(re_, off + nb)
    for x, j, bk, bid, off in o[3]:
        if x in DEALLOC: continue   # operator delete / free on a (conditional) deleting path: not an object write
        if bk == 'p' and bid == k and off >= 0:
            w2, r2, v2 = extent(x, j, depth + 1)
            if w2: we = max(we, off + w2)
            if r2 and x not in SDKF: re_ = max(re_, off + r2)
            var = var or v2
    _EXT[key] = (we, re_, var)
    return _EXT[key]


def compare(fn, f, orig, ocalls, fwd=(), names=None):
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
        # explicit SLUS mem* calls only (GCC turns copy / clear loops into builtin memcpy / memset: coverage check below)
        kn = {'func_0067ECC8': 'memset', 'func_0067EB10': 'memcpy', 'func_0067EBC0': 'memmove'}.get(kk)
        oc = [c for c in ocalls if c[2] == ('p', key[1]) and c[1] == k and c[3] == boff and c[0] == kn] if kn else []
        if oc and all(c[4] is not None and c[4] != n for c in oc):
            rows.append(('memsize', f'arg{key[1]}', f'{kk}(arg{k}) size {n} vs original {",".join(str(c[4]) for c in oc)}', abs(n - oc[0][4]), k == 0))
        elif not oc:
            miss = [b for b in range(boff, boff + min(n, 0x10000)) if b not in ob[key]]
            if miss: unc[key].append((boff, n, 'w' if k == 0 else 'r', 'K', len(miss)))
    # addresses passed to callees: local objects vs the callee's original write extent; argument / global offsets
    # vs what the original passes to the same callee argument
    ofw = collections.defaultdict(set)
    for x, j, bk, bid, off in fwd: ofw[(x, j)].add((bk, bid, off))
    for callee, j, bk, bid, off in f.get('E', []):
        x = L.addr_of(callee, names) if names is not None else None
        if x is None: continue
        if bk == 'l':
            ls = f['L'].get(bid)
            if not ls or ls[0] <= 0: continue
            we, re_, var = extent(x, j)
            if we > ls[0] - off:
                rows.append(('callee-overflow', f'local {bid}', f'func_{x:08X}(a{j}=&{bid}+{off}) writes {we} B (original extent) into a {ls[0]}-byte GCC object'
                             + (' (+indexed)' if var else ''), we - (ls[0] - off), True))
            elif re_ > ls[0] - off and x not in SDKF:
                rows.append(('callee-overread', f'local {bid}', f'func_{x:08X}(a{j}=&{bid}+{off}) reads {re_} B (original extent) from a {ls[0]}-byte GCC object'
                             + (' (+indexed)' if var else ''), re_ - (ls[0] - off), False))
            continue
        o_ = ofw.get((x, j))
        if not o_ or any(c[0] == '?' for c in o_): continue
        if bk in ('p', 'r') or (bk == 'P' and False):
            g = am.get('r') if bk == 'r' else am.get(int(bid))
            if g is None: continue
            cand = {c[2] for c in o_ if c[0] == 'p' and c[1] == g}
            if cand and off not in cand:
                rows.append(('addr-offset', f'arg{g}', f'func_{x:08X}(a{j}) gets arg{g}+{off:#x}; the original passes +{",".join(hex(c) for c in sorted(cand))}',
                             abs(off - min(cand, key=lambda c: abs(c - off))), True))
        elif bk == 'g':
            ga = gaddr(bid, SY)
            if ga is None: continue
            cand = {c[2] for c in o_ if c[0] == 'c'}
            if cand and ga + off not in cand:
                rows.append(('addr-global', bid, f'func_{x:08X}(a{j}) gets {bid}+{off:#x} = {ga + off:#x}; the original passes {",".join(hex(c) for c in sorted(cand))}',
                             abs(ga + off - min(cand, key=lambda c: abs(c - ga - off))), True))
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
    rows += heap_rows(f, fwd, names)
    return rows


ALLOC = {}   # original allocators (main: alloc_set())


def heapcl(cl):
    return cl.startswith(('heap-', 'alloc-', 'array-'))
ARRNEW = {0x539830}   # __construct_new_array(block, ctor, dtor, element size, n)


def heap_rows(f, fwd, names):
    """heap allocations of one decomp function (H records) vs the original function's allocation calls:
    size constants at the allocator a0, element sizes of array new, and what the block receives (own accesses, callees'
    original write extents)"""
    rows = []
    if not f.get('H'): return rows
    osz = collections.Counter(); ocomp = 0; oel = set()
    for x, j, bk, bid, off in fwd:
        if x in ALLOC and j == (1 if ALLOC[x] == 3 else 0):
            if bk == 'n' and ALLOC[x] in (1, 3): osz[off] += 1
            else: ocomp += 1
        elif x in ARRNEW and j == 3 and bk == 'n': oel.add(off)
    dsz = {}
    for hid, callee, sz in f['H']:
        m = re.match(r'c(-?\d+)$', sz); ml = re.match(r'm(-?\d+)\+(-?\d+)$', sz)
        if m:
            n = int(m.group(1)); dsz[hid] = n
            if osz[n] > 0: osz[n] -= 1; continue
            left = sorted(o for o in osz if osz[o] > 0)
            big = [o for o in left if o > n]
            if big: rows.append(('alloc-smaller', f'heap {hid}', f'{callee}({n:#x}); the original allocates {",".join(hex(o) for o in left)}'
                                 + (f' (+{ocomp} computed)' if ocomp else ''), big[0] - n, True))
            elif left: rows.append(('alloc-larger', f'heap {hid}', f'{callee}({n:#x}); the original allocates {",".join(hex(o) for o in left)}', n - left[-1], False))
            elif ocomp: rows.append(('alloc-computed', f'heap {hid}', f'{callee}({n:#x}); the original computes its {ocomp} allocation size(s)', 0, False))
            else: rows.append(('alloc-noorig', f'heap {hid}', f'{callee}({n:#x}); no allocator call in the original function', 0, False))
        elif ml:
            mul = int(ml.group(1)); dl = {v for c_, g, v in f.get('N', []) if g == 3 and (L.addr_of(c_, names) if names is not None else None) in ARRNEW}
            el = oel or dl
            if el and mul not in el and mul < max(el):
                rows.append(('array-elem-smaller', f'heap {hid}', f'{callee}(n*{mul}+{ml.group(2)}); element size {",".join(map(str, sorted(el)))}'
                             + (' (original)' if oel else ' (decomp __construct_new_array)'), max(el) - mul, True))
    for bk, bid, off, size, rw, fl in f['A']:
        if bk == 'h' and bid in dsz and (off + size > dsz[bid] or off < 0):
            rows.append(('heap-self-overflow' if rw == 'w' else 'heap-self-overread', f'heap {bid}',
                         f'{rw} [{off},{off + size}) past the {dsz[bid]}-byte block{" (inlined)" if "i" in fl else ""}', off + size - dsz[bid], rw == 'w'))
    for callee, j, bk, bid, off in sorted(set(f.get('E', []))):   # one row per (callee, gpr, block, offset)
        if bk != 'h' or bid not in dsz: continue
        x = L.addr_of(callee, names) if names is not None else None
        if x is None or x in ALLOC or x in DEALLOC: continue
        we, re_, var = extent(x, j)
        if we > dsz[bid] - off:
            rows.append(('heap-callee-overflow', f'heap {bid}', f'func_{x:08X}(a{j}=block+{off}) writes {we} B (original extent) into the {dsz[bid]}-byte block'
                         + (' (+indexed)' if var else ''), we - (dsz[bid] - off), True))
        elif re_ > dsz[bid] - off and x not in SDKF:
            rows.append(('heap-callee-overread', f'heap {bid}', f'func_{x:08X}(a{j}=block+{off}) reads {re_} B (original extent) from the {dsz[bid]}-byte block',
                         re_ - (dsz[bid] - off), False))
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
    ORIG.update(cache['f']); FEND.update(fend)
    DEALLOC.update(x for x, nm in sdk.items() if re.search(r'free|delete', nm))
    SDKF.update(sdk)
    ap = os.path.join(ABI, 'argmask_exact.txt')
    if os.path.exists(ap):
        for l in open(ap):
            q = l.split()
            if len(q) >= 2 and q[0].startswith('func_') and q[1].isdigit(): ARGN[int(q[0][5:], 16)] = int(q[1])
    ALLOC.update(alloc_set())
    rows = []; nfun = 0; nskip = collections.Counter(); objs_lnk = {l.strip() for l in open(os.path.join(ABI, 'objs.list'))}
    for obj, src, inst, dump, st in units:
        if not dump or not os.path.exists(dump): continue
        for fn, f in load_dump(dump).items():
            a = L.addr_of(fn, names)
            if a is None: nskip['noaddr'] += 1; continue
            if not (0xD0000 <= a < 0x6FF1E4) or a not in fend: nskip['range'] += 1; continue
            o = orig_of(a)
            if o is None: nskip['orig-fail'] += 1; continue
            nfun += 1
            routed = a in rset
            lnk = obj in objs_lnk and not routed
            for cl, base, det, nb, wr in compare(fn, f, o[0], o[1], o[3], names):
                rows.append((cl, f'{a:08X}', fn, base, int(a in exe), 'w' if wr else 'r', nb, 'linked' if lnk else 'routed' if routed else 'calib',
                             os.path.relpath(src, G.SRC) + ('' if not inst else f'#{inst}'), det))
    if '--tsv' not in sys.argv:   # callee write extents per MW argument GPR for the build-time check (layout_check.patch)
        inv = collections.defaultdict(list)
        for nm, x in names.items():
            if re.match(r'^[A-Za-z_]\w*$', nm) and not nm.startswith('_Z') and '__' not in nm: inv[x].append(nm)   # C names (no MW mangling)
        ext_rows = []
        for a in funcs:
            o = orig_of(a) if 0xD0000 <= a < 0x6FF1E4 else None
            if not o: continue
            ks = {bid for (bk, bid), off, w, rw in o[0] if bk == 'p' and rw == 'w'} | {bid for c_, j, (bk, bid), off, nb in o[1] if bk == 'p'} \
                | {bid for x, j, bk, bid, off in o[3] if bk == 'p'}
            ev = [extent(a, k)[0] if k in ks else 0 for k in range(8)]
            ev = [e if e > 4 else 0 for e in ev]   # one word or less: not an aggregate record
            while ev and not ev[-1]: ev.pop()
            if ev: ext_rows.append((a, ev, sorted(inv.get(a, []))))
        with open(os.path.join(ABI, 'layout_extent.txt'), 'w') as fh:
            fh.write('# ADDRESS  W0,W1,..  [NAMES]: bytes the ORIGINAL function writes through MW argument GPR k (a0 = 0; a hidden\n'
                     '# aggregate result is a0), following addresses it passes on (3 levels; operator delete / free excluded);\n'
                     '# extents of one word or less are 0. NAMES = other symbols of the address. tools/audit/layout_audit.py,\n'
                     '# docs/ABI_AUDIT.md section 12; read by the mwret layout check ($MWRET_LAYOUT_EXT, set by gamelink).\n')
            fh.writelines(f'{a:08X} {",".join(map(str, ev))}{"".join(" " + nm for nm in nms)}\n' for a, ev, nms in ext_rows)
    cache['f'] = dict(ORIG)
    pickle.dump(cache, open(cache_p + '.tmp', 'wb')); os.replace(cache_p + '.tmp', cache_p)
    order = ['memcall-overflow', 'local-overflow', 'callee-overflow', 'heap-callee-overflow', 'heap-self-overflow', 'alloc-smaller', 'array-elem-smaller',
             'memsize', 'addr-offset', 'addr-global', 'field-write-beyond', 'field-write', 'global-write',
             'field-read-beyond', 'field-read', 'global-read', 'callee-overread', 'heap-callee-overread', 'heap-self-overread',
             'partial', 'varidx', 'noorig', 'inlined', 'alloc-larger', 'alloc-computed', 'alloc-noorig']
    rows.sort(key=lambda r: (r[7] != 'linked', order.index(r[0]) if r[0] in order else 99, -r[4], r[5] != 'w', r[1]))
    if '--tsv' in sys.argv:
        for r in rows: print('\t'.join(map(str, r)))
        return
    # hand verdicts (build-abi/layout_confirmed.tsv: ADDR  bug|fp  reason) -> status column, force_bin proposals
    # heap rows: build-abi/heap_confirmed.tsv (same format) -> heap_forcebin.txt (b8 patch)
    def verdicts(name):
        v = {}
        cp = os.path.join(ABI, name)
        if os.path.exists(cp):
            for l in open(cp):
                q = l.rstrip('\n').split('\t')
                if len(q) >= 3 and not l.startswith('#'): v[q[0]] = (q[1], q[2])
        return v
    ver = verdicts('layout_confirmed.tsv'); verh = verdicts('heap_confirmed.tsv')
    with open(os.path.join(ABI, 'layout.tsv'), 'w') as fh:
        fh.write('class\taddr\tfunction\tbase\texecuted\trw\tbytes\tform\tsource\tdetail\tverdict\n')
        for r in rows: fh.write('\t'.join(map(str, r)) + '\t' + (verh if heapcl(r[0]) else ver).get(r[1], ('-',))[0] + '\n')
    with open(os.path.join(ABI, 'layout_forcebin.txt'), 'w') as fh:
        fh.write('# ABI audit section 12 (tools/audit/layout_audit.py): decomp layout differs from the original (hand-confirmed,\n'
                 '# build-abi/layout_confirmed.tsv). Translated from the binary, which keeps the original layout. Format: ADDRESS  reason\n')
        done = set()
        for r in rows:
            if r[7] == 'linked' and not heapcl(r[0]) and ver.get(r[1], ('',))[0] == 'bug' and r[1] not in done:
                done.add(r[1]); fh.write(f'{r[1]}  ABI 12: {r[0]} {ver[r[1]][1]}{" (executed)" if r[4] else ""}\n')
    with open(os.path.join(ABI, 'heap_forcebin.txt'), 'w') as fh:
        fh.write('# ABI audit section 13 (tools/audit/layout_audit.py heap_rows): decomp heap block smaller than what the original\n'
                 '# code / its callees put in it (hand-confirmed, build-abi/heap_confirmed.tsv). Translated from the binary. Format: ADDRESS  reason\n')
        done = set()
        for r in rows:
            if r[7] == 'linked' and heapcl(r[0]) and verh.get(r[1], ('',))[0] == 'bug' and r[1] not in done:
                done.add(r[1]); fh.write(f'{r[1]}  ABI 13: {r[0]} {verh[r[1]][1]}{" (executed)" if r[4] else ""}\n')
    c = collections.Counter((r[0], r[7]) for r in rows)
    fset = collections.defaultdict(set)
    for r in rows: fset[(r[0], r[7])].add(r[1])
    print(f'layout_audit: {nfun} decomp functions compared (skipped {dict(nskip)})')
    for cl in order:
        ln = len(fset[(cl, 'linked')]); le = len({x for x in fset[(cl, 'linked')] if int(x, 16) in exe})
        print(f'  {cl:20s} linked functions {ln:5d} (executed {le:4d}); routed {len(fset[(cl, "routed")])}, calib {len(fset[(cl, "calib")])}')


if __name__ == '__main__':
    main()
