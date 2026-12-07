#!/usr/bin/env python3
"""Build-time VU1 microcode -> C translator (no runtime interpretation).

  vu1c.py [--chunks build/vu1/chunks.json] [--out build/vu1/gen] [--entries entries.txt] [--files N]

One C function per unique MPG upload chunk (chunks.json from vu1_extract.py):
    int vu1c_<id>(dc_vu1_t *v, uint32_t pc)   pc = absolute micro address (instruction index) to run from
returns  >=0 : absolute pc where control left the chunk (dispatcher continues there)
         -1  : E-bit end reached        -2 : entry/JR target is not a known label (v->miss_pc)
Pipeline model (see docs/VU1.md): one pair per cycle, no vf/vi interlock stalls (results appear immediately),
MAC/clip flags resolved statically per reader to the latest writer completed >=4 cycles earlier (path-sensitive),
Q/P immediate unless a path reads Q while a DIV/SQRT/RSQRT is in flight (software-pipelined loops): that chunk gets a
cycle counter + pending-Q model.  Lower ops read pre-pair register state (ordering/snapshots).  4x4 MULA/MADDA/MADD
chains become dc_ftrv() (SH-4 FTRV).  Output is deterministic.
entries.txt (optional): lines "<chunkid> <abs entry pc>" adding MSCAL entry labels discovered at runtime (miss log).
"""
import argparse, json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from vu1dec import *
from vu1flow import *

LN = 'xyzw'
VU0, MASK, PFX = False, '0x3FF', 'vu1c'   # --vu0: VU0 micro mode (data memory mask 0xFF, dc_vu0_data, vu0c_ prefix)
TRACE = bool(os.environ.get('VU1C_TRACE'))
NOPP = decode_pair(0x8000033C, 0x000002FF)
EFU = ('esadd', 'ersadd', 'eleng', 'erleng', 'eatanxy', 'eatanxz', 'esum', 'esqrt', 'ersqrt', 'ercpr', 'esin', 'eatan', 'eexp')
UNSUP = ('rnext', 'rget', 'rinit', 'rxor', 'fseq', 'fsset', 'fsand', 'fsor', '?')


def flit(x):
    t = '%.9g' % x
    if '.' not in t and 'e' not in t: t += '.0'
    return t + 'f'


def lanes(d):
    return [c for c in range(4) if d & (8 >> c)]


def up_rw(u):
    r = set(); w = set(); op = u['op']
    if op in ('nop', '?'): return r, w
    if op in ('itof', 'ftoi', 'abs'): r.add(u['fs']); w.add(u['ft'])
    elif op == 'clip': r.update((u['fs'], u['ft']))
    else:
        r.add(u['fs'])
        if u['src2'] == 'ft' or u['src2'].startswith('bc'): r.add(u['ft'])
        if not u.get('acc'): w.add(u['fd'])
    w.discard(0)
    return r, w


def lo_rw(l):
    r = set(); w = set(); op = l['op']
    if op in ('move', 'mr32'): r.add(l['fs']); w.add(l['ft'])
    elif op in ('lq', 'lqi', 'lqd', 'mfir', 'mfp'): w.add(l['ft'])
    elif op in ('sq', 'sqi', 'sqd', 'mtir'): r.add(l['fs'])
    elif op in ('div', 'rsqrt'): r.update((l['fs'], l['ft']))
    elif op == 'sqrt': r.add(l['ft'])
    elif op in EFU: r.add(l['fs'])
    w.discard(0)
    return r, w


class Gen:
    def __init__(s, cid, base, pairs, n, entries):
        s.id = cid; s.base = base; s.n = n; s.P = pairs
        s.F = Flow(pairs, n)
        s.labels = set(s.F.labels) | {e - base for e in entries if 0 <= e - base < n}
        s.errors = []; s.stats = dict(ftrv=0, snap=0, dynq=0, swap=0)
        s.rm = {}
        s.analyse()

    # ------------------------------------------------------------ analysis
    def readers(s, pred):
        out = []
        for i in range(s.n):
            if pred(s.P[i]):
                out.append((i, -2))
                if i > 0 and (i, i - 1) in s.F.succ and s.P[i - 1]['lo']['op'] in BR: out.append((i, i - 1))
        return out

    def inflight(s, node, lat, wq, cap, key):
        seen = set()
        if wq and s.P[node[0]]['lo']['op'] == wq: return False
        def dfs(nd, d):
            if d > cap or (nd, d) in seen: return False
            seen.add((nd, d))
            for p in s.F.pred.get(nd, []):
                pp = s.P[p[0]]
                if wq and pp['lo']['op'] == wq: continue
                w = lat.get(key(pp), 0)
                if w and d + 1 < w: return True
                if dfs(p, d + 1): return True
            return False
        return dfs(node, 0)

    def analyse(s):
        P = s.P; n = s.n
        for i in range(n):
            for sl in ('up', 'lo'):
                if P[i][sl]['op'] in UNSUP: s.errors.append('unsupported %s %s at %d' % (sl, P[i][sl]['op'], i))
            if P[i]['e'] and P[i]['lo']['op'] in BR: s.errors.append('E+branch at %d' % i)
            if P[i]['lo']['op'] in BR and P[i + 1]['lo']['op'] in BR: s.errors.append('branch in delay slot at %d' % i)
        s.macsrc = {}; s.macw = set()
        rd = s.readers(lambda p: p['lo']['op'] in MACR)
        if rd:
            s.macsrc = s.F.sources(lambda p: 4 if writes_mac(p) else 0, 4, rd)
            for k, v in s.macsrc.items():
                if len(v) != 1: s.errors.append('mac reader %s sources %s' % (k, sorted(v)))
                s.macw |= {x for x in v if x >= 0}
        ents = {0} | {i + 2 for i in range(n) if P[i]['e']} | {e - s.base for e in ()}
        for (r, _), v in s.macsrc.items():
            if any(0 <= r - e <= 3 for e in ents): s.errors.append('mac reader %d within 3 pairs of an entry (needs entry state)' % r)
        s.macentry = any(ENTRY in v for v in s.macsrc.values())
        s.dynq = False
        for node in s.readers(lambda p: p['up'].get('src2') == 'q'):
            if s.inflight(node, QW, 'waitq', 13, lambda p: p['lo']['op']): s.dynq = True
        s.stats['dynq'] = int(s.dynq)
        for node in s.readers(lambda p: p['lo']['op'] == 'mfp'):
            if s.inflight(node, PW, 'waitp', 54, lambda p: p['lo']['op']): s.errors.append('premature P read %s' % (node,))
        for node in s.readers(lambda p: p['lo']['op'] in CLIPR):
            if s.inflight(node, {'clip': 4}, None, 4, lambda p: 'clip' if p['up']['op'] == 'clip' else ''): s.errors.append('premature clip read %s' % (node,))

    # ------------------------------------------------------------ small helpers
    def vf(s, r, c):
        return '%s[%d]' % (s.rm.get(r, 'f%d' % r), c)

    def used_regs(s):
        rd = set(); wr = set()
        for i in range(s.n + 3):
            p = s.P[i]; a, b = up_rw(p['up']); rd |= a; wr |= b
            if p['lo']['op'] != 'loi':
                a, b = lo_rw(p['lo']); rd |= a; wr |= b
        return rd | wr, wr

    def acc_dead_after(s, k):
        """ACC value dead if next ACC-touching op (linear scan) overwrites it fully, or program ends, before any read."""
        for j in range(k, s.n + 3):
            p = s.P[j]; u = p['up']
            if u['op'] in ('madd', 'msub') and not u.get('acc'): return False
            if u['op'] in ('madd', 'msub') and u.get('acc'): return False
            if u['op'] in ('opmsub',): return False
            if u.get('acc') and u['op'] in ('mul', 'add', 'sub') and u['dest'] == 15: return True
            if p['lo']['op'] in BR: return False
            if p['e']: return True
        return True

    # ------------------------------------------------------------ upper op
    def blk(s, decl, body):
        return ['{ ' + decl] + ['  ' + b for b in body] + ['}']

    def upper(s, i):
        u = s.P[i]['up']; op = u['op']; ds = lanes(u['dest'])
        if op in ('nop', '?'): return []
        if op in ('abs', 'itof', 'ftoi'):
            if not u['ft']: return []
            body = []
            for c in ds:
                a = s.vf(u['fs'], c)
                if op == 'abs': e = 'fabsf(%s)' % a
                elif op == 'itof': e = '(float)(int32_t)vu_f2u(%s) * %s' % (a, flit(1.0 / (1 << u['shift'])))
                else: e = 'vu_ftoi(%s, %s)' % (a, flit(float(1 << u['shift'])))
                body.append('t%d = %s;' % (c, e))
            body += ['f%d[%d] = t%d;' % (u['ft'], c, c) for c in ds]
            return s.blk('float ' + ', '.join('t%d' % c for c in ds) + ';', body)
        if op == 'clip':
            fs, ft = u['fs'], u['ft']
            e = ' | '.join('((%s %s w_) << %d)' % (s.vf(fs, k // 2), '>' if k % 2 == 0 else '< -', k) for k in range(6))
            return ['{ float w_ = fabsf(%s); clip = ((clip << 6) | %s) & 0xFFFFFFu; }' % (s.vf(ft, 3), e)]
        acc = bool(u.get('acc')); k = u.get('src2')
        decl = []; body = []
        if op in ('opmula', 'opmsub'):
            ds = [0, 1, 2]; fs, ft = u['fs'], u['ft']
            pr = [(1, 2), (2, 0), (0, 1)]
            for c in ds:
                a, b = pr[c]
                m = '%s * %s' % (s.vf(fs, a), s.vf(ft, b))
                body.append('t%d = %s;' % (c, m if op == 'opmula' else 'acc[%d] - %s' % (c, m)))
        else:
            if k.startswith('bc'):
                decl.append('float b = %s;' % s.vf(u['ft'], LN.index(k[2])))
            for c in ds:
                a = s.vf(u['fs'], c)
                b = s.vf(u['ft'], c) if k == 'ft' else ('b' if k.startswith('bc') else ('ii' if k == 'i' else 'q'))
                e = {'add': '%s + %s', 'sub': '%s - %s', 'mul': '%s * %s'}.get(op)
                if e: e = e % (a, b)
                elif op == 'max': e = '(%s > %s ? %s : %s)' % (a, b, a, b)
                elif op == 'mini': e = '(%s < %s ? %s : %s)' % (a, b, a, b)
                elif op == 'madd': e = 'acc[%d] + %s * %s' % (c, a, b)
                elif op == 'msub': e = 'acc[%d] - %s * %s' % (c, a, b)
                body.append('t%d = %s;' % (c, e))
        if not acc and not u['fd'] and i not in s.macw: return []
        if s.dynq and k == 'q': body.insert(0, 'QUPD();')
        mask = sum(8 >> c for c in ds)
        if i in s.macw: body.append('mac_%d = vu_mac4(%s, %d);' % (i, ', '.join('t%d' % c if c in ds else '0.0f' for c in range(4)), mask))
        if acc: body += ['acc[%d] = t%d;' % (c, c) for c in ds]
        elif u['fd']: body += ['f%d[%d] = t%d;' % (u['fd'], c, c) for c in ds]
        return s.blk(' '.join(decl + ['float ' + ', '.join('t%d' % c for c in ds) + ';']), body)

    # ------------------------------------------------------------ lower op
    def mem(s, base_expr, imm=0):
        return 'm[(%s + %d) & %s]' % (base_expr, imm, MASK) if imm else 'm[%s & %s]' % (base_expr, MASK)

    def lower(s, i, ctx):
        p = s.P[i]; l = p['lo']; op = l['op']; ds = lanes(l.get('dest', 0)); L = []
        ft, fs, fd = l.get('ft', 0), l.get('fs', 0), l.get('fd', 0)
        vi = lambda r: 'vi[%d]' % r
        def setvi(r, e):
            return ['vi[%d] = (%s) & 0xFFFF;' % (r, e)] if r else []
        def mac():
            src = s.macsrc.get((i, ctx)) or s.macsrc[(i, -2)]; x = next(iter(src))
            return 'mac_in' if x == ENTRY else 'mac_%d' % x
        if op == 'loi': return ['ii = vu_u2f(0x%08Xu);' % l['w']]
        if op == 'move': return ['f%d[%d] = %s;' % (ft, c, s.vf(fs, c)) for c in ds] if ft else []
        if op == 'mr32': return ['f%d[%d] = %s;' % (ft, c, s.vf(fs, (c + 1) & 3)) for c in ds] if ft else []
        if op in ('lq', 'lqi', 'lqd'):
            if op == 'lqd': L += ['vi[%d] = (vi[%d] - 1) & 0xFFFF;' % (fs, fs)] if fs else []
            a = s.mem(vi(fs), l.get('imm', 0))
            if ft: L += ['f%d[%d] = %s.f[%d];' % (ft, c, a, c) for c in ds]
            if op == 'lqi' and fs: L += ['vi[%d] = (vi[%d] + 1) & 0xFFFF;' % (fs, fs)]
            return L
        if op in ('sq', 'sqi', 'sqd'):
            if op == 'sqd': L += ['vi[%d] = (vi[%d] - 1) & 0xFFFF;' % (ft, ft)] if ft else []
            a = s.mem(vi(ft), l.get('imm', 0))
            L += ['%s.f[%d] = %s;' % (a, c, s.vf(fs, c)) for c in ds]
            if op == 'sqi' and ft: L += ['vi[%d] = (vi[%d] + 1) & 0xFFFF;' % (ft, ft)]
            return L
        if op in ('ilw', 'ilwr'):
            return setvi(ft, '%s.u[%d]' % (s.mem(vi(fs), l.get('imm', 0)), ds[0]))
        if op in ('isw', 'iswr'):
            return ['%s.u[%d] = vi[%d];' % (s.mem(vi(fs), l.get('imm', 0)), c, ft) for c in ds]
        if op == 'iaddiu': return setvi(ft, 'vi[%d] + %d' % (fs, l['imm']))
        if op == 'isubiu': return setvi(ft, 'vi[%d] - %d' % (fs, l['imm']))
        if op == 'iaddi': return setvi(ft, 'vi[%d] + (%d)' % (fs, l['imm']))
        if op in ('iadd', 'isub', 'iand', 'ior'):
            sym = dict(iadd='+', isub='-', iand='&', ior='|')[op]
            return setvi(fd, 'vi[%d] %s vi[%d]' % (fs, sym, ft))
        if op == 'mtir': return setvi(ft, 'vu_f2u(%s)' % s.vf(fs, l['fsf']))
        if op == 'mfir': return ['f%d[%d] = vu_u2f((uint32_t)(int32_t)(int16_t)vi[%d]);' % (ft, c, fs) for c in ds] if ft else []
        if op == 'div': return s.qset('vu_div(%s, %s)' % (s.vf(fs, l['fsf']), s.vf(ft, l['ftf'])), 7)
        if op == 'sqrt': return s.qset('sqrtf(fabsf(%s))' % s.vf(ft, l['ftf']), 7)
        if op == 'rsqrt': return s.qset('vu_div(%s, sqrtf(fabsf(%s)))' % (s.vf(fs, l['fsf']), s.vf(ft, l['ftf'])), 13)
        if op == 'waitq': return ['QWAIT();'] if s.dynq else []
        if op == 'waitp': return []
        if op == 'xtop': return setvi(ft, 'v->tops')
        if op == 'xitop': return setvi(ft, 'v->itop & %s' % MASK)
        if op == 'xgkick':
            if VU0: s.errors.append('xgkick on VU0'); return []
            return ['dc_vu1_xgkick(v, vi[%d] & 0x3FF);' % fs]
        if op == 'mfp': return ['f%d[%d] = p;' % (ft, c) for c in ds] if ft else []
        if op in EFU:
            x = lambda k: s.vf(fs, k)
            e = dict(esadd='%s*%s + %s*%s + %s*%s' % (x(0), x(0), x(1), x(1), x(2), x(2)),
                     esum='%s + %s + %s + %s' % (x(0), x(1), x(2), x(3)),
                     esqrt='sqrtf(fabsf(%s))' % x(l['fsf']), ersqrt='vu_div(1.0f, sqrtf(fabsf(%s)))' % x(l['fsf']),
                     ercpr='vu_div(1.0f, %s)' % x(l['fsf']), esin='sinf(%s)' % x(l['fsf']), eatan='atanf(%s)' % x(l['fsf']),
                     eexp='expf(-%s)' % x(l['fsf']), eatanxy='vu_atan2d(%s, %s)' % (x(1), x(0)), eatanxz='vu_atan2d(%s, %s)' % (x(2), x(0)),
                     ersadd='vu_div(1.0f, %s*%s + %s*%s + %s*%s)' % (x(0), x(0), x(1), x(1), x(2), x(2)),
                     eleng='sqrtf(%s*%s + %s*%s + %s*%s)' % (x(0), x(0), x(1), x(1), x(2), x(2)),
                     erleng='vu_div(1.0f, sqrtf(%s*%s + %s*%s + %s*%s))' % (x(0), x(0), x(1), x(1), x(2), x(2)))[op]
            return ['p = %s;' % e]
        if op == 'fmand': return setvi(ft, '%s & vi[%d]' % (mac(), fs))
        if op == 'fmeq': return setvi(ft, '%s == vi[%d]' % (mac(), fs))
        if op == 'fmor': return setvi(ft, '%s | vi[%d]' % (mac(), fs))
        if op == 'fcget': return setvi(ft, 'clip & 0xFFF')
        if op == 'fcand': return ['vi[1] = (clip & 0x%Xu) != 0;' % l['imm']]
        if op == 'fceq': return ['vi[1] = (clip & 0xFFFFFFu) == 0x%Xu;' % l['imm']]
        if op == 'fcor': return ['vi[1] = ((clip | 0x%Xu) & 0xFFFFFFu) == 0xFFFFFFu;' % l['imm']]
        if op == 'fcset': return ['clip = 0x%Xu;' % l['imm']]
        if op in BR: return []     # handled by control emission
        s.errors.append('lower %s not emitted' % op)
        return []

    def qset(s, e, lat):
        if not s.dynq: return ['q = %s;' % e]
        return ['{ float r_ = %s; QISSUE(); qp = r_; qt = cyc + %d; }' % (e, lat)]

    # ------------------------------------------------------------ pair
    def pair(s, i, ctx, skip_upper=False):
        p = s.P[i]
        L = []
        if p['i'] and False: pass
        ur, uw = up_rw(p['up'])
        if p['lo']['op'] == 'loi': lr, lw = set(), set()
        else: lr, lw = lo_rw(p['lo'])
        sn = {}
        up_first = True
        if lr & uw:
            if ur & lw or p['lo']['op'] in QW: sn = {r: 's%d' % r for r in lr & uw}
            else: up_first = False
        UP = [] if skip_upper else s.upper(i)
        s.rm = sn
        LO = s.lower(i, ctx)
        s.rm = {}
        if sn:
            s.stats['snap'] += 1
            for r, nm in sn.items(): L.append('{ float %s[4] = { f%d[0], f%d[1], f%d[2], f%d[3] };' % (nm, r, r, r, r))
            L += UP + LO + ['}' for _ in sn]
            # nested braces: close each
        elif up_first: L += UP + LO
        else: s.stats['swap'] += 1; L += LO + UP
        if s.dynq: L.append('cyc++;')
        if TRACE: L.append('VU_TR(%d);' % i)
        return L

    def ftrv_at(s, i):
        """Return dict(M,V,D) if pairs i..i+3 form a 4x4 transform chain safe to hoist, else None."""
        if i + 3 >= s.n: return None
        U = [s.P[i + k]['up'] for k in range(4)]
        want = [('mul', True, 'bcx'), ('madd', True, 'bcy'), ('madd', True, 'bcz'), ('madd', False, 'bcw')]
        for u, w in zip(U, want):
            if (u['op'], bool(u.get('acc')), u.get('src2')) != w or u['dest'] != 15: return None
        V = U[0]['ft']
        w1 = U[3]['ft'] == 0 and V != 0
        if any(u['ft'] != V for u in U[:3]) or (U[3]['ft'] != V and not w1): return None
        M = [u['fs'] for u in U]; D = U[3]['fd']
        if D == 0: return None
        for k in range(4):
            p = s.P[i + k]
            if p['e'] or p['i'] or p['lo']['op'] in BR or p['lo']['op'] in ('xgkick',) or (k and (i + k) in s.labels): return None
            if (i + k) in s.macw: return None
            lr, lw = lo_rw(p['lo']) if p['lo']['op'] != 'loi' else (set(), set())
            if lw & set(M + [V, D]): return None
            if k < 3 and D in lr: return None
            if s.P[i + k]['lo']['op'] in QW or s.P[i + k]['lo']['op'] == 'waitq': return None
        if not s.acc_dead_after(i + 4): return None
        return dict(M=M, V=V, D=D, w1=w1)

    def ftrv(s, i, f):
        L = []
        for k in range(4):
            p = s.P[i + k]
            LO = s.lower(i + k, -2)
            L += LO
            if s.dynq: L.append('cyc++;')
        M = f['M']
        vv = 'vv_' if f['w1'] else 'f%d' % f['V']
        pre = 'float vv_[4] = { f%d[0], f%d[1], f%d[2], 1.0f }; ' % ((f['V'],) * 3) if f['w1'] else ''
        L.append('{ float mt_[16] DC_VU_ALIGN = { %s }; %sdc_ftrv(mt_, %s, f%d); }' % (
            ', '.join('f%d[%d]' % (r, c) for r in M for c in range(4)), pre, vv, f['D']))
        s.stats['ftrv'] += 1
        return L

    # ------------------------------------------------------------ control + function
    def goto_t(s, t, cond):
        if 0 <= t < s.n:
            return '%sgoto L%d;' % (('if (%s) ' % cond) if cond else '', t)
        return '%s{ rc = %d; goto out; }' % (('if (%s) ' % cond) if cond else '', s.base + t)

    def branch(s, i):
        p = s.P[i]; l = p['lo']; op = l['op']; ft, fs = l['ft'], l['fs']
        L = []
        vi = lambda r: 'vi[%d]' % r
        cond = None
        if op in COND:
            cond = {'ibeq': '%s == %s' % (vi(ft), vi(fs)), 'ibne': '%s != %s' % (vi(ft), vi(fs)),
                    'ibltz': '(int16_t)%s < 0' % vi(fs), 'ibgtz': '(int16_t)%s > 0' % vi(fs),
                    'iblez': '(int16_t)%s <= 0' % vi(fs), 'ibgez': '(int16_t)%s >= 0' % vi(fs)}[op]
            L.append('c = %s;' % cond)
        if op in ('bal', 'jalr'):
            if ft: L.append('vi[%d] = %d;' % (ft, s.base + i + 2))
        if op in ('jr', 'jalr'): L.append('tgt = vi[%d];' % fs)
        if s.dynq: L.append('cyc++;')
        if TRACE: L.append('VU_TR(%d);' % i)
        L += s.pair(i + 1, i) if i + 1 < len(s.P) else []
        if op in ('jr', 'jalr'):
            L.append('switch ((int)tgt - %d) {' % s.base)
            for t in sorted(s.labels): L.append('case %d: goto L%d;' % (t, t))
            L.append('default: if ((int)tgt >= %d && (int)tgt < %d) { v->miss_pc = tgt; rc = -2; } else rc = (int)tgt; goto out; }' % (s.base, s.base + s.n))
            return L
        t = i + 1 + l['imm']
        if op in COND:
            L.append(s.goto_t(t, 'c')); L.append(s.goto_t(i + 2, None))
        else:
            L.append(s.goto_t(t, None))
        return L

    def function(s):
        n = s.n; base = s.base
        used, written = s.used_regs()
        out = []
        out.append('int %s_%s(dc_vu1_t *v, uint32_t pc) {' % (PFX, s.id))
        out.append('  dc_vq_t *m = %s; uint32_t vi[16], clip = v->clip, tgt = 0; float acc[4], q = v->q, p = v->p, ii = v->i;' % ('dc_vu0_data' if VU0 else 'v->mem'))
        out.append('  int rc = -1; int c = 0; (void)c; (void)m; (void)tgt; (void)p; (void)ii; (void)q; (void)clip; (void)acc;')
        if s.dynq: out.append('  int cyc = 0; float qp = 0; int qt = 0x7FFFFFFF;')
        out.append('  for (int k_ = 0; k_ < 16; k_++) vi[k_] = v->vi[k_];')
        out.append('  for (int k_ = 0; k_ < 4; k_++) acc[k_] = v->acc[k_];')
        for r in sorted(used):
            if r == 0: out.append('  float f0[4] = { 0.0f, 0.0f, 0.0f, 1.0f }; (void)f0;')
            else: out.append('  float f%d[4] DC_VU_ALIGN = { v->vf[%d][0], v->vf[%d][1], v->vf[%d][2], v->vf[%d][3] };' % (r, r, r, r, r))
        for w in sorted(s.macw): out.append('  uint32_t mac_%d = 0;' % w)
        if s.macentry: out.append('  uint32_t mac_in = v->mac;')
        out.append('  switch ((int)pc - %d) {' % base)
        for t in sorted(s.labels): out.append('  case %d: goto L%d;' % (t, t))
        out.append('  default: v->miss_pc = pc; rc = -2; goto out; }')
        i = 0
        while i < n:
            if i in s.labels: out.append('L%d:;' % i)
            p = s.P[i]; l = p['lo']
            f = s.ftrv_at(i)
            if f:
                out += ['  ' + x for x in s.ftrv(i, f)]
                i += 4
                if i >= n: out.append('  rc = %d; goto out;' % (base + n))
                continue
            if l['op'] in BR:
                out += ['  ' + x for x in s.upper(i)]
                out += ['  ' + x for x in s.branch(i)]
            elif p['e']:
                out += ['  ' + x for x in s.pair(i, -2)]
                out += ['  ' + x for x in s.pair(i + 1, 'e')]
                out.append('  v->tpc = %d; rc = -1; goto out;' % (base + i + 2))
            else:
                out += ['  ' + x for x in s.pair(i, -2)]
                if i + 1 == n: out.append('  rc = %d; goto out;' % (base + n))
            i += 1
        out.append('out:;')
        if s.dynq: out.append('  if (qt != 0x7FFFFFFF) q = qp;')
        out.append('  v->q = q; v->p = p; v->i = ii; v->clip = clip;')
        out.append('  for (int k_ = 0; k_ < 16; k_++) v->vi[k_] = vi[k_];')
        out.append('  for (int k_ = 0; k_ < 4; k_++) v->acc[k_] = acc[k_];')
        for r in sorted(written):
            out.append('  v->vf[%d][0] = f%d[0]; v->vf[%d][1] = f%d[1]; v->vf[%d][2] = f%d[2]; v->vf[%d][3] = f%d[3];' % ((r,) * 8))
        out.append('  return rc;')
        out.append('}')
        return out


def main():
    ap = argparse.ArgumentParser()
    here = os.path.dirname(os.path.abspath(__file__))
    ap.add_argument('--chunks', default=os.path.join(here, '..', 'build', 'vu1', 'chunks.json'))
    ap.add_argument('--out', default=os.path.join(here, '..', 'build', 'vu1', 'gen'))
    ap.add_argument('--entries', default=None)
    ap.add_argument('--files', type=int, default=8)
    ap.add_argument('--only', default=None, help='comma list of chunk id prefixes (tests)')
    ap.add_argument('--vu0', action='store_true', help='VU0 micro mode: 4 KiB data memory dc_vu0_data, no XGKICK')
    a = ap.parse_args()
    global VU0, MASK, PFX
    if a.vu0: VU0, MASK, PFX = True, '0xFF', 'vu0c'
    J = json.load(open(a.chunks))
    extra = {}
    if a.entries and os.path.exists(a.entries):
        for ln in open(a.entries):
            t = ln.split()
            if len(t) == 2: extra.setdefault(t[0], set()).add(int(t[1], 0))
    byid = {c['id']: c for c in J['chunks']}
    ctx = {}   # chunk id -> unit chunk ids (for delay-slot lookahead / cross-chunk context)
    for u in J['units']:
        for cid in u: ctx.setdefault(cid, u)
    os.makedirs(a.out, exist_ok=True)
    bodies = []; table = []; tot = dict(ftrv=0, snap=0, dynq=0, swap=0, errors=0)
    sel = a.only.split(',') if a.only else None
    for cid in sorted(byid):
        if sel and not any(cid.startswith(x) for x in sel): continue
        c = byid[cid]; base = c['addr']; n = c['num']
        mem = {}
        for oc in ctx.get(cid, [cid]):
            d = byid[oc]
            for k in range(d['num']): mem[d['addr'] + k] = (d['words'][2 * k], d['words'][2 * k + 1])
        for k in range(n): mem[base + k] = (c['words'][2 * k], c['words'][2 * k + 1])
        pairs = [decode_pair(*mem[base + k]) if base + k in mem else NOPP for k in range(n + 3)]
        g = Gen(cid, base, pairs, n, extra.get(cid, ()))
        if g.errors:
            sys.stderr.write('%s: %s\n' % (cid, '; '.join(g.errors[:5]))); tot['errors'] += len(g.errors)
        bodies.append('\n'.join(g.function()))
        for k in ('ftrv', 'snap', 'dynq', 'swap'): tot[k] += g.stats[k]
        table.append((cid, base, n))
    hdr = '/* GENERATED by tools/vu1c.py%s - do not edit */\n#include "dc_vu1.h"\n#include "dc_vu1_rt.h"\n' % (' --vu0' if VU0 else '')
    if VU0: hdr += 'extern dc_vq_t dc_vu0_data[256];   /* VU0 data memory 4 KiB (dc_vu1.c) */\n'
    U = 'vu0' if VU0 else 'vu1'
    per = (len(bodies) + a.files - 1) // a.files
    for f in range(a.files):
        chunk = bodies[f * per:(f + 1) * per]
        if chunk: open(os.path.join(a.out, '%s_gen_%02d.c' % (U, f)), 'w').write(hdr + '\n'.join(chunk) + '\n')
    t = hdr + ''.join('int %s_%s(dc_vu1_t *v, uint32_t pc);\n' % (PFX, c) for c, _, _ in table)
    t += 'const dc_vu1_prog_t dc_%s_progs[] = {\n' % U + ''.join('  { 0x%sU, %d, %d, %s_%s },\n' % (c, b, n, PFX, c) for c, b, n in table) + '};\n'
    t += 'const unsigned dc_%s_nprogs = %d;\n' % (U, len(table))
    open(os.path.join(a.out, '%s_gen_tab.c' % U), 'w').write(t)
    sys.stderr.write('chunks %d  %s\n' % (len(table), tot))


if __name__ == '__main__':
    main()
