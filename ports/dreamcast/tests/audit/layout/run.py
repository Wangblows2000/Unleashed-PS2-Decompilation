#!/usr/bin/env python3
"""Focused test for the decomp layout-fidelity audit (docs/ABI_AUDIT.md section 12): tools/audit/memdump.cc,
layout_sweep.py, layout_audit.py and the patches written by layout_patch.py.
  * original-side dataflow (layout_audit.analyse) on known functions: memset call in 0x504B80's frame, argument
    copies in callee-saved registers, a pointer stored into the argument object and reloaded (0x28E300), indexed
    loops (varying offsets), switch tables (0x5220B0; targets read from the table, 0x1EDDE0 / 0x368390), a tail-jump
    memset (0x0E1480);
  * memdump on synthetic C: parameter / result / local / global bases, constant offsets through casts and pointer
    arithmetic, mem* calls (builtin and the SLUS alias), bit-fields, inlined bodies flagged, E records (addresses
    passed to calls, the object an aggregate result lands in at gpr 0);
  * extent rules: SDK str* reads ignored, 0x201EA0's 40-byte hit record, unknown forwarded args (0x3E7110);
  * calibration: 0x504B80 (memset 0x18 over a 0x14-byte local) is flagged memcall-overflow; hand-verified clean
    functions are not flagged; every confirmed row of build-abi/layout.tsv is in build-abi/layout_forcebin.txt;
  * layout_check.patch (mwret.cc + gamelink.py) applies, the patched plugin builds, reports 0x504B80 and leaves the
    generated objects byte-identical; layout_forcebin.patch applies.
usage: . ./env.sh; tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/layout/run.py"""
import os, re, sys, subprocess, tempfile, shutil, py_compile
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
sys.path.insert(0, os.path.dirname(HERE))
import patchstate as PS
import layout_audit as LA
import layout_sweep as LS
import bin2asm as B
G = LS.G
ABI = os.path.join(PORT, 'build-abi'); PATCHES = os.path.join(PORT, 'tools', 'audit', 'patches')
FAILS = []
CLEAN = ['000DB7B0', '000E1480', '0028E300', '005220B0', '000DE040', '000E6360', '001E3CA0', '001F39C0', '0028C770', '000DD630']
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + ('' if ok or not detail else '  -- ' + str(detail)[:300]))
    if not ok: FAILS.append(name)


def offs(acc, base):
    return sorted({o for b, o, w, rw in acc if b == base})


def plugin_cmd(so, src, extra=()):
    return [G.CXX] + ['-S' if f == '-c' else f for f in G.FLAGS] + ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS \
        + [src, '-o', '/dev/null', '-fplugin=' + so] + list(extra)


def main():
    td = tempfile.mkdtemp(prefix='layout')
    try:
        # ---- original-side dataflow
        acc, calls, fr, fwd = LA.analyse(0x504B80, B.find_end(0x504B80))
        check('analyse 0x504B80: frame 0x40, memset(sp-0x20, 0x18) recorded', fr == 0x40 and ('memset', 0, ('sp', 0), -0x20, 0x18) in calls, (fr, calls))
        acc, calls, fr, fwd = LA.analyse(0x190210, B.find_end(0x190210))
        check('analyse 0x190210: a1 copied to s0, field 0x37C read through it', 0x37C in offs(acc, ('p', 1)), offs(acc, ('p', 1)))
        acc, calls, fr, fwd = LA.analyse(0x28E300, B.find_end(0x28E300))
        check('analyse 0x28E300: pointer stored at this+0x8C and reloaded -> stores at this+0x98.. (argument-object slot)',
              {0x98, 0x9C, 0xAC, 0xB0} <= set(offs(acc, ('p', 0))), offs(acc, ('p', 0)))
        acc, calls, fr, fwd = LA.analyse(0x28C770, B.find_end(0x28C770))
        check('analyse 0x28C770: indexed loop stores recorded as varying (displacements 0x34 / 0x40)',
              {0x34, 0x40} <= set(offs(acc, ('pv', 0))), offs(acc, ('pv', 0)))
        acc, calls, fr, fwd = LA.analyse(0x5220B0, B.find_end(0x5220B0))
        check('analyse 0x5220B0: switch-table cases reachable (arg1 fields 0x24..0x2C read)', {0x24, 0x28, 0x2C} <= set(offs(acc, ('p', 1))), offs(acc, ('p', 1)))
        for fa, ga in ((0x1EDDE0, 0x87F7B4), (0x368390, 0x760608)):
            acc, calls, fr, fwd = LA.analyse(fa, B.find_end(fa))
            check(f'analyse {fa:#08x}: block after a b-delay slot reached only through its branch keeps the global base '
                  f'(switch table read from the binary, not every block start) -> {ga:#x} read', any(b == ('c', 0) and o == ga for b, o, w, rw in acc))
        acc, calls, fr, fwd = LA.analyse(0x3E7110, B.find_end(0x3E7110))
        check('analyse 0x3E7110: a3 of 0x2194A0 loaded from a stack string list is recorded unknown (no addr-global on a GCC-folded constant)',
              any(x == 0x2194A0 and j == 3 and bk == '?' for x, j, bk, bid, off in fwd) and any(x == 0x2194A0 and j == 3 and bk == 'c' for x, j, bk, bid, off in fwd))
        pk = os.path.join(ABI, 'layout_orig.pickle')
        if os.path.exists(pk):
            import pickle
            LA.ORIG.update(pickle.load(open(pk, 'rb'))['f'])
            LA._EXT.clear(); LA.SDKF.clear(); r_all = LA.extent(0x218D20, 3)[1]
            LA._EXT.clear(); LA.SDKF.update(G.index()[2]); r_sdk = LA.extent(0x218D20, 3)[1]
            check('extent: SDK str* quadword reads are not object reads (0x218D20 a3 -> 0x282910 -> strcmp: 16 B -> 0)', r_all == 16 and r_sdk == 0, (r_all, r_sdk))
            LA._EXT.clear(); we = LA.extent(0x201EA0, 1)[0]
            check('extent: 0x201EA0 a1 -> 0x1F2890 stores +0x20/+0x24, 0x0DB420 -> 0x1F9760 vec3 at +0 / +0x10: 40 B written', we == 40, we)
        acc, calls, fr, fwd = LA.analyse(0xE1480, B.find_end(0xE1480))
        check('analyse 0x0E1480: tail jump to memset(this+0x14, 0, 0x80) recorded', ('memset', 0, ('p', 0), 0x14, 0x80) in calls, calls)
        acc, calls, fr, fwd = LA.analyse(0xE6360, B.find_end(0xE6360))
        check('analyse 0x0E6360: global array walked with an index -> varying global base 0x87C570', any(b == ('gv', 0) and o == 0x87C570 for b, o, w, rw in acc))
        # ---- memdump on synthetic code
        so = os.path.join(ABI, 'memdump.so')
        src = os.path.join(td, 'syn.cpp'); out = os.path.join(td, 'syn.txt')
        open(src, 'w').write(r'''
#include <string.h>
typedef unsigned char u8;
struct S { int a; short b; char c; int d[4]; unsigned f1 : 3, f2 : 5; };
struct V { float x, y, z; };
struct L5 { int a, b, c, d, e; };
extern "C" void func_0067ECC8(void *, int, int);
extern "C" int D_00871234[];
extern "C" int sink(void *);
static inline void helper(S *s) { s->d[3] = 7; }
extern "C" int f_param(S *s, int k, float q, S *t) {
    s->a = k; s->b = 2; s->d[1] = (int)q; s->f2 = 3;
    *(int *)((u8 *)t + 0x40) = 1;
    helper(s);
    return t->c + D_00871234[3];
}
extern "C" V f_ret(V *p) { V r; r.x = p->y; r.y = 0; r.z = p->x; return r; }
extern "C" void *func_000D6BD0(unsigned);
extern "C" void *func_000D6BE0(unsigned);
extern "C" void ctor7(void *);
struct H5 { int a[5]; };
extern "C" void *f_heap(int n) {
    void *p = func_000D6BD0(0x14); ctor7(p); ((int *)p)[6] = 1;
    H5 *q = new H5; q->a[0] = 2; sink(q);
    return func_000D6BE0(n * 36 + 16);
}
extern "C" L5 mk(int k, int *q);
extern "C" int f_hres(int *q) { L5 x = mk(1, q); return x.e; }
extern "C" int f_local(void) {
    L5 l; func_0067ECC8(&l, 0, 0x18); memset(&l.b, 0, 8); l.a = 1; return sink(&l);
}
''')
        env = dict(os.environ, MEMDUMP_ALLOC=LA.write_alloc_names()[0])
        r = subprocess.run(plugin_cmd(so, src, ['-fplugin-arg-memdump-out=' + out]), capture_output=True, text=True, env=env)
        check('memdump plugin compiles synthetic code with the gamelink decomp flags', r.returncode == 0 and os.path.exists(out), r.stderr[-300:])
        if r.returncode == 0:
            d = LA.load_dump(out)
            fp = d.get('f_param', {}); fa = {(a[0], a[1], a[2], a[3], a[4]) for a in fp.get('A', [])}
            check("D record: f_param params 'ifi' (+ pointer) -> argmap s=a0, k=a1, t=a2 (float takes no GPR)",
                  fp.get('ps') == 'iifi' and LA.argmap('iifi')[0] == {0: 0, 1: 1, 3: 2}, (fp.get('ps'), LA.argmap(fp.get('ps', ''))))
            check('A: s->a (p0+0 w4), s->b (p0+4 w2), s->d[1] (p0+12 w4), *(int*)(t+0x40) (p3+0x40 w4)',
                  {('p', '0', 0, 4, 'w'), ('p', '0', 4, 2, 'w'), ('p', '0', 12, 4, 'w'), ('p', '3', 0x40, 4, 'w')} <= fa, sorted(fa))
            check('A: bit-field store flagged B, inlined helper store (p0+20) flagged i',
                  any(a[0] == 'p' and a[1] == '0' and 'B' in a[5] for a in fp['A']) and any(a[2] == 20 and 'i' in a[5] for a in fp['A']), fp['A'])
            check('A: global D_00871234[3] read = g D_00871234 +12', ('g', 'D_00871234', 12, 4, 'r') in fa)
            fr_ = d.get('f_ret', {})
            check("f_ret: hidden result (ps starts with R, argmap r -> a0, p -> a1) and <retval> stores",
                  fr_.get('ps', '').startswith('R') and LA.argmap(fr_.get('ps', ''))[0].get('r') == 0 and LA.argmap(fr_.get('ps', ''))[0].get(0) == 1
                  and any(a[0] == 'r' for a in fr_.get('A', [])), fr_)
            he = [(e[0], e[1], e[2], e[4]) for e in d.get('f_hres', {}).get('E', [])]
            check('E: aggregate result object of mk() named at gpr 0 (MW hidden pointer a0), q at gpr 2 (after k)',
                  ('mk', 0, 'l', 0) in he and ('mk', 2, 'p', 0) in he, he)
            fh_ = d.get('f_heap', {})
            hs = fh_.get('H', [])
            check('H: func_000D6BD0(0x14) -> c20, new H5 (operator new) -> c20, func_000D6BE0(n*36+16) -> m36+16 ($MEMDUMP_ALLOC + DECL_IS_OPERATOR_NEW_P)',
                  [h[2] for h in hs] == ['c20', 'c20', 'm36+16'] and hs[0][1] == 'func_000D6BD0' and hs[2][1] == 'func_000D6BE0', hs)
            check('heap base: ctor7(p) is E gpr 0 on h 0; ((int*)p)[6] = A h 0 +24 w4; N record for the size constant',
                  ('ctor7', 0, 'h', '0', 0) in fh_.get('E', []) and any(a[:5] == ('h', '0', 24, 4, 'w') for a in fh_.get('A', []))
                  and ('func_000D6BD0', 0, 20) in fh_.get('N', []), (fh_.get('E'), fh_.get('A'), fh_.get('N')))
            LA.ALLOC.update(LA.alloc_set())
            hr = LA.heap_rows(fh_, [(0x0D6BD0, 0, 'n', 0, 0x18), (0x0D6BD0, 0, 'n', 0, 0x14), (0x539830, 3, 'n', 0, 40)], {})
            cls_ = sorted({r_[0] for r_ in hr})
            check('heap_rows: 0x14 matches an original 0x14 call, the H5 0x14 is smaller than the original 0x18 (alloc-smaller), '
                  'the +24 store is past the 20-byte block, n*36 < element size 40 (array-elem-smaller)',
                  cls_ == ['alloc-smaller', 'array-elem-smaller', 'heap-self-overflow'], hr)
            fl = d.get('f_local', {})
            ks = [(k[0], k[2], k[4], k[5]) for k in fl.get('K', [])]
            check('K: func_0067ECC8(&l, 0, 0x18) and memset(&l.b, 0, 8) with local base and offsets 0 / 4',
                  ('func_0067ECC8', 'l', 0, 24) in ks and any(k[1] == 'l' and k[2] == 4 and k[3] == 8 for k in ks), ks)
            rows = LA.compare('f_local', fl, [], [])
            check('compare: memset 0x18 over the 20-byte local -> memcall-overflow; memset(&l.b, 8) fits -> not flagged',
                  [r_[0] for r_ in rows] == ['memcall-overflow'], rows)
        # ---- calibration on the sweep output
        tsv = os.path.join(ABI, 'layout.tsv')
        rows = [l.rstrip('\n').split('\t') for l in open(tsv).read().splitlines()[1:]] if os.path.exists(tsv) else []
        check('layout.tsv exists (layout_audit.py ran)', bool(rows))
        r504 = [r_ for r_ in rows if r_[1] == '00504B80']
        check('calibration: 0x504B80 flagged memcall-overflow (memset 0x18 over the 0x14-byte local)', any(r_[0] == 'memcall-overflow' for r_ in r504), r504)
        hard = {'memcall-overflow', 'local-overflow', 'memsize', 'field-write-beyond', 'field-write', 'global-write',
                'field-read-beyond', 'field-read', 'global-read'}
        bad = [r_[:4] for r_ in rows if r_[1] in CLEAN and r_[0] in hard]
        check(f'hand-verified clean functions ({len(CLEAN)}) carry no hard-class row', not bad, bad)
        conf = os.path.join(ABI, 'layout_confirmed.tsv')
        if os.path.exists(conf):
            cr = [l.rstrip('\n').split('\t') for l in open(conf) if l.strip() and not l.startswith('#')]
            fbt = os.path.join(ABI, 'layout_forcebin.txt')
            fb = {l.split()[0] for l in open(fbt) if l.strip() and not l.startswith('#')} if os.path.exists(fbt) else set()
            fb |= {l.split()[0].upper() for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
            miss = [c[0] for c in cr if c[1] == 'bug' and c[0] not in fb]
            check(f'every confirmed bug of layout_confirmed.tsv ({sum(1 for c in cr if c[1] == "bug")}) is proposed in layout_forcebin.txt '
                  'or already routed (src/game/force_bin.txt, b7)', not miss, miss)
        # ---- patches
        wd = os.path.join(td, 'w'); pd = os.path.join(wd, 'ports', 'dreamcast')
        os.makedirs(os.path.join(pd, 'tools', 'gccplugin')); os.makedirs(os.path.join(pd, 'src', 'game'))
        for rel in ('tools/gccplugin/mwret.cc', 'tools/gamelink.py', 'src/game/force_bin.txt'):
            shutil.copy(os.path.join(PORT, rel), os.path.join(pd, rel))
        inte, frac, det = PS.integrated(os.path.join(PATCHES, 'layout_check.patch'))   # decided from the code content
        if inte: ok, msg = True, ''; print(f'     layout_check.patch is integrated ({det}); testing the current files')
        else:
            r = subprocess.run(['git', 'apply', os.path.join(PATCHES, 'layout_check.patch')], cwd=wd, capture_output=True, text=True)
            ok, msg = r.returncode == 0, r.stderr + f' [content: {det}]'
        check('layout_check.patch applies to (or is integrated in) the current mwret.cc + gamelink.py', ok, msg)
        pf = os.path.join(PATCHES, 'layout_forcebin.patch')
        if os.path.exists(pf):
            r2 = subprocess.run(['git', 'apply', pf], cwd=wd, capture_output=True, text=True)
            fbl = {l.split()[0].upper() for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
            pad = {l[1:].split()[0].upper() for l in open(pf) if l.startswith('+') and not l.startswith('+++') and l[1:].strip() and not l[1:].startswith('#')}
            check('layout_forcebin.patch applies to the current src/game/force_bin.txt (or is integrated: b7)', r2.returncode == 0 or pad <= fbl, r2.stderr)
        try: py_compile.compile(os.path.join(pd, 'tools', 'gamelink.py'), doraise=True); ok = True; err = ''
        except py_compile.PyCompileError as e: ok = False; err = e
        check('patched gamelink.py compiles', ok, err)
        inc = subprocess.run(['sh-elf-g++', '-print-file-name=plugin'], capture_output=True, text=True).stdout.strip() + '/include'
        gmp = os.path.expanduser('~/src/gmpdev/root/usr/include')
        cso = os.path.join(td, 'mwret.so')
        r = subprocess.run(['g++', '-shared', '-fPIC', '-fno-rtti', '-O2', '-I' + inc] + (['-I' + gmp + '/x86_64-linux-gnu', '-I' + gmp] if os.path.isdir(gmp) else [])
                           + ['-o', cso, os.path.join(pd, 'tools', 'gccplugin', 'mwret.cc')], capture_output=True, text=True)
        check('patched mwret.cc builds (Makefile command)', r.returncode == 0, r.stderr[-400:])
        if r.returncode == 0:
            import abi_sweep as W
            srcs = [os.path.join(G.SRC, 'gameplay', 's116_func_00504B80.cpp'), os.path.join(G.SRC, 'gameplay', 't84_func_0028E300.cpp'),
                    os.path.join(G.SRC, 'gameplay', 'setVar_001F39C0.cpp'), os.path.join(G.SRC, 'gameplay', 'CC_CVector_36_Construct_0028F820.cpp'),
                    os.path.join(G.SRC, 'gameplay', 't105_func_001E3CA0.cpp'), os.path.join(G.SRC, 'gameplay', 'm06_func_00191E20.cpp'),
                    os.path.join(G.SRC, 'gameplay', 't68_func_00351300.cpp')]
            ext = os.path.join(ABI, 'layout_extent.txt'); env = dict(os.environ, MWRET_LAYOUT_EXT=ext)
            same = 0; rep = ''
            for k, s_ in enumerate(srcs):
                txt, _ = W.gen_text(s_, None, open(s_, errors='replace').read())
                if txt is None: continue
                g = os.path.join(td, f'u{k}.cpp'); open(g, 'w').write(txt)
                objs = []
                for tag, plug in (('cur', G.MWRET), ('pat', cso)):
                    o = os.path.join(td, f'u{k}.{tag}.o')
                    rr = subprocess.run([G.CXX] + G.FLAGS + ['-fpcc-struct-return', '-fplugin=' + plug] + G.DECOMP_FLAGS
                                        + ['-iquote', os.path.dirname(s_), g, '-o', o], capture_output=True, text=True, env=env)
                    if tag == 'pat': rep += rr.stderr
                    objs.append(subprocess.run(['sh-elf-objdump', '-d', '-r', o], capture_output=True, text=True).stdout.split('\n', 3)[-1])
                same += objs[0] == objs[1]
            check(f'patched mwret: objects byte-identical in code ({same}/{len(srcs)})', same == len(srcs))
            check('patched mwret reports 0x504B80: "mwret-layout: ... memset of 24 bytes at +0 over the 20-byte local"',
                  'func_00504B80: memset of 24 bytes at +0 over the 20-byte local' in rep, rep[-400:])
            if os.path.exists(ext):
                check('patched mwret + layout_extent.txt reports the callee-extent cases (0x191E20: 0x201EA0 a1 40 B over 36; '
                      '0x351300: CVector_Construct49 48 B over 32) and nothing in the 5 clean units',
                      'func_00191E20: func_00201EA0(a1) write of 40 bytes at +0 over the 36-byte local' in rep
                      and 'func_00351300: CVector_Construct49(a0) write of 48 bytes at +0 over the 32-byte local' in rep
                      and rep.count('mwret-layout:') == 3, rep[-600:])
    finally:
        shutil.rmtree(td, ignore_errors=True)
    print(f'layout: {len(FAILS)} failures')
    return 1 if FAILS else 0


if __name__ == '__main__':
    sys.exit(main())
