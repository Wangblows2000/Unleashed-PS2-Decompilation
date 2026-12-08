#!/usr/bin/env python3
"""Focused test for ABI class 1b (tools/audit/sig_short.py): the case that motivated it, w3_call1_return_arg
instance 0 = 0xE9C00 `void *func_000E9C00(void *a) { func_000E9C30(a); return a; }`. The original jal passes the
caller's a1 on to 0xE9C30, which reads it; the decomp signature drops it.
The family instance is compiled exactly like gamelink (abi_sweep.gen_text + the gamelink decomp command) with the
abidump plugin (its real GCC signature) and to an object (what GCC does with r5). Checks: the signature loses a1, the
original body consumes it at `jal 0xE9C30`, the linked 0xE9C30 reads it -> verdict harmful, fix force_bin; plus
the classifier's negative cases (dtor flag, ldl/ldr merge false positive, benign consumer); and the proposed
tools/audit/patches/force_bin_1b7.patch: applies to the current src/game/force_bin.txt and, applied, routes every OPEN
harmful / possible row of build-abi/sig_short.tsv and every GCC-vtable unit of build-abi/dshadow.tsv to bin2asm.
usage: . ./env.sh; ~/src/venv/bin/python tests/audit/sigshort/run.py"""
import os, re, sys, subprocess, tempfile, shutil
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import abi_sweep as W   # imports gamelink (read-only use)
import abi_link as L
import sig_short as SS
G = W.G
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + ('' if ok or not detail else '  -- ' + str(detail)[:300]))
    if not ok: FAILS.append(name)

def main():
    src = os.path.join(G.SRC, 'families', 'w3_call1_return_arg.cpp')
    txt, is_mw = W.gen_text(src, 0, open(src, errors='replace').read())
    td = tempfile.mkdtemp(prefix='sigshort')
    try:
        g = os.path.join(td, 'e9c00.cpp'); open(g, 'w').write(txt)
        so = os.path.join(PORT, 'build-abi', 'eediv', 'mwret.so')
        plug = ['-fplugin=' + so, '-fplugin-arg-mwret-no-eediv'] if os.path.exists(so) else ['-fplugin=' + G.MWRET]
        base = [G.CXX] + G.FLAGS + ['-fpcc-struct-return'] + plug + G.DECOMP_FLAGS + ['-DFAMILY_INSTANCE=0', '-iquote', os.path.dirname(src), g]
        dump = os.path.join(td, 'd.txt'); obj = os.path.join(td, 'e9c00.o')
        r1 = subprocess.run(base + ['-o', obj], capture_output=True, text=True)
        r2 = subprocess.run([x if x != '-c' else '-S' for x in base] + ['-o', '/dev/null', '-fplugin=' + W.PLUGIN,
                            '-fplugin-arg-abidump-out=' + dump], capture_output=True, text=True)
        check('w3_call1_return_arg instance 0 compiles with the gamelink command (+ abidump)', r1.returncode == 0 and r2.returncode == 0,
              r1.stderr + r2.stderr)
        if r1.returncode or r2.returncode: return 1
        D = {p[1]: p for p in (l.rstrip('\n').split('\t') for l in open(dump)) if p[0] == 'D'}
        params = D.get('func_000E9C00', [''] * 5)[4].replace('-', '')
        check("GCC signature of func_000E9C00 = one pointer ('i')", params == 'i', D.get('func_000E9C00'))
        lk = L.Link()
        mask = lk.mask_def.get(0xE9C00)
        check('argmask_exact: the original 0xE9C00 reads a0 and a1', mask is not None and mask[0] == 2, mask)
        ls = SS.lost(params, mask)
        check('lost(): the signature drops a1', ls == ['a1'], ls)
        ex = SS.explain(0xE9C00, 'a1')
        check('explain(): the original passes a1 on at jal 0xE9C30 (pass-through, no own read)', ex == {'call:000E9C30'}, ex)
        fb, pts = SS.routed()
        form = SS.build_form(lk, fb, pts)
        ls2, cons, verdict = SS.assess(lk, 0xE9C00, mask, ls, form, set())
        check('assess(): 0xE9C30 as linked reads a1 -> verdict harmful', verdict == 'harmful' and cons and cons[0].startswith('a1>call:000E9C30('), (cons, verdict))
        gt = SS.gcc_treatment(obj, 'func_000E9C00', [SS.sh_location('a1', mask)])
        check('GCC object: a1 maps to r5; treatment classified (preserved = works only by accident)', set(gt) == {'r5'} and gt['r5'] in ('preserved', 'clobbered'), gt)
        print(f'     0xE9C00 GCC r5: {gt["r5"]}; routed by the current gamelink: '
              f'{"force_bin" if 0xE9C00 in fb else "passthru_scan" if 0xE9C00 in pts else "NO"}')
        # negative / edge cases of the classifier
        check('is_dtor: MW flag a1 of a D2 dtor is excluded (gamelink dtor wrapper consumes it)', SS.is_dtor('_ZN11CD_000D02D0D2Ev') and not SS.is_dtor('func_000E9C00'))
        check("lost(): argmask's conservative stack flag ignored below 8 int registers", SS.lost('i', (1, 0, 1, set())) == [])
        check('lost(): floats past the signature are lost (0x521DD0 shape: 2 ints, needs f12-f14)', SS.lost('ii', (2, 3, 1, set())) == ['f12', 'f13', 'f14'])
        check('sh_location: f12/f13/f14 -> fr5/fr4/fr7, a1 -> r5, a4 -> stack',
              [SS.sh_location(r, (5, 3, 0, set())) for r in ('f12', 'f13', 'f14', 'a1', 't0')] == ['fr5', 'fr4', 'fr7', 'r5', 'stack'])
        ex2 = SS.explain(0x1F4B60, 'a1')
        check('explain(): SqObject_GetSize a1 is only an ldl/ldr merge destination (false positive)', ex2 and all(e.startswith('merge:') for e in ex2), ex2)
        check('native_arity: strcpy reads 2 int args (0x23BD20 tail-jumps to it with src in a1)', SS.native_arity('strcpy') == (2, 0))
        # the proposed force_bin set (A: class 1b OPEN rows, B: GCC-vtable units)
        pt = os.path.join(PORT, 'tools', 'audit', 'patches', 'force_bin_1b7.patch')
        wd = os.path.join(td, 'fb'); os.makedirs(os.path.join(wd, 'ports', 'dreamcast', 'src', 'game'))
        fbp = os.path.join(wd, 'ports', 'dreamcast', 'src', 'game', 'force_bin.txt')
        shutil.copy(os.path.join(PORT, 'src', 'game', 'force_bin.txt'), fbp)
        r = subprocess.run(['git', 'apply', pt], cwd=wd, capture_output=True, text=True)
        if r.returncode:   # already integrated by the lead (b5): the current file is the patched state
            rv = subprocess.run(['git', 'apply', '-R', '--check', pt], cwd=wd, capture_output=True, text=True)
            if rv.returncode == 0: print('     force_bin_1b7.patch already applied in the current src/game/force_bin.txt'); r = rv
            else:   # integrated, then later lead edits moved its context: every added address is listed in the file
                have = {l.split()[0].upper() for l in open(fbp) if l.strip() and not l.startswith('#')}
                add = [l[1:].split()[0].upper() for l in open(pt) if l.startswith('+') and not l.startswith('+++') and l[1:].strip() and not l[1:].startswith('#')]
                if add and all(a in have for a in add):
                    print(f'     force_bin_1b7.patch integrated: all {len(add)} added addresses are in the current src/game/force_bin.txt'); r = rv; r.returncode = 0
        check('force_bin_1b7.patch applies to (or is already applied in) the current src/game/force_bin.txt', r.returncode == 0, r.stderr)
        tsv = os.path.join(PORT, 'build-abi', 'sig_short.tsv'); dsv = os.path.join(PORT, 'build-abi', 'dshadow.tsv')
        if r.returncode == 0 and os.path.exists(tsv):
            fb2, _ = SS.routed(fbp)
            rows = [l.split('\t') for l in open(tsv).read().splitlines()[1:]]
            need = {int(x[0], 16) for x in rows if x[7] == 'OPEN' and x[9] in ('harmful', 'possible')}
            vt = {int(m, 16) for l in (open(dsv).read().splitlines()[1:] if os.path.exists(dsv) else [])
                  if l.split('\t')[4] == 'BUG gcc-vtable' for m in re.findall(r'unit addrs ([0-9A-F]{8})', l)}
            miss = sorted(f'{a:08X}' for a in need | vt if a not in fb2 and a not in pts)
            padd = {int(l[1:].split()[0], 16) for l in open(pt) if l.startswith('+') and not l.startswith('+++') and l[1:].strip() and not l[1:].startswith('#')}
            intg = bool(padd) and padd <= set(SS.routed(os.path.join(PORT, 'src', 'game', 'force_bin.txt'))[0])   # lead integrated it: rows now say force_bin
            check(f'patched force_bin routes all {len(need)} OPEN harmful/possible 1b rows + {len(vt)} GCC-vtable units'
                  + (f' (patch integrated: its {len(padd)} addresses are routed)' if intg and not need else ''), not miss and (need or intg), miss)
            fixed = {int(x[0], 16) for x in rows if x[7] == 'OPEN' and x[9] in ('benign', 'false-positive')}
            check('benign / false-positive rows are not forced', not (fixed & (set(fb2) - set(fb))), sorted(fixed & set(fb2)))
    finally:
        shutil.rmtree(td)
    print(f'sigshort: {len(FAILS)} failures')
    return 1 if FAILS else 0

if __name__ == '__main__':
    sys.exit(main())
