/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_00167510(void);
extern "C" void func_00167660(void);
extern "C" void func_001D7330(void);
extern "C" void func_001DB1C0(void);
extern "C" void func_001E98B0(void);
extern "C" void func_004A0020(void);
extern "C" void func_004A0410(void);
extern "C" void func_004A0450(void);
extern "C" void func_004A0490(void);
#pragma schedule off
extern "C" asm void func_0049D9D0(void) {
    addiu sp, sp, -0x110
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s0, a0, zero
    jal func_001D7330
    swc1 $f20, 0x0(sp)
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0x10C
    addiu a2, sp, 0x108
    jal func_00167510
    addiu a3, zero, 0x13E
    beql v0, zero, L0049DA7C
    lw a1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0x10C(sp)
    bltzl v0, L0049DA20
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049DA38
    cvt.s.w $f2, $f0
L0049DA20:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049DA38:
    lwc1 $f1, 0x108(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049DA68
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a1, $f0
    b L0049DA7C
    nop
L0049DA68:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
L0049DA7C:
    jal func_001DB1C0
    daddu a0, s0, zero
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0x104
    addiu a2, sp, 0x100
    jal func_00167510
    addiu a3, zero, 0x140
    beql v0, zero, L0049DB18
    lw a1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0x104(sp)
    bltzl v0, L0049DABC
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049DAD4
    cvt.s.w $f2, $f0
L0049DABC:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049DAD4:
    lwc1 $f1, 0x100(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049DB04
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a1, $f0
    b L0049DB18
    nop
L0049DB04:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
L0049DB18:
    jal func_004A0020
    daddu a0, s0, zero
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0x94
    addiu a2, sp, 0x90
    jal func_00167510
    addiu a3, zero, 0x13F
    beql v0, zero, L0049DB4C
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x94(sp)
    lwc1 $f1, 0x90(sp)
    mul.s $f0, $f1, $f0
L0049DB4C:
    swc1 $f0, 0x13D8(s0)
    addiu a1, sp, 0xFC
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xF8
    jal func_00167510
    addiu a3, zero, 0x144
    beql v0, zero, L0049DB7C
    lwc1 $f12, -0x46D8(gp)
    jal func_00167660
    lw a0, 0xFC(sp)
    lwc1 $f1, 0xF8(sp)
    mul.s $f12, $f1, $f0
L0049DB7C:
    jal func_004A0410
    daddu a0, s0, zero
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0xF4
    addiu a2, sp, 0xF0
    jal func_00167510
    addiu a3, zero, 0x145
    beql v0, zero, L0049DBB0
    lwc1 $f12, -0x46D8(gp)
    jal func_00167660
    lw a0, 0xF4(sp)
    lwc1 $f1, 0xF0(sp)
    mul.s $f12, $f1, $f0
L0049DBB0:
    jal func_004A0450
    daddu a0, s0, zero
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0xEC
    addiu a2, sp, 0xE8
    jal func_00167510
    addiu a3, zero, 0x146
    beql v0, zero, L0049DBE4
    lwc1 $f12, -0x46D8(gp)
    jal func_00167660
    lw a0, 0xEC(sp)
    lwc1 $f1, 0xE8(sp)
    mul.s $f12, $f1, $f0
L0049DBE4:
    jal func_004A0490
    daddu a0, s0, zero
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0x8C
    addiu a2, sp, 0x88
    jal func_00167510
    addiu a3, zero, 0x148
    beql v0, zero, L0049DC18
    lwc1 $f20, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x8C(sp)
    lwc1 $f1, 0x88(sp)
    mul.s $f20, $f1, $f0
L0049DC18:
    lw a0, 0x14D8(s0)
    addiu a1, sp, 0x84
    addiu a2, sp, 0x80
    jal func_00167510
    addiu a3, zero, 0x147
    beql v0, zero, L0049DC44
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x84(sp)
    lwc1 $f1, 0x80(sp)
    mul.s $f0, $f1, $f0
L0049DC44:
    swc1 $f0, 0x13E8(s0)
    addiu a1, sp, 0x7C
    swc1 $f20, 0x13EC(s0)
    addiu a2, sp, 0x78
    lw a0, 0x14D8(s0)
    jal func_00167510
    addiu a3, zero, 0x149
    beql v0, zero, L0049DC78
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x7C(sp)
    lwc1 $f1, 0x78(sp)
    mul.s $f0, $f1, $f0
L0049DC78:
    swc1 $f0, 0x13F0(s0)
    addiu a1, sp, 0x74
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x70
    jal func_00167510
    addiu a3, zero, 0x14C
    beql v0, zero, L0049DCA8
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x74(sp)
    lwc1 $f1, 0x70(sp)
    mul.s $f0, $f1, $f0
L0049DCA8:
    swc1 $f0, 0x1340(s0)
    addiu a1, sp, 0x6C
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x68
    jal func_00167510
    addiu a3, zero, 0x14D
    beql v0, zero, L0049DCD8
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x6C(sp)
    lwc1 $f1, 0x68(sp)
    mul.s $f0, $f1, $f0
L0049DCD8:
    swc1 $f0, 0x1344(s0)
    addiu a1, sp, 0x64
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x60
    jal func_00167510
    addiu a3, zero, 0x14E
    beql v0, zero, L0049DD08
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x64(sp)
    lwc1 $f1, 0x60(sp)
    mul.s $f0, $f1, $f0
L0049DD08:
    swc1 $f0, 0x1348(s0)
    addiu a1, sp, 0x5C
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x58
    jal func_00167510
    addiu a3, zero, 0x14F
    beql v0, zero, L0049DD38
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x5C(sp)
    lwc1 $f1, 0x58(sp)
    mul.s $f0, $f1, $f0
L0049DD38:
    swc1 $f0, 0x134C(s0)
    addiu a1, sp, 0x54
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x50
    jal func_00167510
    addiu a3, zero, 0x150
    beql v0, zero, L0049DDD0
    lw v1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0x54(sp)
    bltzl v0, L0049DD74
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049DD8C
    cvt.s.w $f2, $f0
L0049DD74:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049DD8C:
    lwc1 $f1, 0x50(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049DDBC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0049DDD0
    nop
L0049DDBC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L0049DDD0:
    sw v1, 0x1350(s0)
    addiu a1, sp, 0x4C
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x48
    jal func_00167510
    addiu a3, zero, 0x151
    beql v0, zero, L0049DE00
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x4C(sp)
    lwc1 $f1, 0x48(sp)
    mul.s $f0, $f1, $f0
L0049DE00:
    swc1 $f0, 0x1354(s0)
    addiu a1, sp, 0x44
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x40
    jal func_00167510
    addiu a3, zero, 0x152
    beql v0, zero, L0049DE30
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x44(sp)
    lwc1 $f1, 0x40(sp)
    mul.s $f0, $f1, $f0
L0049DE30:
    swc1 $f0, 0x1358(s0)
    addiu a1, sp, 0x3C
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x38
    jal func_00167510
    addiu a3, zero, 0x153
    beql v0, zero, L0049DE60
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x3C(sp)
    lwc1 $f1, 0x38(sp)
    mul.s $f0, $f1, $f0
L0049DE60:
    swc1 $f0, 0x135C(s0)
    addiu a1, sp, 0x34
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x30
    jal func_00167510
    addiu a3, zero, 0x154
    beql v0, zero, L0049DE90
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0x34(sp)
    lwc1 $f1, 0x30(sp)
    mul.s $f0, $f1, $f0
L0049DE90:
    swc1 $f0, 0x1360(s0)
    addiu a1, sp, 0xE4
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xE0
    jal func_00167510
    addiu a3, zero, 0x15E
    beql v0, zero, L0049DEC0
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0xE4(sp)
    lwc1 $f1, 0xE0(sp)
    mul.s $f0, $f1, $f0
L0049DEC0:
    swc1 $f0, 0x14E0(s0)
    addiu a1, sp, 0xDC
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xD8
    jal func_00167510
    addiu a3, zero, 0x15F
    beql v0, zero, L0049DEF0
    lwc1 $f0, -0x46D8(gp)
    jal func_00167660
    lw a0, 0xDC(sp)
    lwc1 $f1, 0xD8(sp)
    mul.s $f0, $f1, $f0
L0049DEF0:
    swc1 $f0, 0x14E4(s0)
    addiu a1, sp, 0xD4
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xD0
    jal func_00167510
    addiu a3, zero, 0x160
    beql v0, zero, L0049DF88
    lw v1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0xD4(sp)
    bltzl v0, L0049DF2C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049DF44
    cvt.s.w $f2, $f0
L0049DF2C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049DF44:
    lwc1 $f1, 0xD0(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049DF74
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0049DF88
    nop
L0049DF74:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L0049DF88:
    sw v1, 0x14E8(s0)
    addiu a1, sp, 0xCC
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xC8
    jal func_00167510
    addiu a3, zero, 0x161
    beql v0, zero, L0049E020
    lw v1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0xCC(sp)
    bltzl v0, L0049DFC4
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049DFDC
    cvt.s.w $f2, $f0
L0049DFC4:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049DFDC:
    lwc1 $f1, 0xC8(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049E00C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0049E020
    nop
L0049E00C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L0049E020:
    sw v1, 0x14EC(s0)
    addiu a1, sp, 0xC4
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xC0
    jal func_00167510
    addiu a3, zero, 0x162
    beql v0, zero, L0049E0B8
    lw v1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0xC4(sp)
    bltzl v0, L0049E05C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049E074
    cvt.s.w $f2, $f0
L0049E05C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049E074:
    lwc1 $f1, 0xC0(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049E0A4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0049E0B8
    nop
L0049E0A4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L0049E0B8:
    sw v1, 0x14F0(s0)
    addiu a1, sp, 0xBC
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xB8
    jal func_00167510
    addiu a3, zero, 0x163
    beql v0, zero, L0049E150
    lw v1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0xBC(sp)
    bltzl v0, L0049E0F4
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049E10C
    cvt.s.w $f2, $f0
L0049E0F4:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049E10C:
    lwc1 $f1, 0xB8(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049E13C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0049E150
    nop
L0049E13C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L0049E150:
    sw v1, 0x14F4(s0)
    addiu a1, sp, 0xB4
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xB0
    jal func_00167510
    addiu a3, zero, 0x164
    beql v0, zero, L0049E1E8
    lw v1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0xB4(sp)
    bltzl v0, L0049E18C
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049E1A4
    cvt.s.w $f2, $f0
L0049E18C:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049E1A4:
    lwc1 $f1, 0xB0(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049E1D4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0049E1E8
    nop
L0049E1D4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L0049E1E8:
    sw v1, 0x14F8(s0)
    addiu a1, sp, 0xAC
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xA8
    jal func_00167510
    addiu a3, zero, 0x165
    beql v0, zero, L0049E280
    lw v1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0xAC(sp)
    bltzl v0, L0049E224
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049E23C
    cvt.s.w $f2, $f0
L0049E224:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049E23C:
    lwc1 $f1, 0xA8(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049E26C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0049E280
    nop
L0049E26C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L0049E280:
    sw v1, 0x14FC(s0)
    addiu a1, sp, 0xA4
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0xA0
    jal func_00167510
    addiu a3, zero, 0x166
    beql v0, zero, L0049E318
    lw v1, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0xA4(sp)
    bltzl v0, L0049E2BC
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0049E2D4
    cvt.s.w $f2, $f0
L0049E2BC:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049E2D4:
    lwc1 $f1, 0xA0(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049E304
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0049E318
    nop
L0049E304:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
L0049E318:
    sw v1, 0x1500(s0)
    addiu a1, sp, 0x9C
    lw a0, 0x14D8(s0)
    addiu a2, sp, 0x98
    jal func_00167510
    addiu a3, zero, 0x167
    beql v0, zero, L0049E3B0
    lw a0, -0x46DC(gp)
    jal func_001E98B0
    lw a0, 0x9C(sp)
    bltzl v0, L0049E354
    srl a0, v0, 1
    mtc1 v0, $f0
    b L0049E36C
    cvt.s.w $f2, $f0
L0049E354:
    andi v1, v0, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L0049E36C:
    lwc1 $f1, 0x98(sp)
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L0049E39C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L0049E3B0
    nop
L0049E39C:
    lui v1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v1
L0049E3B0:
    sw a0, 0x1504(s0)
    ld ra, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x110
}
#pragma schedule on

