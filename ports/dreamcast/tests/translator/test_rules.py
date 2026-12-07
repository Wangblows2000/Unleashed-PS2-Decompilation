#!/usr/bin/env python3
"""Focused host tests for translator / linker ABI rules (docs/COMPATIBILITY.md rows). No game data needed except
where noted (skipped when ~/Desktop/game is absent). Run: python3 tests/translator/test_rules.py"""
import os, sys, struct, subprocess, tempfile, shutil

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

print(f'{len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
