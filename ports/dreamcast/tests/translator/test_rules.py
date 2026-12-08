#!/usr/bin/env python3
"""Focused host tests for translator / linker ABI rules (docs/COMPATIBILITY.md rows). No game data needed except
where noted (skipped when ~/Desktop/game is absent). Run: python3 tests/translator/test_rules.py"""
import os, re, sys, struct, subprocess, tempfile, shutil

PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(PORT, 'tools'))
import mips2c, gamelink

FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({detail})' if detail and not ok else ''))
    if not ok: FAILS.append(name)

def enc_j(op, tgt): return (op << 26) | ((tgt >> 2) & 0x3FFFFFF)
def enc_i(op, rs, rt, imm): return (op << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF)
def enc_r(rs, rt, rd, fn): return (rs << 21) | (rt << 16) | (rd << 11) | fn

# 1. mips_dest: the GPR an instruction writes (jal target bits are not an rt field; R-type writes rd)
A1, S0, A0, RA, V0 = 5, 16, 4, 31, 2
check('mips_dest jal -> ra', gamelink.mips_dest(enc_j(3, 0x145AF0)) == RA)
check('mips_dest j -> none', gamelink.mips_dest(enc_j(2, 0x145AF0)) is None)
check('mips_dest daddu rd', gamelink.mips_dest(enc_r(S0, 0, A0, 0x2D)) == A0)
check('mips_dest sw -> none', gamelink.mips_dest(enc_i(0x2B, 29, A1, 4)) is None)
check('mips_dest lw -> rt', gamelink.mips_dest(enc_i(0x23, 29, A1, 4)) == A1)
check('mips_dest addiu -> rt', gamelink.mips_dest(enc_i(0x09, A1, A1, 0x10)) == A1)
check('mips_dest jalr -> rd', gamelink.mips_dest(enc_r(25, 0, RA, 0x09)) == RA)
check('mips_dest mult -> none', gamelink.mips_dest(enc_r(A0, A1, 0, 0x18)) is None)

# 2. mips2c fold_addr: lui before a call, addiu in the NEXT call's delay slot -> &func_X (not the MIPS address)
ASM = '''#include "common.h"
extern "C" void ext_a(void);
extern "C" void ext_b(void);
extern "C" asm void t_fold(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    jal ext_a
    addiu a1, zero, 0x1
    lui a2, 0x2E
    addiu a1, zero, 0x1
    jal ext_b
    addiu a2, a2, 0x4220
    lui s0, 0x2E
    jal ext_a
    nop
    addiu a0, s0, 0x4220
    ld ra, 0x10(sp)
    jr ra
    addiu sp, sp, 0x20
}
'''
tmp = tempfile.mkdtemp()
try:
    src = os.path.join(tmp, 't_fold_00100000.cpp'); dst = os.path.join(tmp, 'out.cpp')
    open(src, 'w').write(ASM)
    mips2c.FUNCS = {0x002E4220}
    mips2c.translate_file(src, dst)
    out = open(dst).read()
    check('fold_addr delay slot (a2)', 'r_a2 = (u64)(s64)(s32)(u32)(uintptr_t)&func_002E4220;' in out)
    check('fold_addr callee-saved across jal (s0)', 'r_a0 = (u64)(s64)(s32)(u32)(uintptr_t)&func_002E4220;' in out)
    check('fold_addr no raw 0x4220 add', '+ 16928' not in out)
finally:
    shutil.rmtree(tmp)

# 3. decomp compile flags: a missing return on an error path must return, not fall into other code
CXX = shutil.which('sh-elf-g++')
if CXX:
    tmp = tempfile.mkdtemp()
    try:
        c = os.path.join(tmp, 'nr.cpp'); o = os.path.join(tmp, 'nr.o')
        open(c, 'w').write('extern "C" int g(int); extern "C" void h(int);\n'
                           'extern "C" int f(int a, int c) { if (c) h(c); else h(0);\n'
                           '  if (g(a) >= 0) { h(2); return 0; } else { h(1); } }\n')
        def unreachable(extra):   # optimized tree of f: GCC's inserted __builtin_unreachable on the missing-return path
            subprocess.run([CXX, '-Os', '-m4-single', '-ml', '-w', '-fdump-tree-optimized=' + o + '.t'] + extra + ['-c', c, '-o', o],
                           check=True, cwd=tmp)
            return '__builtin_unreachable' in open(o + '.t').read()
        check('baseline: GCC marks the missing-return path unreachable', unreachable([]))
        check('DECOMP_FLAGS: missing-return path kept (no __builtin_unreachable)', not unreachable(gamelink.DECOMP_FLAGS))
        # same-named inline function with different bodies in two TUs: must stay TU-local (not weak/COMDAT-merged)
        for nm_, body in (('a', 'struct I { int p[10]; int f; }; extern "C" I X; inline I* inst() { return &X; } extern "C" int fa() { return inst()->f; }'),
                          ('b', 'struct I { int p[12]; int f; }; extern "C" I Y; inline I* inst() { return &Y; } extern "C" int fb() { return inst()->f; }')):
            open(os.path.join(tmp, nm_ + '.cpp'), 'w').write(body)
            subprocess.run([CXX, '-Os', '-m4-single', '-ml', '-w', '-fno-inline'] + gamelink.DECOMP_FLAGS + ['-c', nm_ + '.cpp', '-o', nm_ + '.o'], check=True, cwd=tmp)
        syms = subprocess.run([CXX.replace('g++', 'nm'), 'a.o', 'b.o'], capture_output=True, text=True, cwd=tmp).stdout
        check('DECOMP_FLAGS: inline helpers are TU-local (no weak inst() to merge)', ' t __Z4instv' in syms and ' W __Z4instv' not in syms, syms)
        # link fixups: owner's inline own-address export becomes global, non-owner copy stays local; duplicate GCC
        # vtables of a virtual-base class stay global in the first object only
        vb = 'struct B { int b; }; struct D : virtual B { int d; D(); }; D::D() {} '
        for nm_, body in (('own', 'extern "C" inline int func_00123450(int x) { return x + 1; } void* ref = (void*)&func_00123450; ' + vb),
                          ('non', 'extern "C" inline int func_00123450(int x) { return x + 2; } void* ref2 = (void*)&func_00123450; ' + vb.replace('D::D() {}', 'D* mk() { return new D; }')),
                          ('use', 'extern "C" int func_00123450(int); int use(int v) { return func_00123450(v); }')):
            open(os.path.join(tmp, nm_ + '.cpp'), 'w').write(body)
            subprocess.run([CXX, '-Os', '-m4-single', '-ml', '-w'] + gamelink.DECOMP_FLAGS + ['-c', nm_ + '.cpp', '-o', nm_ + '.o'], check=True, cwd=tmp)
        objs = [os.path.join(tmp, x + '.o') for x in ('non', 'own', 'use')]
        defined = set().union(*(gamelink.nm(o, '--defined-only') for o in objs)); undef = set().union(*(gamelink.nm(o, '-u') for o in objs))
        check('fno-weak: local copies are not counted as definitions', 'func_00123450' not in defined and 'func_00123450' in undef)
        gamelink.fno_weak_fixup(objs, {0x123450: objs[1]}, {}, defined, undef)
        tys = {o: {n: t for t, n in gamelink.nm_all(o)} for o in objs}
        check('fno-weak: address owner copy exported', tys[objs[1]].get('_func_00123450') == 'T' and tys[objs[0]].get('_func_00123450') == 't', tys)
        zt = [o for o in objs if tys[o].get('__ZTV1D') == 'R']
        check('fno-weak: one global GCC vtable copy', len(zt) == 1 and tys[objs[1]].get('__ZTV1D') == 'r', tys)
        r = subprocess.run([CXX.replace('g++', 'ld'), '-EL', '-r', '-o', os.path.join(tmp, 'all.o')] + objs, capture_output=True, text=True)
        check('fno-weak: objects link without multiple definitions', r.returncode == 0, r.stderr)
    finally:
        shutil.rmtree(tmp)
else:
    print('skip missing-return test (sh-elf-g++ not on PATH: . ./env.sh)')

# 3b. mwret plugin: aggregate locals >= 8 bytes are 16-byte aligned like MW's EE frames (lq/sq/sqc2 address masking)
PLUGIN = os.path.join(PORT, 'build', 'mwret.so')
if CXX and os.path.exists(PLUGIN):
    tmp = tempfile.mkdtemp()
    try:
        c = os.path.join(tmp, 'al.cpp'); o = os.path.join(tmp, 'al.o')
        open(c, 'w').write('struct M { float m[16]; }; struct V3 { float x, y, z; };\n'
                           'extern "C" void g(M*); extern "C" void g3(V3*);\n'
                           'extern "C" void f() { int a = 1; M t; V3 v; g(&t); g3(&v); (void)a; }\n')
        subprocess.run([CXX, '-Os', '-m4-single', '-ml', '-w', '-fplugin=' + PLUGIN, '-fdump-rtl-expand=' + o + '.r',
                        '-c', c, '-o', o], check=True, cwd=tmp)
        dis = subprocess.run([CXX.replace('g++', 'objdump'), '-d', o], capture_output=True, text=True).stdout
        # dynamic realignment of the local area: (sp + k) >> 4 << 4 via shlr2/shlr2/shll2/shll2
        check('plugin: aggregate locals realigned to 16', dis.count('shll2') >= 2 and dis.count('shlr2') >= 2, dis)
    finally:
        shutil.rmtree(tmp)

# 4. custom_delete classification on the original binary (Havok destructor vs global-delete destructor)
ELF = os.path.expanduser('~/Desktop/game/SLUS_218.46')
if os.path.exists(ELF):
    e = open(ELF, 'rb').read()
    def calls(a, n=0x200):
        return {(struct.unpack_from('<I', e, pc - 0xD0000 + 0x200)[0] & 0x3FFFFFF) << 2
                for pc in range(a, a + n, 4) if struct.unpack_from('<I', e, pc - 0xD0000 + 0x200)[0] >> 26 in (2, 3)}
    check('0x1F2F00 frees via Havok 0x552AF0, not 0xD6BF0', 0x552AF0 in calls(0x1F2F00, 0x84) and 0xD6BF0 not in calls(0x1F2F00, 0x84))
else:
    print('skip binary tests (no ~/Desktop/game)')

# 5. mw_vtables.py: family files compile one instance per TU (-DFAMILY_INSTANCE=k); instance 1 of the sp_counted_impl
#    ctor family (0xEA120) stores vtable 0x84A660 -- missed when only instance 0 was preprocessed (base vptr left in place)
import mw_vtables
FAM = os.path.join(PORT, '..', '..', 'src', 'families', 'w19_sp_counted_impl_ctor.cpp')
if os.path.exists(mw_vtables.CDIR) and os.path.exists(FAM):
    blk = dict(mw_vtables.instances(FAM))
    check('mw_vtables: family instances split', sorted(blk) == [0, 1, 2, 3, 4], sorted(blk))
    _, rows = mw_vtables.one((FAM, 1, blk[1]))
    check('mw_vtables: instance 1 resolves __vt__10C_0084A660 = 0x84A660 at 0xEA120',
          rows is not None and ('__vt__10C_0084A660', 0x84A660) in [(r[0], r[1]) for r in rows] and all(r[3] == 0xEA120 for r in rows), rows)
    # vtable shape filter: {RTTI in data window, -(vptr offset)}; mispaired relocations of non-matching units rejected
    check('mw_vtables: shape accepts 0x84A2C0 (CVector), 0x859A70 (vptr at +0x20)', mw_vtables.valid_vtable(0x84A2C0) and mw_vtables.valid_vtable(0x859A70))
    check('mw_vtables: shape rejects 0x50000 / 0xC00034 (outside the data image)', not mw_vtables.valid_vtable(0x50000) and not mw_vtables.valid_vtable(0xC00034))
    vrows = dict(l.strip().split(',') for l in open(os.path.join(PORT, 'src', 'game', 'mw_vtables.csv')) if not l.startswith('class'))
    check('mw_vtables.csv: no CONFLICT rows, CVector = 0x0084A2C0', 'CONFLICT' not in vrows.values() and vrows.get('__vt__7CVector') == '0x0084A2C0')
else:
    print('skip mw_vtables test (no MW compiler / decomp tree)')

# 6. gamelink per-unit vtable slice: a mw_vtables.csv change re-runs mwabi only for units naming a changed class
tmp = tempfile.mkdtemp()
try:
    csv = os.path.join(tmp, 'vt.csv'); unit = os.path.join(tmp, 'u.cpp'); out = os.path.join(tmp, 'u.out.cpp')
    def setcsv(rows, t):
        open(csv, 'w').write('class_symbol,vtable_address\n' + ''.join(r + '\n' for r in rows)); os.utime(csv, (t, t))
        gamelink._VTI[0] = None; gamelink._MT.clear()
    gamelink.VTCSV = csv
    import time as _t; T = _t.time()   # key files are written at real time: CSV changes are dated after them
    setcsv(['__vt__10C_0084A660,0x0084A660', '__vt__Q23Foo3Bar,0x00800000', '__vt__5Other,0x00810000'], T - 100)
    idx = gamelink.vt_index()
    check('vt_index: length-prefixed and qualified names', 'C_0084A660' in idx and 'Bar' in idx and 'Other' in idx, sorted(idx))
    open(unit, 'w').write('struct C_0084A660 { virtual ~C_0084A660(); }; struct Bar { virtual void f(); };\n')
    open(out, 'w').write('x'); os.utime(out, (T - 50, T - 50))
    check('vt slice: bootstrap from an output newer than the CSV', gamelink.vt_slice_changed(unit, out) is None)
    setcsv(['__vt__10C_0084A660,0x0084A660', '__vt__Q23Foo3Bar,0x00800000', '__vt__5Other,0x00820000'], T + 100)
    check('vt slice: unrelated class changed -> cached', gamelink.vt_slice_changed(unit, out) is None)
    setcsv(['__vt__10C_0084A660,0x0084A660', '__vt__Q23Foo3Bar,0x00800010', '__vt__5Other,0x00820000'], T + 200)
    check('vt slice: referenced class changed -> re-run', gamelink.vt_slice_changed(unit, out) is not None)
finally:
    shutil.rmtree(tmp); gamelink.VTCSV = os.path.join(PORT, 'src', 'game', 'mw_vtables.csv'); gamelink._VTI[0] = None; gamelink._MT.clear()

# 7. 64-bit v0 returns (fp-bit doubles, src/prof/patches/softfp_abi.md): a WRET callee keeps the full v0 at the call
# site, a WRET function returns u64; other callees keep the 32-bit sign-extended v0. argmask/gamelink rows on the
# real binary are checked when a build has produced them.
ASMW = '''#include "common.h"
extern "C" void ext_d(void);
extern "C" void ext_i(void);
extern "C" asm void t_wret(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    jal ext_i
    nop
    jal ext_d
    daddu a0, v0, zero
    ld ra, 0x10(sp)
    jr ra
    addiu sp, sp, 0x20
}
'''
tmp = tempfile.mkdtemp()
try:
    src = os.path.join(tmp, 't_wret_00100100.cpp'); dst = os.path.join(tmp, 'outw.cpp')
    open(src, 'w').write(ASMW)
    mips2c.FUNCS = set(); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()
    mips2c.MASKS.update({'ext_d': (2, 0, 0), 'ext_i': (1, 0, 0)}); mips2c.WIDE['ext_d'] = {'a0', 'a1'}
    mips2c.WRET.update({'ext_d', 't_wret'})
    mips2c.translate_file(src, dst)
    out = open(dst).read()
    check('wret: definition returns u64', 'extern "C" u64 t_wret(' in out and 'return r_v0;' in out, out[-400:])
    check('wret: WRET call keeps the full v0', 'r_v0 = ((u64 (*)(u32, u32, u32, u32))&ext_d)((u32)r_a0, (u32)(r_a0 >> 32), (u32)r_a1, (u32)(r_a1 >> 32));' in out,
          [l for l in out.splitlines() if 'ext_d' in l])
    check('wret: other callee keeps 32-bit sign extension', 'r_v0 = (u64)(s64)(s32)((u32 (*)(u32))&ext_i)((u32)r_a0);' in out,
          [l for l in out.splitlines() if 'ext_i' in l])
    CXXW = shutil.which('sh-elf-g++')
    if CXXW:
        r = subprocess.run([CXXW, '-Os', '-m4-single', '-ml', '-w', '-c', dst, '-o', dst + '.o'], capture_output=True, text=True)
        check('wret: generated unit compiles (sh-elf-g++)', r.returncode == 0, r.stderr[-300:])
finally:
    shutil.rmtree(tmp); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()
am = os.path.join(PORT, 'build', 'game', 'argmask_eff.txt')
if os.path.exists(am):
    rows = {l.split()[0]: l.split()[1:] for l in open(am)}
    check('argmask: __adddf3 spills a0/a1 locally -> wide a0,a1 + 64-bit v0', rows.get('func_00688A58', [])[3:] == ['a0,a1', 'w'], rows.get('func_00688A58'))
    check('argmask: compare 00688FB8 wide a0,a1, int return', rows.get('func_00688FB8', [])[3:] == ['a0,a1'], rows.get('func_00688FB8'))
    check('argmask: __floatsidf 00689008 64-bit v0', rows.get('func_00689008', [])[3:] == ['-', 'w'], rows.get('func_00689008'))
    check('gamelink: 64-bit v0 dropped for C++ callee SqObject_GetSize 001F4B60', 'w' not in rows.get('func_001F4B60', ['w']), rows.get('func_001F4B60'))
else:
    print('skip argmask row checks (no build/game/argmask_eff.txt)')

# --- 8. symbols defined by Makefile-generated objects linked next to stubs.o must never get a trap stub ---
# (b5: stubs.c trapped mips_resolve_w, which wide_ind.c from tools/audit/gen_wide_ind.py defines -> multiple definition)
import re as _re
gw = open(os.path.join(os.path.dirname(gamelink.__file__), 'audit', 'gen_wide_ind.py')).read()
wide_defs = set(_re.findall(r"void \*(\w+)\(uint32_t addr", gw))
check('gamelink LIBC covers wide_ind.c definitions', wide_defs and wide_defs <= gamelink.LIBC, sorted(wide_defs - gamelink.LIBC))

# --- 9. build/psdata.bin stays the RAW data window (gamelink vtable / code-pointer / data-shadow scans); only the disc
# copy is DCZ1 (b6: the GD-ROM patch compressed build/psdata.bin -> function discovery lost 730 functions) ---
mp = os.path.join(os.path.dirname(gamelink.__file__), 'make_psdata.py')
with tempfile.TemporaryDirectory() as tmp:
    raw = os.path.join(tmp, 'raw.bin'); open(raw, 'wb').write(bytes(range(256)) * 64)
    z = os.path.join(tmp, 'z.bin'); r = subprocess.run([sys.executable, mp, '--z', raw, z], capture_output=True)
    import zlib as _zl
    zz = open(z, 'rb').read() if r.returncode == 0 else b''
    check('make_psdata --z: DCZ1 round-trips to the raw input', zz[:4] == b'DCZ1' and _zl.decompress(zz[16:], -15) == open(raw, 'rb').read())
    r2 = subprocess.run([sys.executable, mp, '--z', z, os.path.join(tmp, 'zz.bin')], capture_output=True)
    check('make_psdata --z: refuses DCZ1 input', r2.returncode != 0)
pb = os.path.join(gamelink.PORT, 'build', 'psdata.bin')
if os.path.exists(pb):
    check('build/psdata.bin is the raw window', os.path.getsize(pb) == 0x9A6980 - 0x600000 and open(pb, 'rb').read(4) != b'DCZ1')

# --- 10. rewritten decomp sources (build/game/hw, ti) are named per unit, never by basename: 2,815 basenames repeat
# across src/ directories, and two units writing one file would compile each other's text ---
gsrc = open(gamelink.__file__).read()
check('gamelink hw/ti paths are per unit (rel + instance)', not re.search(r"OUT, '(?:hw|ti)', os\.path\.basename", gsrc)
      and len(re.findall(r"OUT, '(?:hw|ti)', rel \+ tag", gsrc)) == 3)

print(f'{len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
