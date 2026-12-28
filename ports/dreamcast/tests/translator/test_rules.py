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

# 2b. mips2c far fold (docs/ABI_AUDIT.md sections 29, 33): EE scheduling hoists a callback's lui 14-20 instructions above
# its addiu (func_00583120). The pair folds to &func_X, and the lui is not taken for the 64 KiB-aligned function at its
# high half (SH-4 address + low half = wild pointer)
FILL = ''.join(f'    sw zero, 0x{0x20 + 4 * k:X}(sp)\n' for k in range(15))
ASM2 = '''#include "common.h"
extern "C" asm void t_far(void) {
    addiu sp, sp, -0x60
    lui a1, 0x58
''' + FILL + '''    addiu a1, a1, 0x3450
    sw a1, 0x10(sp)
    jr ra
    addiu sp, sp, 0x60
}
'''
tmp = tempfile.mkdtemp()
try:
    src = os.path.join(tmp, 't_far_00100000.cpp'); dst = os.path.join(tmp, 'out.cpp')
    open(src, 'w').write(ASM2)
    mips2c.FUNCS = {0x00583450, 0x00580000}
    mips2c.translate_file(src, dst)
    out = open(dst).read()
    check('fold_addr across 16 instructions (lui a1 .. addiu a1): &func_00583450', '&func_00583450;' in out)
    check('lone-lui test sees the far addiu: no &func_00580000', '&func_00580000;' not in out)
finally:
    shutil.rmtree(tmp)

# 2c. lui-built addresses over the control flow (docs/ABI_AUDIT.md section 33): `&func_X` only for a value that IS the
# function address. A jump-table function labels every instruction (A<addr>); a lui in a case block and its addiu
# behind such a label folded to nothing and the lui became &func_002C0000, the addiu adding 0x2570 to that SH-4
# address (func_00190900: a wild dtor for __register_global_object). The table (read from the original binary)
# tells which labels a computed jr reaches; the others are straight-line code.
JT = """#include "common.h"
extern "C" asm void t_jt(void) {
    sltiu at, a0, 0x2
    beqz at, L0010003C
    sll v1, a0, 2
    lui v0, 0x10
    addiu v0, v0, 0x100
    addu v1, v1, v0
    lw v1, 0x0(v1)
    jr v1
    nop
    nop
    lui a1, 0x2C
    addiu a0, zero, 0x1
    addiu a1, a1, 0x2570
    jr ra
    nop
L0010003C:
    jr ra
    nop
}
"""
def m2c(name, asm, funcs, slus=None):
    tmp = tempfile.mkdtemp(); keep = mips2c._SLUS[0]
    try:
        src = os.path.join(tmp, name); dst = os.path.join(tmp, 'out.cpp'); open(src, 'w').write(asm)
        mips2c.FUNCS = funcs
        if slus is not None: mips2c._SLUS[0] = slus
        mips2c.translate_file(src, dst); return open(dst).read()
    finally:
        mips2c._SLUS[0] = keep; shutil.rmtree(tmp)
img = bytearray(0x200 + 0x100108 - 0xD0000)   # SLUS layout: file offset 0x200 + a - 0xD0000
struct.pack_into('<II', img, 0x200 + 0x100100 - 0xD0000, 0x100028, 0x10003C)   # cases: 0x100028, 0x10003C
out = m2c('t_jt_00100000.cpp', JT, {0x002C2570, 0x002C0000}, bytes(img))
check('jump table read: lui / addiu across A-labels fold to &func_002C2570', '&func_002C2570;' in out)
check('jump table read: no lone &func_002C0000 (SH-4 address + 0x2570)', '&func_002C0000;' not in out)
out = m2c('t_jt_00100000.cpp', JT, {0x002C2570, 0x002C0000}, b'')
check('table unreadable (every label a jr target): no &func_002C0000, the pair stays raw',
      '&func_002C0000;' not in out and '&func_002C2570;' not in out and '+ 9584' in out)
out = m2c('t_data_00100000.cpp', """#include "common.h"
extern "C" asm void t_data(void) {
    lui v0, 0x84
L00100004:
    lw v1, -0x60C0(v0)
    bnez v1, L00100004
    nop
    jr ra
    nop
}
""", {0x00840000})
check('lui used as a data base behind a label (func_006FEE60: 0x84 << 16 - 0x60C0): no &func_00840000',
      '&func_00840000;' not in out)
out = m2c('t_move_00100000.cpp', """#include "common.h"
extern "C" asm void t_move(void) {
    lui s0, 0x58
    daddu a1, s0, zero
    jr ra
    addiu a1, a1, 0x2DD0
}
""", {0x00582DD0, 0x00580000})
check('lui value copied (daddu a1, s0, zero) then addiu: &func_00582DD0, no &func_00580000',
      '&func_00582DD0;' in out and '&func_00580000;' not in out)
out = m2c('t_lone_00100000.cpp', """#include "common.h"
extern "C" asm void t_lone(void) {
    lui a0, 0x58
    jr ra
    nop
}
""", {0x00580000})
check('a lui that IS the function address (no offset use) stays &func_00580000', '&func_00580000;' in out)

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
        # stores into an object's storage before its constructor (class operator new: Havok m_memSizeAndFlags) and a null
        # test after a dereference must survive (-fno-lifetime-dse, -fno-delete-null-pointer-checks: MW semantics)
        open(os.path.join(tmp, 'lt.cpp'), 'w').write(
            'extern "C" void* al(unsigned); extern "C" void g(void*);\n'
            'struct B { B() {} unsigned short size; short ref; int m8;\n'
            '  static void* operator new(unsigned n) { void* p = al(n); ((unsigned short*)p)[0] = 0x1234; return p; } };\n'
            'struct D : B { D() { ref = 1; m8 = 0; } };\n'
            'extern "C" void* mk() { return new D; }\n'
            'extern "C" int nz(int* p) { int v = *p; if (!p) g(p); return v; }\n'
            'extern "C" int pw(char* p, unsigned n) { if (p + n < p) return 77003; return 77004; }\n')
        def lt(extra):
            subprocess.run([CXX, '-Os', '-m4-single', '-ml', '-w', '-fno-strict-aliasing', '-fno-store-merging', '-fdump-tree-optimized=' + o + '.lt'] + extra + ['-c', 'lt.cpp', '-o', 'lt.o'], check=True, cwd=tmp)
            t = open(o + '.lt').read(); return '4660' in t, 'g (' in t, 'n.0' not in t
        base_, dec_ = lt([]), lt(gamelink.DECOMP_FLAGS)
        check('baseline: GCC drops the pre-constructor store of operator new and the null test after a dereference, folds the pointer-wrap test', base_ == (False, False, False), base_)
        check('DECOMP_FLAGS: pre-constructor store kept (-fno-lifetime-dse), null test kept (-fno-delete-null-pointer-checks), pointer-wrap test kept (-fwrapv-pointer)', dec_ == (True, True, True), dec_)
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
        # 3c. hidden aggregate result slots: a discarded result (`mk(a);`) and a copied one (`t = mk(a)`, t addressable:
        # no return-slot optimization) went to GCC's expand-time temporary at sp + k, 4-aligned only. b197p stg155 night
        # boss: func_0038C3F0 discarded func_001FA2C0's matrix into sp+0, the callee's masked sq copy (func_005182E0,
        # `ea & ~15`) overwrote its saved pr: FAULT pc = pr = 3F800000. Both now pass a realigned VAR_DECL slot.
        open(os.path.join(tmp, 'rs.cpp'), 'w').write(
            'struct M { float m[16]; };\nextern "C" M mk(int); extern "C" void use(M*);\n'
            'extern "C" void f(int a) { mk(a); }\n'
            'extern "C" void h(int a) { M t; use(&t); t = mk(a); use(&t); }\n')
        r = subprocess.run([CXX, '-Os', '-m4-single', '-ml', '-w', '-fpcc-struct-return', '-fplugin=' + PLUGIN,
                            '-fplugin-arg-mwret-rslot-stats', '-c', 'rs.cpp', '-o', 'rs.o'], capture_output=True, text=True, cwd=tmp)
        dis = subprocess.run([CXX.replace('g++', 'objdump'), '-d', '--no-show-raw-insn', os.path.join(tmp, 'rs.o')],
                             capture_output=True, text=True).stdout
        check('plugin: discarded / copied aggregate results get an aligned return slot (no sp-direct r4)',
              r.returncode == 0 and 'mwret-rslot: f mk discarded 64' in r.stderr and 'mwret-rslot: h mk copied 64' in r.stderr
              and not re.search(r'mov\s+r15,r4', dis), (r.stderr.strip()[-300:], dis))
    finally:
        shutil.rmtree(tmp)
# 3d. the whole class on a linked build (tools/audit/qalign.py): no call (direct, hoisted / spilled target, vtable slot,
# pointer; arguments a0-a3 and stack words t0-t3) passes r15 + k as an argument that the ORIGINAL callee reaches with
# lq / sq / lqc2 / sqc2 (b197p: exactly func_0038C3F0 -> func_001FA2C0 a0 sp+0)
sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import qalign as _qa
_L = [(0x00, 'mov.l', '00000010 <_g+0x10>,r1\t! 400 <_func_A>'),   # literal (pool word at 0x10), spilled in the
      (0x02, 'jsr', '@r1'), (0x04, 'mov.l', 'r1,@(8,r15)'),            # delay slot of the call through it
      (0x06, 'mov.l', '00000044 <_g+0x44>,r2\t! 500 <_mips_resolve>'),
      (0x08, 'jsr', '@r2'), (0x0a, 'nop', ''),
      (0x0c, 'bra', '00000014 <_g+0x14>'), (0x0e, 'mov', 'r0,r9'),
      (0x10, '.word', '0x0400'), (0x12, 'mov.w', '@(8,r13),r9'),     # pool word decoded as an instruction
      (0x14, 'mov.l', '@(8,r15),r3'), (0x16, 'jsr', '@r3'), (0x18, 'nop', ''),
      (0x1a, 'jsr', '@r9'), (0x1c, 'nop', '')]
_P = _qa.Cfg(_L)
check('qalign: call target through a delay-slot spill and r15 reload = the literal',
      _qa.defs(_L, _P, 11, 'r3') == {('sym', '_func_A')}, _qa.defs(_L, _P, 11, 'r3'))
check('qalign: pointer from mips_resolve across a branch (literal-pool words skipped) = translated jalr',
      _qa.defs(_L, _P, 13, 'r9') == {('ret', '_mips_resolve')}, _qa.defs(_L, _P, 13, 'r9'))
_elf = os.path.join(PORT, 'build', 'unleashed.elf'); _vpy = os.path.expanduser('~/src/venv/bin/python')
if CXX and os.path.exists(_elf) and os.path.exists(_vpy) and os.path.exists(os.path.join(PORT, '..', '..', 'orig', 'SLUS_218.46')):
    r = subprocess.run([_vpy, os.path.join(PORT, 'tools', 'audit', 'qalign.py'), _elf], capture_output=True, text=True)
    check('qalign: no sp-direct argument reaches an original quadword access (linked build)', r.returncode == 0,
          (r.stdout.splitlines()[:8], r.stderr.strip()[-300:]))
else: print('info qalign: no linked build / venv / orig here, section 3d skipped')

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
    def setcsv(rows, t):   # the content stamp (OUT/vtcsv.stamp, not the CSV's own mtime) dates the CSV content at t
        open(csv, 'w').write('class_symbol,vtable_address\n' + ''.join(r + '\n' for r in rows)); os.utime(csv, (t, t))
        gamelink._VTI[0] = None; gamelink._MT.clear(); gamelink._CS.pop('vtcsv', None)
        os.utime(gamelink.content_stamp('vtcsv', [csv]), (t, t))
    out0 = gamelink.OUT; gamelink.OUT = tmp; gamelink.VTCSV = csv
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
    gamelink.OUT = out0; gamelink._CS.pop('vtcsv', None)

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
def fnptr_elf(path, pairs):   # minimal ELF32 LE with a non-alloc .fnptr_build section: {at, fn} pairs + {0, 0}
    tab = b''.join(struct.pack('<II', a, f) for a, f in pairs) + bytes(8); strs = b'\0.fnptr_build\0.shstrtab\0'
    so = 52 + len(tab); sho = (so + len(strs) + 3) & ~3
    hdr = b'\x7fELF\x01\x01\x01' + bytes(9) + struct.pack('<HHIIIIIHHHHHH', 2, 0x2A, 1, 0, 0, sho, 0, 52, 0, 0, 40, 3, 2)
    sh = bytes(40) + struct.pack('<10I', 1, 1, 0, 0, 52, len(tab), 0, 0, 4, 0) + struct.pack('<10I', 14, 3, 0, 0, so, len(strs), 0, 0, 1, 0)
    open(path, 'wb').write(hdr + tab + strs + bytes(sho - so - len(strs)) + sh)
with tempfile.TemporaryDirectory() as tmp:
    rawb = bytearray((bytes(range(256)) * 4097)[:0x100100]); raw = os.path.join(tmp, 'raw.bin'); open(raw, 'wb').write(rawb)
    elf = os.path.join(tmp, 'g.elf'); fnptr_elf(elf, [(0x6FF010, 0x8C012340), (0x600010, 0x8C000000)])   # 2nd: below 0x6FF000, skipped
    z = os.path.join(tmp, 'z.bin'); r = subprocess.run([sys.executable, mp, '--z', raw, z, '--fnptr', elf], capture_output=True)
    import zlib as _zl
    zz = open(z, 'rb').read() if r.returncode == 0 else b''
    want = bytearray(rawb); struct.pack_into('<I', want, 0xFF010, 0x8C012340)
    check('make_psdata --z: DCZ1 round-trips to the raw input with the code pointers patched (text-page data only)',
          zz[:4] == b'DCZ1' and _zl.decompress(zz[16:], -15) == bytes(want), (r.stderr or b'')[-200:])
    r2 = subprocess.run([sys.executable, mp, '--z', z, os.path.join(tmp, 'zz.bin'), '--fnptr', elf], capture_output=True)
    check('make_psdata --z: refuses DCZ1 input', r2.returncode != 0)
pb = os.path.join(gamelink.PORT, 'build', 'psdata.bin')
if os.path.exists(pb):
    check('build/psdata.bin is the raw window', os.path.getsize(pb) == 0x9A6980 - 0x600000 and open(pb, 'rb').read(4) != b'DCZ1')

# --- 10. rewritten decomp sources (build/game/hw, ti) are named per unit, never by basename: 2,815 basenames repeat
# across src/ directories, and two units writing one file would compile each other's text ---
gsrc = open(gamelink.__file__).read()
check('gamelink hw/ti paths are per unit (rel + instance)', not re.search(r"OUT, '(?:hw|ti)', os\.path\.basename", gsrc)
      and len(re.findall(r"OUT, '(?:hw|ti)', rel \+ tag", gsrc)) == 4)   # hw, ti x2, the ti_stamp dependency (i27)

# --- 11. MIPS2C_CMP32: compares on registers proven sign-extended on every path are emitted 32-bit (forward dataflow
# over delay slots, likely annulment, delay-slot labels, calls); anything else keeps the 64-bit compare ---
ASMC = """#include "common.h"
extern "C" void ext_i(void);
extern "C" void ext_w(void);
extern "C" asm void t_cmp32(void) {
    addiu sp, sp, -0x30
    sd s0, 0x10(sp)
    sd ra, 0x20(sp)
    lw s0, 0x0(a0)
    ld t0, 0x8(a0)
    beqz s0, L0010A001
    nop
    beqz t0, L0010A001
    nop
    slt v1, s0, a1
    sltu v1, a2, a3
    sltiu v1, a1, -0x1
    slti v1, t0, 0x5
    bgezl a1, L0010A002
    ld a2, 0x10(a0)
    bnez a2, L0010A003
    nop
  L0010A002:
    bnez a2, L0010A003
    nop
    jal ext_w
    nop
    bnez v0, L0010A003
    nop
    jal ext_i
    nop
    movz a3, s0, v0
    movn a3, s0, t0
  L0010A003:
    bne s0, a1, L0010A001
    nop
  L0010A001:
    ld s0, 0x10(sp)
    ld ra, 0x20(sp)
    jr ra
    addiu sp, sp, 0x30
}
"""
tmp = tempfile.mkdtemp()
try:
    src = os.path.join(tmp, 't_cmp32_00100200.cpp'); dst = os.path.join(tmp, 'outc.cpp'); dst0 = os.path.join(tmp, 'outc0.cpp')
    open(src, 'w').write(ASMC)
    mips2c.FUNCS = set(); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()
    mips2c.MASKS.update({'ext_i': (0, 0, 0), 'ext_w': (0, 0, 0)}); mips2c.WRET.add('ext_w')
    mips2c.translate_file(src, dst); out = open(dst).read()
    lines = out.splitlines()
    has = lambda t: any(t in l for l in lines)
    check('cmp32: lw-defined s0 compared 32-bit (later ld restore in the epilogue does not count)', has('int bc = ((u32)r_s0 == 0);'), [l for l in lines if 'bc =' in l])
    check('cmp32: ld-defined t0 keeps the 64-bit compare', has('int bc = (r_t0 == 0);'))
    check('cmp32: slt / sltu / sltiu on proven registers', has('r_v1 = (s32)r_s0 < (s32)r_a1;') and has('r_v1 = (u32)r_a2 < (u32)r_a3;') and has('r_v1 = (u32)r_a1 < 4294967295u;'))
    check('cmp32: slti on an ld result stays 64-bit', has('r_v1 = (s64)r_t0 < (s64)5;'))
    check('cmp32: likely branch: annulled ld leaves a2 proven on the fall-through', has('int bc = ((u32)r_a2 != 0);'))
    check('cmp32: likely branch: taken path (ld a2) keeps the 64-bit compare at the join', has('int bc = (r_a2 != 0);'))
    check('cmp32: v0 of a 64-bit-return (WRET) callee keeps the 64-bit compare', has('int bc = (r_v0 != 0);'))
    check('cmp32: movz on the v0 of a 32-bit callee is 32-bit, movn on an ld result 64-bit',
          has('if ((u32)r_v0 == 0) r_a3 = r_s0;') and has('if (r_t0 != 0) r_a3 = r_s0;'))
    check('cmp32: bne of two proven registers', has('int bc = ((u32)r_s0 != (u32)r_a1);'))
    decl = next((l for l in lines if 'dc_sx r_' in l), '')
    n32 = set(decl.split('dc_sx', 1)[1].split(';')[0].replace(',', ' ').split()) if decl else set()
    check('sx32: registers sign-extended after every write are 32-bit images (s0: entry-valued restore, v1 slt, a3 movz/movn)',
          {'r_s0', 'r_v1', 'r_a1', 'r_a3', 'r_sp'} <= n32, decl[:200])
    check('sx32: ld / likely ld / 64-bit-return v0 keep u64 images', not n32 & {'r_t0', 'r_a2', 'r_v0'}, decl[:200])
    saved = mips2c.CMP32; mips2c.CMP32 = False
    try: mips2c.translate_file(src, dst0)
    finally: mips2c.CMP32 = saved
    out0 = open(dst0).read()
    check('cmp32: MIPS2C_CMP32=0 emits the 64-bit compares', 'int bc = (r_s0 == 0);' in out0 and '(u32)r_' not in ''.join(l for l in out0.splitlines() if 'bc =' in l))
    CXXC = shutil.which('sh-elf-g++')
    if CXXC:
        r = subprocess.run([CXXC, '-Os', '-m4-single', '-ml', '-w', '-c', dst, '-o', dst + '.o'], capture_output=True, text=True)
        check('cmp32: generated unit compiles (sh-elf-g++)', r.returncode == 0, r.stderr[-300:])
finally:
    shutil.rmtree(tmp); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()
# --- 11b. 32-bit register images: the dsll32 / dsra32 sign-extension pair is one sext32 write (its shifted intermediate
# is never observable), the zero-extension pair stays 64-bit, an untranslated COP0 read (trap) writes no register ---
ASMX = """#include "common.h"
extern "C" asm void t_sx32(void) {
    ld t0, 0x0(a0)
    dsll32 v1, t0, 0
    dsra32 v1, v1, 0
    dsll32 t1, t0, 0
    dsrl32 t1, t1, 0
    mfc0 t2, Reserved25
    sd t1, 0x8(a0)
    sw v1, 0x10(a0)
    sw t2, 0x14(a0)
    jr ra
    nop
}
extern "C" asm void t_sx32w(void) {
    addiu v0, zero, 0x1
    j ext_w
    nop
}
"""
tmp = tempfile.mkdtemp()
try:
    src = os.path.join(tmp, 't_sx32_00100300.cpp'); dst = os.path.join(tmp, 'outx.cpp')
    open(src, 'w').write(ASMX)
    mips2c.FUNCS = set(); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()
    mips2c.MASKS.update({'ext_w': (0, 0, 0)}); mips2c.WRET.update({'ext_w', 't_sx32w'})
    mips2c.translate_file(src, dst); out = open(dst).read(); lines = out.splitlines()
    wdecl = out.split('t_sx32w(', 1)[1].split('dc_sx', 1)[1].split(';')[0] if 'dc_sx' in out.split('t_sx32w(', 1)[-1] else ''
    check('sx32: a u64-returning function keeps v0 u64 (its tail call returns the callee\'s 64-bit v0)', 'r_v0' not in wdecl, wdecl[:120])
    decl = next((l for l in lines if 'dc_sx r_' in l), '')
    n32 = set(decl.split('dc_sx', 1)[1].split(';')[0].replace(',', ' ').split()) if decl else set()
    check('sx32: dsll32 / dsra32 pair -> one sign extension, a 32-bit image', 'r_v1 = (u64)(s64)(s32)r_t0;' in out and 'r_v1' in n32, decl[:200])
    check('sx32: zero-extension pair and ld keep u64 images; trapped mfc0 leaves t2 32-bit', not n32 & {'r_t0', 'r_t1'} and 'r_t2' in n32)
    CXXC = shutil.which('sh-elf-g++')
    if CXXC:
        r = subprocess.run([CXXC, '-Os', '-m4-single', '-ml', '-w', '-c', dst, '-o', dst + '.o'], capture_output=True, text=True)
        check('sx32: generated unit compiles (sh-elf-g++)', r.returncode == 0, r.stderr[-300:])
finally:
    shutil.rmtree(tmp); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()
# delay-slot label: the slot is also reached by a (likely) jump whose annulled-otherwise slot loads a1 -> its slt stays 64-bit
ASMD = """#include "common.h"
extern "C" asm void t_dsl(void) {
    beql a0, zero, L0010A005
    ld a1, 0x0(a2)
    bnez a3, L0010A006
  L0010A005:
    slt v0, a1, a3
    jr ra
    nop
  L0010A006:
    jr ra
    slt v0, a3, a0
}
"""
tmp = tempfile.mkdtemp()
try:
    src = os.path.join(tmp, 't_dsl_00100300.cpp'); dst = os.path.join(tmp, 'outd.cpp')
    open(src, 'w').write(ASMD); mips2c.FUNCS = set(); mips2c.MASKS.clear()
    mips2c.translate_file(src, dst); out = open(dst).read()
    check('cmp32: delay slot reached through its label from an ld path keeps the 64-bit slt', 'r_v0 = (s64)r_a1 < (s64)' in out and '(s32)r_a1' not in out, out[-600:])
    check('cmp32: delay slot of jr ra on proven registers is 32-bit', 'r_v0 = (s32)r_a3 < (s32)r_a0;' in out)
finally:
    shutil.rmtree(tmp)

# 12. MIPS2C_NAMED (src/prof/patches/mips2c_named.patch): config/symbols.txt names take the argmask row of their address
# at call sites (masked cast, selective dc_mips_argsp) and in their own definition; MIPS2C_NAMED=0 keeps the universal
# 8+8 call / definition for names.
ASMN = """#include "common.h"
extern "C" void sq_pushobject(void);
extern "C" asm void t_named_00100400(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    jal sq_pushobject
    nop
    ld ra, 0x10(sp)
    jr ra
    addiu sp, sp, 0x20
}
"""
ASMN2 = """#include "common.h"
extern "C" asm void sq_pushobject(void) {
    jr ra
    addu v0, a0, a1
}
"""
tmp = tempfile.mkdtemp(); env0 = {k: os.environ.get(k) for k in ('MIPS2C_MASKS', 'MIPS2C_ARGSP', 'MIPS2C_NAMED')}
try:
    mf = os.path.join(tmp, 'masks.txt')
    open(mf, 'w').write('func_0011AAD0 2 0 0 -\nfunc_00100400 0 0 0 -\n')
    outs = {}
    for named in ('1', '0'):
        os.environ.update({'MIPS2C_MASKS': mf, 'MIPS2C_ARGSP': 'sel', 'MIPS2C_NAMED': named}); mips2c.load_tables()
        mips2c.FUNCS = set()
        for nm_, asm_ in (('c', ASMN), ('d', ASMN2)):
            src = os.path.join(tmp, f't_named_00100400.cpp' if nm_ == 'c' else 'sq_pushobject_0011AAD0.cpp')
            dst = os.path.join(tmp, f'out{nm_}{named}.cpp'); open(src, 'w').write(asm_)
            mips2c.translate_file(src, dst); outs[nm_ + named] = open(dst).read()
    c1, d1, c0, d0 = outs['c1'], outs['d1'], outs['c0'], outs['d0']
    check('named: call takes the address row (masked cast, no argsp store for column 4 = 0)',
          'r_v0 = (u64)(s64)(s32)((u32 (*)(u32, u32))&sq_pushobject)((u32)r_a0, (u32)r_a1);' in c1
          and 'dc_mips_argsp = (u32)r_sp; r_v0 = (u64)(s64)(s32)((u32 (*)(u32, u32))&sq_pushobject)' not in c1,
          [l for l in c1.splitlines() if 'sq_pushobject' in l])
    check('named: definition declares the address row', 'extern "C" u32 sq_pushobject(u32 a0_, u32 a1_) {' in d1,
          [l for l in d1.splitlines() if 'sq_pushobject(' in l])
    check('named: MIPS2C_NAMED=0 keeps the universal call', '((MIPS_FN_I)(&sq_pushobject))' in c0 and 'dc_mips_argsp = (u32)r_sp;' in c0,
          [l for l in c0.splitlines() if 'sq_pushobject' in l])
    check('named: MIPS2C_NAMED=0 keeps the universal definition',
          'extern "C" u32 sq_pushobject(u32 a0_, u32 a1_, u32 a2_, u32 a3_, volatile u32 t0_, volatile u32 t1_, volatile u32 t2_, volatile u32 t3_, f32 f12_' in d0,   # stack slots volatile (mips2c_volatile_stackargs)
          [l for l in d0.splitlines() if 'sq_pushobject(' in l])
    CXXN = shutil.which('sh-elf-g++')
    if CXXN:
        for k in ('c1', 'd1'):
            r = subprocess.run([CXXN, '-Os', '-m4-single', '-ml', '-w', '-c', os.path.join(tmp, f'out{k}.cpp'), '-o', os.path.join(tmp, k + '.o')],
                               capture_output=True, text=True)
            check(f'named: generated unit {k} compiles (sh-elf-g++)', r.returncode == 0, r.stderr[-300:])
finally:
    shutil.rmtree(tmp)
    for k, v in env0.items():
        if v is None: os.environ.pop(k, None)
        else: os.environ[k] = v
    mips2c.load_tables(); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()

# 13. native-prototype argument masks (src/prof/patches/argmask_proto.patch): gamelink.native_proto() reads the
# extern "C" definition of the native callee and accepts only 32-bit scalar parameter / return types.
tmp = tempfile.mkdtemp()
try:
    def np_(src, a=0x00123450):
        p = os.path.join(tmp, f'u_{a:08X}.cpp'); open(p, 'w').write('#include "common.h"\n' + src); return gamelink.native_proto(p, a)
    check('proto: ints, pointer, reference, array, float in any order',
          np_('extern "C" void func_00123450(s32 a, f32 b, char *c, int &d, float e[4], unsigned f, long g) { }') == (6, 1))
    check('proto: void / empty parameter lists', np_('extern "C" s32 func_00123450(void) { return 0; }') == (0, 0)
          and np_('extern "C" u8 *func_00123450() { return 0; }') == (0, 0))
    check('proto: comments ignored', np_('/* extern "C" void func_00123450(double x) { } */\nextern "C" void func_00123450(u32 a) { }') == (1, 0))
    for d, why in (('void func_00123450(struct V v)', 'struct by value'), ('void func_00123450(Vec v)', 'unknown typedef'),
                   ('Vec func_00123450(int a)', 'aggregate return (hidden result pointer)'), ('void func_00123450(double d)', 'double'),
                   ('void func_00123450(long long x)', 'long long'), ('s64 func_00123450(int a)', '64-bit return'),
                   ('void func_00123450(int a, ...)', 'varargs'), ('void func_00123450(void (*cb)(int))', 'function pointer'),
                   ('void func_00123450(f64 d)', 'f64'), ('void func_00123450(enum E e)', 'enum')):
        check(f'proto: rejected: {why}', np_(f'extern "C" {d} {{ }}') is None)
    check('proto: definition only (declaration ignored)', np_('extern "C" void func_00123450(int a);\n') is None)
    check('proto: other address not matched', np_('extern "C" void func_00123454(int a) { }') is None)
    check('proto: more than 8 per class rejected', np_('extern "C" void func_00123450(' + ', '.join(f'int a{k}' for k in range(9)) + ') { }') is None)
    # SDK aliases: libc ISO prototypes, src/platform C definitions (real files)
    check('proto: SDK libc rows', gamelink.sdk_proto('memset') == (3, 0) and gamelink.sdk_proto('atan2f') == (0, 2))
    check('proto: SDK platform definition (8 ints over two lines)', gamelink.sdk_proto('dc_sceSifCallRpc') == (8, 0))
    check('proto: SDK pointer typedef return / uint64_t parameter rejected',
          gamelink.sdk_proto('ADXF_Open') is None and gamelink.sdk_proto('dc_TimerBusClock2USec') is None)
finally:
    shutil.rmtree(tmp)

# --- 14. argmask: MI secondary vtables in the slot unions; ARGMASK_CLOBBER=1 (src/prof/patches/argmask_clobber.patch):
# MIPS calling-convention liveness (a return edge drops the caller-saved argument registers the callee may write unless
# the function's own code reads them after the call), exact delay slots, syscall a0-a3 t0, ldl/ldr pairs. A synthetic
# image runs through the real argmask.main() (rabbitizer: ~/src/venv python); ARGMASK_PY= selects the file under test ---
AM_SRC = r'''
import os, sys, struct
am, tools, outd, mode = sys.argv[1:5]
os.environ['ARGMASK_CLOBBER'] = mode[0]
if mode.endswith('f'):   # H defined natively with row (1, 0)
    open(os.path.join(outd, 'fixed.txt'), 'w').write('func_00100140 1 0\n'); os.environ['ARGMASK_FIXED'] = os.path.join(outd, 'fixed.txt')
sys.path.insert(0, tools)
import importlib.util
spec = importlib.util.spec_from_loader('argmask_t', loader=None); A = importlib.util.module_from_spec(spec)
A.__file__ = os.path.join(outd, 'tools', 'argmask.py'); src = open(am).read()
exec(compile(src.replace("sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))", "pass"), am, 'exec'), A.__dict__)
R = {'sp': 29, 'zero': 0, 'v0': 2, 'v1': 3, 'a0': 4, 'a1': 5, 'a2': 6, 'a3': 7, 't0': 8, 't2': 10, 't3': 11, 't9': 25, 'ra': 31}
def r3(f, d, s, t): return (R[s] << 21) | (R[t] << 16) | (R[d] << 11) | f
def i(op, t, s, imm): return (op << 26) | (R[s] << 21) | (R[t] << 16) | (imm & 0xFFFF)
JR, NOP = (31 << 21) | 8, 0
def jal(a): return (3 << 26) | ((a >> 2) & 0x3FFFFFF)
B0 = 0x00100000; G, H, Q, RR = B0 + 0x100, B0 + 0x140, B0 + 0x1C0, B0 + 0x200
F = {B0: [jal(G), NOP, jal(H), NOP, JR, NOP],                                      # F1: t3 read only by H, after G
     B0 + 0x40: [jal(G), NOP, jal(G), NOP, r3(0x21, 'v0', 't3', 'zero'), JR, NOP],   # F2: own read of t3 after 2 calls
     B0 + 0x60: [jal(Q), NOP, jal(H), NOP, JR, NOP],                                # F3: Q preserves t3, H reads it
     B0 + 0x80: [i(9, 'v1', 'zero', 0x3C), 0x0C, JR, NOP],                          # S: syscall
     B0 + 0xC0: [i(0x1B, 'a1', 'a0', 0), i(0x1A, 'a1', 'a0', 7), r3(0x21, 'v0', 'a1', 'zero'), JR, NOP],   # P
     G: [r3(0x21, 't3', 'zero', 'zero'), JR, NOP], H: [r3(0x21, 'v0', 't3', 'zero'), JR, NOP],   # G writes t3
     B0 + 0x180: [i(5, 'zero', 'a0', 1), r3(0x2D, 'a3', 'zero', 'zero'), r3(0x21, 'v0', 'a3', 'zero'), JR, NOP],   # Bf
     Q: [r3(0x21, 'v0', 'a0', 'zero'), JR, NOP], RR: [r3(0x21, 'v0', 't0', 'zero'), JR, NOP],
     B0 + 0x1D0: [i(4, 'zero', 'a0', (H - (B0 + 0x1D4)) >> 2), NOP, JR, NOP],   # F5: branches (not calls) into H
     **{B0 + 0x240 + 0x20 * k: [i(0x23, 'v0', 'a0', 0), i(0x23, 't9', 'v0', 8 + 4 * k), (R['t9'] << 21) | (31 << 11) | 9, NOP, JR, NOP]
        for k in range(3)},   # V, V2, V3: vcalls of slots 0, 1, 2
     B0 + 0x2A0: [jal(0x140040), NOP, JR, NOP],   # F4: calls overlay code OVF directly
     B0 + 0x2B0: [(2 << 26) | ((B0 + 0xC8) >> 2), NOP, (2 << 26) | ((B0 + 0x2B8) >> 2), NOP]}   # T: tail call into P+8 (reads a1); j to a label
NI = 0x240   # straight-line filler (0x900 bytes): the long-function cases below put their 64-bit use past +0x800
if mode == 'L':   # 64-bit scans over the whole function extent: LC reads LR's v0 wide (sd) after a call at +0x908; LA
    # reads its a1 wide (dsrl32) at +0x900; LR returns a0 in v0
    LC, LR, LA = B0, B0 + 0x980, B0 + 0x9A0
    F = {LC: [i(9, 'sp', 'sp', -0x20), i(0x3F, 'ra', 'sp', 0x18)] + [NOP] * NI
             + [jal(LR), NOP, i(0x3F, 'v0', 'sp', 0x10), i(0x37, 'ra', 'sp', 0x18), JR, i(9, 'sp', 'sp', 0x20)],
         LR: [JR, r3(0x2D, 'v0', 'a0', 'zero')],
         LA: [NOP] * NI + [r3(0x3E, 'v0', 'zero', 'a1'), JR, NOP]}
    img = bytearray(0x1300)
    for a, ws in F.items():
        for k, x in enumerate(ws): struct.pack_into('<I', img, a - B0 + 4 * k, x)
    A.B.ELF, A.B.BASE, A.B.FOFF = bytes(img), B0, 0
    A.TEXT_END, A.DATA_END = B0 + 0x12C0, B0 + 0x1300
    os.makedirs(os.path.join(outd, 'L'), exist_ok=True); os.environ['UNLEASHED_GAME'] = os.path.join(outd, 'L')
    fa = os.path.join(outd, 'fa.txt'); open(fa, 'w').write(''.join(f'{a:08X}\n' for a in sorted(F)))
    sys.argv = ['argmask.py', os.path.join(outd, 'am.txt'), '-', fa]
    A.main(); sys.exit(0)
if mode == 'G':   # `given` (section 46): X.. are all-live (a computed call through a pointer in memory); P.. call them, each after CL,
    # which writes every argument register
    def mt(k): return (17 << 26) | (4 << 21) | (k << 11)   # mtc1 zero, f<k>
    def set_(*rs): return [r3(0x21, r, 'zero', 'zero') for r in rs]
    CC = [i(0x23, 't9', 'zero', 0x40), (R['t9'] << 21) | (31 << 11) | 9, NOP, JR, NOP]   # lw t9; jalr t9
    n = lambda k: B0 + 0x80 * k
    CL, LEAF, RD, X1, X2, X3, X4, X5, X6 = (n(k) for k in range(9))
    def call(f, *rs): return [jal(CL), NOP] + set_(*rs) + [jal(f), NOP]
    R['t1'] = 9
    F = {CL: set_('a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3') + [mt(k) for k in range(12, 20)] + [JR, NOP],
         LEAF: [r3(0x21, 'v0', 'a0', 'zero'), JR, NOP], RD: [r3(0x21, 'v0', 'a1', 'zero'), JR, NOP],
         X1: CC, X2: [r3(0x21, 'v0', 'a1', 'zero')] + CC, X3: [jal(RD), NOP] + CC, X4: CC, X5: CC, X6: CC,
         n(9): call(X1, 'a0', 'a1') + call(X1, 'a0') + [JR, NOP],       # a1 only at one of the two sites
         n(10): call(X2, 'a0', 'a1') + call(X2, 'a0') + [JR, NOP],      # the same, X2 reads a1 itself
         n(11): call(X3, 'a0', 'a1') + call(X3, 'a0') + [JR, NOP],      # the same, X3 hands a1 to RD
         n(12): call(X4, 'a0', 'a2') + [JR, NOP],                       # a gap: a2 is scratch
         n(13): [jal(CL), NOP] + set_('a0', 'a1') + [jal(LEAF), NOP] + set_('a0', 'a2') + [jal(X5), NOP, JR, NOP]}   # LEAF leaves a1 alone
    F[n(13)] += [NOP, (2 << 26) | (X6 >> 2), r3(0x21, 'a0', 'zero', 'zero')]   # a thunk no list names: j X6
    F[n(14)] = call(X6, 'a0', 'a1', 'a2') + [JR, NOP]; F[n(15)] = CC
    U = n(14) + 0x40; F[U] = [r3(0x21, 'v0', 'a0', 'a1'), r3(0x21, 'v0', 'a2', 't3'), (17 << 26) | (16 << 21) | (19 << 16) | (19 << 11), JR, NOP]   # a callback: the union of the computed calls
    img = bytearray(0x900); struct.pack_into('<I', img, 0x840, U)
    for a, ws in F.items():
        for k, x in enumerate(ws): struct.pack_into('<I', img, a - B0 + 4 * k, x)
    A.B.ELF, A.B.BASE, A.B.FOFF = bytes(img), B0, 0
    A.TEXT_END, A.DATA_END = B0 + 0x800, B0 + 0x900
    os.makedirs(os.path.join(outd, 'L'), exist_ok=True); os.environ['UNLEASHED_GAME'] = os.path.join(outd, 'L')
    os.environ['ARGMASK_MAYDEF_OUT'] = os.path.join(outd, 'md.txt')
    fa = os.path.join(outd, 'fa.txt'); open(fa, 'w').write(''.join(f'{a:08X}\n' for a in sorted(F)))
    sys.argv = ['argmask.py', os.path.join(outd, 'am.txt'), '-', fa]
    A.main(); sys.exit(0)
img = bytearray(0x340)
for a, ws in F.items():
    for k, x in enumerate(ws): struct.pack_into('<I', img, a - B0 + 4 * k, x)
# primary {rtti, 0, Q, G, G} (3 slots), MI secondary {rtti, -0x20, RR}
for a, x in ((0x2C0, B0 + 0x2F8), (0x2D0, B0 + 0x2C0), (0x2D8, Q), (0x2DC, G), (0x2E0, G), (0x2E8, B0 + 0x2C0), (0x2EC, 0xFFFFFFE0), (0x2F0, RR)):
    struct.pack_into('<I', img, a, x)
A.B.ELF, A.B.BASE, A.B.FOFF = bytes(img), B0, 0
A.TEXT_END, A.DATA_END = B0 + 0x2C0, B0 + 0x340
# MWo3 overlay at 0x140000: text OVF (reads t2), data: vtable {rtti, 0, Q, H, OVF} of an overlay class (H: main
# function referenced only here); overlay code is analysed like the main text
OV = 0x140000; ov = bytearray(0x70)
struct.pack_into('<6I', ov, 0, 0x336F574D, 1, OV, 0x10, 0x20, 0); ov[0x20:0x24] = b'TEST'
for k, x in enumerate([r3(0x21, 'v0', 't2', 'zero'), JR, NOP, NOP, B0 + 0x2C0, 0, Q, H, OV + 0x40]): struct.pack_into('<I', ov, 0x40 + 4 * k, x)
os.makedirs(os.path.join(outd, 'PS2ROOT', 'BIN'), exist_ok=True); open(os.path.join(outd, 'PS2ROOT', 'BIN', 'TEST.BIN'), 'wb').write(ov)
os.environ['UNLEASHED_GAME'] = outd
fa = os.path.join(outd, 'fa.txt'); open(fa, 'w').write(''.join(f'{a:08X}\n' for a in sorted(F)))
sys.argv = ['argmask.py', os.path.join(outd, 'am.txt'), '-', fa]
A.main()
'''
tmp = tempfile.mkdtemp(); vpy = os.path.expanduser('~/src/venv/bin/python')
ampy = os.environ.get('ARGMASK_PY', os.path.join(PORT, 'tools', 'argmask.py'))
if os.path.exists(vpy):
    os.makedirs(os.path.join(tmp, 'tools')); os.makedirs(os.path.join(tmp, 'src', 'game'))
    open(os.path.join(tmp, 'src', 'game', 'mw_vtables.csv'), 'w').write('class_symbol,vtable_address\n')
    open(os.path.join(tmp, 't.py'), 'w').write(AM_SRC)
    rows = {}
    for mode in ('0', '1', '0f', 'L', 'G'):
        r = subprocess.run([vpy, os.path.join(tmp, 't.py'), ampy, os.path.join(PORT, 'tools'), tmp, mode], capture_output=True, text=True)
        rows[mode] = {l.split()[0][5:]: (int(l.split()[1]), int(l.split()[2])) for l in open(os.path.join(tmp, 'am.txt'))} if r.returncode == 0 else {}
        if mode == 'L': rawL = {l.split()[0][5:]: l.split()[3:] for l in open(os.path.join(tmp, 'am.txt'))} if r.returncode == 0 else {}
        if r.returncode: print(r.stderr[-800:])
    d, c = rows['0'], rows['1']
    gr = [rows['G'].get(f'{0x00100000 + 0x80 * k:08X}') for k in (3, 4, 5, 6, 7, 8, 15)]
    for k, (want, why) in enumerate((((1, 0), 'a register one direct call site does not hold is no parameter'), ((2, 0), '... unless the function reads it itself'),
                                     ((2, 0), '... or hands it to a direct callee that reads it'), ((1, 0), 'a register above a gap is scratch'),
                                     ((3, 0), 'a register held over a leaf that leaves it alone is no gap'), ((3, 0), 'a thunk no list names does not count as a caller without arguments'),
                                     ((8, 8), 'a function nothing calls keeps its row'))):
        check('argmask given: ' + why, gr[k] == want, str(gr[k]))
    check('argmask: secondary vtable {rtti, -0x20, slot0} joins the slot-0 union (vcall caller reads t0)', d.get('00100240') == (5, 0), str(d.get('00100240')))
    check('argmask: a main function only an overlay vtable holds joins its slot (slot 1: G + H reads t3)', d.get('00100260') == (8, 0), str(d.get('00100260')))
    check('argmask: an overlay entry joins its vtable slot with its own liveness (slot 2: OVF reads t2)', d.get('00100280') == (7, 0), str(d.get('00100280')))
    check('argmask: a main call into an overlay region reads what the overlay code reads (OVF: t2)', d.get('001002A0') == (7, 0), str(d.get('001002A0')))
    check('argmask default: t3 read by a later callee flows back over the earlier call', d.get('00100000') == (8, 0), str(d.get('00100000')))
    # syscall a0-a3 t0 and the ldl/ldr pair as a definition are exact in every mode since b52 (build-xlate review X6);
    # the default mode keeps superset delay slots
    check('argmask default: syscall a0-a3 t0, ldl/ldr pair a definition, superset delay slot',
          (d.get('00100080'), d.get('001000C0'), d.get('00100180')) == ((5, 0), (1, 0), (4, 0)), str((d.get('00100080'), d.get('001000C0'), d.get('00100180'))))
    if c != d:   # the file under test has ARGMASK_CLOBBER
        check('argmask clobber: register a later callee reads is cut at the earlier call', c.get('00100000') == (0, 0), str(c.get('00100000')))
        check('argmask clobber: a register the earlier callee cannot write stays live (Q preserves t3)', c.get('00100060') == (8, 0), str(c.get('00100060')))
        check('argmask clobber: own read after two calls keeps the register live (translation keeps it over both)', c.get('00100040') == (8, 0), str(c.get('00100040')))
        check('argmask clobber: syscall reads a0-a3 t0, ldl/ldr pair is a definition, delay slot exact',
              (c.get('00100080'), c.get('001000C0'), c.get('00100180')) == ((5, 0), (1, 0), (1, 0)), str((c.get('00100080'), c.get('001000C0'), c.get('00100180'))))
        check('argmask clobber: callee rows unchanged (H t3, Q a0, secondary slot t0)', (c.get('00100140'), c.get('001001C0'), c.get('00100200')) == ((8, 0), (1, 0), (5, 0)))
    else: print('info argmask: ARGMASK_CLOBBER not in the file under test (default-mode checks only)')
    if '001000C8' in d:   # the file under test emits tail-call entries
        check('argmask tail: a j out of its function to a non-inventory address gets that node\'s row (P+8 reads a1); caller agrees',
              (d.get('001000C8'), d.get('001002B0')) == ((2, 0), (2, 0)), str((d.get('001000C8'), d.get('001002B0'))))
        check('argmask tail: a j target that stays a label gets its node row too (unused name; self loop reads nothing)', d.get('001002B8') == (0, 0), str(d.get('001002B8')))
    else: print('info argmask: tail-call entries not in the file under test')
    # 64-bit ABI scans cover the whole function extent (src/prof/patches/argmask_w2k.patch): newlib _strtod_r reads
    # ratio()'s double v0 at +0x950 and hung in its correction loop while the scans stopped at +0x800
    check('argmask 64-bit: a v0 read wide after a call past +0x800 of the caller marks the callee w',
          rawL.get('00100980', [])[-1:] == ['w'], str(rawL.get('00100980')))
    check('argmask 64-bit: an argument read wide (dsrl32) past +0x800 of straight-line code is wide',
          rawL.get('001009A0', ['', ''])[1:2] == ['a1'], str(rawL.get('001009A0')))
    f = rows['0f']
    if f != d:   # the file under test has ARGMASK_FIXED
        check('argmask fixed: a natively defined callee reads only its row (H 1 0: caller F1 and slot-1 vcall V2 read a0)',
              (f.get('00100000'), f.get('00100260')) == ((1, 0), (1, 0)), str((f.get('00100000'), f.get('00100260'))))
        check('argmask fixed: call edges only -- H keeps its MIPS row, a branch into H (F5) keeps H\'s body (t3)',
              (f.get('00100140'), f.get('001001D0'), d.get('001001D0')) == ((8, 0), (8, 0), (8, 0)), str((f.get('00100140'), f.get('001001D0'), d.get('001001D0'))))
    else: print('info argmask: ARGMASK_FIXED not in the file under test')
else: print('info argmask: ~/src/venv/bin/python (rabbitizer) missing, section 14 skipped')
shutil.rmtree(tmp, ignore_errors=True)

# 14a. unaligned doubleword loads (mips2c PRELUDE ULD_L / ULD_R) == byte-level MIPS LDL / LDR (little-endian EE), lone and
# as the ldl 7(x) / ldr 0(x) pair at every alignment, with a nonzero old register (the pair must not read it: argmask
# PAIR, E1/E2 do not pass it). ULD_L kept the n + 1 low bytes (PCSX2 LDL_MASK: 7 - n): pairs at x & 7 = 5..7 ORed old
# bytes in, and the translation read the uninitialised argument register (tests/asm_c/test_drawsub.sh 00518590).
ULD_SRC = r"""
#include <stdio.h>
#include <stdint.h>
#include <string.h>
typedef uint32_t u32; typedef uint64_t u64;
static uint8_t m_[96] __attribute__((aligned(8)));
#define MEMBASE ((uintptr_t)m_)
@MACROS@
static u64 ref_l(u64 r, u32 ea) { u32 n = ea & 7, b = ea & ~7u; uint8_t x[8]; memcpy(x, &r, 8); for (u32 k = 0; k <= n; k++) x[7 - n + k] = m_[b + k]; memcpy(&r, x, 8); return r; }
static u64 ref_r(u64 r, u32 ea) { u32 n = ea & 7; uint8_t x[8]; memcpy(x, &r, 8); for (u32 k = 0; k < 8 - n; k++) x[k] = m_[ea + k]; memcpy(&r, x, 8); return r; }
int main(void) {
    int bl = 0, br = 0, bp = 0;
    for (int i = 0; i < 96; i++) m_[i] = (uint8_t)(0x31 + 7 * i);
    for (u32 ea = 8; ea < 48; ea++) {
        const u64 o = 0xA1B2C3D4E5F60718ull; u64 r = o, q = o;
        ULD_L(r, ea); ULD_R(q, ea);
        bl += r != ref_l(o, ea); br += q != ref_r(o, ea);
    }
    for (u32 a = 8; a < 40; a++) {
        u64 want; memcpy(&want, m_ + a, 8);
        u64 r = 0xA1B2C3D4E5F60718ull; ULD_L(r, a + 7); ULD_R(r, a); bp += r != want;
        r = ~0ull; ULD_R(r, a); ULD_L(r, a + 7); bp += r != want;
    }
    printf("%d %d %d\n", bl, br, bp);
    return 0;
}
"""
cc_ = shutil.which('cc') or shutil.which('gcc')
if cc_:
    mac = re.findall(r'#define ULD_[LR]\(r, ea\).*?while \(0\)', mips2c.PRELUDE, re.S)
    tmp = tempfile.mkdtemp()
    try:
        src = ULD_SRC.replace('@MACROS@', '\n'.join(m.replace('*(u64*)b_', '*(u64*)(MEMBASE + b_)') for m in mac))
        open(os.path.join(tmp, 'u.c'), 'w').write(src)
        r = subprocess.run([cc_, '-O1', '-w', '-o', os.path.join(tmp, 'u'), os.path.join(tmp, 'u.c')], capture_output=True, text=True)
        out = subprocess.run([os.path.join(tmp, 'u')], capture_output=True, text=True).stdout.split() if not r.returncode else r.stderr[-300:]
        check('mips2c ULD_L / ULD_R == byte-level LDL / LDR (40 addresses each), ldl/ldr pairs at every alignment ignore the old register',
              len(mac) == 2 and out == ['0', '0', '0'], (len(mac), out))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
else: print('skip ULD test (no host cc)')

# 14b. ARGMASK_FIXED warm start from a seeded build/game (gamelink.argmask_fixed_next): a tree seeded with another tree's
# argmask_fixed.txt holds foreign rows (X: a function this link translates) and narrow rows of its own natives. Each
# pass = the real argmask on a synthetic chain A -> B -> C -> D -> X (natives A-D forward a0-a2 unread, X reads them;
# prototypes 3 ints) + gamelink's decision; a rerun re-reads the file. Writing nat_fix widened one native per rerun
# (Deck ws-mem: rows still unbacked after 3 reruns); the prototypes converge in one, then the warm start stays backed.
AM14B_SRC = r"""
import os, sys, struct
am, tools, outd, fx = sys.argv[1:5]
sys.path.insert(0, tools)
import importlib.util
spec = importlib.util.spec_from_loader('argmask_t', loader=None); A = importlib.util.module_from_spec(spec)
A.__file__ = os.path.join(outd, 'tools', 'argmask.py'); src = open(am).read()
exec(compile(src.replace("sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))", "pass"), am, 'exec'), A.__dict__)
R = {'zero': 0, 'v0': 2, 'a0': 4, 'a1': 5, 'a2': 6, 'ra': 31}
def r3(f, d, s, t): return (R[s] << 21) | (R[t] << 16) | (R[d] << 11) | f
def jal(a): return (3 << 26) | ((a >> 2) & 0x3FFFFFF)
JR, NOP = (31 << 21) | 8, 0
B0 = 0x00100000; FA, FB, FC, FD, FX = (B0 + 0x20 * k for k in range(5))
FN = {FA: [jal(FB), NOP, JR, NOP], FB: [jal(FC), NOP, JR, NOP], FC: [jal(FD), NOP, JR, NOP], FD: [jal(FX), NOP, JR, NOP],
      FX: [r3(0x21, 'v0', 'a0', 'a1'), r3(0x21, 'v0', 'v0', 'a2'), JR, NOP]}
img = bytearray(0xC0)
for a, ws in FN.items():
    for k, x in enumerate(ws): struct.pack_into('<I', img, a - B0 + 4 * k, x)
A.B.ELF, A.B.BASE, A.B.FOFF = bytes(img), B0, 0
A.TEXT_END, A.DATA_END = B0 + 0xA0, B0 + 0xC0
os.makedirs(os.path.join(outd, 'nogame'), exist_ok=True); os.environ['UNLEASHED_GAME'] = os.path.join(outd, 'nogame')
if os.path.getsize(fx): os.environ['ARGMASK_FIXED'] = fx
fa = os.path.join(outd, 'fa.txt'); open(fa, 'w').write(''.join(f'{a:08X}\n' for a in sorted(FN)))
sys.argv = ['argmask.py', os.path.join(outd, 'am.txt'), '-', fa]
A.main()
"""
tmp = tempfile.mkdtemp()
try:
    if not os.path.exists(vpy): raise FileNotFoundError
    os.makedirs(os.path.join(tmp, 'tools')); os.makedirs(os.path.join(tmp, 'src', 'game'))
    open(os.path.join(tmp, 'src', 'game', 'mw_vtables.csv'), 'w').write('class_symbol,vtable_address\n')
    open(os.path.join(tmp, 't.py'), 'w').write(AM14B_SRC)
    fxp = os.path.join(tmp, 'argmask_fixed.txt')
    NAT = {0x00100000 + 0x20 * k: (3, 0) for k in range(4)}   # A-D: natives with a 3-int prototype; X (0x100080) is not
    SEED = ''.join(f'func_{a:08X} 1 0\n' for a in sorted(NAT)) + 'func_00100080 1 0\n'
    def gl_pass(nxt):   # one gamelink pass up to the ARGMASK_FIXED decision -> rows of the fixed file it cut at, fbad
        fx_used = open(fxp).read()
        fixed_used = {int(q[0][5:], 16): (int(q[1]), int(q[2])) for q in (x.split() for x in fx_used.splitlines()) if len(q) >= 3}
        r = subprocess.run([vpy, os.path.join(tmp, 't.py'), ampy, os.path.join(PORT, 'tools'), tmp, fxp], capture_output=True, text=True)
        if r.returncode: print(r.stderr[-600:]); return None
        rows = {int(q[0][5:], 16): (int(q[1]), int(q[2])) for q in (l.split() for l in open(os.path.join(tmp, 'am.txt'))) if q}
        nat_fix = {a: (min(rows[a][0], p[0]), min(rows[a][1], p[1])) for a, p in NAT.items() if a in rows and (rows[a] != (0, 0) or a in fixed_used)}
        fxw, fbad = nxt(fixed_used, fx_used, nat_fix, dict(NAT))
        if fxw is not None: open(fxp, 'w').write(fxw)
        return fbad
    def old_next(fixed_used, fx_used, nat_fix, nat_pr):   # the rule before: nat_fix written whatever happened
        fbad = sorted(a for a, (ni, nf) in fixed_used.items() if a not in nat_fix or nat_fix[a][0] > ni or nat_fix[a][1] > nf)
        fx = ''.join(f'func_{a:08X} {ni} {nf}\n' for a, (ni, nf) in sorted(nat_fix.items()))
        return (fx if fx != fx_used else None), fbad
    def reruns(nxt, limit=5):
        open(fxp, 'w').write(SEED); n = 0
        while n <= limit:
            fb = gl_pass(nxt)
            if fb is None: return None
            if not fb: return n
            n += 1
        return n
    nold = reruns(old_next)
    check('ARGMASK_FIXED seeded with foreign rows: writing nat_fix widens one native per rerun (the Deck failure, > 3 reruns)',
          nold is not None and nold > 3, str(nold))
    nnew = reruns(gamelink.argmask_fixed_next)
    fb2 = [gl_pass(gamelink.argmask_fixed_next) for _ in range(2)]   # two more links: warm start (nat_fix) stays backed
    check('ARGMASK_FIXED seeded with foreign rows: gamelink converges in one rerun (prototypes), the warm start stays backed',
          nnew == 1 and fb2 == [[], []] and 'func_00100080' not in open(fxp).read(), (nnew, fb2, open(fxp).read()))
except FileNotFoundError: print('info argmask fixed: ~/src/venv/bin/python (rabbitizer) missing, section 14b skipped')
finally:
    shutil.rmtree(tmp, ignore_errors=True)

# 15. rare EE forms (tools/audit/patches/xl_mips2c.patch, docs/ABI_AUDIT.md section 18): MW inline-asm local labels
# (@L<address> keeps the jump-table form, other @name -> at_name), D_XXXXXXXX operands (absolute: syms.ld defines every
# D_ symbol at its PS2 address) in loads / stores / la, rabbitizer's `move` (= or rd, rs, zero), pcpyh and padduw (host
# semantics against a reference model). gamelink link rules (tools/audit/patches/xl_link.patch) when integrated.
if hasattr(mips2c, 'dsym'):
    ASMR = '''#include "common.h"
extern "C" char D_00872F58[];
extern "C" asm void func_00100300(void) {
    lw a0, D_00872F58
    lw a1, D_00872F58+4
    beqz a0, @L00100320
    nop
    bnel a0, a1, @out
    sw a1, D_00873E20
    la v0, D_00816B60
    lwc1 $f2, D_008702F0
    move v1, a0
    b @out
    nop
@L00100320:
    addiu v0, zero, 0x1
@out:
    jr ra
    nop
}
'''
    ASMAT = '''#include "common.h"
extern "C" asm void func_00100400(void) {
    lw a0, D_00872F58
    jr ra
    daddu v0, at, zero
}
'''
    tmp = tempfile.mkdtemp()
    try:
        src = os.path.join(tmp, 'r_func_00100300.cpp'); dst = os.path.join(tmp, 'outr.cpp')
        open(src, 'w').write(ASMR)
        mips2c.FUNCS = set(); mips2c.MASKS.clear()
        mips2c.translate_file(src, dst)
        out = open(dst).read()
        check('rare: @L<address> label / branch keep the L<address> form', 'goto L00100320;' in out and '  L00100320:;' in out, out[-600:])
        check('rare: @name label / likely branch -> at_name', 'goto at_out;' in out and '  at_out:;' in out and '@' not in out.split('*/', 1)[-1])
        check('rare: lw / lw +4 / sw (likely delay slot) on D_ operands use the PS2 address',
              'r_a0 = (u64)(s64)*(s32*)(u32)0x00872F58u;' in out and 'r_a1 = (u64)(s64)*(s32*)(u32)0x00872F5Cu;' in out
              and '{ *(u32*)(u32)0x00873E20u = (u32)r_a1; goto at_out; }' in out, [l for l in out.splitlines() if '0x0087' in l])
        check('rare: la / lwc1 on D_ operands', 'r_v0 = (u64)(s64)(s32)0x00816B60u;' in out and 'f2 = *(f32*)(u32)0x008702F0u;' in out)
        check('rare: move = or rd, rs, zero (64-bit copy)', 'r_v1 = r_a0 | ((u64)0);' in out)
        open(src, 'w').write(ASMAT)
        try: mips2c.translate_file(src, dst); at_ok = False
        except mips2c.Unsupported as e: at_ok = 'at' in str(e)
        check('rare: D_ operand in a function that names at -> unsupported (MW lui-at form unknown; bin2asm fallback)', at_ok)
        CXXR = shutil.which('sh-elf-g++')
        if CXXR:
            open(src, 'w').write(ASMR); mips2c.translate_file(src, dst)
            r = subprocess.run([CXXR, '-Os', '-m4-single', '-ml', '-w', '-c', dst, '-o', dst + '.o'], capture_output=True, text=True)
            check('rare: generated unit compiles (sh-elf-g++)', r.returncode == 0, r.stderr[-300:])
        # pcpyh / padduw: emitted statements run on the host against the EE definitions
        HCXX = shutil.which('g++') or shutil.which('c++')
        if HCXX:
            vec = [(0x123456789ABCDEF0, 0x0FEDCBA987654321, 0xFFFFFFFF80000000, 0x00000001FFFFFFFE),
                   (0x8000FFFF0001CAFE, 0x7FFF00000000BEEF, 0x80000001FFFFFFFF, 0xFFFFFFFF00000002)]
            stm = [mips2c.simple('pcpyh', ['v0', 'a0']), mips2c.simple('padduw', ['v1', 'a0', 'a1'])]
            prog = ('#include <stdint.h>\n#include <string.h>\n#include <stdio.h>\n'
                    'typedef uint8_t u8; typedef int8_t s8; typedef uint16_t u16; typedef int16_t s16; typedef uint32_t u32;'
                    ' typedef int32_t s32; typedef uint64_t u64; typedef int64_t s64;\nint main(void) {\n'
                    + ''.join(f'  {{ u64 r_a0 = {a}ull, q_a0 = {b}ull, r_a1 = {c}ull, q_a1 = {d}ull, r_v0 = 0, q_v0 = 0, r_v1 = 0, q_v1 = 0;\n'
                              f'    {stm[0]}\n    {stm[1]}\n    printf("%llx %llx %llx %llx\\n", (unsigned long long)r_v0, (unsigned long long)q_v0,'
                              f' (unsigned long long)r_v1, (unsigned long long)q_v1); }}\n' for a, b, c, d in vec) + '  return 0;\n}\n')
            open(os.path.join(tmp, 'h.c'), 'w').write(prog)
            r = subprocess.run([HCXX, '-x', 'c++', '-O2', '-o', os.path.join(tmp, 'h'), os.path.join(tmp, 'h.c')], capture_output=True, text=True)
            got = subprocess.run([os.path.join(tmp, 'h')], capture_output=True, text=True).stdout.split() if r.returncode == 0 else []
            def ref(a, b, c, d):
                rep = lambda h: h * 0x0001000100010001
                w = lambda lo, hi: [(lo >> (32 * k)) & 0xFFFFFFFF for k in (0, 1)] + [(hi >> (32 * k)) & 0xFFFFFFFF for k in (0, 1)]
                s = [min(x + y, 0xFFFFFFFF) for x, y in zip(w(a, b), w(c, d))]
                return [f'{rep(a & 0xFFFF):x}', f'{rep(b & 0xFFFF):x}', f'{s[0] | s[1] << 32:x}', f'{s[2] | s[3] << 32:x}']
            want = [x for v in vec for x in ref(*v)]
            check('rare: pcpyh (halfword 0 / 4 to every halfword of the low / high doubleword) and padduw (unsigned saturating '
                  'word add) match the EE definitions on the host', got == want, f'{r.stderr[-200:]} got {got} want {want}')
        else: print('info rare: no host g++, pcpyh / padduw semantics skipped')
    finally:
        shutil.rmtree(tmp, ignore_errors=True); mips2c.MASKS.clear()
else: print('info rare: xl_mips2c.patch not in the mips2c under test, section 15 skipped')
if hasattr(gamelink, 'CFREE_RE'):
    check('xl_link: func_/lbl_ names of data addresses are absolute symbols, code / overlay / D_ names are not',
          all(gamelink.DATA_NAME_RE.fullmatch(s) and not gamelink.in_code(int(s[-8:], 16)) for s in ('func_008867F0', 'lbl_0086FF30'))
          and all(gamelink.in_code(int(s[-8:], 16)) or gamelink.OVL_LO <= int(s[-8:], 16) < gamelink.OVL_HI for s in ('func_002676B0', 'func_0083A100', 'func_008DDA30'))
          and not gamelink.DATA_NAME_RE.fullmatch('D_00872F58'))
    check('xl_link: C++-mangled free func_ with pointer / integer parameters aliases the C-linkage definition; float / 64-bit do not',
          gamelink.CFREE_RE.fullmatch('_Z13func_002676B0PviS_').group(1) == 'func_002676B0'
          and not gamelink.CFREE_RE.fullmatch('_Z13func_00100000f') and not gamelink.CFREE_RE.fullmatch('_Z13func_00100000x'))
    check('xl_link: family PMF placeholders recognised', bool(gamelink.PMF_PH_RE.match('_ZN9W10PmfObj18W10PMF_T1_00325670Ev'))
          and not gamelink.PMF_PH_RE.match('_ZN7CPlayer3fooEv'))
else: print('info xl_link: tools/audit/patches/xl_link.patch not in the gamelink under test')

# 16. data-only entry points (tools/audit/patches/pmf_entries.patch, docs/ABI_AUDIT.md section 19): a function after a
# tail call `j` / computed `jr` reached only through data is discovered when the word is a MW non-virtual PMF
# {delta, -1, f} or the target opens a frame; jump-table case labels after a `jr` are not (b18: 0x351C90 not linked)
if hasattr(gamelink, 'data_entries'):
    T = 0x00351C60; code = {}
    def put(a, *ws):
        for k, w in enumerate(ws): code[a + 4 * k] = w
    put(T, enc_j(2, 0x3440B0), 0, 0, 0)                                    # thunk A: j; nop; pad pad
    put(T + 0x10, enc_j(2, 0x3444B0), 0, 0, 0)                             # thunk B (PMF only)
    put(T + 0x20, enc_i(0x23, A0, 25, 0x1C), enc_i(0x23, 25, 25, 0x110), enc_r(25, 0, 0, 8), 0)   # virtual thunk C
    put(T + 0x30, enc_i(0x09, 29, 29, 0xFFE0), enc_r(0, 0, 0, 0x25), enc_r(31, 0, 0, 8), enc_i(0x09, 29, 29, 0x20))  # D
    put(T + 0x40, enc_i(0x23, A0, 8, 0), enc_r(8, 0, 0, 8), 0, enc_i(0x09, 0, 2, 1))  # jr t0 dispatch, case label E
    put(T + 0x50, enc_i(0x09, 0, 2, 2), enc_r(31, 0, 0, 8), 0, 0)          # F: mid-function (no terminator before)
    word = lambda a: code.get(a, 0)
    neg = lambda d: d & 0xFFFFFFFF
    img = struct.pack('<22I', 0, 0, 0xFFFFFFFF, T + 0x10, 0,               # PMF {0, -1, B}
                      neg(-8), 0xFFFFFFFF, T + 0x20, 0,                    # PMF {-8, -1, C} (virtual-call thunk)
                      0, 0x10020002, T + 0x30, 0,                          # task table entry D (frame-opening, after C's jr t9)
                      T + 0x4C, T + 0x4C,                                  # jump table -> case label E (after jr t0)
                      5, 0xFFFFFFFF, T + 0x4C,                             # PMF-shaped, delta not 4-aligned -> label E
                      0, 0xFFFFFFFF, T + 0x54, T)                          # PMF to mid-function F; known A
    got = gamelink.data_entries(img, word, {T})
    check('pmf_entries: PMF member / virtual-call thunks and frame-opening table entries after j / jr are discovered; '
          'jump-table case labels, mid-function words and known starts are not',
          got == {T + 0x10, T + 0x20, T + 0x30}, sorted(hex(x) for x in got))
    pb, slus = os.path.join(gamelink.PORT, 'build', 'psdata.bin'), os.path.join(gamelink.REPO, 'orig', 'SLUS_218.46')
    if os.path.exists(pb) and os.path.exists(slus) and os.path.getsize(pb) == 0x9A6980 - 0x600000:
        elf = open(slus, 'rb').read(); img = open(pb, 'rb').read()
        w32 = lambda a: struct.unpack_from('<I', elf, 0x200 + a - 0xD0000)[0]
        got = gamelink.data_entries(img, w32, set())
        # 0x351C90: b18 'computed call to PS2 code 00351c90 not linked'; 0x16B4A0 virtual-call thunk; 0x32DA20 task
        # table 0x7C09D4; 0x64D748 / 0x5C3828: jump-table labels (20 / 3 table words)
        check('pmf_entries: real binary (0x351C90 PMF thunk, 0x16B4A0 virtual thunk, 0x32DA20 task entry in; '
              'jump-table labels 0x64D748 / 0x5C3828 out)',
              {0x351C90, 0x16B4A0, 0x32DA20} <= got and not {0x64D748, 0x5C3828} & got,
              sorted(hex(x) for x in {0x351C90, 0x16B4A0, 0x32DA20, 0x64D748, 0x5C3828} & got))
    else: print('info pmf_entries: build/psdata.bin or orig/SLUS_218.46 missing, real-binary check skipped')
else: print('info pmf_entries: tools/audit/patches/pmf_entries.patch not in the gamelink under test')

# 17. code overlays (tools/audit/patches/ovl_*.patch, docs/ABI_AUDIT.md section 20): overlay-region code is not pulled into
# the main closure; main code naming an overlay function links a 16-byte thunk (r1 = PS2 address, jmp dc_ovl_tramp);
# the regions are the MWo3 load areas of tools/overlays.py and src/platform/dc_overlay.h; func_0053B870 -> dc_overlay_load
if hasattr(gamelink, 'ovl_thunk_asm'):
    ot = open(os.path.join(PORT, 'tools', 'overlays.py')).read()
    reg = {int(a, 16): int(b, 16) for a, b in re.findall(r'(0x[0-9A-Fa-f]{8}): (0x[0-9A-Fa-f]{8})', re.search(r'REGIONS = \{([^}]*)\}', ot).group(1))}
    hp = os.path.join(PORT, 'src', 'platform', 'dc_overlay.h')
    hh = open(hp).read() if os.path.exists(hp) else ''
    hlo, hhi = (int(x, 16) for x in re.findall(r'#define DC_OVL_(?:LO|HI) (0x[0-9A-Fa-f]{8})u', hh)) if hh else (None, None)
    check('ovl: gamelink overlay region = tools/overlays.py REGIONS = dc_overlay.h DC_OVL_LO / DC_OVL_HI',
          (gamelink.OVL_LO, gamelink.OVL_HI) == (min(reg), max(reg.values())) == (hlo, hhi), (hex(gamelink.OVL_LO), reg, hlo, hhi))
    check('ovl: ovl_code bounds; the overlay region is outside the main code ranges',
          gamelink.ovl_code(0x008CEA00) and gamelink.ovl_code(0x009A697C) and not gamelink.ovl_code(0x008CE9FC)
          and not gamelink.ovl_code(0x009A6980) and not any(gamelink.in_code(a) for a in (0x008CEA00, 0x00983B00, 0x009A697C)))
    cc = shutil.which('kos-cc')
    if cc and os.environ.get('KOS_CFLAGS'):
        td = tempfile.mkdtemp(prefix='ovlth')
        open(os.path.join(td, 't.c'), 'w').write(gamelink.ovl_thunk_asm(0, 'func_008D1234', 0x008D1234)
                                                 + gamelink.ovl_thunk_asm(1, '_ZN3Foo3barEv', 0x00983C00))
        r = subprocess.run([cc] + os.environ['KOS_CFLAGS'].split() + ['-c', os.path.join(td, 't.c'), '-o', os.path.join(td, 't.o')],
                           capture_output=True, text=True)
        ok = not r.returncode
        if ok:
            subprocess.run(['sh-elf-objcopy', '-O', 'binary', '-j', '.text.ovlthunk0', os.path.join(td, 't.o'), os.path.join(td, 't0.bin')], check=True)
            b = open(os.path.join(td, 't0.bin'), 'rb').read()
            rl = subprocess.run(['sh-elf-objdump', '-r', '-t', os.path.join(td, 't.o')], capture_output=True, text=True).stdout
            # mov.l @(1,PC),r1 (d101) / mov.l @(2,PC),r0 (d002) / jmp @r0 (402b) / nop (0009) / .long 0x008D1234 / .long _dc_ovl_tramp
            ok = (len(b) == 16 and struct.unpack('<4H', b[:8]) == (0xD101, 0xD002, 0x402B, 0x0009)
                  and struct.unpack_from('<I', b, 8)[0] == 0x008D1234 and re.search(r'0000000c R_SH_DIR32\s+_dc_ovl_tramp', rl)
                  and re.search(r'\.text\.ovlthunk1\s+00000000 __ZN3Foo3barEv', rl) is not None)
        shutil.rmtree(td, ignore_errors=True)
        check('ovl: main-code thunk = mov.l a, r1; mov.l &dc_ovl_tramp, r0; jmp @r0; nop (16 bytes, own section, C++ names)',
              ok, r.stderr[-300:])
    else: print('info ovl: kos-cc / KOS_CFLAGS missing (. ./env.sh), thunk assembly check skipped')
    sm = open(os.path.join(PORT, 'src', 'game', 'sdk_map.txt')).read()
    check('ovl: sdk_map maps the overlay loader func_0053B870 to dc_overlay_load',
          re.search(r'^0x0053B870 dc_overlay_load$', sm, re.M) is not None)
    slus = os.path.join(gamelink.REPO, 'orig', 'SLUS_218.46')
    if os.path.exists(slus):
        elf = open(slus, 'rb').read(); w = lambda a: struct.unpack_from('<I', elf, 0x200 + a - 0xD0000)[0]
        body = [w(0x53B870 + 4 * k) for k in range(36)]
        calls = [(x & 0x3FFFFFF) << 2 for x in body if x >> 26 == 3]
        # loader: read (0x53B900), FlushCache x2 (0x6584E0), memset bss (0x67ECC8), static-init table (0x539FB0);
        # callers: func_000E8C10 at 0xE8C5C (ENM_DAY / ENM_NIGH) and 0xE8D14 (boss)
        check('ovl: func_0053B870 = read 0x53B900, FlushCache 0x6584E0 x2, memset 0x67ECC8, sinit 0x539FB0; called at 0xE8C5C / 0xE8D14',
              calls == [0x53B900, 0x6584E0, 0x6584E0, 0x67ECC8, 0x539FB0] and w(0xE8C5C) == (3 << 26) | (0x53B870 >> 2)
              and w(0xE8D14) == (3 << 26) | (0x53B870 >> 2), [hex(c) for c in calls])
    else: print('info ovl: orig/SLUS_218.46 missing, loader disassembly check skipped')
else: print('info ovl: tools/audit/patches/ovl_gamelink.patch not in the gamelink under test')

# 18. implicit constructors of (formerly) polymorphic classes (tools/mwabi.py, docs/ABI_AUDIT.md section 41): a class
# with virtuals and no user-declared constructor, default-constructed in the unit (new X(), X x;, as a member or base),
# and default-constructible (Vec: member without a default constructor, only copied -> none) gets a default constructor
# storing its MW vtable address; without it `new X()` value-initialised __mwvp to 0
# (CSoundSq, t107_func_0035FAF0: null+8 call in its Squirrel release hook). Host g++ compiles and runs the output.
vpy = os.path.expanduser('~/src/venv/bin/python')
if os.path.exists(vpy) and shutil.which('g++'):
    tmp = tempfile.mkdtemp()
    try:
        csv = os.path.join(tmp, 'vt.csv'); src = os.path.join(tmp, 'imp.cpp'); dst = os.path.join(tmp, 'imp.out.cpp')
        open(csv, 'w').write('class_symbol,vtable_address\n__vt__4Snd0,0x00854D20\n__vt__4Base,0x00800010\n'
                             '__vt__4Derv,0x00800020\n__vt__4Memb,0x00800030\n__vt__4User,0x00800040\n__vt__3Vec,0x00800050\n')
        open(src, 'w').write(
            'class Snd0 { public: virtual void v0(); };\n'
            'class Base { public: virtual void f(); int b; };\n'
            'class Derv : public Base { public: virtual void g(); };\n'
            'class Memb { public: virtual void h(); };\n'
            'struct Hold { int k; Memb m[2]; };\n'
            'class User { public: User(int); virtual void u(); Memb m; };\n'
            'User::User(int) {}\n'
            'class Copy { public: virtual void c(); };\n'
            'void Snd0::v0() {} void Base::f() {} void Derv::g() {} void Memb::h() {} void User::u() {} void Copy::c() {}\n'
            'void *mk_snd() { return new Snd0(); }\n'
            'void *mk_derv() { return new Derv; }\n'
            'void *mk_hold() { return new Hold(); }\n'
            'void *mk_user() { return new User(1); }\n'
            'void cp(Copy *a, Copy *b) { *a = *b; }\n'
            'struct NoDf { NoDf(const NoDf &o); int x; };\n'
            'class Vec { public: virtual void w(); NoDf v; };\n'
            'struct Trio { Vec a; Trio(const Trio &o); };\n'
            'NoDf::NoDf(const NoDf &o) : x(o.x) {} void Vec::w() {} Trio::Trio(const Trio &o) : a(o.a) {}\n')
        r = subprocess.run([vpy, os.path.join(PORT, 'tools', 'mwabi.py'), src, dst, f'--vtables={csv}'], capture_output=True, text=True)
        out = open(dst).read() if r.returncode == 0 else ''
        check('mwabi implicit ctor: Snd0/Derv/Memb get one, Base too (base of Derv), User/Copy/Hold/Vec not',
              all(f'{n}() {{' in out for n in ('Snd0', 'Derv', 'Memb', 'Base')) and 'Copy() {' not in out
              and 'Hold() {' not in out and 'User() {' not in out and 'Vec() {' not in out, r.stderr.strip()[-300:])
        main = dst + '.main.cpp'
        open(main, 'w').write(open(dst).read() + '\n#include <cstdio>\n#include <cstdint>\n'
            'extern "C" void dc_mw_null_slot(const void *, const void *, int, const char *) {}\n'
            'static unsigned vp(void *p) { return (unsigned)(uintptr_t)*(void **)p; }\n'
            'int main() { Hold *h = (Hold *)mk_hold(); User *u = (User *)mk_user();\n'
            '  printf("%x %x %x %x %x\\n", vp(mk_snd()), vp(mk_derv()), vp(&h->m[0]), vp(&h->m[1]), vp(&u->m)); return 0; }\n')
        exe = os.path.join(tmp, 'imp')
        c = subprocess.run(['g++', '-w', '-o', exe, main], capture_output=True, text=True)
        run = subprocess.run([exe], capture_output=True, text=True).stdout.split() if c.returncode == 0 else []
        check('mwabi implicit ctor: host run stores the MW vtables (new X(), new D, members of new Hold(), member of User(int))',
              run == ['854d20', '800020', '800030', '800030', '800030'], run or c.stderr.strip()[-300:])
    finally:
        shutil.rmtree(tmp)
else: print('info mwabi implicit ctor: ~/src/venv/bin/python (libclang) or g++ missing, section 18 skipped')

# 19. E1 (tools/mips2c.py x_analyse / x_calluse): after ANY call the EE argument registers are leftovers; one that was
# not written since is still passed only when the next callee's own code reads it at entry (may-def file column 3).
def e1_asm(name, calls):
    return ('#include "common.h"\n' + ''.join(f'extern "C" void {c}(void);\n' for c in sorted(set(calls)))
            + f'extern "C" asm void {name}(void) {{\n    addiu sp, sp, -0x20\n    sd ra, 0x10(sp)\n'
            + ''.join(f'    jal {c}\n    nop\n' for c in calls) + '    ld ra, 0x10(sp)\n    jr ra\n    addiu sp, sp, 0x20\n}\n')
tmp = tempfile.mkdtemp(); env0 = {k: os.environ.get(k) for k in ('MIPS2C_MASKS', 'MIPS2C_ARGSP')}
sv = (mips2c.XKILL, mips2c.MAYDEF, mips2c.OWNIN)
try:
    mf = os.path.join(tmp, 'masks.txt')
    open(mf, 'w').write('func_00200000 1 0 0 -\nfunc_00200100 8 8 0 -\nfunc_00200200 8 8 0 -\n'
                        + ''.join(f'func_0010{k}00 8 8 0 -\n' for k in (5, 6, 7)))
    os.environ.update({'MIPS2C_MASKS': mf, 'MIPS2C_ARGSP': 'sel'}); mips2c.load_tables(); mips2c.FUNCS = set()
    mips2c.XKILL = True
    mips2c.MAYDEF = {'func_00200000': 0x000F, 'func_00200100': 0xFFFF, 'func_00200200': 0xFFFF}
    mips2c.OWNIN = {'func_00200000': 0x0001, 'func_00200100': 0x0000, 'func_00200200': 0x0020}
    outs = {}
    for nm_, calls in (('func_00100500', ['func_00200000', 'func_00200100']), ('func_00100600', ['func_00200000', 'func_00200200']),
                       ('func_00100700', ['func_00200200'])):
        src = os.path.join(tmp, nm_ + '.cpp'); dst = os.path.join(tmp, nm_ + '_out.cpp'); open(src, 'w').write(e1_asm(nm_, calls))
        mips2c.translate_file(src, dst); outs[nm_] = [l for l in open(dst).read().splitlines() if '&func_002001' in l or '&func_002002' in l]
    a, b, c = (outs[k][0] if outs[k] else '' for k in ('func_00100500', 'func_00100600', 'func_00100700'))
    XI = mips2c.XGI
    check('E1: nothing written since the previous call, callee reads nothing itself -> no arguments',
          '((u32 (*)(void))&func_00200100)()' in a, a)
    check('E1: the register the callee\'s own code reads is still passed (t1), the rest are unspecified / dropped',
          b.count(XI) == 5 and 't1' in b and 'f12' not in b and '(u32, u32, u32, u32, u32, u32))&func_00200200)' in b, b)
    check('E1: no call before it -> the full row', c.count('u32') >= 16 and 'f19' in c and XI not in c, c)
    # section 46: a computed call after a gap; the function's row is (1, 0), a2 is written, a1 given (its row lacks it: unread) or not
    srcj = os.path.join(tmp, 'func_00100F00.cpp'); dstj = os.path.join(tmp, 'oj.cpp')
    open(srcj, 'w').write('#include "common.h"\nextern "C" asm void func_00100F00(void) {\n    addiu sp, sp, -0x20\n    sd ra, 0x10(sp)\n    lw t9, 0x40(a0)\n'
                          '    addiu a2, zero, 5\n    jalr t9\n    nop\n    ld ra, 0x10(sp)\n    jr ra\n    addiu sp, sp, 0x20\n}\n')
    mips2c.MASKS['func_00100F00'] = (1, 0, 0); jc = {}
    for gv in (0x0001, 0x0003):
        mips2c.GIVEN = {'func_00100F00': gv}; mips2c.translate_file(srcj, dstj); jc[gv] = [l for l in open(dstj).read().splitlines() if 'mips_resolve((u32)r_jt)' in l][0]
    mips2c.GIVEN = {}; del mips2c.MASKS['func_00100F00']
    check('given: a computed call passes nothing above a register its function was not given', '(u32 (*)(u32))(' in jc[1] and 'r_a2' not in jc[1], jc[1])
    check('given: a register given but in no row (unread) is no gap: a2 is passed, a1 unspecified', 'r_a2' in jc[3] and jc[3].count(XI) == 1, jc[3])
    # E2: a tail call (`j`) after a call drops its leftovers the same way
    srct = os.path.join(tmp, 'func_00100800.cpp'); dstt = os.path.join(tmp, 'ot.cpp')
    open(srct, 'w').write('#include "common.h"\nextern "C" void func_00200000(void);\nextern "C" void func_00200100(void);\n'
                          'extern "C" asm void func_00100800(void) {\n    addiu sp, sp, -0x20\n    sd ra, 0x10(sp)\n    jal func_00200000\n    nop\n'
                          '    ld ra, 0x10(sp)\n    j func_00200100\n    addiu sp, sp, 0x20\n}\n')
    mips2c.translate_file(srct, dstt); t = [l for l in open(dstt).read().splitlines() if '&func_00200100' in l]
    check('E2: tail call after a call passes no leftovers', bool(t) and '((u32 (*)(void))&func_00200100)()' in t[0], t)
    # E1 guard: own code reads t2 after the first call without writing it (hand-written asm) -> the whole unit keeps the
    # may-def rule (t0-t3 / f12-f19 still passed); an ldr / ldl pair into a1 after a call is a definition, no such read
    for nm_, mid, key in (('func_00100900', '    addu v1, t2, zero\n', 'g'), ('func_00100A00', '    ldr a1, 0x8(sp)\n    ldl a1, 0xF(sp)\n', 'p')):
        srcg = os.path.join(tmp, nm_ + '.cpp'); dstg = os.path.join(tmp, nm_ + '_o.cpp')
        open(srcg, 'w').write('#include "common.h"\nextern "C" void func_00200000(void);\nextern "C" void func_00200100(void);\n'
                              f'extern "C" asm void {nm_}(void) {{\n    addiu sp, sp, -0x20\n    sd ra, 0x10(sp)\n    jal func_00200000\n    nop\n'
                              + mid + '    jal func_00200100\n    nop\n    ld ra, 0x10(sp)\n    jr ra\n    addiu sp, sp, 0x20\n}\n')
        mips2c.E1X.clear(); mips2c.translate_file(srcg, dstg); g = [l for l in open(dstg).read().splitlines() if '&func_00200100' in l]
        if key == 'g':
            check('E1 guard: a unit that reads an argument register after a call keeps the may-def rule',
                  nm_ in mips2c.E1X and bool(g) and 'f19' in g[0] and g[0].count(XI) == 4, (dict(mips2c.E1X), g))
        else:
            check('E1 guard: ldr / ldl pair after a call is a definition (unit stays in E1, a1 passed)',
                  nm_ not in mips2c.E1X and bool(g) and '(u32 (*)(u32, u32))&func_00200100)' in g[0] and '(u32)r_a1' in g[0], (dict(mips2c.E1X), g))
    mips2c.OWNIN = {}
    src = os.path.join(tmp, 'func_00100500.cpp'); dst = os.path.join(tmp, 'o2.cpp'); mips2c.translate_file(src, dst)
    o = [l for l in open(dst).read().splitlines() if '&func_00200100' in l]
    check('E1: no column 3 (own reads unknown) -> may-def rule only (a0-a3 unspecified, t0-t3 / f12-f19 passed)',
          bool(o) and o[0].count(XI) == 4 and 'f19' in o[0], o)
    CXXN = shutil.which('sh-elf-g++')
    if CXXN:
        for k in ('func_00100500', 'func_00100600'):
            r = subprocess.run([CXXN, '-Os', '-m4-single', '-ml', '-w', '-c', os.path.join(tmp, k + '_out.cpp'), '-o', os.path.join(tmp, k + '.o')],
                               capture_output=True, text=True)
            check(f'E1: generated unit {k} compiles (sh-elf-g++)', r.returncode == 0, r.stderr[-300:])
finally:
    shutil.rmtree(tmp)
    mips2c.XKILL, mips2c.MAYDEF, mips2c.OWNIN = sv
    for k, v in env0.items():
        if v is None: os.environ.pop(k, None)
        else: os.environ[k] = v
    mips2c.load_tables(); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()

# 19b. E1 forwarding (tools/argmask.py column 3, docs/ABI_AUDIT.md section 43): a callee that passes a register on
# unwritten into a call reads it (func_004CFE60's entry f12 -> func_0016F6D0 -> 0x1F9670 -> 0x517FD0). argmask runs on
# a synthetic image and writes the may-def file; mips2c translates callers whose t0 / f12 are convention leftovers
# (an earlier leaf L preserves them: the may-def rule passed them) and must still pass them where the next callee
# forwards them: jal (F -> G reads t0 f12; FD writes t0 first, forwards f12), a vtable-slot call (slot 0 = M reads
# t1, M2 jal G), a callee whose own computed call forwards (FC: FULL). ARGMASK_PY selects the argmask under test.
AM19_SRC = r'''
import os, sys, struct
am, tools, outd = sys.argv[1:4]
sys.path.insert(0, tools)
import importlib.util
spec = importlib.util.spec_from_loader('argmask_t', loader=None); A = importlib.util.module_from_spec(spec)
A.__file__ = os.path.join(outd, 'tools', 'argmask.py'); src = open(am).read()
exec(compile(src.replace("sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))", "pass"), am, 'exec'), A.__dict__)
R = {'zero': 0, 'v0': 2, 'v1': 3, 'a0': 4, 't0': 8, 't1': 9, 'ra': 31}
def r3(f, d, s, t): return (R[s] << 21) | (R[t] << 16) | (R[d] << 11) | f
def i(op, t, s, imm): return (op << 26) | (R[s] << 21) | (R[t] << 16) | (imm & 0xFFFF)
def jal(a): return (3 << 26) | ((a >> 2) & 0x3FFFFFF)
JR, NOP, MOVS = (31 << 21) | 8, 0, (0x11 << 26) | (0x10 << 21) | (12 << 11) | 6   # mov.s f0, f12
B0 = 0x00100000; L, G, F, FD, M, M2, FC = (B0 + 0x20 * k for k in range(7))
FN = {L: [JR, NOP], G: [r3(0x21, 'v0', 't0', 'zero'), MOVS, JR, NOP], F: [jal(G), NOP, JR, NOP],
      FD: [i(9, 't0', 'zero', 1), jal(G), NOP, JR, NOP], M: [r3(0x21, 'v0', 't1', 'zero'), JR, NOP],
      M2: [jal(G), NOP, JR, NOP], FC: [i(0x23, 'v1', 'a0', 0x10), (R['v1'] << 21) | (31 << 11) | 9, NOP, JR, NOP]}
img = bytearray(0x180)
for a, ws in FN.items():
    for k, x in enumerate(ws): struct.pack_into('<I', img, a - B0 + 4 * k, x)
for off, x in ((0x100, B0 + 0x170), (0x108, M), (0x110, B0 + 0x170), (0x118, M2)): struct.pack_into('<I', img, off, x)
A.B.ELF, A.B.BASE, A.B.FOFF = bytes(img), B0, 0   # vtables {rtti, 0, M} and {rtti, 0, M2}
A.TEXT_END, A.DATA_END = B0 + 0x100, B0 + 0x180
os.makedirs(os.path.join(outd, 'nogame'), exist_ok=True); os.environ['UNLEASHED_GAME'] = os.path.join(outd, 'nogame')
os.environ['ARGMASK_MAYDEF_OUT'] = os.path.join(outd, 'maydef.txt')
fa = os.path.join(outd, 'fa.txt'); open(fa, 'w').write(''.join(f'{a:08X}\n' for a in sorted(FN)))
sys.argv = ['argmask.py', os.path.join(outd, 'am.txt'), '-', fa]
A.main()
'''
tmp = tempfile.mkdtemp(); vpy = os.path.expanduser('~/src/venv/bin/python')
env0 = {k: os.environ.get(k) for k in ('MIPS2C_MASKS', 'MIPS2C_ARGSP')}
sv = (mips2c.XKILL, mips2c.MAYDEF, mips2c.OWNIN, mips2c.NATNEW)
try:
    if not os.path.exists(vpy): raise FileNotFoundError
    os.makedirs(os.path.join(tmp, 'tools')); os.makedirs(os.path.join(tmp, 'src', 'game'))
    open(os.path.join(tmp, 'src', 'game', 'mw_vtables.csv'), 'w').write('class_symbol,vtable_address\n')
    open(os.path.join(tmp, 't.py'), 'w').write(AM19_SRC)
    r = subprocess.run([vpy, os.path.join(tmp, 't.py'), ampy, os.path.join(PORT, 'tools'), tmp], capture_output=True, text=True)
    if r.returncode: print(r.stderr[-800:])
    md = {p[0]: p[1:] for p in (l.split() for l in open(os.path.join(tmp, 'maydef.txt')))} if r.returncode == 0 else {}
    c3 = {k[5:] if k.startswith('func_') else k: int(v[1], 16) for k, v in md.items() if len(v) >= 2}
    check('argmask column 3: F passes t0 / f12 on into jal G (G reads them)', c3.get('00100040') == 0x0110, f'{c3.get("00100040", 0):04x}')
    check('argmask column 3: FD writes t0 before jal G: f12 only', c3.get('00100060') == 0x0100, f'{c3.get("00100060", 0):04x}')
    check('argmask column 3: slot row = members\' reads incl. forwarding (M t1, M2 -> G t0 f12)', c3.get('slot0') == 0x0130, f'{c3.get("slot0", 0):04x}')
    check('argmask column 3: a computed non-slot call forwards every register not written before it (FC)', c3.get('001000C0') == 0xFFFF, f'{c3.get("001000C0", 0):04x}')
    mips2c.XKILL = True; os.environ.update({'MIPS2C_MASKS': os.path.join(tmp, 'am.txt'), 'MIPS2C_ARGSP': 'sel'})
    mips2c.load_tables(); mips2c.FUNCS = set()
    mips2c.MAYDEF = {k: int(v[0], 16) for k, v in md.items() if not k.startswith('slot')}
    mips2c.OWNIN = {k: int(v[1], 16) for k, v in md.items() if len(v) >= 2}
    def tr19(name, body, callee):
        s = os.path.join(tmp, name + '.cpp'); d = os.path.join(tmp, name + '_o.cpp')
        open(s, 'w').write('#include "common.h"\n' + ''.join(f'extern "C" void func_{a}(void);\n' for a in ('00100000', callee))
                           + f'extern "C" asm void {name}(void) {{\n    addiu sp, sp, -0x20\n    sd ra, 0x10(sp)\n    sd s0, 0x8(sp)\n'
                           + '    daddu s0, a0, zero\n    jal func_00100000\n    nop\n' + body
                           + '    ld s0, 0x8(sp)\n    ld ra, 0x10(sp)\n    jr ra\n    addiu sp, sp, 0x20\n}\n')
        mips2c.E1X.clear(); mips2c.translate_file(s, d)
        key = 'mips_resolve' if callee == 'slot' else f'&func_{callee})'
        ls = [l for l in open(d).read().split(f'{name}(', 1)[-1].splitlines() if key in l and not l.lstrip().startswith(('extern', '#', '/*', '*', 'static'))]   # behind the prelude (mips_rs)
        return ls[0] if ls else '', name in mips2c.E1X
    XI, XF = mips2c.XGI, mips2c.XGF
    def rg(l, r): return re.search(rf'\b(r_{r}|{r}_)\b' if r[0] != 'f' else rf'\b{r}\b', l) is not None   # passed (LAZYP: t0_)
    l1, h1 = tr19('func_00100800', '    jal func_00100040\n    nop\n', '00100040')
    check('E1 forwarding: jal F after the leaf L still passes t0 and f12 (F hands them to G)',
          not h1 and rg(l1, 't0') and rg(l1, 'f12') and XF not in l1, l1)
    l2, h2 = tr19('func_00100900', '    jal func_00100060\n    nop\n', '00100060')
    check('E1 forwarding: FD (writes t0 first) gets f12', not h2 and rg(l2, 'f12') and not rg(l2, 't0'), l2)
    l3, h3 = tr19('func_00100A00', '    lw v0, 0x0(s0)\n    lw t9, 0x8(v0)\n    jalr t9\n    nop\n', 'slot')
    check('E1 forwarding: vtable-slot call passes t0 (slot member M2 hands it to G)', not h3 and rg(l3, 't0'), l3)
    l4, h4 = tr19('func_00100B00', '    jal func_001000C0\n    nop\n', '001000C0')
    check('E1 forwarding: FC (computed call of its own) gets t0 and t1', not h4 and rg(l4, 't0') and rg(l4, 't1'), l4)
    l5, _ = tr19('func_00100C00', '    jal func_00100080\n    nop\n', '00100080')
    mips2c.NATNEW = {'func_00100080'}
    l6, _ = tr19('func_00100D00', '    jal func_00100080\n    nop\n', '00100080')
    check('E1 natives: M reads t1 only (t0 unspecified); as a native new in this link (NATNEW) every register',
          rg(l5, 't1') and not rg(l5, 't0') and rg(l6, 't0') and rg(l6, 't1'), (l5, l6))
except FileNotFoundError: print('info E1 forwarding: ~/src/venv/bin/python (rabbitizer) missing, section 19b skipped')
finally:
    shutil.rmtree(tmp, ignore_errors=True)
    mips2c.XKILL, mips2c.MAYDEF, mips2c.OWNIN, mips2c.NATNEW = sv
    for k, v in env0.items():
        if v is None: os.environ.pop(k, None)
        else: os.environ[k] = v
    mips2c.load_tables(); mips2c.MASKS.clear(); mips2c.WIDE.clear(); mips2c.WRET.clear()

# 20. vtable words under multiple inheritance (tools/mwabi.py info(): words / size). MWCC embeds the vtables of the
# further polymorphic bases ({rtti, -offset, slots...}) after the primary base's slots; the class's new virtuals and
# those of its derived classes follow. The dispatchers used 2+N for every slot, so ~SetObjectCharacter (0x001F7A30,
# original loads vptr+0x58 / +0x60) called +0x4C / +0x54 = func_001F7BD0 with leftover arguments: FAULT in Dragon Road
# when the first Enemy is destroyed (b195p, tea 029b4350). Expected offsets are the original instructions' (SLUS).
if os.path.exists(vpy):
    tmp = tempfile.mkdtemp()
    try:
        src = os.path.join(tmp, 'mi.cpp'); dst = os.path.join(tmp, 'mi.out.cpp')
        open(src, 'w').write(
            'struct P { char pad[0x1C]; virtual ~P(); virtual void p1(); virtual void p2(); };\n'      # 3 slots: words 2-4
            'struct Q { virtual ~Q(); };\n'                                                            # embedded: 3 words
            'struct R { virtual void r0(); virtual void r1(); };\n'                                    # embedded: 4 words
            'struct D : P, Q { virtual ~D(); virtual void d0(); };\n'                                  # d0: word 5+3 = 8
            'struct E : D { virtual void p2(); virtual void e0(); };\n'                                # p2 stays 4, e0: 9
            'struct F : E, R { virtual void f0(); };\n'                             # f0: 10+4 = 14
            'struct S { virtual void s0(); virtual void s1(); };\n'                                    # single: 2+N
            'void use(F *f, S *s, R *r) { f->p1(); f->p2(); f->d0(); f->e0(); f->f0(); s->s1(); r->r1(); }\n')
        r = subprocess.run([vpy, os.path.join(PORT, 'tools', 'mwabi.py'), src, dst], capture_output=True, text=True)
        out = open(dst).read() if r.returncode == 0 else ''
        got = {(c, n): int(w) for c, body in re.findall(r'^struct (\w) ([^\n]*)$', out, re.M)
               for n, w in re.findall(r'__mw_(\w+)\([^)]*\) \{ void \*__f = \(\(void\*\*\)[^)]*\)\[(\d+)\]', body)}
        exp = {('P', 'p1'): 3, ('P', 'p2'): 4, ('D', 'd0'): 8, ('E', 'p2'): 4, ('E', 'e0'): 9, ('F', 'f0'): 14,
               ('R', 'r0'): 2, ('R', 'r1'): 3, ('S', 's0'): 2, ('S', 's1'): 3}
        exp.update({(c, 'dtor'): 2 for c in 'PQDEF'})
        check('mwabi MI vtable words: new slots follow the embedded secondary vtables', got == exp,
              (sorted(got.items()), r.stderr.strip()[-300:]))
        real = os.path.join(PORT, '..', '..', 'src')
        for rel, defs, want in (('families/w14_a_m_001F7A30.cpp', ['-DFAMILY_INSTANCE=0'], {'unk_v17': 0x58, 'unk_v19': 0x60}),
                                ('gameplay/GimSonicPulley_Construct_00413530.cpp', [], {'nv': 0x54}),
                                ('families/w14_dt_mi2k9_1089_vcall3_mem2oo.cpp', ['-DFAMILY_INSTANCE=0'],
                                 {'unk_v27': 0x80, 'unk_v25': 0x78, 'unk_v23': 0x70}),
                                ('families/w14_a_m_00179EE0.cpp', ['-DFAMILY_INSTANCE=0'], {'unk_v28': 0x84})):
            r = subprocess.run([vpy, os.path.join(PORT, 'tools', 'mwabi.py'), os.path.join(real, rel), dst] + defs,
                               capture_output=True, text=True)
            out = open(dst).read() if r.returncode == 0 else ''
            got = {n: 4 * int(w) for n, w in re.findall(r'__mw_(\w+)\([^)]*\) \{ void \*__f = \(\(void\*\*\)[^)]*\)\[(\d+)\]', out)}
            check(f'mwabi MI vtable words: {rel} calls the original offsets', all(got.get(k) == v for k, v in want.items()),
                  ({k: hex(got.get(k, 0)) for k in want}, r.stderr.strip()[-200:]))
    finally:
        shutil.rmtree(tmp)
else: print('info mwabi MI vtable words: ~/src/venv/bin/python (libclang) missing, section 20 skipped')

# 21. void-defined decomp functions that return a fresh `operator new` object in v0 (tools/audit/void_new_ret.py):
# GCC does not keep r0 after the call, so they must be translated from the binary (src/game/force_bin.txt).
# boost::any holder<bool>::clone 0x176180 returned 1: FAULT pc func_000FBE70+0x2a at the first short jump (Apotos).
if os.path.exists(os.path.join(PORT, '..', '..', 'orig', 'SLUS_218.46')):
    sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
    import void_new_ret
    vn = void_new_ret.scan()
    fb = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
    check('void-new-ret: the scan finds the five boost::any holder clones',
          {0x176180, 0x1926A0, 0x194980, 0x1CD030, 0x1EB9B0} <= {a for a, _ in vn}, [hex(a) for a, _ in vn])
    check('void-new-ret: every such function is in force_bin.txt', all(a in fb for a, _ in vn),
          [hex(a) for a, _ in vn if a not in fb])
else: print('info void-new-ret: orig/SLUS_218.46 missing, section 21 skipped')

# 22. void-defined decomp functions whose original v0 at `jr ra` is a value GCC's r0 does not carry
# (tools/audit/void_ret.py; rest of the class of section 21). Static part: class E (v0 written, never read, at every
# return) and the callers-read-v0 cases must be in force_bin.txt; branch-likely delay slots must not count as writes
# (func_00160900: `bnel v1, zero, body; sll v0, s0, 3` is a loop, a real void). With a linked build
# (build/unleashed.elf + build/game/objs.list) the whole audit must report nothing missing.
if os.path.exists(os.path.join(PORT, '..', '..', 'orig', 'SLUS_218.46')):
    import void_ret
    vc = void_ret.classify()
    fb = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
    ve = sorted(a for a, v in vc.items() if v[0] == 'E')
    check('void-ret: class E is exactly 0xF1C20, 0x1E6920, 0x1F5C10 (loops with likely branches are not E)',
          ve == [0xF1C20, 0x1E6920, 0x1F5C10] and 0x160900 not in ve, [hex(a) for a in ve])
    check('void-ret: class E and the functions whose callers read v0 are in force_bin.txt',
          all(a in fb for a in ve + [0x2C1FC0, 0x34BD30, 0x368960, 0x2F9150]), [hex(a) for a in ve if a not in fb])
    check('void-ret: the any-holder clones are class C (v0 = operator new result at every return)',
          all(vc.get(a, ('',))[0] == 'C' for a in (0x176180, 0x1926A0, 0x194980, 0x1CD030, 0x1EB9B0)))
    cons = void_ret.consumers([0x176180, 0x2C1FC0, 0x160900])
    check('void-ret consumers: 0x176180 in data (vtable slot), 0x2C1FC0 read by a direct caller, 0x160900 none',
          'data' in (cons.get(0x176180) or '') and 'reads v0' in (cons.get(0x2C1FC0) or '') and 0x160900 not in cons, cons)
    elf_ = os.path.join(PORT, 'build', 'unleashed.elf'); ol_ = os.path.join(PORT, 'build', 'game', 'objs.list')
    if os.path.exists(elf_) and os.path.exists(ol_) and os.path.isdir('/opt/toolchains/sh-elf/bin'):
        r = subprocess.run([sys.executable, os.path.join(PORT, 'tools', 'audit', 'void_ret.py'), elf_, ol_], capture_output=True, text=True)
        check('void-ret: the linked build has no unforced function that loses a possibly consumed v0', r.returncode == 0,
              [l for l in r.stdout.splitlines() if 'MISSING' in l][:8])
    else: print('info void-ret: no linked build here, SH-4 r0 check skipped')
else: print('info void-ret: orig/SLUS_218.46 missing, section 22 skipped')

# 23. decomp data symbols as absolute-address accesses (tools/gamelink.py dsym_abs). GCC assumes two distinct
# declarations never overlap, but D_ symbols are carved out of larger original objects (D_00872C90[8] IS D_00872C98)
# and no option turns that assumption off; `const`-declared ones are also cached across calls.
da = gamelink.dsym_abs
t23, n23 = da('extern "C" {\nextern s32 D_0076062C[]; extern s32 D_00760630[];\nextern s32 D_0076062C[];\n'
              'extern void D_000E2FD0(void); extern u32 D_10000000; extern u8 D_00872C98, D_00872C99;\n'
              'u32 D_00880000 = 1; void* tbl[] = { &D_00760630 };\n'
              'int f() { static int D_00890000; extern u8 D_008A0000; return D_00890000 + D_008A0000 + D_0076062C[1]; }\n}\n')
check('dsym_abs: data symbols rewritten after each extern declaration (redeclaration re-armed), code / hardware addresses, '
      'the unit\'s own definition and a local static left alone',
      n23 == 5 and t23.count('#define D_0076062C (*(__typeof__(D_0076062C) *)0x0076062Cu)') == 2
      and t23.count('#undef D_0076062C') == 2 and '#define D_00872C99' in t23 and '#define D_008A0000' in t23
      and not any(f'#define {x}' in t23 for x in ('D_000E2FD0', 'D_10000000', 'D_00880000', 'D_00890000')), (n23, t23))
check('dsym_abs: a unit without extern data declarations is returned unchanged',
      da('int f(int a) { return a + 1; }\n') == ('int f(int a) { return a + 1; }\n', 0)
      and da('#define X extern u8 D_00872C98;\nX\nint g() { return D_00872C98; }\n')[1] == 0)
if CXX:
    tmp = tempfile.mkdtemp()
    try:
        srcs = ('typedef int s32; typedef unsigned char u8;\nextern "C" { void h(int);\nextern s32 D_0076062C[]; extern s32 D_00760630[]; '
                'extern const s32 D_00700000; extern u8 D_00760900[0x10]; struct G { char pad[0xC]; s32 c; }; extern G D_00760700;\n'
                'int al(int i) { D_00760630[0] = 1; D_0076062C[i] = 2; return D_00760630[0] + 91000; }\n'
                'int cs() { int a = D_00700000; h(2); return a + D_00700000 + 5; }\n'
                'void* tbl[] = { &D_00760700, D_00760900, D_0076062C + 2 };\n'
                'int mm() { return D_00760700.c + sizeof(D_00760900); }\n}\n')
        def al(txt, tag):
            open(os.path.join(tmp, tag + '.cpp'), 'w').write(txt)
            subprocess.run([CXX, '-Os', '-m4-single', '-ml', '-w', '-fno-strict-aliasing', '-fdump-tree-optimized=' + os.path.join(tmp, tag + '.opt')]
                           + gamelink.DECOMP_FLAGS + ['-S', tag + '.cpp', '-o', tag + '.s'], check=True, cwd=tmp)
            o_ = open(os.path.join(tmp, tag + '.opt')).read(); a_ = open(os.path.join(tmp, tag + '.s')).read()
            return 'return 91001' in o_, '* 2' in o_, a_
        b0, b1, _ = al(srcs, 'base'); r0, r1, ra = al(da(srcs)[0], 'abs')
        check('baseline: GCC forwards a store past an overlapping symbol and caches a const-declared symbol across a call', b0 and b1, (b0, b1))
        check('dsym_abs: the load after the overlapping store and the second const load are kept', not r0 and not r1, (r0, r1))
        check('dsym_abs: static initialisers keep the addresses (0x760700, 0x760900, 0x760634), no D_ symbol left undefined',
              all(f'.long\t{v}' in ra for v in (0x760700, 0x760900, 0x760634)) and '_D_00' not in ra, [l for l in ra.splitlines() if 'long' in l][:8])
    finally:
        shutil.rmtree(tmp)

# 24. MW semantics GCC treats as undefined (docs/COMPATIBILITY.md "MW semantics" rows; tools/gccplugin/mwret.cc,
# tools/mips2c.py poll_loads, tools/audit/mwsem.py). Probed on mwccps2 -O4,s: `!b` = sltu+xori (normalised), `b == true`
# = raw byte compare, `(int)b` = raw byte, variable shifts = sllv/srlv/srav (count & 31), an empty polling loop re-loads.
if CXX and os.path.exists(PLUGIN):
    tmp = tempfile.mkdtemp()
    try:
        open(os.path.join(tmp, 'ms.cpp'), 'w').write(
            'typedef unsigned u32; typedef int s32; typedef unsigned long long u64;\n'
            'struct S { bool b; unsigned char c; bool d; }; extern bool D_G; extern "C" void h(int);\n'
            'extern "C" { int bnot(S* s) { return !s->b; }  int beqt(S* s) { return s->b == true; }\n'
            'int beqf(S* s) { return s->b == false; }  int bint(S* s) { return s->b; }\n'
            'void bcpn(S* s) { s->d = !s->b; }  int bglob() { return !D_G; }\n'
            'int band(S* s) { return s->b && s->d; }  int bloc(int a) { bool l = a > 3; return !l; }\n'
            'u32 shr(u32 x, u32 n) { return x >> n; }  s32 sar(s32 x, int n) { x >>= n; return x; }\n'
            'u32 shl(u32 x, u32 n) { return x << n; }  u32 msk(u32 n) { return 0xFFFFFFFFu >> (32 - n); }\n'
            'u64 shl64(u64 x, u32 n) { return x << n; }  u32 shc(u32 x) { return x >> 3; }\n'
            'int un1(int c) { int x; if (c) x = 5; return x; }  int un2(int c) { int y; return y + c; }\n'
            'enum E { A, B, C }; int en(E e) { switch (e) { case A: return 1; case B: return 2; case C: return 3; } return 81000; }\n'
            'struct H { unsigned short a, b; int c; }; void sm(H* h) { h->a = 1; h->b = 2; }\n'
            'bool br(int); int bcn(int x) { return !br(x); }  int bca(int x) { return br(x) && br(x + 1); }\n'
            'int bpn(bool b) { return !b; }  void bpw(bool b) { b = !b; h(b); } }\n')
        def ms(extra):
            r = subprocess.run([CXX, '-Os', '-m4-single', '-ml', '-w', '-g0', '-fno-strict-aliasing'] + gamelink.DECOMP_FLAGS + extra
                               + ['-S', 'ms.cpp', '-o', 'ms.s'], capture_output=True, text=True, cwd=tmp)
            fn = {}; cur = None
            for l in open(os.path.join(tmp, 'ms.s')):
                m = re.match(r'_(\w+):$', l)
                if m: cur = m.group(1); fn[cur] = ''; continue
                if cur and l.startswith('\t') and not l.startswith('\t.'): fn[cur] += l
            return fn, r.stderr
        b0, _ = ms([]); p0, err = ms(['-fplugin=' + PLUGIN])
        check('baseline: GCC `!b` on a bool field = xor #1, `b == true` = the byte itself, `x >> n` without a count mask',
              'xor\t#1' in b0['bnot'] and 'cmp/eq' not in b0['beqt'] and '#31' not in b0['shr'], (b0['bnot'], b0['beqt'], b0['shr']))
        check('plugin: `!b` / `b == false` / `s->d = !s->b` / `!global` test the whole byte (tst, no xor #1)',
              all('tst' in p0[f] and 'xor\t#1' not in p0[f] for f in ('bnot', 'beqf', 'bcpn', 'bglob')), {f: p0[f] for f in ('bnot', 'beqf', 'bcpn', 'bglob')})
        check('plugin: `b == true` compares the raw byte with 1, `(int)b` is the raw byte, `b && d` is 0/1',
              'cmp/eq\t#1' in p0['beqt'] and 'tst' not in p0['bint'] and p0['band'].count('tst') == 2, (p0['beqt'], p0['bint'], p0['band']))
        check('plugin: a call declared bool, used as a truth value, tests the whole r0 (`!f()` tst, no xor #1; `f() && g()` 0/1)',
              'tst' in p0['bcn'] and 'xor\t#1' not in p0['bcn'] and 'xor\t#1' in b0['bcn'] and p0['bca'].count('tst') == 2, (b0['bcn'], p0['bcn'], p0['bca']))
        check('plugin: a bool parameter is tested on the whole register (`!b`: tst r4,r4; GCC: low byte); a written one is left alone',
              'tst\tr4,r4' in p0['bpn'] and '#255' not in p0['bpn'] and 'tst\tr4,r4' not in b0['bpn'] and 'tst\tr4,r4' not in p0['bpw'], (b0['bpn'], p0['bpn'], p0['bpw']))
        check('plugin: a bool local is not rewritten (no byte load: always 0/1)', 'mov.b' not in p0['bloc'], p0['bloc'])
        check('plugin: variable shift counts masked like sllv/srlv/srav (& 31; 64-bit & 63), constant shifts untouched',
              all('#31' in p0[f] for f in ('shr', 'sar', 'shl', 'msk')) and '#63' in p0['shl64'] and '#31' not in p0['shc'],
              {f: p0[f] for f in ('shr', 'sar', 'shl', 'msk', 'shl64', 'shc')})
        check('DECOMP_FLAGS: an enum value outside the enumerators reaches the code after the switch (no -fstrict-enums)',
              '81000' in p0['en'] or '81000' in open(os.path.join(tmp, 'ms.s')).read(), p0['en'])
        check('DECOMP_FLAGS: adjacent u16 field stores stay two 16-bit stores (-fno-store-merging; MW stores each field)',
              p0['sm'].count('mov.w') == 2 and 'mov.l\tr' not in p0['sm'].replace('mov.l\t.L', ''), p0['sm'])
        check('plugin: uninitialised locals reported (definite / maybe) for tools/audit/mwsem.py uninit',
              re.search(r"mwret-uninit: \S+: un2: 'y' definite", err) and re.search(r"mwret-uninit: \S+: un1: 'x' maybe", err), err)
    finally:
        shutil.rmtree(tmp)
else: print('skip section 24 plugin rows (sh-elf-g++ or build/mwret.so missing)')
POLL = """#include "common.h"
extern "C" asm void t_poll(void) {
    lui v0, 0x84
L00100004:
    lw v1, 0x10(v0)
    andi v1, v1, 0x4
    nop
    beqz v1, L00100004
    nop
    addiu a0, zero, 0x8
L00100018:
    lw a1, 0x0(a0)
    bnez a1, L00100018
    daddu a0, a1, zero
    lui a2, 0x84
L00100028:
    lw a3, 0x20(a2)
    addiu a2, a2, 0x4
    bnez a3, L00100028
    nop
    jr ra
    nop
}
"""
out = m2c('t_poll_00100000.cpp', POLL, set())
check('mips2c poll_loads: the load deciding a call-free store-free loop from an unchanged address is volatile',
      '*(volatile s32*)(u32)(r_v0 + 16)' in out, [l for l in out.splitlines() if 'r_v0 + 16' in l])
check('mips2c poll_loads: pointer chasing and a moving address keep plain loads',
      out.count('volatile s32*') == 1, [l for l in out.splitlines() if 'volatile s32' in l])
if os.path.exists(os.path.join(PORT, '..', '..', 'orig', 'SLUS_218.46')):
    sys.path.insert(0, os.path.join(PORT, 'tools', 'audit')); import mwsem
    ps = {s for _, s in mwsem.poll_sites()}; pb = {b for b, _ in mwsem.poll_sites()}
    check('mwsem poll: the linked SDK polling loops are found in the original (0x659B8C, 0x6A5F04, 0x5B7244, 0x5B7FBC)',
          {0x659B8C, 0x6A5F04, 0x5B7244, 0x5B7FBC} <= pb, sorted(hex(x) for x in pb))
    inv_ = mwsem.inventory(); fa_ = sorted(inv_)
    def src_(a):
        k = fa_[max(0, __import__('bisect').bisect_right(fa_, a) - 1)]
        return inv_[k][1] if a < k + inv_[k][0] else ''
    dp_ = [hex(b) for b in pb if src_(b).startswith('src/') and not src_(b).startswith('src/asm/')]
    check('mwsem poll: no decomp-sourced function has one (the plugin needs no polling rewrite)', not dp_, dp_)

# 25. mw_vtables.py entry mapping (ABI audit 2026-12-20 F1-grindpath): a single-function unit names its entry by
# `// SYMBOL:`, by the `/* X was func_ADDR */` trailer or by its file stem; a unit that also defines operator new had
# two global MW functions and no row at all -> no __vt__54boost_detail_sp_counted_impl_p_Message_MsgHitGrindPath, so
# its counted block kept the abstract base vptr 0x84A720 (dispose slot 0: exit at the first grind rail).
import mw_vtables
tg = mw_vtables.targets('/x/gameplay/Message_MsgHitGrindPath_MakeSharedPtr_00232960.cpp',
                        '/* Message_MsgHitGrindPath_MakeSharedPtr was func_00232960 (address 0x00232960) */\n')
check('mw_vtables targets: file stem / renaming trailer name the entry',
      tg.get('Message_MsgHitGrindPath_MakeSharedPtr') == 0x232960 and tg.get('func_00232960') == 0x232960, tg)
vtrows = dict(l.split(',') for l in open(os.path.join(PORT, 'src', 'game', 'mw_vtables.csv')).read().splitlines()[1:])
check('mw_vtables.csv: grind-path counted block, CObjNutsBattle, SQStream rows present',
      vtrows.get('__vt__54boost_detail_sp_counted_impl_p_Message_MsgHitGrindPath') == '0x00850B00'
      and vtrows.get('__vt__14CObjNutsBattle') == '0x00853C40' and vtrows.get('__vt__8SQStream') == '0x0084B240')
if os.path.exists(os.path.join(PORT, '..', '..', 'tools', 'local', 'wibo')) and os.path.exists(os.path.join(PORT, '..', '..', 'orig', 'SLUS_218.46')):
    _, rows_ = mw_vtables.one(os.path.join(PORT, '..', '..', 'src', 'gameplay', 'Message_MsgHitGrindPath_MakeSharedPtr_00232960.cpp'))
    check('mw_vtables: the grind-path unit resolves its counted-block vtable 0x850B00 (MW compile)',
          isinstance(rows_, list) and ('__vt__54boost_detail_sp_counted_impl_p_Message_MsgHitGrindPath', 0x850B00) in [(r[0], r[1]) for r in rows_], rows_)
else: print('info mw_vtables MW compile: tools/local/wibo or orig/SLUS_218.46 missing, skipped')

# 26. mwabi diagnostics -> gamelink (tools/gamelink.py mwabi_bad): a polymorphic constructor without its vtable store
# (no mw_vtables.csv row, or an MI embedded vtable that does not check out) fails the unit (bin2asm fallback);
# destructor findings and implicit constructors of classes built only as a base subobject (Bv under SquirrelObject in
# s81_func_001F4A20: the derived constructor stores its own vptr) do not. tools/audit/mwabi_audit.py: 0 linked.
tmp = tempfile.mkdtemp()
try:
    o = os.path.join(tmp, 'u.cpp')
    open(o + '.diag', 'w').write('mwabi: NO_VTABLE_ADDR __vt__4Dtor (destructor) at x.cpp:3\n'
                                 'mwabi: NO_VTABLE_ADDR __vt__2Bv (implicit base constructor) at x.cpp:15\n')
    ok1 = gamelink.mwabi_bad(o) is None
    open(o + '.diag', 'a').write('mwabi: NO_VTABLE_ADDR __vt__1X (constructor) at x.cpp:9\n')
    e1 = gamelink.mwabi_bad(o)
    open(o + '.diag', 'w').write('mwabi: MI_VTABLE_MISMATCH E base B word 11 of 0x008546D0 (implicit constructor) at x.cpp:4: x\n')
    e2 = gamelink.mwabi_bad(o)
    check('gamelink mwabi_bad: constructor findings fail the unit, destructor / base-only implicit ones do not',
          ok1 and e1 and '__vt__1X (constructor)' in e1 and e2 and 'MI_VTABLE_MISMATCH' in e2, (ok1, e1, e2))
finally:
    shutil.rmtree(tmp)

# 27. MI secondary vptr stores (tools/mwabi.py vt_stores; ABI audit 2026-12-20 F2): MWCC constructors / destructors
# store the vptr of every further polymorphic base subobject (its embedded vtable VT + 4k), not only the primary one.
# TResult 0x33AF70 `sw 0x854700,0x48(s1)` (else CMessageActor keeps 0x84AF40: slot 2 = `return 0`, the message
# manager drops every result-screen message); MAutoSave 0x481CB8 0x85A740 @+0x34. Each embedded vtable is checked in
# the original image ({RTTI of the class, negative offset}); a stand-in base with too few virtuals is reported.
if os.path.exists(vpy) and os.path.exists(os.path.join(PORT, '..', '..', 'orig', 'SLUS_218.46')):
    tmp = tempfile.mkdtemp()
    try:
        real = os.path.join(PORT, '..', '..', 'src'); dst = os.path.join(tmp, 'o.cpp'); csv0 = os.path.join(PORT, 'src', 'game', 'mw_vtables.csv')
        for rel, want in (('gameplay/TResult_Construct_0033AED0.cpp', '__mwvp = (void*)0x008546D0u; ((CC_CMessageActor*)this)->__mwvp = (void*)0x00854700u;'),
                          ('gameplay/MAutoSave_Construct_00481C80.cpp', '__mwvp = (void*)0x0085A6F0u; ((CC_CMessageActor*)this)->__mwvp = (void*)0x0085A740u;')):
            r = subprocess.run([vpy, os.path.join(PORT, 'tools', 'mwabi.py'), os.path.join(real, rel), dst, f'--vtables={csv0}'], capture_output=True, text=True)
            check(f'mwabi MI vptr: {rel} stores the primary and the embedded vtable', r.returncode == 0 and want in open(dst).read(), r.stderr.strip()[-300:])
        # synthetic classes on TResult's real vtable: 10 primary slots -> CMessageActor table at word 12 (checks out);
        # a primary base with 9 virtuals puts it at word 11 (a slot word): reported, no store
        src = os.path.join(tmp, 'mi2.cpp'); csv = os.path.join(tmp, 'vt.csv')
        open(csv, 'w').write('class_symbol,vtable_address\n__vt__1D,0x008546D0\n__vt__1E,0x008546D0\n__vt__1F,0x008546D0\n')
        v10 = ''.join(f'virtual void a{i}(); ' for i in range(10)); v9 = ''.join(f'virtual void a{i}(); ' for i in range(9))
        open(src, 'w').write(
            f'struct A {{ char pad[0x1C]; {v10}}};\nstruct A9 {{ char pad[0x1C]; {v9}}};\n'
            'struct B { char pad[0x28]; virtual void b0(); };\n'
            'struct D : A, B { D(); ~D(); };\nD::D() {}\nD::~D() {}\n'
            'struct E : A9, B { E(); };\nE::E() {}\n'
            'struct F : A, B { virtual void f0(); };\nvoid *mk_f() { return new F(); }\n'
            + ''.join(f'void A::a{i}() {{}} ' for i in range(10)) + ''.join(f'void A9::a{i}() {{}} ' for i in range(9))
            + 'void B::b0() {} void F::f0() {}\n')
        r = subprocess.run([vpy, os.path.join(PORT, 'tools', 'mwabi.py'), src, dst, f'--vtables={csv}'], capture_output=True, text=True)
        out = open(dst).read() if r.returncode == 0 else ''
        check('mwabi MI vptr: ctor, dtor and implicit ctor store B at 0x854700; a mis-declared primary base is reported, not stored',
              out.count('((B*)this)->__mwvp = (void*)0x00854700u;') == 3 and '0x008546FCu' not in out
              and 'MI_VTABLE_MISMATCH E base B word 11' in r.stderr, r.stderr.strip()[-400:])
        if shutil.which('g++') and out:
            main = dst + '.main.cpp'
            open(main, 'w').write(out + '\n#include <cstdio>\n#include <cstdint>\n'
                'extern "C" void dc_mw_null_slot(const void *, const void *, int, const char *) {}\n'
                'int main() { D d; F *f = (F *)mk_f(); printf("%x %x %x %x\\n", (unsigned)(uintptr_t)((A *)&d)->__mwvp, (unsigned)(uintptr_t)((B *)&d)->__mwvp,'
                ' (unsigned)(uintptr_t)((A *)f)->__mwvp, (unsigned)(uintptr_t)((B *)f)->__mwvp); return 0; }\n')
            exe = os.path.join(tmp, 'mi2')
            c = subprocess.run(['g++', '-w', '-o', exe, main], capture_output=True, text=True)
            run = subprocess.run([exe], capture_output=True, text=True).stdout.split() if c.returncode == 0 else []
            check('mwabi MI vptr: host run (D(), new F()) leaves both subobjects on the MW vtables', run == ['8546d0', '854700'] * 2,
                  run or c.stderr.strip()[-300:])
    finally:
        shutil.rmtree(tmp)
else: print('info mwabi MI vptr: libclang or orig/SLUS_218.46 missing, section 27 skipped')

# 28. long64() contexts (ABI audit 2026-12-20 F1-long-cast-refcount): MW `long` is 64-bit wherever it names storage or
# a value -- pointer / reference targets, casts, sizeof, for-statement declarations -- and stays 32-bit only as a
# by-value parameter or return declarator. `*(long*)c = 1; *(long*)(c + 8) = 1;` (boost refcounts, original `sd`)
# compiled to two 32-bit stores before: the high words stayed heap garbage and the counts never reached 0.
src26 = ('long g; long f(long a, unsigned long *b, long &c);\n'
         'void h(char *c, void *p, int x) { *(long*)c = 1; *(long*)(c + 8) = 1; g = (long)x + sizeof(long);\n'
         '  for (unsigned long i = 0; i < 3; i++) {} long v = static_cast<long>(x); void (*fp)(long) = 0;\n'
         '  if ((unsigned long)x >= 0x80) {} }\n'
         'static inline long k(long n) { return (long)n; }\n')
out26, n26 = gamelink.long64(src26)
exp26 = ('s64 g; long f(long a, u64 *b, s64 &c);\n'
         'void h(char *c, void *p, int x) { *(s64*)c = 1; *(s64*)(c + 8) = 1; g = (s64)x + sizeof(s64);\n'
         '  for (u64 i = 0; i < 3; i++) {} s64 v = static_cast<s64>(x); void (*fp)(long) = 0;\n'
         '  if ((u64)x >= 0x80) {} }\n'
         'static inline long k(long n) { return (s64)n; }\n')
check('long64: pointers, casts, sizeof, for declarations 64-bit; by-value parameters / returns 32-bit', out26 == exp26, out26)
for rel in ('gameplay/SharedPtr_ConstructFromRawPtr_B_0033ED40.cpp', 'twins/SharedPtr_ConstructFromRawPtr_0040D3B0.cpp',
            'twins/SharedPtr_ConstructFromRawPtr_C_00215E40.cpp', 'twins/t_SLUS_218_func_00481080.cpp',
            'twins/t_SLUS_218_func_004828A0.cpp', 'gameplay/s53_func_00525660.cpp'):
    t26, _ = gamelink.long64(open(os.path.join(PORT, '..', '..', 'src', rel), errors='replace').read())
    check(f'long64: {rel} keeps no 32-bit long cast / pointer', not re.search(r'\(\s*(?:unsigned\s+)?long\s*\*?\s*\)', t26)
          and '*(s64*)c = 1' in t26 if 'SharedPtr' in rel or 't_SLUS' in rel else not re.search(r'\(\s*long\s*\)', t26))

# 29. 64-bit integer argument widths (tools/abiwidth.py; ABI audit 2026-12-20 F1-u64-mask-1FF660): a native definition
# `u64* func_001FF660(u64* p, u64 m)` reads m from r5:r6; translated callers pass a1 by the argmask row (not wide ->
# one slot), decomp callers by their own declaration (`s32`). gamelink makes the row's wide column the native
# definition's (eff_row) and fails the link on a declaration whose widths differ (decl_def_mismatches).
import abiwidth
r27 = abiwidth.regs('u64*', 'u64* p, u64 m')
check('abiwidth regs: pointer -> a0 i, u64 -> a1 L; floats skipped; aggregate return takes a0',
      r27 == [('a0', 'i'), ('a1', 'L')] and abiwidth.regs('void', 'f32 x, s64 y, int z') == [('a0', 'L'), ('a1', 'i')]
      and abiwidth.regs('CVec', 'int a') == [('a0', 'i'), ('a1', 'i')] and abiwidth.regs('void', 'Foo f') is None, r27)
check('abiwidth eff_row: `2 0 0 -` + u64 a1 -> a1; agreeing rows unchanged; a wide row of a 32-bit definition narrowed',
      abiwidth.eff_row(['func_001FF660', '2', '0', '0', '-'], r27) == 'a1'
      and abiwidth.eff_row(['f', '2', '0', '0', 'a1'], r27) is None
      and abiwidth.eff_row(['f', '2', '0', '0', 'a1'], [('a0', 'i'), ('a1', 'i')]) == '-')
tmp = tempfile.mkdtemp()
try:
    for n, t in (('def.cpp', 'extern "C" u64* func_001FF660(u64* p, u64 m) { return p; }\n'),
                 ('bad.cpp', 'extern "C" void func_001FF660(void* p, s32 v);\nvoid g(void *p) { func_001FF660(p, 0); }\n'),
                 ('good.cpp', 'extern "C" u64* func_001FF660(u64* p, u64 m);\n')):
        open(os.path.join(tmp, n), 'w').write(t)
    us = [(os.path.join(tmp, n), None) for n in ('def.cpp', 'bad.cpp', 'good.cpp')]
    mm27 = abiwidth.decl_def_mismatches(us, {'func_001FF660': us[0]})
    check('abiwidth decl_def_mismatches: the s32 declaration of a u64 definition is reported, the u64 one is not',
          [(os.path.basename(u[0]), n, g, a, b) for u, n, g, a, b in mm27] == [('bad.cpp', 'func_001FF660', 'a1', 'i', 'L')], mm27)
    # the answers kept from link to link (facts.pickle): asked again only when the file or the code that answers changed
    fp27 = os.path.join(tmp, 'facts'); n27 = []; q27 = lambda f=us[0][0]: abiwidth.fact(f, 'q', lambda: (n27.append(f), open(f).read())[1])
    a27 = q27(); abiwidth.facts_save(fp27, 'v1', True); abiwidth.facts_load(fp27, 'v1')
    check('abiwidth facts: kept for the next link', q27() == a27 and len(n27) == 1, n27)
    check('abiwidth facts: the same mismatches from the kept answers', abiwidth.decl_def_mismatches(us, {'func_001FF660': us[0]}) == mm27)
    abiwidth.facts_load(fp27, 'v1'); open(us[0][0], 'a').write('// x\n')
    check('abiwidth facts: a changed file is read again', q27() != a27 and len(n27) == 2, n27)
    abiwidth.facts_load(fp27, 'v2'); q27(us[0][0]); check('abiwidth facts: another version of the code asks again', len(n27) == 3, n27)
    abiwidth.facts_load('', '')
finally:
    shutil.rmtree(tmp)
fb27 = {int(l.split()[0], 16) for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
check('force_bin.txt: func_001FF660 translated from the binary (callers declare s32, row a1 narrow)', 0x1FF660 in fb27)
ul27 = os.path.join(PORT, 'build', 'game', 'units.list')
if os.path.exists(ul27):
    r = subprocess.run([sys.executable, os.path.join(PORT, 'tools', 'abiwidth.py'), ul27], capture_output=True, text=True)
    check('abiwidth: the linked build has no declaration / definition width mismatch', r.returncode == 0, r.stdout.strip()[-400:])
else: print('info abiwidth: no linked build here, units.list check skipped')

# 30. redeclared vtable layouts vs the original (tools/mwabi.py vt_of / vt_real / layout_decl / check_word; follow-up of
# ABI audit F2): every unit redeclares its classes; a stand-in base with fewer virtuals than the original (TResult's
# CC_CMessageActor: 1 virtual, CMessageActor 0x84AF40 has dtor + 4) shifts every later word (TResult::w0 is word 15 as
# declared, the original's first own slot is word 19 = 0x331400). Class identity = mw_vtables row of its name (or of a
# `CC_` stand-in's name) whose original RTTI names that class. A call / delete through a shifted word, past the
# original's end or on an embedded header is VTABLE_LAYOUT_MISMATCH and gamelink fails the unit (bin2asm); unused
# shifted words are listed only (VTABLE_LAYOUT_DECL): no linked unit uses one (tools/audit/mwabi_audit.py).
if os.path.exists(vpy) and os.path.exists(os.path.join(PORT, '..', '..', 'orig', 'SLUS_218.46')):
    tmp = tempfile.mkdtemp()
    try:
        csv = os.path.join(tmp, 'vt.csv'); src = os.path.join(tmp, 'lay.cpp'); dst = os.path.join(tmp, 'lay.out.cpp')
        open(csv, 'w').write('class_symbol,vtable_address\n__vt__7TResult,0x008546D0\n__vt__13CMessageActor,0x0084AF40\n'
                             '__vt__1V,0x0084A2C0\n')
        def mw30(text):
            open(src, 'w').write(text)
            r = subprocess.run([vpy, os.path.join(PORT, 'tools', 'mwabi.py'), src, dst, f'--vtables={csv}'], capture_output=True, text=True)
            return r.stderr
        v10 = ''.join(f'virtual void a{i}(); ' for i in range(10))
        cls = (f'struct TObj {{ char pad[0x1C]; {v10}}};\n'
               'struct CC_CMessageActor { char pad[0x28]; virtual void w0(); };\n'
               'struct TResult : TObj, CC_CMessageActor { virtual void x0(); };\n')
        e = mw30(cls + 'void use(TResult *t) { t->x0(); }\n')
        check('mwabi layout: a call through a word a short stand-in base shifted is VTABLE_LAYOUT_MISMATCH',
              'VTABLE_LAYOUT_MISMATCH TResult word 15 (call x0)' in e and 'shifted' in e
              and 'VTABLE_LAYOUT_DECL TResult words 15-16 untrusted' in e, e.strip()[-400:])
        e = mw30(cls + 'void use(TResult *t, CC_CMessageActor *m) { t->a3(); m->w0(); }\n')
        check('mwabi layout: calls before the shift / inside the stand-in block are not', 'VTABLE_LAYOUT_MISMATCH' not in e, e.strip()[-400:])
        v7 = ''.join(f'virtual void w{i}(); ' for i in range(7))
        e = mw30(f'struct CC_CMessageActor {{ char pad[0x28]; {v7}}};\nvoid use(CC_CMessageActor *m) {{ m->w1(); m->w6(); }}\n')
        check('mwabi layout: a call past the original vtable (over-declared) is VTABLE_LAYOUT_MISMATCH, an earlier one is not',
              'VTABLE_LAYOUT_MISMATCH CC_CMessageActor word 8 (call w6)' in e and 'word 3 (call w1)' not in e, e.strip()[-400:])
        v12 = ''.join(f'virtual void v{i}(); ' for i in range(12))
        e = mw30(f'struct V {{ {v12}}};\nvoid use(V *v) {{ v->v11(); }}\n')
        check('mwabi layout: a row whose original RTTI names another class (V -> CVector 0x84A2C0) is not that class',
              'VTABLE_LAYOUT' not in e, e.strip()[-400:])
        o30 = os.path.join(tmp, 'u.cpp'); open(o30 + '.diag', 'w').write('mwabi: VTABLE_LAYOUT_MISMATCH X word 8 (call w6) at a.cpp:2: y\n')
        check('gamelink mwabi_bad: a call through a shifted vtable word fails the unit', bool(gamelink.mwabi_bad(o30)))
        rel = 'gameplay/TResult_Construct_0033AED0.cpp'
        r = subprocess.run([vpy, os.path.join(PORT, 'tools', 'mwabi.py'), os.path.join(PORT, '..', '..', 'src', rel), dst,
                            f'--vtables={os.path.join(PORT, "src", "game", "mw_vtables.csv")}'], capture_output=True, text=True)
        check(f'mwabi layout: {rel} lists TResult words 15+ (short CC_CMessageActor), uses none, keeps its MI vptr store',
              r.returncode == 0 and 'VTABLE_LAYOUT_DECL TResult words 15-16 untrusted' in r.stderr and 'VTABLE_LAYOUT_MISMATCH' not in r.stderr
              and '0x00854700' in open(dst).read(), r.stderr.strip()[-300:])
    finally:
        shutil.rmtree(tmp)
else: print('info mwabi layout: libclang or orig/SLUS_218.46 missing, section 30 skipped')

# 31. compile reports (<obj>.uninit / .layout) travel with the object through the host object store: a store hit restores
# them; an entry without stored reports marks the object .noside (mwsem uninit counts it as not covered)
_oc = tempfile.mkdtemp(); _sv = (gamelink.OCACHE, gamelink.OCACHE_MB); gamelink.OCACHE, gamelink.OCACHE_MB = _oc + '/s', 64
_o = _oc + '/a.o'; open(_o, 'wb').write(b'O'); open(_o + '.uninit', 'w').write("mwret-uninit: f.c:3: f: 'x' definite\n")
gamelink.ocache_put('cd' * 8, _o); os.remove(_o + '.uninit'); open(_o + '.layout', 'w').write('stale\n')
_h1 = gamelink.ocache_get('cd' * 8, _o)
_r1 = (open(_o + '.uninit').read() if os.path.exists(_o + '.uninit') else '', os.path.exists(_o + '.layout'), os.path.exists(_o + '.noside'))
os.remove(os.path.join(_oc, 's', 'cd', 'cd' * 8 + '.o.side')); _h2 = gamelink.ocache_get('cd' * 8, _o)
_r2 = (os.path.exists(_o + '.uninit'), os.path.exists(_o + '.noside'))
gamelink.OCACHE, gamelink.OCACHE_MB = _sv; shutil.rmtree(_oc)
check('object store: a hit restores the unit\'s compile reports (uninit kept, stale layout removed); no stored reports -> .noside',
      _h1 and _h2 and _r1 == ("mwret-uninit: f.c:3: f: 'x' definite\n", False, False) and _r2 == (False, True), (_r1, _r2))

# 32. B56-L inline cores (tools/mips2c.py inline_core / inline_row_ok, tools/gamelink.py inline filter; ws-cg 2026-12-21):
# gp only as a load / store base, FPU arithmetic, at most INL_MAX instructions; a core that reads a register outside the
# callee's mask row (an ARGMASK_FIXED prototype of a native callee) is not inlined; a call is replaced by its core.
def seq30(*ins):
    return [(mn, list(ops), None) for mn, ops in ins] + [('jr', ['ra'], None), ('nop', [], None)]
q30 = mips2c.inline_core('func_00300000', seq30(('lw', ['v0', '-0x5290(gp)']), ('lwc1', ['f0', '0x4(a0)']), ('mul.s', ['f0', 'f0', 'f12']),
                                               ('abs.s', ['f0', 'f0']), ('cvt.w.s', ['f1', 'f0'])))
check('inline_core: gp-based load, FPU arithmetic (mul.s / abs.s / cvt.w.s) accepted', q30 is not None and len(q30[1]) == 5, q30)
check('inline_core: gp written / gp as an ALU operand rejected',
      mips2c.inline_core('func_00300000', seq30(('lw', ['gp', '0x0(a0)']))) is None
      and mips2c.inline_core('func_00300000', seq30(('addu', ['v0', 'gp', 'a0']))) is None)
check('inline_core: sp / ra / at operands and c.cond rejected',
      all(mips2c.inline_core('func_00300000', seq30(x)) is None for x in
          (('lw', ['v0', '0x0(sp)']), ('addu', ['v0', 'at', 'a0']), ('c.eq.s', ['f12', 'f13']), ('move', ['v0', 'ra']))))
n30 = mips2c.INL_MAX
check(f'inline_core: {n30} core instructions accepted, {n30 + 1} rejected',
      mips2c.inline_core('func_00300000', seq30(*[('addiu', ['v0', 'v0', '1'])] * n30)) is not None
      and mips2c.inline_core('func_00300000', seq30(*[('addiu', ['v0', 'v0', '1'])] * (n30 + 1))) is None)
sv30 = (dict(mips2c.MASKS), dict(mips2c.INLINE))
try:
    mips2c._INL_OK.clear()
    mips2c.MASKS.clear(); mips2c.MASKS.update({'func_00300100': (2, 0, 0), 'func_00300200': (1, 0, 0), 'func_00300300': (0, 1, 0), 'func_00300500': (1, 0, 0)})
    core30 = [('lw', ['v0', '0x0(a0)']), ('addu', ['v0', 'v0', 'a1'])]
    check('inline_row_ok: reads a0 a1 inside row (2, 0); outside row (1, 0); f12 inside (0, 1); a register written first is no read',
          mips2c.inline_row_ok('func_00300100', core30) and not mips2c.inline_row_ok('func_00300200', core30)
          and mips2c.inline_row_ok('func_00300300', [('mov.s', ['f0', 'f12'])])
          and mips2c.inline_row_ok('func_00300500', [('addiu', ['a1', 'a0', '4']), ('lw', ['v0', '0x0(a1)'])]))
    mips2c.INLINE.clear(); mips2c.INLINE.update({'func_00300100': (None, core30), 'func_00300200': (None, core30)})
    body30 = [('ins', 'jal', ['func_00300100']), ('ins', 'addiu', ['a1', 'zero', '7']), ('ins', 'jal', ['func_00300200']), ('ins', 'nop', [])]
    mips2c.INL_KEEP.clear()
    out30 = mips2c.inline_calls('func_00300400', body30)
    check('inline_calls: delay slot first, then the core; the call outside the row stays a call',
          out30[:3] == [('ins', 'addiu', ['a1', 'zero', '7']), ('ins', 'lw', ['v0', '0x0(a0)']), ('ins', 'addu', ['v0', 'v0', 'a1'])]
          and out30[3] == ('ins', 'jal', ['func_00300200']), out30)
    check('inline_calls: the inlined callee is kept (INL_KEEP), the one still called is not', mips2c.INL_KEEP == {'func_00300100'},
          mips2c.INL_KEEP)
    # the unit keeps an undefined reference to an inlined callee (tex-b57: a thunk called by name from native code
    # dropped out of the gamelink closure once every translated caller had inlined it)
    d30 = tempfile.mkdtemp(); s30 = os.path.join(d30, 'func_00300400.cpp')
    open(s30, 'w').write('extern "C" asm void func_00300400(void) {\n    addiu sp, sp, -0x10\n    sd ra, 0x0(sp)\n'
                         '    jal func_00300100\n    addiu a1, zero, 0x7\n    ld ra, 0x0(sp)\n    jr ra\n    addiu sp, sp, 0x10\n}\n')
    mips2c.translate_file(s30, s30 + '.out'); o30 = open(s30 + '.out').read()
    check('translate_file: an inlined callee is referenced by `.globl` only (no call, no address)',
          '__asm__(".globl " M2C_KEEP(__USER_LABEL_PREFIX__) "func_00300100");' in o30 and '&func_00300100' not in o30, o30[-600:])
finally:
    mips2c.MASKS.clear(); mips2c.MASKS.update(sv30[0]); mips2c.INLINE.clear(); mips2c.INLINE.update(sv30[1]); mips2c._INL_OK.clear()
gl30 = open(os.path.join(PORT, 'tools', 'gamelink.py')).read()
check('gamelink inline filter: matched decomp units of the decomp tree (no family instance) are candidates',
      "ss[0][0].startswith(SRC + os.sep) and ss[0][1] is None and '/families/' not in ss[0][0]" in gl30)

# 33. native_closure (tools/native_closure.py, run before the final link): a game function native code calls by name
# (func_X, __real_func_X) must be defined by the game link (gamelink closure.txt `D`), not a trap stub (`T`); one a
# native object defines, or a --wrap name with a native __wrap_ definition, is fine. Host objects (nm, no prefix).
sys.path.insert(0, os.path.join(PORT, 'tools')); import native_closure
d31 = tempfile.mkdtemp()
open(os.path.join(d31, 'a.c'), 'w').write(
    'void func_00100010(void); void func_00100020(void); void func_00100030(void); void __real_func_00100040(void);\n'
    'void func_00100050(void); void func_00100060(void);\n'
    'void nat_a(void) { func_00100010(); func_00100020(); func_00100030(); __real_func_00100040(); func_00100050(); func_00100060(); }\n')
open(os.path.join(d31, 'b.c'), 'w').write('void func_00100060(void) {}\nvoid __wrap_func_00100050(void) {}\n')
for f31 in ('a', 'b'): subprocess.run(['cc', '-c', '-o', os.path.join(d31, f31 + '.o'), os.path.join(d31, f31 + '.c')], check=True)
open(os.path.join(d31, 'closure.txt'), 'w').write('D func_00100010\nT func_00100020\nD func_00100070\n')
n31, bad31 = native_closure.check(os.path.join(d31, 'closure.txt'), [os.path.join(d31, 'a.o'), os.path.join(d31, 'b.o')], 'nm', '', {'func_00100050'})
check('native_closure: a trap-stub name, a name outside the closure and a __real_ name outside it fail; native / wrapped ones pass',
      bad31 == ['func_00100020 (trap stub)', 'func_00100030 (not in the game link)', 'func_00100040 (not in the game link)'], (n31, bad31))
n31b, bad31b = native_closure.check(os.path.join(d31, 'closure.txt'), [os.path.join(d31, 'a.o'), os.path.join(d31, 'b.o')], 'nm', '', set())
check('native_closure: without --wrap the wrapped name must be in the closure itself', 'func_00100050 (not in the game link)' in bad31b, bad31b)
shutil.rmtree(d31, ignore_errors=True)
mk31 = open(os.path.join(PORT, 'Makefile')).read()
check('native_closure runs before the final link (Makefile)', 'python3 tools/native_closure.py build/game/closure.txt --wrap "$(GAME_WRAPS)' in mk31
      and mk31.index('tools/native_closure.py') < mk31.index('\t$(GAME_LINK)\n'))

# 34. weak_undef (tools/weak_undef.py, run after the final link): every weak-undefined symbol in the game ELF is
# address 0 at run time; only reviewed (guarded) names may stay. 3ea9e544: dc_sd_iv_hook (DC_SD_TEST-only) read unguarded.
import weak_undef
d34 = tempfile.mkdtemp()
open(os.path.join(d34, 'w.c'), 'w').write(
    'extern void (*test_only_hook)(void) __attribute__((weak));\nextern void gprof_init(void) __attribute__((weak));\n'
    'int main(void) { if (gprof_init) gprof_init(); return test_only_hook != 0; }\n')
subprocess.run(['cc', '-o', os.path.join(d34, 'w'), os.path.join(d34, 'w.c')], check=True)
w34 = weak_undef.weak_undef(os.path.join(d34, 'w'), 'nm', '')
check('weak_undef: lists weak-undefined data and function refs of a linked binary', {'test_only_hook', 'gprof_init'} <= w34, w34)
check('weak_undef: an unreviewed name is not allowed, a reviewed one is', 'test_only_hook' not in weak_undef.ALLOWED
      and 'gprof_init' in weak_undef.ALLOWED and 'dc_sd_iv_hook' not in weak_undef.ALLOWED, sorted(weak_undef.ALLOWED))
shutil.rmtree(d34, ignore_errors=True)
mk34 = open(os.path.join(PORT, 'Makefile')).read()
check('weak_undef runs on the linked game ELF (Makefile)', 'python3 tools/weak_undef.py $@' in mk34
      and mk34.index('\t$(GAME_LINK)\n') < mk34.index('tools/weak_undef.py $@'))

# 35. word_copies (mips2c.py): a float that is only stored again travels as a word; any other reader keeps the FPR form
def wc35(*l):
    o = list(l); return mips2c.word_copies(o, 'r_v0'), o
LD35, ST35 = 'f0 = *(f32*)(u32)(r_a0 + 4);', '*(f32*)(u32)(r_a1 + 8) = f0;'
check('word_copies: load + store -> one word, the FPR keeps its bits', wc35(LD35, ST35, 'return RET;') == (['wc0'],
      ['f0 = dc_ee_f(wc0 = *(u32*)(u32)(r_a0 + 4));', '*(u32*)(u32)(r_a1 + 8) = wc0;', 'return RET;']))
check('word_copies: read by arithmetic', not wc35(LD35, 'f1 = f0 * f2;', ST35, 'return RET;')[0])
check('word_copies: read after a later label', not wc35(LD35, ST35, 'goto L1;', 'L1:;', 'f1 = f0 * f2;')[0])
check('word_copies: a label between load and store', not wc35(LD35, 'L1:;', ST35, 'return RET;')[0])
check('word_copies: float result', not mips2c.word_copies([LD35, ST35, 'return RET;'], 'f0'))
check('word_copies: call argument', not wc35(LD35.replace('f0', 'f12'), ST35.replace('f0', 'f12'), 'r_v0 = func_X(ARGS);')[0])

# 36. two_step (tools/gccplugin/blkpack.cc): every constant it splits comes out as it was, and it takes the ones a word would be loaded for
d36 = tempfile.mkdtemp(); f36 = re.search(r'^static bool two_step.*?^}\n', open(os.path.join(PORT, 'tools', 'gccplugin', 'blkpack.cc')).read(), re.M | re.S).group(0)
open(os.path.join(d36, 't.cpp'), 'w').write('#include <cstdio>\n#include <cstdint>\n#define HOST_WIDE_INT long long\n#define HOST_WIDE_INT_1 1LL\n' + f36 + """
int main() {
    int n = 0, bad = 0;
    for (long long v = -0x900000; v <= 0x900000; v++) {
        long long k; int op;
        if (!two_step(v, k, op)) continue;
        const uint32_t m = (uint32_t)k, r = op > 0 ? m << op : op == -1 ? m & 255 : m & 65535;
        n++; bad += k < -128 || k > 127 || r != (uint32_t)v;
    }
    printf("%d %d", n, bad);
}
""")
r36 = subprocess.run(f'g++ -O2 -o {d36}/t {d36}/t.cpp && {d36}/t', shell=True, capture_output=True, text=True)
check('blkpack two_step: 955 constants, none wrong', r36.stdout == '955 0', r36.stdout + r36.stderr[-300:])
shutil.rmtree(d36, ignore_errors=True)

print(f'{len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
