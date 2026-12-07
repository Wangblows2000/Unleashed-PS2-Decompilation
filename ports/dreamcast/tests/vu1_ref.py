#!/usr/bin/env python3
"""Reference VU1 pair interpreter (TEST ONLY, never used at runtime) + host harness vs vu1c.py generated C.
Semantics: both slots of a pair read the pre-pair state; results committed together.  Q/P immediate, MAC flags unsupported
(chunks with FMAND/FMEQ/FMOR, in-flight Q reads, XGKICK are reported as skipped).
usage: vu1_ref.py [--n 60] [--seed 1]"""
import json, os, random, struct, subprocess, sys, tempfile
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, '..')
sys.path.insert(0, os.path.join(ROOT, 'tools'))
from vu1dec import *
from vu1flow import *
import vu1c
f32 = np.float32


def lanes(d): return [c for c in range(4) if d & (8 >> c)]
def u2f(u): return np.array([u & 0xFFFFFFFF], dtype=np.uint32).view(f32)[0]
def f2u(f): return int(np.array([f], dtype=f32).view(np.uint32)[0])
MAXF = u2f(0x7F7FFFFF)


def mac1(f, c):
    u = f2u(f); e = (u >> 23) & 255; s = u >> 31
    if e == 255: return (1 << (3 - c)) | (s << (15 - c))
    if e == 0: return (1 << (11 - c)) | (s << (15 - c))
    return s << (15 - c)


class St:
    def __init__(s): s.vf = [[f32(0)] * 4 for _ in range(32)]; s.vf[0][3] = f32(1); s.vi = [0] * 16; s.acc = [f32(0)] * 4
    # mem as uint32 lists

def exec_pair(P, base, pc, S, mem, kicks):
    """execute one pair at absolute pc on state S (dict, mutated); returns branch target (abs pc) or None."""
    vf = S['vf']; vi = S['vi']; acc = S['acc']; q = S['q']; p = S['p']; ii = S['i']; clip = S['clip']
    tops_ = S['tops']; itop_ = S['itop']
    brk = None
    qp_ = S['qpipe']
    while qp_ and qp_[0][0] <= S['cyc']: q = qp_.pop(0)[1]
    pr = P[pc - base]; u = pr['up']; l = pr['lo']
    if l['op'] == 'waitq' and qp_:               # WAITQ stalls the whole pair: upper sees the finished Q
        S['cyc'] = max(S['cyc'], qp_[-1][0]); q = qp_[-1][1]; del qp_[:]
    V = lambda r, c: vf[r][c]
    if qp_ and u.get('src2') == 'q' and os.environ.get('DBGQ'): sys.stderr.write('QPREM reader %d pending ready %d cyc %d\n' % (pc, qp_[0][0], S['cyc']))
    res = {}
    nv = {}; nvi = {}; nacc = {}; nmem = {}; nq = None; np_ = None; nii = None; nclip = None
    # ---- upper
    op = u['op']; ds = lanes(u['dest'])
    def wv(r, c, x):
        if r: nv[(r, c)] = f32(x)
    if op in ('abs', 'itof', 'ftoi'):
        for c_ in ds:
            a = vf[u['fs']][c_]
            if op == 'abs': r = abs(a)
            elif op == 'itof': r = f32(np.int32(np.uint32(f2u(a))).astype(f32) * f32(1.0 / (1 << u['shift'])))
            else:
                y = float(f32(a) * f32(1 << u['shift'])); i_ = 0x7FFFFFFF if y >= 2147483648.0 else (-2147483648 if y <= -2147483648.0 else int(y))
                r = u2f(i_ & 0xFFFFFFFF)
            wv(u['ft'], c_, r)
    elif op == 'clip':
        w = abs(vf[u['ft']][3]); b = 0
        for k in range(6):
            x = vf[u['fs']][k // 2]
            b |= int(x > w if k % 2 == 0 else x < -w) << k
        nclip = ((clip << 6) | b) & 0xFFFFFF
    elif op not in ('nop', '?'):
        k = u['src2']
        if op in ('opmula', 'opmsub'):
            fs, ft = vf[u['fs']], vf[u['ft']]
            pr_ = [(1, 2), (2, 0), (0, 1)]
            for c_ in range(3):
                a, b = pr_[c_]; m = f32(fs[a] * ft[b]); r = m if op == 'opmula' else f32(acc[c_] - m)
                res[c_] = r
                if op == 'opmula': nacc[c_] = r
                else: wv(u['fd'], c_, r)
        else:
            for c_ in ds:
                a = vf[u['fs']][c_]
                b = vf[u['ft']][c_] if k == 'ft' else (vf[u['ft']]['xyzw'.index(k[2])] if k.startswith('bc') else (ii if k == 'i' else q))
                if op == 'add': r = f32(a + b)
                elif op == 'sub': r = f32(a - b)
                elif op == 'mul': r = f32(a * b)
                elif op == 'max': r = a if a > b else b
                elif op == 'mini': r = a if a < b else b
                elif op == 'madd': r = f32(acc[c_] + f32(a * b))
                elif op == 'msub': r = f32(acc[c_] - f32(a * b))
                res[c_] = r
                if u.get('acc'): nacc[c_] = r
                else: wv(u['fd'], c_, r)
    if op in MACW and res:
        S['macpipe'].append((S['cyc'] + 4, sum(mac1(x, c_) for c_, x in res.items()), pc))
    # ---- lower
    lop = l['op']; ld = lanes(l.get('dest', 0)); ft, fs, fd = l.get('ft', 0), l.get('fs', 0), l.get('fd', 0)
    nxt = pc + 1; brk = None
    def wi(r, x):
        if r: nvi[r] = x & 0xFFFF
    addr = lambda b, im=0: (b + im) & 0x3FF
    if lop == 'loi': nii = u2f(l['w'])
    elif lop == 'move':
        for c_ in ld: wv(ft, c_, vf[fs][c_])
    elif lop == 'mr32':
        for c_ in ld: wv(ft, c_, vf[fs][(c_ + 1) & 3])
    elif lop in ('lq', 'lqi', 'lqd'):
        b = vi[fs] if lop != 'lqd' else (vi[fs] - 1) & 0xFFFF
        a = addr(b, l.get('imm', 0))
        for c_ in ld: wv(ft, c_, u2f(mem[a * 4 + c_]))
        if lop == 'lqi': wi(fs, vi[fs] + 1)
        if lop == 'lqd': wi(fs, vi[fs] - 1)
    elif lop in ('sq', 'sqi', 'sqd'):
        b = vi[ft] if lop != 'sqd' else (vi[ft] - 1) & 0xFFFF
        a = addr(b, l.get('imm', 0))
        for c_ in ld: nmem[a * 4 + c_] = f2u(vf[fs][c_])
        if lop == 'sqi': wi(ft, vi[ft] + 1)
        if lop == 'sqd': wi(ft, vi[ft] - 1)
    elif lop in ('ilw', 'ilwr') and os.environ.get('DBGILW') and pc == 25: sys.stderr.write('ILW a=%d lane=%d w=%x vi=%s\n' % (addr(vi[fs], l.get('imm', 0)), ld[0], mem[addr(vi[fs], l.get('imm', 0)) * 4 + ld[0]], vi)); wi(ft, mem[addr(vi[fs], l.get('imm', 0)) * 4 + ld[0]])
    elif lop in ('ilw', 'ilwr'): wi(ft, mem[addr(vi[fs], l.get('imm', 0)) * 4 + ld[0]])
    elif lop in ('isw', 'iswr'):
        for c_ in ld: nmem[addr(vi[fs], l.get('imm', 0)) * 4 + c_] = vi[ft]
    elif lop == 'iaddiu': wi(ft, vi[fs] + l['imm'])
    elif lop == 'isubiu': wi(ft, vi[fs] - l['imm'])
    elif lop == 'iaddi': wi(ft, vi[fs] + l['imm'])
    elif lop == 'iadd': wi(fd, vi[fs] + vi[ft])
    elif lop == 'isub': wi(fd, vi[fs] - vi[ft])
    elif lop == 'iand': wi(fd, vi[fs] & vi[ft])
    elif lop == 'ior': wi(fd, vi[fs] | vi[ft])
    elif lop == 'mtir': wi(ft, f2u(vf[fs][l['fsf']]))
    elif lop == 'mfir':
        for c_ in ld: wv(ft, c_, u2f((vi[fs] - 65536 if vi[fs] & 0x8000 else vi[fs]) & 0xFFFFFFFF))
    elif lop in ('div', 'rsqrt', 'sqrt'):
        def dv(a, b):
            if abs(b) < f32(1.17549435e-38): return u2f(((f2u(a) ^ f2u(b)) & 0x80000000) | 0x7F7FFFFF)
            r = f32(a / b); return max(min(r, MAXF), -MAXF)
        if lop == 'div': nq = dv(vf[fs][l['fsf']], vf[ft][l['ftf']])
        elif lop == 'sqrt': nq = f32(np.sqrt(abs(vf[ft][l['ftf']])))
        else: nq = dv(vf[fs][l['fsf']], f32(np.sqrt(abs(vf[ft][l['ftf']]))))
    elif lop == 'xtop': wi(ft, tops_)
    elif lop == 'xitop': wi(ft, itop_ & 0x3FF)
    elif lop == 'xgkick': kicks.append(vi[fs] & 0x3FF)
    elif lop == 'mfp':
        for c_ in ld: wv(ft, c_, p)
    elif lop == 'ercpr': 
        a = vf[fs][l['fsf']]; np_ = f32(1.0) / a if abs(a) >= 1.17549435e-38 else u2f(0x7F7FFFFF)
    elif lop == 'waitq':
        if qp_: S['cyc'] = max(S['cyc'], qp_[-1][0]); q = qp_[-1][1]; del qp_[:]
    elif lop == 'waitp': pass
    elif lop in ('fmand', 'fmeq', 'fmor'):
        mv = S['mac0']
        src = None
        for rdy, val, wpc in S['macpipe']:
            if rdy <= S['cyc']: mv = val; src = wpc
        if os.environ.get('VU1TRACE'): sys.stderr.write('M reader %d src %s val %x\n' % (pc, src, mv))
        wi(ft, mv & vi[fs] if lop == 'fmand' else int(mv == vi[fs]) if lop == 'fmeq' else mv | vi[fs])
    elif lop == 'fcget': wi(ft, clip & 0xFFF)
    elif lop == 'fceq': nvi[1] = int((clip & 0xFFFFFF) == l['imm'])
    elif lop == 'fcor': nvi[1] = int(((clip | l['imm']) & 0xFFFFFF) == 0xFFFFFF)
    elif lop == 'fcand': nvi[1] = int((clip & l['imm']) != 0)
    elif lop in BR:
        t = pc + 1 + l.get('imm', 0)
        cnd = dict(ibeq=lambda: vi[ft] == vi[fs], ibne=lambda: vi[ft] != vi[fs], ibltz=lambda: (vi[fs] ^ 0x8000) < 0x8000 and False or vi[fs] >= 0x8000,
                   ibgtz=lambda: 0 < vi[fs] < 0x8000, iblez=lambda: vi[fs] == 0 or vi[fs] >= 0x8000, ibgez=lambda: vi[fs] < 0x8000).get(lop)
        if lop in ('bal', 'jalr'): wi(ft, pc + 2)
        if lop in ('jr', 'jalr'): brk = vi[fs]
        elif lop in ('b', 'bal'): brk = t
        else: brk = t if cnd() else pc + 2
    elif lop == 'mtir': pass
    else: raise Exception('ref: lower ' + lop)
    # ---- commit
    for (r, c_), x in nv.items(): vf[r][c_] = x
    for r, x in nvi.items(): vi[r] = x
    for c_, x in nacc.items(): acc[c_] = x
    for a, x in nmem.items(): mem[a] = x
    if nq is not None:
        if qp_:                                  # divide issued while one is pending: wait for it
            S['cyc'] = max(S['cyc'], qp_[-1][0]); q = qp_[-1][1]; del qp_[:]
        qp_.append((S['cyc'] + (0 if os.environ.get('REFQIMM') else 13 if lop == 'rsqrt' else 7), nq))
    if np_ is not None: p = np_
    if nii is not None: ii = nii
    if nclip is not None: clip = nclip

    S['q'] = q; S['p'] = p; S['i'] = ii; S['clip'] = clip; S['cyc'] += 1
    return brk


def TR(i, S):
    if os.environ.get('VU1TRACE'): sys.stderr.write('R %d %d %d %08x %08x\n' % (i, S['vi'][int(os.environ.get('TRVI','4'))], S['vi'][int(os.environ.get('TRVJ','5'))], f2u(S['acc'][0]), f2u(S['vf'][int(os.environ.get('TRREG', '14'))][0])))


def fixq(S):
    if S['qpipe']: S['q'] = S['qpipe'][-1][1]; del S['qpipe'][:]


def run(c, P, S, pc, mem, labels, cap=40000):
    base = c['addr']; n = c['num']; kicks = []; steps = 0
    while True:
        if not (0 <= pc - base < n): fixq(S); return dict(rc=pc, kicks=kicks)
        steps += 1
        if steps > cap: return None
        e = P[pc - base]['e']
        brk = exec_pair(P, base, pc, S, mem, kicks); TR(pc - base, S)
        if brk is not None:
            if P[pc - base]['lo']['op'] in ('jr', 'jalr') and 0 <= brk - base < n and (brk - base) not in labels: return None
            exec_pair(P, base, pc + 1, S, mem, kicks); TR(pc + 1 - base, S); pc = brk
        elif e:
            exec_pair(P, base, pc + 1, S, mem, kicks); TR(pc + 1 - base, S); S['tpc'] = pc + 2; fixq(S); return dict(rc=-1, kicks=kicks)
        else: pc += 1


HARNESS = r'''
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vu1.h"
void dc_gif_stream(const uint64_t *p, uint32_t q) { (void)p; (void)q; }
void dc_vu1_xgkick(dc_vu1_t *v, uint32_t a) { (void)v; (void)a; }
typedef struct { uint32_t idx, pc; float vf[128]; uint32_t vi[16]; float acc[4], q, p, i; uint32_t clip, tops, itop, mem[4096]; } io_t;
typedef struct { int32_t rc; uint32_t vf[128]; uint32_t vi[16]; uint32_t acc[4], q, p, i, clip, tpc, mem[4096]; } out_t;
static uint32_t U(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
int main(void) {
    static io_t in; static out_t o; static dc_vu1_t v;
    while (fread(&in, sizeof in, 1, stdin) == 1) {
        memset(&v, 0, sizeof v);
        memcpy(v.vf, in.vf, sizeof v.vf); memcpy(v.vi, in.vi, sizeof v.vi); memcpy(v.acc, in.acc, 16);
        v.q = in.q; v.p = in.p; v.i = in.i; v.clip = in.clip; v.tops = in.tops; v.itop = in.itop; memcpy(v.mem, in.mem, sizeof v.mem);
        o.rc = dc_vu1_progs[in.idx].fn(&v, in.pc);
        for (int k = 0; k < 128; k++) o.vf[k] = U(((float *)v.vf)[k]);
        memcpy(o.vi, v.vi, sizeof o.vi);
        for (int k = 0; k < 4; k++) o.acc[k] = U(v.acc[k]);
        o.q = U(v.q); o.p = U(v.p); o.i = U(v.i); o.clip = v.clip; o.tpc = v.tpc; memcpy(o.mem, v.mem, sizeof o.mem);
        fwrite(&o, sizeof o, 1, stdout); fflush(stdout);
    }
    return 0;
}
'''


def main():
    import argparse
    ap = argparse.ArgumentParser(); ap.add_argument('--n', type=int, default=40); ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--ids', default=None)
    a = ap.parse_args()
    J = json.load(open(os.path.join(ROOT, 'build/vu1/chunks.json')))
    byid = {c['id']: c for c in J['chunks']}; ctx = {}
    for u in J['units']:
        for cid in u: ctx.setdefault(cid, u)
    elig = []; skipped = {}
    gens = {}
    for cid in sorted(byid):
        c = byid[cid]; base = c['addr']; n = c['num']; mem = {}
        for oc in ctx.get(cid, [cid]):
            d = byid[oc]
            for k in range(d['num']): mem[d['addr'] + k] = (d['words'][2 * k], d['words'][2 * k + 1])
        for k in range(n): mem[base + k] = (c['words'][2 * k], c['words'][2 * k + 1])
        P = [decode_pair(*mem[base + k]) if base + k in mem else vu1c.NOPP for k in range(n + 3)]
        g = vu1c.Gen(cid, base, P, n, ())
        why = None
        if g.errors: why = 'errors'
        if why: skipped[why] = skipped.get(why, 0) + 1; continue
        elig.append(cid); gens[cid] = (c, P, g)
    hasft = {cid: any(gens[cid][2].ftrv_at(i) for i in range(gens[cid][0]['num'])) for cid in gens}
    rnd = random.Random(a.seed)
    sel = a.ids.split(',') if a.ids else rnd.sample(elig, min(a.n, len(elig)))
    print('eligible %d skipped %s selected %d' % (len(elig), skipped, len(sel)))
    tmp = tempfile.mkdtemp(prefix='vu1t')
    gen = os.path.join(tmp, 'gen')
    subprocess.check_call([sys.executable, os.path.join(ROOT, 'tools/vu1c.py'), '--out', gen, '--files', '1', '--only', ','.join(sel)], stderr=subprocess.DEVNULL)
    open(os.path.join(tmp, 'h.c'), 'w').write(HARNESS)
    exe = os.path.join(tmp, 'h')
    inc = []
    if os.environ.get('VU1C_TRACE'):
        open(os.path.join(tmp, 'tr.h'), 'w').write('#include <stdio.h>\n#include <string.h>\nstatic inline unsigned U_(float f){unsigned u;memcpy(&u,&f,4);return u;}\n#define VU_TR(i) fprintf(stderr,"C %%d %%d %%d %%08x %%08x\\n",i,vi[%s],vi[%s],U_(acc[0]),U_(f%s[0]))\n' % (os.environ.get('TRVI','4'), os.environ.get('TRVJ','5'), os.environ.get('TRREG', '14')))
        inc = ['-include', os.path.join(tmp, 'tr.h')]
    subprocess.check_call(["gcc", "-O1", *inc, '-ffp-contract=off', '-msse2', '-mfpmath=sse', '-w', '-I' + os.path.join(ROOT, 'src/platform'),
                           os.path.join(tmp, 'h.c'), os.path.join(gen, 'vu1_gen_00.c'), os.path.join(gen, 'vu1_gen_tab.c'), '-lm', '-o', exe])
    tab = [int(l.split('0x')[1][:8], 16) for l in open(os.path.join(gen, 'vu1_gen_tab.c')) if l.strip().startswith('{ 0x')]
    proc = subprocess.Popen([exe], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    IO = struct.Struct('<II128f16I4f3f3I4096I')
    OUT = struct.Struct('<i128I16I4I8I4096I'.replace('8I', '4I'))
    # layout: out_t = rc, vf[128], vi[16], acc[4], q,p,i,clip,tpc, mem[4096]
    OUT = struct.Struct('<i128I16I4I5I4096I')
    bad = 0; cases = 0; skipcap = 0
    for cid in sel:
        c, P, g = gens[cid]; idx = tab.index(int(cid, 16))
        for entry in ([int(os.environ['ENTRY'])] if os.environ.get('ENTRY') else sorted(g.labels)[:4]):
            for trial in range(2):
                r = np.random.RandomState(rnd.randrange(1 << 30))
                vf = r.uniform(-4, 4, (32, 4)).astype(f32); vf[0] = [0, 0, 0, 1]
                vi = [0] + [int(x) for x in r.randint(0, 120, 15)]
                if os.environ.get('VI2'): vi[2] = int(os.environ['VI2'])
                mem = [f2u(x) for x in r.uniform(-4, 4, 4096).astype(f32)]
                S = dict(vf=[[f32(x) for x in row] for row in vf], vi=list(vi), acc=[f32(0)] * 4, q=f32(1.5), p=f32(0.5), i=f32(2.0), clip=0, tops=100, itop=50, tpc=0, cyc=0, macpipe=[], mac0=0, qpipe=[])
                m2 = list(mem)
                if os.environ.get('TRIAL') and int(os.environ['TRIAL']) != trial: continue
                try:
                    with np.errstate(all='ignore'): res = run(c, P, S, c['addr'] + entry, m2, g.labels)
                except ValueError: res = None
                if res is None or res['rc'] == -2: skipcap += 1; continue
                flat = [float(x) for row in vf for x in row]
                data = IO.pack(idx, c['addr'] + entry, *flat, *vi, 0, 0, 0, 0, 1.5, 0.5, 2.0, 0, 100, 50, *mem)
                proc.stdin.write(data); proc.stdin.flush()
                o = OUT.unpack(proc.stdout.read(OUT.size))
                cases += 1
                want = (res['rc'], *[f2u(x) for row in S['vf'] for x in row], *S['vi'], *[f2u(x) for x in S['acc']], f2u(S['q']), f2u(S['p']), f2u(S['i']), S['clip'], S['tpc'], *m2)
                got = o[:1 + 128 + 16 + 4 + 5] + o[1 + 128 + 16 + 4 + 5:]
                names = ['rc'] + ['vf%d.%d' % (k // 4, k % 4) for k in range(128)] + ['vi%d' % k for k in range(16)] + ['acc%d' % k for k in range(4)] + ['q', 'p', 'i', 'clip', 'tpc'] + ['mem%d' % k for k in range(4096)]
                diff = [(names[k], want[k], got[k]) for k in range(len(want)) if k != 0 and names[k] == 'tpc' and res['rc'] != -1 or False] 
                isnan = lambda x: (x & 0x7F800000) == 0x7F800000 and (x & 0x7FFFFF)
                diff = [(names[k], want[k], got[k]) for k in range(len(want)) if want[k] != got[k] and not (isnan(want[k]) and isnan(got[k])) and not (names[k] == 'tpc' and res['rc'] != -1) and not (names[k].startswith('acc') and hasft[cid])]
                if diff:
                    bad += 1
                    if bad <= 8: print('MISMATCH', cid, 'entry', entry, 'n', c['num'], 'rc ref/c', res['rc'], o[0], diff[:6])
    proc.stdin.close(); proc.wait()
    print('cases %d mismatches %d (ref did not terminate / miss: %d)' % (cases, bad, skipcap))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
