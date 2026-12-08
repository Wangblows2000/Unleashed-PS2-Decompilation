#!/usr/bin/env python3
"""Return-value ABI across the translated (mips2c) / native (GCC decomp) boundary (docs/ABI_AUDIT.md section 11).

Views of the value one original function X returns:
  original      SLUS callers after `jal X` read f0 (mips2c f0_read_after on the bin2asm text), v0 (read before written,
                branch conditions included) or hand it back unchanged to their own caller (`jal X .. jr ra` with v0 / f0
                intact, `j X`): pass-through edges carry the callers' evidence to X. Callee side: X's return block writes
                f0 (not consumed there) / v0.
  translated    mips2c callee: f32 iff its asm unit declares f32/float (DECL_FLOAT_RET; bin2asm units declare void),
                u64 iff argmask_eff 'w', else u32 (`return (u32)r_v0`: the f0 local is dropped).
                mips2c caller, per site: f0 iff f0_read_after (else r0 sign-extended, u64 iff the callee keeps 'w');
                tail `j X`: f0 iff the caller itself returns f32. A `jal X .. jr ra` site in an f32 function never
                assigns f0 (f0_read_after stops at the branch): it returns a stale f0.
  native        abidump D ret (definition) / C ret (the caller's declaration): v i l f d S (S = hidden first-argument
                result pointer under mwret, r0 = that pointer).
Linked form = the snapshot link (build-abi/objs.list) with the current routing applied (force_bin.txt, passthru_scan,
fp-bit users -> bin2asm), i.e. what the next gamelink links.
Classes (build-abi/ret_abi.tsv, one row per caller/callee pair):
  1  argmask 'w' dropped for a C/C++ callee: original v0 provenance (is the upper half a sign extension?)
  2  native callers of translated 'w' (u64) callees: declaration width
  3a translated caller -> native callee, 3b native caller -> translated callee, 3c translated -> translated,
  3d stale f0 in an f32 translated function (`jal X .. jr ra`)          float (fr0) vs integer (r0) disagreements
  4  aggregate results (hidden pointer): native S vs original call sites passing a stack result buffer in a0,
     native callers of SDK aliases (built without mwret)
Output also build-abi/fret.txt: original functions that return float (proposed mips2c input, see ret_abi.patch).
usage: . ./env.sh; ~/src/venv/bin/python tools/audit/ret_abi.py"""
import os, re, sys, collections, pickle, bisect, hashlib, subprocess
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE); sys.path.insert(0, os.path.join(PORT, 'tools'))
import abi_link as L
import bin2asm as B
import mips2c as M
ABI = L.ABI
VERSION = '6'   # 6: f0 read in the delay slot of the next branch / call (class 3f)
GPR = r'\b(v0|v1|a[0-3]|t[0-9]|s[0-8]|ra|sp|fp|gp|at|k[01])\b'
STOREM = {'sb', 'sh', 'sw', 'sd', 'sq', 'swl', 'swr', 'sdl', 'sdr', 'swc1', 'sqc2', 'sdc1', 'cache', 'pref'}
NOW = M.NOWRITE | STOREM | {'mtc1', 'ctc1', 'dmtc1', 'teq', 'tne', 'tge', 'tlt', 'jr', 'jalr', 'syscall'}


def gpr_rw(mn, ops):
    """(read set, write set) of GPRs for one parsed instruction (mips2c ops strings)"""
    if not ops: return set(), set()
    if mn in M.BRANCH or mn in NOW or (mn in ('mult', 'multu', 'div', 'divu', 'madd', 'maddu') and len(ops) == 2):
        return set(re.findall(GPR, ' '.join(ops))), set()
    d = re.fullmatch(GPR, ops[0].strip())
    w = {d.group(1)} if d else set()
    rd = set(re.findall(GPR, ' '.join(ops[1:])))
    if mn in ('movn', 'movz'): rd |= w   # conditional move keeps the old value
    if not d: rd |= set(re.findall(GPR, ops[0]))
    return rd, w


def f0_rw(mn, ops):
    """(reads f0, writes f0) with mips2c f0_read_after's operand rules"""
    if mn == 'c1' and ops:
        imm = M.num(ops[0]); return (imm >> 16) & 31 == 0, (imm >> 6) & 31 == 0
    fo = [o for o in ops if re.fullmatch(r'\$?f\d+', o)]
    if not fo: return False, False
    writes = mn not in ('swc1', 'mfc1') and not mn.startswith('c.') and not mn.endswith('a.s')
    reads = fo[1:] if writes else fo
    if mn in ('madda.s', 'mula.s', 'adda.s', 'msuba.s', 'suba.s'): reads = fo
    return 'f0' in [M.F(x) for x in reads], writes and M.F(fo[0]) == 'f0'


def f0_read_lab(body, i):
    """f0 read after the call at body[i] before it is written: 1 = mips2c f0_read_after sees it, 2 = only past a
    label (mips2c stops at labels: the callee f0 is dropped), 3 = only in the delay slot of the next branch / call,
    which runs before that branch takes effect (`jal X; nop; jal Y; mov.s $f12, $f0`: mips2c before b15 stopped at the
    branch), 0 = not read. The next branch ends the scan after its delay slot."""
    seen_lab = False
    for j in range(i + 2, min(len(body), i + 40)):
        kind, mn, ops = body[j]
        if kind == 'label': seen_lab = True; continue
        if kind != 'ins': return 0
        if mn in M.BRANCH:
            d = j + 1
            while d < len(body) and body[d][0] == 'label': d += 1
            return 3 if (d < len(body) and body[d][0] == 'ins' and body[d][1] not in M.BRANCH and f0_rw(body[d][1], body[d][2])[0]) else 0
        r, w = f0_rw(mn, ops)
        if r: return 2 if seen_lab else 1
        if w: return 0
    return 0


def v0_read_after(body, i):
    """first instruction reading v0 after the call at body[i] (after the delay slot) before v0 is written, branch
    conditions included -> its text ('' = not read)"""
    for kind, mn, ops in body[i + 2:i + 40]:
        if kind == 'label': continue
        if kind != 'ins': return ''
        r, w = gpr_rw(mn, ops)
        if 'v0' in r: return (mn + ' ' + ','.join(ops)).strip()
        if 'v0' in w or mn in M.BRANCH: return ''
    return ''


def passthrough(body, i, labels):
    """straight-line path from the call at body[i] to `jr ra` (following unconditional `b` to a label, at most 4):
    -> (v0 intact, f0 intact) at the return, or (False, False) when another branch intervenes"""
    k = i + 2; hops = 0; v0 = f0 = True; n = 0
    while k < len(body) and n < 80:
        n += 1
        kind, mn, ops = body[k]
        if kind != 'ins': k += 1; continue
        if mn == 'jr' and ops and ops[0] == 'ra':
            if k + 1 < len(body) and body[k + 1][0] == 'ins':
                _, w = gpr_rw(body[k + 1][1], body[k + 1][2]); _, fw = f0_rw(body[k + 1][1], body[k + 1][2])
                v0 = v0 and 'v0' not in w; f0 = f0 and not fw
            return v0, f0
        if mn == 'b' and ops and ops[-1] in labels and hops < 4:
            if k + 1 < len(body) and body[k + 1][0] == 'ins':
                _, w = gpr_rw(body[k + 1][1], body[k + 1][2]); _, fw = f0_rw(body[k + 1][1], body[k + 1][2])
                v0 = v0 and 'v0' not in w; f0 = f0 and not fw
            k = labels[ops[-1]] + 1; hops += 1; continue
        if mn in M.BRANCH: return False, False
        _, w = gpr_rw(mn, ops); _, fw = f0_rw(mn, ops)
        if 'v0' in w: v0 = False
        if fw: f0 = False
        if not v0 and not f0: return False, False
        k += 1
    return False, False


def a0_stack(body, i):
    """the call at body[i] passes a stack address in a0 (last a0 write in the block: addiu/daddiu a0, sp|fp, imm)"""
    for j in (i + 1,) + tuple(range(i - 1, max(-1, i - 24), -1)):
        kind, mn, ops = body[j] if 0 <= j < len(body) else ('label', '', [])
        if kind != 'ins' or (j < i and mn in M.BRANCH): return False
        r, w = gpr_rw(mn, ops)
        if 'a0' in w: return mn in ('addiu', 'daddiu') and len(ops) == 3 and ops[1] in ('sp', 'fp')
    return False


def ret_block(body):
    """callee side: every `jr ra` block (label/branch to jr ra + delay slot): f0 written there and not consumed after
    the last write, v0 written there -> (f0 returned in all, f0 in some, v0 in any)"""
    fl = []; vw = False
    for k, (kind, mn, ops) in enumerate(body):
        if kind == 'ins' and mn == 'jr' and ops and ops[0] == 'ra':
            seq = [b for b in body[max(0, k - 24):k + 2]]
            st = 0
            for j in range(len(seq) - 3, -1, -1):
                if seq[j][0] != 'ins' or seq[j][1] in M.BRANCH: st = j + 1; break
            seq = [b for b in seq[st:] if b[0] == 'ins' and b[1] != 'jr']
            fw = False
            for _, mn2, ops2 in seq:
                r, w = f0_rw(mn2, ops2)
                if r: fw = False
                if w: fw = True
                _, gw = gpr_rw(mn2, ops2)
                if 'v0' in gw: vw = True
            fl.append(fw)
    return (bool(fl) and all(fl)), any(fl), vw


W64OP = {'ld', 'lq', 'dsll', 'dsll32', 'dsrl', 'dsrl32', 'dsra', 'dsra32', 'dsllv', 'dsrlv', 'dsrav', 'dadd', 'dsub',
         'dsubu', 'dmult', 'ddiv', 'pcpyld', 'pcpyud', 'qmfc2', 'dmfc1'}
LOGIC = {'or', 'and', 'xor', 'nor', 'ori', 'andi', 'xori', 'daddu', 'daddiu', 'movn', 'movz'}
def v0_prov(x):
    """provenance of v0 at the original function's returns: '32' (every return value is a sign-extended 32-bit
    result), '64' (a 64-bit operation feeds it), 'callee:ADDR' (another call's v0), '?'"""
    try: body = M.parse(B.asm_text(x))[0][1]
    except Exception: return '?'
    out = set()
    for k, (kind, mn, ops) in enumerate(body):
        if not (kind == 'ins' and mn == 'jr' and ops and ops[0] == 'ra'): continue
        seq = [b for b in body[max(0, k - 40):k] if b[0] == 'ins'] + \
              ([body[k + 1]] if k + 1 < len(body) and body[k + 1][0] == 'ins' else [])   # delay slot runs before the return
        def prov(reg, n, depth=0):
            if reg == 'zero': return '32'
            for j in range(n - 1, -1, -1):
                mn2, ops2 = seq[j][1], seq[j][2]
                if mn2 == 'jal' and reg == 'v0': return 'callee:' + ops2[0][5:]
                if mn2 in ('jal', 'jalr') and reg in M.SAVED: continue   # callee-saved across the call
                if mn2 in M.BRANCH: return '?'
                _, w = gpr_rw(mn2, ops2)
                if reg in w:
                    if mn2 in W64OP: return '64'
                    if mn2 in LOGIC and depth < 8:
                        src = [o for o in ops2[1:] if re.fullmatch(GPR, o)]   # zero / immediates keep the width
                        ps = {prov(r, j, depth + 1) for r in src}
                        return '64' if '64' in ps else (ps.pop() if len(ps) == 1 else '?') if ps else '32'
                    return '32'
            return '?'
        out.add(prov('v0', len(seq)))
    return '64' if '64' in out else out.pop() if len(out) == 1 else ','.join(sorted(out)) or '?'


def scan(funcs):
    """original call sites and callee-side return evidence for every function (cached on funcaddrs + VERSION)"""
    key = hashlib.sha1((open(os.path.join(ABI, 'funcaddrs.txt')).read() + VERSION).encode()).hexdigest()   # bump VERSION on scan changes
    cp = os.path.join(ABI, 'ret_sites.pickle')
    if os.path.exists(cp):
        c = pickle.load(open(cp, 'rb'))
        if c.get('key') == key: return c['sites'], c['body']
    sites = []; body_ev = {}
    for k, a in enumerate(funcs):
        e = funcs[k + 1] if k + 1 < len(funcs) else a + 4
        if not (0xD0000 <= a < 0x6FF1E4) or e - a > 0x10000 or e <= a: continue
        try: body = M.parse(B.asm_text(a, e - a))[0][1]
        except Exception: continue
        labels = {b[1]: j for j, b in enumerate(body) if b[0] == 'label'}
        body_ev[a] = ret_block(body)
        jt = any(b[0] == 'ins' and b[1] == 'jr' and b[2] and b[2][0] != 'ra' for b in body)   # mips2c labels every insn
        for i, (kind, mn, ops) in enumerate(body):
            if kind != 'ins' or mn not in ('jal', 'j') or not ops or not ops[0].startswith('func_'): continue
            x = int(ops[0][5:], 16)
            if mn == 'j':
                sites.append((a, x, 'j', 0, '', True, True, False, jt)); continue
            pv, pf = passthrough(body, i, labels)
            sites.append((a, x, 'jal', f0_read_lab(body, i), v0_read_after(body, i), pv, pf, a0_stack(body, i), jt))
    pickle.dump({'key': key, 'sites': sites, 'body': body_ev}, open(cp + '.tmp', 'wb')); os.replace(cp + '.tmp', cp)
    return sites, body_ev


def evidence(sites, body_ev):
    """-> {X: set of kinds}: 'f' callers read f0, 'v' callers read v0, via pass-through chains; 'bf' callee body"""
    ev = collections.defaultdict(set); passf = collections.defaultdict(set); passv = collections.defaultdict(set)
    for f, x, k, rf, rv, pv, pf, _, _ in sites:
        if rf: ev[x].add('f')
        if rv: ev[x].add('v')
        if pv: passv[f].add(x)
        if pf: passf[f].add(x)
    changed = True
    while changed:
        changed = False
        for f in list(ev):
            for kd, edges in (('f', passf), ('v', passv)):
                if kd in ev[f]:
                    for x in edges.get(f, ()):
                        if kd not in ev[x]: ev[x].add(kd); changed = True
    for a, (fall, fsome, vw) in body_ev.items():
        if fall and not vw: ev[a].add('bf')
    return ev


_GCC = {}
def gcc_ret(obj, sym, reg):
    """GCC object: after the function's last call, is `reg` (r0 / fr0) written before rts? -> accidental (the
    last callee's value survives, works by accident) / garbage (written or no call) / ?"""
    k = (obj, sym, reg)
    if k in _GCC: return _GCC[k]
    d = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', obj], capture_output=True, text=True).stdout
    m = re.search(r'<_' + re.escape(sym) + r'>:\n(.*?)(?:\n\n|\Z)', d, re.S)
    r = '?'
    if m:
        ins = [l.split('\t', 1)[1].strip() for l in m.group(1).splitlines() if '\t' in l]
        last = max([n for n, t in enumerate(ins) if re.match(r'(jsr|bsr|bsrf|jmp|braf)\b', t)], default=None)
        if last is None: r = 'garbage'
        else:
            r = 'accidental'
            for t in ins[last + 2:]:
                op = t.split('!')[0].split(None, 1)   # objdump `! constant` comment
                if len(op) < 2: continue
                dst = op[1].split(',')[-1].strip()
                if op[0].startswith(('cmp', 'tst', 'fcmp')) or '@' in dst: continue
                if dst == reg or (reg == 'fr0' and dst == 'dr0'): r = 'garbage'; break
    _GCC[k] = r
    return r
def hidden_ok(x):
    """original x takes a hidden result pointer in a0: stores through a0 (or its copy) in its body"""
    try: body = M.parse(B.asm_text(x))[0][1]
    except Exception: return None
    cp = {'a0'} | {o[0] for k, mn, o in body if k == 'ins' and mn in ('daddu', 'or', 'addu') and len(o) == 3 and o[1] == 'a0' and o[2] == 'zero'}
    dv = cp | {o[0] for k, mn, o in body if k == 'ins' and mn in ('addiu', 'daddiu') and len(o) == 3 and o[1] == 'a0'}   # a0+imm (0x54B7D0)
    if any(k == 'ins' and mn in STOREM and len(o) > 1 and any(o[1].endswith(f'({r})') for r in dv) for k, mn, o in body): return True
    if any(k == 'ins' and mn in ('daddu', 'or', 'addu') and len(o) == 3 and o[0] == 'a0' and o[1] in cp - {'a0'} and o[2] == 'zero'
           for k, mn, o in body): return True   # a saved copy is forwarded as a0 to a later call (0x190210)
    for k, mn, o in body:   # forwarded: a0 still the incoming pointer at the first call / tail jump (delay slot included)
        if k != 'ins': continue
        if mn in ('jal', 'j', 'jalr', 'jr') and not (mn == 'jr' and o and o[0] == 'ra'): return True
        if 'a0' in gpr_rw(mn, o)[1]: return False
    return False


def routed(by_addr):
    import sig_short as SS
    import gamelink as G
    fb, pts = SS.routed()
    G.FPB_PATH = os.path.join(ABI, 'fpbit_users.pickle')
    fpb = G.fpbit_users(by_addr)
    return set(fb) | pts | fpb, set(fb), pts, fpb


def asm_rets(path):
    """asm unit -> {function name: 'f' | 'i'} from its `extern "C" asm TYPE name(` declarations"""
    out = {}
    try: t = open(path, errors='replace').read()
    except OSError: return out
    for m in re.finditer(r'^extern "C" asm\s+([\w\s\*]+?)\s*\b(\w+)\s*\(', t, re.M):
        out[m.group(2)] = 'f' if m.group(1).strip() in ('f32', 'float') else 'i'
    return out


def load_exec():
    """executed functions (DMA agent coverage, build-mem/hot_boot1_final.txt): original addresses"""
    p = os.path.join(PORT, 'build-mem', 'hot_boot1_final.txt'); out = set(); names = L.load_names()
    if os.path.exists(p):
        for l in open(p):
            s = l.strip(); s = s[1:] if s.startswith('_') else s   # SH ELF leading underscore
            a = L.addr_of(s, names)
            if a is not None: out.add(a)
    return out


def main():
    import gamelink as G
    lk = L.Link()
    funcs = sorted(int(l.split()[0], 16) for l in open(os.path.join(ABI, 'funcaddrs.txt')) if l.strip())
    sites, body_ev = scan(funcs)
    ev = evidence(sites, body_ev)
    by_addr, names, sdk = G.index()
    rset, fbset, pts, fpb = routed(by_addr)
    wret = {int(l.split()[0][5:], 16) for l in open(os.path.join(ABI, 'argmask_w.txt')) if l.rstrip().endswith(' w')}
    weff = {int(l.split()[0][5:], 16) for l in open(os.path.join(ABI, 'argmask_eff.txt')) if l.rstrip().endswith(' w')}
    exe = load_exec()
    # linked form after routing: ('bin'|'asm', ret) translated, ('decomp', D ret, obj, sym), ('sdk', name)
    form = {}
    for o in lk.objs:
        k = lk.kind(o)
        if k == 'translated':
            ar = asm_rets(lk.units.get(o, ('',))[0]) if '/obj/bin2asm/' not in o else {}
            for x in lk.unit_addrs(o):
                r = 'i'
                for nm_, rr in ar.items():
                    if L.addr_of(nm_, lk.names) == x or len(ar) == 1: r = rr
                form.setdefault(x, ('bin' if '/obj/bin2asm/' in o else 'asm', r, o, None))
        elif k == 'decomp':
            defd = {n[1:] for t, n in (lk.nmc.get(o) or (0, []))[1] if t in 'TW'}
            for sy, dd in lk.dump(o)['D'].items():
                x = L.addr_of(sy, lk.names)
                if x is not None and sy in defd and not sy.startswith('_ZZ'): form.setdefault(x, ('decomp', dd[1], o, sy))
    for x in list(form):
        if x in rset and form[x][0] == 'decomp': form[x] = ('bin', 'i', None, None)
    for x, n in sdk.items(): form[x] = ('sdk', '?', None, n)
    def tret(x):   # translated callee's C return
        f = form.get(x)
        if not f or f[0] not in ('bin', 'asm'): return None
        return 'f' if f[1] == 'f' else 'l' if x in weff else 'i'
    fret = sorted(x for x, e in ev.items() if ('f' in e or 'bf' in e) and 'v' not in e and 0xD0000 <= x < 0x6FF1E4)
    fset = set(fret)
    def fl_post(x): return x in fset or tret(x) == 'f'   # translated callee returns f32 after ret_abi.patch
    def nat_ret(x):   # what the linked decomp code for address x returns: wrappers (stubs.c) return the object
        s2, o2 = lk.resolve(f'func_{x:08X}')
        if o2 == 'stub:wrapper' or (s2 != f'func_{x:08X}' and s2.startswith('__mw')): return 'i', s2, None
        f = form.get(x)
        return (f[1], f[3], f[2]) if f and f[0] == 'decomp' else (None, None, None)
    rows = []
    def add(cls, caller, cform, callee, view_c, view_e, n, detail, fix, post):
        rows.append((cls, f'{caller:08X}' if isinstance(caller, int) else caller, cform, f'{callee:08X}',
                     (form.get(callee) or ('-',))[0], view_c, view_e, n,
                     int((isinstance(caller, int) and caller in exe) or callee in exe), detail, fix, post))
    # ---- class 1: 'w' dropped for C/C++ callees: is the original upper half more than a sign extension?
    for x in sorted(wret - weff):
        f = form.get(x, ('-', '?', None, None)); pv = v0_prov(x)
        real = pv == '64'
        add('1', '-', '-', x, 'u64 (argmask w)', f'{f[0]}:{f[1]}', 0, f'w dropped (C/C++ callee); original v0 = {pv}',
            'force_bin' if real else '-', 'truncates a real upper half' if real else 'ok (sign extension of the low word)')
    # ---- native callers (decomp C records) of translated / SDK callees: classes 2, 3b, 4
    nat_calls = collections.defaultdict(list)
    for o in lk.objs:
        if lk.kind(o) != 'decomp': continue
        if any(x in rset for x in lk.unit_addrs(o)): continue   # unit itself now translated from the binary
        for caller, callee, ret, args, nproto, va, defd in lk.dump(o)['C']:
            if callee == '*' or defd: continue
            x = L.addr_of(callee, lk.names)
            if x is None: continue
            nat_calls[(o, caller, x, ret)].append(args)
    hid_cache = {}
    for (o, caller, x, ret), al in sorted(nat_calls.items(), key=lambda t: (t[0][2], t[0][1])):
        ca = L.addr_of(caller, lk.names); cl = ca if ca is not None else caller
        t = tret(x); f = form.get(x)
        if t is not None:
            if x in weff and ret != 'v':
                ok = ret in ('l', 'i')
                add('2', cl, 'decomp', x, f'native:{ret}', 'translated:u64', len(al),
                    {'l': 'r0:r1, full value', 'i': 'low word only (declared 32-bit)', 'd': 'reads dr0', 'f': 'reads fr0'}.get(ret, ret),
                    '-' if ok else 'force_bin caller', 'ok' if ok else 'mismatch')
            ev_x = ",".join(sorted(ev.get(x, set()))) or "-"
            if ret == 'f' and t != 'f':
                add('3b', cl, 'decomp', x, 'native:f (fr0)', f'translated:{t}', len(al),
                    f'translated callee returns u32: f0 dropped, fr0 undefined; original evidence {ev_x}',
                    'fret' if x in fset else 'review', 'fixed by fret' if x in fset else 'open')
            elif ret in ('i', 'l', 'S') and fl_post(x):
                add('3b', cl, 'decomp', x, f'native:{ret} (r0)', 'translated:f32' + ('' if t == 'f' else ' after fret'), len(al),
                    f'native caller reads r0 of an f32 function; original evidence {ev_x}', 'force_bin caller', 'open')
            elif ret == 'd' or (ret == 'l' and t == 'i'):
                add('3b', cl, 'decomp', x, f'native:{ret}', f'translated:{t}', len(al), 'expects dr0' if ret == 'd' else 'expects r0:r1, translated u32',
                    'force_bin caller', 'open')
            if ret == 'S':
                if x not in hid_cache: hid_cache[x] = hidden_ok(x)
                if hid_cache[x] is False:
                    add('4', cl, 'decomp', x, 'native:S (r4 = result)', 'translated', len(al),
                        'original body neither stores through a0 nor forwards it', 'review', 'open')
        elif f and f[0] == 'sdk' and ret == 'S':
            add('4', cl, 'decomp', x, 'native:S (mwret r4)', f'sdk:{f[3]} (no mwret)', len(al), 'SDK alias built without mwret', 'review', 'open')
    # ---- translated callers (original sites of functions linked translated): classes 3a, 3c, 3d, 4
    pair = collections.defaultdict(list)
    for s_ in sites:
        fF = form.get(s_[0])
        if fF and fF[0] in ('bin', 'asm'): pair[(s_[0], s_[1], s_[2])].append(s_)
    for (F, x, kd), ss in sorted(pair.items()):
        fx = form.get(x)
        if not fx: continue
        F_now = tret(F) == 'f'; F_post = fl_post(F)
        if kd == 'j': reads = {'fpass'} if F_post else {'v'} if 'v' in ev.get(F, ()) else set()   # tail: F's callers decide
        else:
            reads = set()
            for s_ in ss:
                if s_[3]: reads.add('f')
                if s_[4]: reads.add('v' if s_[4] != 'daddu v1,v0,zero' else 'v1copy')
                if s_[6] and F_post and not s_[3]: reads.add('fpass')
                elif s_[5] and 'v' in ev.get(F, ()): reads.add('v')   # F hands v0 back and its callers read it
        lost = [s_ for s_ in ss if kd == 'jal' and (s_[3] == 2 or (s_[3] == 1 and s_[8]))]
        if lost:
            add('3e', F, 'translated', x, 'reads fr0', f'{fx[0]}:{fx[1] if fx[0] != "bin" else tret(x)}', len(lost),
                'f0 read after the call only past a label' + (' (jump-table function: mips2c labels every instruction)' if lost[0][8] else '')
                + ': mips2c f0_read_after stops at labels, the callee f0 is dropped and a stale f0 is read',
                'mips2c f0_read_after passes labels', 'fixed by patch')
        dsl = [s_ for s_ in ss if kd == 'jal' and s_[3] == 3]
        if dsl:   # mips2c b15 f0_read_after reads the next delay slot (f0_use); before, the call was typed u32 (stale f0)
            add('3f', F, 'translated', x, 'reads fr0 in a later delay slot', f'{fx[0]}:{fx[1] if fx[0] != "bin" else tret(x)}', len(dsl),
                'f0 read only in the delay slot of the next branch / call (runs before it): mips2c typed the call u32',
                'mips2c f0_read_after reads the delay slot (b15)', 'fixed by patch' if hasattr(M, 'f0_use') else 'open')
        if 'fpass' in reads and F_now:
            add('3d', F, 'translated:f32', x, 'returns the callee f0', f'{fx[0]}:{fx[1]}', len(ss),
                'jal/j X then jr ra with f0 intact in an f32 translation: mips2c never assigns f0 from the call',
                'fret (mips2c f0_pass_after)', 'fixed by fret')
        if fx[0] == 'decomp':
            er, sym, obj = nat_ret(x)
            if er is None: continue
            fr = reads & {'f', 'fpass'}
            if fr and er != 'f':
                g = gcc_ret(obj, sym, 'fr0') if obj else '?'
                add('3a', F, 'translated', x, 'reads fr0', f'decomp:{er}', len(ss),
                    f'decomp {sym} returns {"void" if er == "v" else er}; GCC fr0 {g}; original evidence {",".join(sorted(ev.get(x, set()))) or "-"}',
                    'force_bin callee', 'open' if g != 'accidental' else 'accidental')
            if 'v' in reads and er in ('f', 'v'):
                g = gcc_ret(obj, sym, 'r0') if obj else '?'
                add('3a', F, 'translated', x, 'reads r0', f'decomp:{er}', len(ss),
                    f'decomp {sym} {"returns float (fr0)" if er == "f" else "declares void"}; GCC r0 {g}; first use: '
                    + '; '.join(sorted({s_[4] for s_ in ss if s_[4]}))[:80], 'force_bin callee', 'open' if er == 'f' or g != 'accidental' else 'accidental')
            if er == 'S' and kd == 'jal':
                if x not in hid_cache: hid_cache[x] = hidden_ok(x)
                if hid_cache[x] is False:
                    add('4', F, 'translated', x, 'a0 = first argument', 'decomp:S (r4 = result)', len(ss),
                        'native expects the hidden result pointer in r4; the original body stores no result through a0', 'force_bin callee', 'open')
        elif fx[0] in ('bin', 'asm'):
            if reads & {'f', 'fpass'} and not (tret(x) == 'f'):
                add('3c', F, 'translated', x, 'reads fr0', f'{fx[0]}:{tret(x)}', len(ss),
                    f'translated callee returns u32 (f0 dropped); original evidence {",".join(sorted(ev.get(x, set()))) or "-"}',
                    'fret' if x in fset else 'review', 'fixed by fret' if x in fset else 'open')
            if 'v' in reads and fl_post(x):
                add('3c', F, 'translated', x, 'reads r0', f'{fx[0]}:f32' + ('' if tret(x) == 'f' else ' after fret'), len(ss),
                    'caller reads v0 of an f32 function', 'review', 'open')
    with open(os.path.join(ABI, 'fret.txt'), 'w') as fh:
        fh.write('# Original functions returning float in f0 (tools/audit/ret_abi.py, docs/ABI_AUDIT.md section 11): an original\n'
                 '# caller reads f0 after the call (f, also through `jal X .. jr ra` / `j X` pass-through) or every return block\n'
                 '# leaves an unconsumed f0 (bf); no caller reads v0. mips2c defines these with an f32 return. Format: func_ADDR evidence\n')
        for x in fret: fh.write(f'func_{x:08X} {",".join(sorted(ev[x]))}\n')
    with open(os.path.join(ABI, 'ret_abi.tsv'), 'w') as fh:
        fh.write('class\tcaller\tcaller_form\tcallee\tcallee_form\tcaller_view\tcallee_view\tsites\texecuted\tdetail\tfix\tstatus\n')
        for r in sorted(rows, key=lambda r: (r[0], -r[8], r[3], r[1])): fh.write('\t'.join(map(str, r)) + '\n')
    fb_prop = sorted({r[3] for r in rows if r[10] == 'force_bin callee' and r[11] == 'open'} |
                     {r[3] for r in rows if r[0] == '1' and r[10] == 'force_bin'} |
                     {r[1] for r in rows if r[10] == 'force_bin caller' and r[11] in ('open', 'mismatch') and r[2] == 'decomp'})
    with open(os.path.join(ABI, 'ret_abi_forcebin.txt'), 'w') as fh:
        fh.write('# ABI audit section 11 (tools/audit/ret_abi.py): decomp return type disagrees with what the original callers read\n'
                 '# (void / int / float / 32-bit long). Translated from the binary (with src/game/fret.txt). Format: ADDRESS  reason\n')
        for a in fb_prop:
            rr = [r for r in rows if r[3] == a and r[10] in ('force_bin', 'force_bin callee')]
            if rr:
                fh.write(f'{a}  ABI 11: {rr[0][0]} {rr[0][6]} vs caller {rr[0][5]} ({len(rr)} callers{", executed" if any(r[8] for r in rr) else ""})\n')
                continue
            rr = [r for r in rows if r[1] == a and r[10] == 'force_bin caller']
            fh.write(f'{a}  ABI 11: {rr[0][0]} decomp caller reads {rr[0][5]} of {rr[0][3]} ({rr[0][6]}){" executed" if any(r[8] for r in rr) else ""}\n')
    c = collections.Counter(r[0] for r in rows); ce = collections.Counter(r[0] for r in rows if r[8])
    st = collections.Counter((r[0], r[11]) for r in rows)
    mixed = sum(1 for x, e in ev.items() if 'f' in e and 'v' in e)
    tr_f = [x for x in fret if (form.get(x) or ('-',))[0] in ('bin', 'asm') and tret(x) != 'f']
    print(f'ret_abi: {len(sites)} original call sites; float-returning functions {len(fret)} (mixed f/v evidence {mixed}); '
          f'linked translated without f32 return {len(tr_f)} ({sum(1 for x in tr_f if x in exe)} executed)')
    print('  rows per class: ' + ', '.join(f'{k} {c[k]} ({ce[k]} executed)' for k in sorted(c)))
    print('  status: ' + ', '.join(f'{k[0]}/{k[1]} {v}' for k, v in sorted(st.items())))
    print(f'  force_bin proposals {len(fb_prop)} -> build-abi/ret_abi_forcebin.txt; routed: force_bin {len(fbset)}, passthru {len(pts)}, '
          f'fp-bit {len(fpb)}; w rows {len(wret)}, kept {len(weff)}')

if __name__ == '__main__':
    main()
