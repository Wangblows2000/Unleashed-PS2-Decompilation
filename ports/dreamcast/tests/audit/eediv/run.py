#!/usr/bin/env python3
"""Standalone test for tools/audit/patches/mwret_eediv.patch (EE division semantics in the decomp GCC plugin).
1. applies the patch to a copy of tools/gccplugin/mwret.cc and builds it (Makefile's command) -> build-abi/eediv/mwret.so
2. sem.cpp: compiles with the patched plugin (and -fplugin-arg-mwret-no-eediv as the baseline), checks the disassembly
3. host semantics: the plugin's GIMPLE for sem.cpp -> C (gimple2c.py) vs the mips2c prelude vs the EE rules (host_main.c)
4. decomp sites 0xD9040 (1.0/(float)D_0087C330[0]), 0x5145D0, 0x51A7E0: exact gamelink compile command on the
   prepared unit text (build-abi/src, tools/audit/abi_sweep.py), disassembly + bytes per site -> build-abi/eediv/*.dis
usage: . ./env.sh; ~/src/venv/bin/python tests/audit/eediv/run.py     (heavy steps go through tools/memguard.sh 1000)"""
import os, re, sys, shutil, hashlib, subprocess, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(PORT, 'tools'))
import gamelink as G
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit'))
import patchstate as PS
OUT = os.path.join(PORT, 'build-abi', 'eediv'); os.makedirs(OUT, exist_ok=True)
MG = [os.path.join(PORT, 'tools', 'memguard.sh'), '1000']
PATCH = os.path.join(PORT, 'tools', 'audit', 'patches', 'mwret_eediv.patch')
SO = os.path.join(OUT, 'mwret.so')
OBJDUMP = G.CXX.replace('g++', 'objdump'); READELF = G.CXX.replace('g++', 'readelf')
FAILS = []

def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + ('' if ok or not detail else '  -- ' + str(detail)[:300]))
    if not ok: FAILS.append(name)

def build_plugin():
    td = tempfile.mkdtemp(prefix='eediv')
    try:
        d = os.path.join(td, 'ports', 'dreamcast', 'tools', 'gccplugin'); os.makedirs(d)
        shutil.copy(os.path.join(PORT, 'tools', 'gccplugin', 'mwret.cc'), d)
        inte, frac, det = PS.integrated(PATCH)   # integrated by the lead (decided from the code content): test the current file
        if inte:
            ok, msg = True, ''; print(f'     mwret_eediv.patch is integrated in tools/gccplugin/mwret.cc ({det}); testing the current file')
        else:
            r = subprocess.run(['patch', '-p1', '-s', '-N', '-d', td, '-i', PATCH], capture_output=True, text=True)
            ok, msg = r.returncode == 0, r.stdout + r.stderr + f' [content: {det}]'
        check('mwret_eediv.patch applies to (or is integrated in) the current tools/gccplugin/mwret.cc', ok, msg)
        src = open(os.path.join(d, 'mwret.cc'), 'rb').read()
        key = hashlib.sha1(src).hexdigest()
        if os.path.exists(SO) and os.path.exists(SO + '.key') and open(SO + '.key').read() == key: return
        open(os.path.join(OUT, 'mwret_patched.cc'), 'wb').write(src)
        inc = subprocess.run(['sh-elf-g++', '-print-file-name=plugin'], capture_output=True, text=True).stdout.strip() + '/include'
        gmp = os.path.expanduser('~/src/gmpdev/root/usr/include')
        cmd = MG + ['g++', '-shared', '-fPIC', '-fno-rtti', '-O2', '-I' + inc] + \
              (['-I' + gmp + '/x86_64-linux-gnu', '-I' + gmp] if os.path.isdir(gmp) else []) + \
              ['-Wall', '-o', SO, os.path.join(OUT, 'mwret_patched.cc')]
        r = subprocess.run(cmd, capture_output=True, text=True)
        warn = [l for l in r.stderr.splitlines() if 'warning' in l or 'error' in l]
        check('patched plugin builds with the Makefile command (+ -Wall, no warnings)', r.returncode == 0 and not warn, '\n'.join(warn) or r.stderr[-500:])
        if r.returncode == 0: open(SO + '.key', 'w').write(key)
    finally: shutil.rmtree(td)

def compile_unit(src, obj, eediv=True, extra=(), iquote=None, text=None):
    """gamelink compile_one command for a decomp unit, plugin swapped for the patched one."""
    xinc = ['-include', G.XARGS_H] if text and any(n in text for n in G.XARGS_NAMES) else []
    lang = ['-x', 'c'] if src.endswith('.c') else []
    cmd = [G.CXX] + G.FLAGS + ['-fpcc-struct-return', '-fplugin=' + SO] + (['-fplugin-arg-mwret-no-eediv'] if not eediv else []) \
          + G.DECOMP_FLAGS + xinc + lang + (['-iquote', iquote] if iquote else []) + list(extra) + [src, '-o', obj]
    r = subprocess.run(MG + cmd, capture_output=True, text=True)
    return r

def funcs(obj):
    """{symbol: (size, [disassembly lines])} for the .text functions of obj."""
    sizes = {}
    for l in subprocess.run([READELF, '-sW', obj], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) >= 8 and p[3] == 'FUNC': sizes[p[7]] = int(p[2])
    out, cur = {}, None
    for l in subprocess.run([OBJDUMP, '-dr', obj], capture_output=True, text=True).stdout.splitlines():
        m = re.match(r'^[0-9a-f]+ <(\S+)>:', l)
        if m: cur = m.group(1); out[cur] = (sizes.get(cur, 0), []); continue
        if cur and re.match(r'^\s+[0-9a-f]+:', l): out[cur][1].append(l)
    return out

def stats(lines):
    ins = [l.split('\t')[2].strip() if len(l.split('\t')) > 2 else '' for l in lines]
    return {'fdiv': sum(1 for i in ins if i.startswith('fdiv')), 'fsqrt': sum(1 for i in ins if i.startswith('fsqrt')),
            'fabs': sum(1 for i in ins if i.startswith('fabs')), 'exp': sum('7f800000' in l for l in lines),
            'fmax': sum('7f7fffff' in l for l in lines), 'fsrra': sum(1 for i in ins if i.startswith('fsrra')),
            'sqrtcall': sum('R_SH_DIR32\t_sqrtf' in l for l in lines)}

def code(f):
    """(size, instruction bytes) of a function: address-independent identity."""
    return [l.split('\t')[1].strip() for l in f[1] if 'R_SH_' not in l and len(l.split('\t')) > 2
            and l.split('\t')[2].strip() != 'nop']   # literal-pool alignment padding depends on the start address

def main():
    build_plugin()
    if not os.path.exists(SO): return 1
    # -- 2. sem.cpp ---------------------------------------------------------------------------------------------
    sem = os.path.join(HERE, 'sem.cpp'); so, sb = os.path.join(OUT, 'sem.o'), os.path.join(OUT, 'sem_base.o')
    gim = os.path.join(OUT, 'sem.gimple')
    r = compile_unit(sem, so, extra=['-fplugin-arg-mwret-eediv-stats', '-fdump-tree-gimple=' + gim])
    check('sem.cpp compiles with the patched plugin', r.returncode == 0, r.stderr)
    st = re.search(r'mwret-eediv: div (\d+) rsqrt (\d+) sqrt (\d+) const-skipped (\d+)', r.stderr)
    check('stats: 7 divisions, 1 rsqrt, 1 sqrt rewritten, 1 constant divisor skipped (double untouched)',
          st and st.groups() == ('7', '1', '1', '1'), r.stderr)
    r = compile_unit(sem, sb, eediv=False)
    check('baseline (-fplugin-arg-mwret-no-eediv) compiles', r.returncode == 0, r.stderr)
    fe, fb = funcs(so), funcs(sb)
    s = {k: stats(v[1]) for k, v in fe.items()}
    check('sem_div: one fdiv, Fmax literal, exponent-mask literal', s['_sem_div']['fdiv'] == 1 and s['_sem_div']['fmax'] and s['_sem_div']['exp'], s['_sem_div'])
    # -Os with -fmath-errno (gamelink flags): sqrtf stays a call (to __wrap_sqrtf, ee_sqrtf.patch); fsqrt if inlined
    sq = lambda d: d['fsqrt'] + d['sqrtcall'] == 1
    check('sem_rsq: fabs(x) -> sqrtf -> one fdiv, no fsrra', s['_sem_rsq']['fabs'] == 1 and sq(s['_sem_rsq']) and s['_sem_rsq']['fdiv'] == 1 and not s['_sem_rsq']['fsrra'], s['_sem_rsq'])
    check('sem_sqrt: fabs(x) -> sqrtf', s['_sem_sqrt']['fabs'] == 1 and sq(s['_sem_sqrt']), s['_sem_sqrt'])
    check('sem_cdiv (a / 4.0f): byte-identical to the baseline', code(fe['_sem_cdiv']) == code(fb['_sem_cdiv']))
    check('sem_ddiv (double): byte-identical to the baseline', code(fe['_sem_ddiv']) == code(fb['_sem_ddiv']))
    check('sem_czero (a / 0.0f): no fdiv, folded to +-Fmax', s['_sem_czero']['fdiv'] == 0 and s['_sem_czero']['fmax'], s['_sem_czero'])
    check('sem_nest: two fdiv (one per division)', s['_sem_nest']['fdiv'] == 2, s['_sem_nest'])
    # decomp C units (-x c): the C front end runs the same PRE_GENERICIZE hook
    cs = os.path.join(OUT, 'sem_c.c'); co = os.path.join(OUT, 'sem_c.o')
    open(cs, 'w').write('float sem_cdivf(float a, float b) { return a / b; }\nfloat sem_cconst(float a) { return a / 3.0f; }\n')
    r = compile_unit(cs, co, extra=['-fplugin-arg-mwret-eediv-stats'])
    fc = funcs(co) if r.returncode == 0 else {}
    check('C unit: a / b rewritten (fdiv + Fmax literal), a / 3.0f untouched',
          r.returncode == 0 and 'div 1 rsqrt 0 sqrt 0 const-skipped 1' in r.stderr and stats(fc['_sem_cdivf'][1])['fmax']
          and not stats(fc['_sem_cconst'][1])['fmax'], r.stderr)
    # -- 3. host semantics --------------------------------------------------------------------------------------
    sys.path.insert(0, HERE); import gimple2c
    open(os.path.join(OUT, 'sem_host.c'), 'w').write(gimple2c.convert(open(gim).read()))
    t = open(os.path.join(PORT, 'tools', 'mips2c.py')).read()
    # the prelude as integrated (b17+: always_inline added by the lead, ee_div.patch had plain `static inline`)
    pre = re.compile(r'^static inline (?:__attribute__\(\(always_inline\)\) )?f32 (dc_ee_f|dc_ee_rsqrtf)\(', re.M)
    st = {m.group(1): m.start() for m in pre.finditer(t)}
    blk = t[st['dc_ee_f']:]
    blk = blk[:blk.index('\n}\n', st['dc_ee_rsqrtf'] - st['dc_ee_f']) + 3]
    open(os.path.join(OUT, 'prelude.h'), 'w').write('#include <string.h>\n#include <math.h>\ntypedef float f32; typedef unsigned int u32;\n' + blk)
    exe = os.path.join(OUT, 'host_test')
    r = subprocess.run(MG + ['gcc', '-std=gnu11', '-O1', '-frounding-math', '-fwrapv', '-msse2', '-I', OUT, os.path.join(HERE, 'host_main.c'),
                             '-o', exe, '-lm'], capture_output=True, text=True)
    check('host test builds from the plugin GIMPLE (gimple2c) + mips2c prelude', r.returncode == 0, r.stderr)
    if r.returncode == 0:
        r = subprocess.run([exe], capture_output=True, text=True)
        open(os.path.join(OUT, 'host_test.txt'), 'w').write(r.stdout)
        for l in r.stdout.splitlines(): print('     ' + l)
        check('host semantics: plugin == mips2c prelude == EE rules', r.returncode == 0 and 'EEDIV-HOST DONE 0 failures' in r.stdout)
    # -- 4. decomp sites ----------------------------------------------------------------------------------------
    rep = []
    for name, fn in (('s22_func_000D9040', '_func_000D9040'), ('t76_func_005145D0', '_func_005145D0'), ('p5_func_0051A7E0', '_func_0051A7E0')):
        gsrc = os.path.join(PORT, 'build-abi', 'src', 'gameplay', name + '.cpp.cpp')
        txt = open(gsrc).read(); iq = os.path.join(G.SRC, 'gameplay')
        oe, ob = os.path.join(OUT, name + '.o'), os.path.join(OUT, name + '_base.o')
        r1 = compile_unit(gsrc, oe, iquote=iq, text=txt, extra=['-fplugin-arg-mwret-eediv-stats'])
        r2 = compile_unit(gsrc, ob, eediv=False, iquote=iq, text=txt)
        if r1.returncode or r2.returncode: check(f'{name} compiles', False, r1.stderr + r2.stderr); continue
        n = int(re.search(r'mwret-eediv: div (\d+)', r1.stderr).group(1)) + int(re.search(r'rsqrt (\d+)', r1.stderr).group(1))
        e, b = funcs(oe)[fn], funcs(ob)[fn]
        se = stats(e[1])
        open(os.path.join(OUT, name + '.dis'), 'w').write(f'# {name}: eediv {e[0]} bytes, baseline {b[0]} bytes, {n} sites\n' + '\n'.join(e[1]) + '\n')
        check(f'{name}: {n} site(s), {se["fdiv"]} fdiv, each guarded (exponent mask + Fmax literals)',
              n >= 1 and se['fdiv'] == n and se['exp'] >= 1 and se['fmax'] >= 1, se)
        rep.append((name, n, b[0], e[0]))
        print(f'     {name}: {b[0]} -> {e[0]} bytes ({n} site(s), {(e[0] - b[0]) / n:+.1f} bytes/site)')
    with open(os.path.join(OUT, 'sites.txt'), 'w') as f:
        for x in rep: f.write('%s\t%d\t%d\t%d\n' % x)
    print(f'eediv: {len(FAILS)} failures')
    return 1 if FAILS else 0

if __name__ == '__main__':
    sys.exit(main())
