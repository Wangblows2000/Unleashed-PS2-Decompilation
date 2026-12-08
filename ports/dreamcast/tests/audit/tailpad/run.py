#!/usr/bin/env python3
"""Focused test for MW base-class tail padding (docs/ABI_AUDIT.md section 13): tools/audit/tailpad.py and
tools/audit/patches/mw_tailpad.patch (gamelink.py: tailpad() on every decomp C++ unit).
  * mw_tailpad.patch applies to a copy of tools/gamelink.py; the patched module's tailpad() is the measured one
    (same source as tools/audit/tailpad.py) and is part of the rewrite stamp;
  * synthetic layouts compiled with the exact decomp command (-Os, mwret plugin, decomp flags): boost
    sp_counted_impl_p (base s64,s64,vptr: px_ 0x14 -> 0x18, block 0x18 -> 0x20), a non-POD {int,char} base, a
    dependent template base, two bases in both orders, a base-only derived class used as a base again; unchanged:
    POD bases, empty bases (EBO, __is_empty), aggregate initialisation, enum bases, `::` in template arguments,
    comments / strings, packed classes;
  * the real unit families/boost_shared_ptr_new.cpp instance 0 (0x0F7610): only CFreeCamera_MakeSharedPtr changes,
    to new(32) and the px_ store at +24 (the original `li a0,0x20` / `sw @0x18`).
usage: . ./env.sh; tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/tailpad/run.py"""
import os, re, sys, subprocess, tempfile, shutil, inspect
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import tailpad as T
import gamelink as G
ABI = os.path.join(PORT, 'build-abi'); PATCHES = os.path.join(PORT, 'tools', 'audit', 'patches')
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + ('' if ok or not detail else '  -- ' + str(detail)[:300]))
    if not ok: FAILS.append(name)


def cc(src_txt, td, name):
    p = os.path.join(td, name + '.cpp'); open(p, 'w').write(src_txt)
    cmd = [G.CXX] + ['-S' if f == '-c' else f for f in G.FLAGS] + ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS + [p, '-o', p + '.s']
    r = subprocess.run(cmd, capture_output=True, text=True)
    return (open(p + '.s').read() if r.returncode == 0 else None), r.stderr


def ints(asm):
    """`int v_xxx = ...;` globals -> {name: value} from the .s data."""
    out = {}; cur = None
    for l in asm.splitlines():
        m = re.match(r'^_(v_\w+):$', l)
        if m: cur = m.group(1); continue
        m = re.match(r'^\s*\.long\s+(-?\d+)$', l)
        if m and cur: out[cur] = int(m.group(1)); cur = None
    return out


SYN = r'''
#include "common.h"
struct boost_detail_sp_counted_base { s64 use_count_; s64 weak_count_; void* __mwvp; boost_detail_sp_counted_base(); };
struct SpImpl : boost_detail_sp_counted_base { void* px_; SpImpl(void* p) : px_(p) {} };
SpImpl* mk(void* p) { return new SpImpl(p); }
struct NA { int a; char c; NA(); };            // non-POD, dsize 5, sizeof 8
struct ND : NA { char d; };
class NC : public NA { public: char d; };
struct NF final : NA { char d; };
struct POD { int a; char c; };                // POD for layout: GCC already uses sizeof
struct PD : POD { char d; };
struct EB {}; struct E2 : EB {}; struct E3 : E2 { int a; };
template<class X> struct TB { X a; char c; TB(); };
template<class X> struct TD : TB<X> { char d; };
struct M1 : NA, EB { char d; };
struct M2 : EB, NA { char d; };
struct BO : boost_detail_sp_counted_base {};
struct BO2 : BO { char z; };
namespace ns { struct K { int a; char c; K(); }; }
template<class X> struct TK { X v; };
template<> struct TK<ns::K> : ns::K { char d; };
struct AG : POD { int x; };
AG ag = {{1, 2}, 3};
enum class EC : u8 { A, B };
/* struct CM : NA { char d; }; */
const char* str = "struct SS : NA { char d; };";
struct __attribute__((packed)) PK : NA { char d; };
int v_sp_size = sizeof(SpImpl), v_sp_px = __builtin_offsetof(SpImpl, px_);
int v_nd = __builtin_offsetof(ND, d), v_nc = sizeof(NC), v_nf = __builtin_offsetof(NF, d), v_pd = __builtin_offsetof(PD, d);
int v_e3 = 100 + __builtin_offsetof(E3, a), v_e3s = sizeof(E3), v_e2empty = __is_empty(E2);
int v_td = __builtin_offsetof(TD<int>, d), v_m1 = __builtin_offsetof(M1, d), v_m2 = __builtin_offsetof(M2, d);
int v_bo2 = __builtin_offsetof(BO2, z), v_tk = __builtin_offsetof(TK<ns::K>, d), v_ag = sizeof(AG), v_ec = sizeof(EC);
int v_pk = __builtin_offsetof(PK, d);
'''


def main():
    td = tempfile.mkdtemp()
    try:
        # patch -> patched gamelink copy
        w = os.path.join(td, 'w', 'ports', 'dreamcast', 'tools'); os.makedirs(w)
        shutil.copy(os.path.join(PORT, 'tools', 'gamelink.py'), w)
        integrated = 'def tailpad(' in open(os.path.join(PORT, 'tools', 'gamelink.py')).read()
        r = subprocess.run(['patch', '-p1', '-s', '-N', '-d', os.path.join(td, 'w'), '-i', os.path.join(PATCHES, 'mw_tailpad.patch')], capture_output=True, text=True)
        check('mw_tailpad.patch applies to tools/gamelink.py (or is integrated)', r.returncode == 0 or integrated, r.stdout + r.stderr)
        gp = os.path.join(w, 'gamelink.py') if r.returncode == 0 else os.path.join(PORT, 'tools', 'gamelink.py')
        lc = os.path.join(PATCHES, 'layout_check.patch')   # the other pending gamelink.py patch (deferred b8 full recompile)
        if os.path.exists(lc) and r.returncode == 0:
            r3 = subprocess.run(['git', 'apply', '--check', '--include=ports/dreamcast/tools/gamelink.py', lc], cwd=os.path.join(td, 'w'), capture_output=True, text=True)
            check('layout_check.patch (gamelink.py part) still applies on top of mw_tailpad.patch', r3.returncode == 0, r3.stderr)
        gtxt = open(gp).read()
        # the patched module's tail-padding block (TP_HEAD .. tailpad), executed alone (gamelink's import needs build/ files)
        import types
        i0 = gtxt.find('TP_HEAD = '); i1 = gtxt.find('\ndef tailpad(', i0); i2 = gtxt.find("\nSYNC_RE = ", i1)   # the patch inserts the block right before SYNC_RE
        blk = gtxt[i0:i2] if min(i0, i1, i2) > 0 else ''
        GP = types.SimpleNamespace(); ns = {'re': re}
        try: exec(compile(blk, gp, 'exec'), ns); ok = 'tailpad' in ns
        except Exception as e: ok = False
        check('patched gamelink.py defines the tail-padding block', ok, blk[:200])
        if not ok: return
        for k in ('tailpad', 'tp_bases', 'TP_HEAD', 'TP_STRIP'): setattr(GP, k, ns[k])
        src_of = lambda name: re.search(r'^def ' + name + r'\(.*?(?=^\S)', gtxt + '\nEND', re.M | re.S).group(0).rstrip()
        check('patched gamelink: tailpad() / tp_bases() / TP_HEAD identical to tools/audit/tailpad.py',
              src_of('tailpad') == inspect.getsource(T.tailpad).rstrip() and src_of('tp_bases') == inspect.getsource(T.tp_bases).rstrip()
              and GP.TP_HEAD.pattern == T.TP_HEAD.pattern and GP.TP_STRIP.pattern == T.TP_STRIP.pattern)
        check('patched gamelink: tailpad is part of the rewrite stamp and runs on .cpp units after the hw / long64 / sync rewrites',
              'inspect.getsource(tailpad)' in gtxt and re.search(r"if src\.endswith\('\.cpp'\):.*\n\s+txt2, ntp = tailpad\(txt2\); nhw \+= ntp", gtxt) is not None
              and gtxt.index('txt2, ntp = tailpad') > gtxt.index("re.subn(SYNC_RE"))
        check('patched gamelink: tail-padded units get a per-unit+instance hw/ file (or hw/ paths are relative already)',
              "rel + tag + '.cpp' if ntp" in gtxt or "os.path.join(OUT, 'hw', os.path.basename(src))" not in gtxt)

        # rewrite unit behaviour
        t2, n = GP.tailpad(SYN)
        heads = re.findall(r'\b(?:struct|class)\s+(\w+)\s*(?:<[^{};]*?>)?\s*(?:final\s*)?:(?!:)[^{};]*\{ typedef char', t2)
        want = ['SpImpl', 'ND', 'NC', 'NF', 'PD', 'E2', 'E3', 'TD', 'M1', 'M2', 'BO', 'BO2', 'TK', 'AG']
        check('tailpad rewrites exactly the derived classes (not enum bases, comments, strings, packed)', heads == want, (heads, n))
        check('tailpad: idempotent text outside the inserted bit-fields', re.sub(r' typedef char __attribute__\(\(aligned\(.*?\)\)\) __mw_tpt; __mw_tpt : 0; ', '', t2) == SYN)
        a0, e0 = cc(SYN, td, 'gcc'); a1, e1 = cc(t2, td, 'mw')
        check('synthetic unit compiles with and without the rewrite (decomp command)', a0 is not None and a1 is not None, (e0 + e1)[-300:])
        if a0 is None or a1 is None: return
        g, m = ints(a0), ints(a1)
        exp_gcc = {'v_sp_size': 24, 'v_sp_px': 20, 'v_nd': 5, 'v_bo2': 20, 'v_td': 5, 'v_tk': 5, 'v_m1': 5}
        check('GCC baseline reuses base tail padding (the bug)', all(g.get(k) == v for k, v in exp_gcc.items()), {k: g.get(k) for k in exp_gcc})
        exp = {'v_sp_size': 32, 'v_sp_px': 24, 'v_nd': 8, 'v_nc': 12, 'v_nf': 8, 'v_pd': 8, 'v_e3': 100, 'v_e3s': 4, 'v_e2empty': 1,
               'v_td': 8, 'v_m1': 8, 'v_m2': 8, 'v_bo2': 24, 'v_tk': 8, 'v_ag': 12, 'v_ec': 1, 'v_pk': g.get('v_pk')}
        check('rewritten: MW layout (fields at sizeof(base)); POD / empty / aggregate / enum / packed unchanged',
              all(m.get(k) == v for k, v in exp.items()), {k: (g.get(k), m.get(k)) for k, v in exp.items() if m.get(k) != v})
        check('rewritten: new SpImpl allocates 32 and stores px_ at +24', re.search(r'mov\s+#32,r4', a1) is not None and '@(24,' in a1
              and re.search(r'mov\s+#24,r4', a0) is not None, '')
        check('aggregate initialisation unchanged ({{1,2},3} -> 1,2,3)', re.search(r'_ag:\s*\n\s*\.long\s+1\s*\n\s*\.byte\s+2[\s\S]*?\.long\s+3', a1) is not None
              or re.search(r'_ag:[\s\S]{0,120}\.long\s+3', a1) is not None, re.findall(r'_ag:[\s\S]{0,120}', a1)[:1])

        # real unit: families/boost_shared_ptr_new.cpp instance 0 (generated text from layout_sweep)
        ms = os.path.join(ABI, 'msrc', 'families', 'boost_shared_ptr_new.cpp.0.cpp')
        if os.path.exists(ms):
            txt = open(ms, errors='replace').read()
            if '__mw_tpt' in txt:   # gamelink already rewrites (integrated): baseline = the text without the inserted bit-fields
                txi = txt; txt = T.TP_INS.sub('', txt)
                check('integrated gamelink text == tailpad(text without the inserted bit-fields) (boost_shared_ptr_new #0)', GP.tailpad(txt)[0] == txi)
            txt2, n2 = GP.tailpad(txt)
            def comp(t, name):
                p = os.path.join(td, name + '.cpp'); open(p, 'w').write(t)
                cmd = [G.CXX] + ['-S' if f == '-c' else f for f in G.FLAGS] + ['-fpcc-struct-return', '-fplugin=' + G.MWRET] + G.DECOMP_FLAGS \
                    + ['-DFAMILY_INSTANCE=0', '-iquote', os.path.join(G.SRC, 'families'), p, '-o', p + '.s']
                rr = subprocess.run(cmd, capture_output=True, text=True)
                return T.norm_asm(open(p + '.s').read()) if rr.returncode == 0 else None
            fa, fb = comp(txt, 'sp_a'), comp(txt2, 'sp_b')
            ch = sorted(k for k in set(fa or {}) | set(fb or {}) if (fa or {}).get(k) != (fb or {}).get(k)) if fa and fb else None
            body = fb.get('_CFreeCamera_MakeSharedPtr', '') if fb else ''
            check('boost_shared_ptr_new #0 (0x0F7610): only CFreeCamera_MakeSharedPtr changes: new(32), px_ at +24',
                  ch == ['_CFreeCamera_MakeSharedPtr'] and re.search(r'mov\s+#32,r4', body) and '@(24,' in body, ch)
        else:
            print('info build-abi/msrc missing (layout_sweep.py not run): real-unit check skipped')
    finally:
        shutil.rmtree(td, ignore_errors=True)


main()
print(f'tailpad: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
