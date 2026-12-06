/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001F1180(void);
extern "C" void func_001F11E0(void);
extern "C" void func_001F12D0(void);
extern "C" void func_001F17F0(void);
extern "C" void func_001F94C0(void);
extern "C" void hkpCdPointCollector_Construct3(void);
extern "C" void func_001FDD40(void);
extern "C" void func_002100B0(void);
extern "C" void func_002103B0(void);
extern "C" void func_002111D0(void);
extern "C" void func_00211290(void);
extern "C" void func_002112D0(void);
extern "C" void func_00211390(void);
extern "C" void func_002113D0(void);
extern "C" void func_002113F0(void);
extern "C" void func_00211480(void);
extern "C" void func_002114A0(void);
extern "C" void func_002114E0(void);
extern "C" void func_00211530(void);
extern "C" void hkpAllCdPointCollector_Construct2(void);
extern "C" void func_00212320(void);
extern "C" void func_002123E0(void);
extern "C" void func_00212420(void);
extern "C" void func_00213050(void);
extern "C" void func_002131D0(void);
extern "C" void func_005483E0(void);
extern "C" void func_005B1620(void);
#pragma schedule off
extern "C" asm void func_00211A00(void) {
    addiu sp, sp, -0x500
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a2, zero
    sq s1, 0x20(sp)
    daddu s2, a3, zero
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f20, 0x0(sp)
    daddu s0, a1, zero
    mov.s $f20, $f12
    jal hkpAllCdPointCollector_Construct2
    addiu a0, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, 0x1B0
    daddu a1, zero, zero
    sw v0, 0x1A0(sp)
    jal func_00211530
    sw s1, 0x340(sp)
    lw v0, 0xBC(s1)
    daddu a1, s3, zero
    addiu a0, sp, 0x190
    jal func_001F1180
    sw v0, 0x4E0(sp)
    bnel s2, zero, L00211AC0
    lw a2, 0xD4(s1)
    daddu a0, s1, zero
    jal func_00212420
    addiu a1, sp, 0x1A0
    b L00211AAC
    daddu s2, zero, zero
L00211A84:
    lw v0, 0x350(sp)
    addu v1, v1, s2
    sll v1, v1, 4
    addu v0, v0, v1
    jal func_001F12D0
    lw a0, 0x28(v0)
    lw a0, 0x340(sp)
    jal func_002131D0
    daddu a1, v0, zero
    addiu s2, s2, 0x1
L00211AAC:
    lw v0, 0x354(sp)
    slt v0, s2, v0
    bnel v0, zero, L00211A84
    sll v1, s2, 1
    lw a2, 0xD4(s1)
L00211AC0:
    lui v0, 0x8000
    lw a1, 0x40(s1)
    addiu v1, zero, -0x10
    lw a0, -0x5018(gp)
    addu a1, a1, a2
    sw v0, 0x188(sp)
    addiu s2, a1, 0xA
    sw zero, 0x180(sp)
    sll v0, s2, 6
    sw zero, 0x184(sp)
    addiu a1, v0, 0x10
    and a1, a1, v1
    lw v0, 0xC(a0)
    lw v1, 0x18(a0)
    addu a2, v0, a1
    sltu at, v1, a2
    bnel at, zero, L00211B10
    lw t9, 0x0(a0)
    b L00211B1C
    sw a2, 0xC(a0)
L00211B10:
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
L00211B1C:
    sw v0, 0x180(sp)
    daddu s3, zero, zero
    lui v0, 0x8000
    or v0, s2, v0
    sw v0, 0x188(sp)
    lw v0, 0x180(sp)
    sw v0, 0x18C(sp)
    lw s2, 0xD4(s1)
    b L00211B88
    sw s2, 0x184(sp)
L00211B44:
    sll v1, s3, 1
    lw v0, 0xD0(s1)
    sll a2, s3, 6
    addu v1, v1, s3
    daddu a0, s1, zero
    addu a1, a1, a2
    sll v1, v1, 4
    mtc1 zero, $f12
    jal func_002100B0
    addu a2, v0, v1
    lwc1 $f12, 0x60(s1)
    daddu a0, s1, zero
    addiu a1, sp, 0x180
    daddu a2, s3, zero
    jal func_002103B0
    addiu a3, s1, 0x70
    addiu s3, s3, 0x1
L00211B88:
    slt v0, s3, s2
    bnel v0, zero, L00211B44
    lw a1, 0x180(sp)
    lw v0, 0x188(sp)
    lw a1, 0x184(sp)
    lw v1, 0x40(s1)
    dsll32 a0, v0, 2
    dsrl32 a0, a0, 2
    subu v0, a0, a1
    sltu at, v0, v1
    beql at, zero, L00211BE8
    lw a1, 0x40(s1)
    addu v0, v1, a1
    slt at, a0, v0
    beqz at, L00211BE4
    nop
    sll a1, a0, 1
    slt at, v0, a1
    beql at, zero, L00211BD8
    daddu a1, v0, zero
L00211BD8:
    addiu a0, sp, 0x180
    jal func_005483E0
    addiu a2, zero, 0x40
L00211BE4:
    lw a1, 0x40(s1)
L00211BE8:
    lui v1, 0x8000
    lw a2, 0x184(sp)
    addiu v0, zero, -0x10
    lw a0, -0x5018(gp)
    sw v1, 0x178(sp)
    addu s2, a1, a2
    sw zero, 0x170(sp)
    sll v1, s2, 4
    sw zero, 0x174(sp)
    addiu v1, v1, 0x10
    and a1, v1, v0
    lw v0, 0xC(a0)
    lw v1, 0x18(a0)
    addu a2, v0, a1
    sltu at, v1, a2
    bnel at, zero, L00211C34
    lw t9, 0x0(a0)
    b L00211C40
    sw a2, 0xC(a0)
L00211C34:
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
L00211C40:
    sw v0, 0x170(sp)
    lui a2, 0x8000
    or v0, s2, a2
    lw a1, 0x184(sp)
    sw v0, 0x178(sp)
    lw v1, 0x170(sp)
    addiu v0, zero, -0x10
    lw a0, -0x5018(gp)
    sw v1, 0x17C(sp)
    lw v1, 0x40(s1)
    addu s2, v1, a1
    sw a2, 0x168(sp)
    sll v1, s2, 4
    sw zero, 0x160(sp)
    addiu v1, v1, 0x10
    sw zero, 0x164(sp)
    and a1, v1, v0
    lw v0, 0xC(a0)
    lw v1, 0x18(a0)
    addu a2, v0, a1
    sltu at, v1, a2
    bnel at, zero, L00211CA4
    lw t9, 0x0(a0)
    b L00211CB0
    sw a2, 0xC(a0)
L00211CA4:
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
L00211CB0:
    sw v0, 0x160(sp)
    lwc1 $f0, -0x7F04(gp)
    lui v0, 0x8000
    lw v1, 0x180(sp)
    or v0, s2, v0
    sw zero, 0x140(sp)
    sw v0, 0x168(sp)
    swc1 $f0, 0x154(sp)
    lui v0, 0x3F80
    lw a3, 0x160(sp)
    lwc1 $f0, 0x198(sp)
    sw v0, 0x144(sp)
    lui v0, 0x3400
    sw zero, 0x148(sp)
    sw v0, 0x130(sp)
    lwc1 $f2, 0x190(sp)
    swc1 $f0, 0x128(sp)
    sw v0, 0x134(sp)
    lwc1 $f1, 0x194(sp)
    sw v0, 0x138(sp)
    sw v0, 0x13C(sp)
    lwc1 $f0, 0x19C(sp)
    lw v0, 0x184(sp)
    swc1 $f20, 0x150(sp)
    sw zero, 0x14C(sp)
    swc1 $f2, 0x120(sp)
    sw zero, 0x11C(sp)
    swc1 $f1, 0x124(sp)
    sw v0, 0x15C(sp)
    swc1 $f0, 0x12C(sp)
    sw zero, 0x118(sp)
    daddu a0, s1, zero
    sw zero, 0x114(sp)
    addiu a1, s1, 0xD0
    sw zero, 0x110(sp)
    addiu a2, sp, 0x110
    sw a3, 0x16C(sp)
    sw v1, 0x158(sp)
    lwc1 $f0, 0x70(s1)
    lw v0, 0x170(sp)
    swc1 $f0, 0x140(sp)
    lwc1 $f0, 0x74(s1)
    swc1 $f0, 0x144(sp)
    lwc1 $f0, 0x78(s1)
    swc1 $f0, 0x148(sp)
    lwc1 $f0, 0x7C(s1)
    swc1 $f0, 0x14C(sp)
    lwc1 $f0, 0x80(s1)
    sw v0, 0x104(sp)
    swc1 $f0, 0x130(sp)
    swc1 $f0, 0x134(sp)
    swc1 $f0, 0x138(sp)
    jal func_00213050
    swc1 $f0, 0x13C(sp)
    lw v0, 0x168(sp)
    lw s2, 0x15C(sp)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    slt at, v0, s2
    beql at, zero, L00211DC4
    lw v0, 0x178(sp)
    sll a1, v0, 1
    slt at, s2, a1
    beql at, zero, L00211DB4
    daddu a1, s2, zero
L00211DB4:
    addiu a0, sp, 0x160
    jal func_005483E0
    addiu a2, zero, 0x10
    lw v0, 0x178(sp)
L00211DC4:
    sw s2, 0x164(sp)
    lw s2, 0x15C(sp)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    slt at, v0, s2
    beql at, zero, L00211E00
    lw v0, 0x188(sp)
    sll a1, v0, 1
    slt at, s2, a1
    beql at, zero, L00211DF0
    daddu a1, s2, zero
L00211DF0:
    addiu a0, sp, 0x170
    jal func_005483E0
    addiu a2, zero, 0x10
    lw v0, 0x188(sp)
L00211E00:
    sw s2, 0x174(sp)
    lw s2, 0x15C(sp)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    slt at, v0, s2
    beql at, zero, L00211E3C
    sw s2, 0x184(sp)
    sll a1, v0, 1
    slt at, s2, a1
    beql at, zero, L00211E2C
    daddu a1, s2, zero
L00211E2C:
    addiu a0, sp, 0x180
    jal func_005483E0
    addiu a2, zero, 0x40
    sw s2, 0x184(sp)
L00211E3C:
    b L00211E94
    daddu a2, zero, zero
L00211E44:
    sll a1, a2, 6
    sll v1, a2, 4
    lw v0, 0x160(sp)
    addiu a2, a2, 0x1
    addu a0, a0, a1
    lwc1 $f0, 0x10(a0)
    addu v0, v0, v1
    swc1 $f0, 0x0(v0)
    lwc1 $f0, 0x14(a0)
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x18(a0)
    swc1 $f0, 0x8(v0)
    lwc1 $f0, 0x1C(a0)
    swc1 $f0, 0xC(v0)
    lw v0, 0x180(sp)
    addu v0, v0, a1
    sw zero, 0x1C(v0)
    sw zero, 0x18(v0)
    sw zero, 0x14(v0)
    sw zero, 0x10(v0)
L00211E94:
    lw v0, 0x15C(sp)
    slt v0, a2, v0
    bnel v0, zero, L00211E44
    lw a0, 0x180(sp)
    addiu a0, sp, 0x110
    jal func_005B1620
    addiu a1, sp, 0xE0
    jal func_001F17F0
    addiu a0, sp, 0x70
    addiu a0, sp, 0x70
    addiu a1, sp, 0xF0
    jal func_002114E0
    addiu a2, sp, 0x190
    addiu a0, sp, 0x70
    jal func_002114A0
    daddu a1, a0, zero
    jal func_001F17F0
    addiu a0, sp, 0x60
    lwc1 $f12, -0x7E4C(gp)
    jal func_00211480
    addiu a0, sp, 0x60
    addiu a0, sp, 0x4FC
    addiu a1, sp, 0x70
    jal func_002113F0
    addiu a2, sp, 0x60
    addiu a0, sp, 0x4FC
    jal func_002113D0
    addiu a1, zero, 0xE
    beql v0, zero, L00211F24
    lwc1 $f3, 0xF4(sp)
    sb zero, 0x0(s0)
    addiu a0, s0, 0x20
    jal func_001F94C0
    sw zero, 0x30(s0)
    b L00212010
    lbu v0, 0x0(s0)
L00211F24:
    lwc1 $f2, 0xF0(sp)
    lwc1 $f1, 0xF8(sp)
    mula.s $f3, $f3
    madda.s $f2, $f2
    lwc1 $f0, -0x7E4C(gp)
    madd.s $f1, $f1, $f1
    mtc1 zero, $f9
    c.lt.s $f1, $f0
    bc1f L00211F58
    nop
    addiu v0, zero, 0x1
    b L00212004
    sw v0, 0x30(s0)
L00211F58:
    c.eq.s $f1, $f9
    bc1t L00211F80
    nop
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    rsqrt.s $f9, $f0, $f1
    nop
    nop
    nop
L00211F80:
    lwc1 $f1, 0xF0(sp)
    lui v0, 0x3F80
    lwc1 $f7, 0xF4(sp)
    lwc1 $f6, 0xF8(sp)
    mul.s $f8, $f1, $f9
    mul.s $f7, $f7, $f9
    lwc1 $f1, 0x194(sp)
    lwc1 $f3, 0x190(sp)
    lwc1 $f5, 0xFC(sp)
    mula.s $f7, $f1
    mul.s $f1, $f6, $f9
    madda.s $f8, $f3
    mul.s $f3, $f5, $f9
    lwc1 $f4, 0x198(sp)
    swc1 $f1, 0xF8(sp)
    mtc1 zero, $f2
    mtc1 v0, $f0
    nop
    madd.s $f1, $f1, $f4
    adda.s $f2, $f0
    swc1 $f8, 0xF0(sp)
    swc1 $f7, 0xF4(sp)
    swc1 $f3, 0xFC(sp)
    lwc1 $f0, 0x60(s1)
    msub.s $f1, $f1, $f1
    mul.s $f0, $f0, $f0
    c.lt.s $f1, $f0
    bc1fl L00212000
    addiu v0, zero, 0x1
    addiu v0, zero, 0x2
    b L00212004
    sw v0, 0x30(s0)
L00212000:
    sw v0, 0x30(s0)
L00212004:
    addiu v0, zero, 0x1
    sb v0, 0x0(s0)
    lbu v0, 0x0(s0)
L00212010:
    beql v0, zero, L0021224C
    lw a0, 0x16C(sp)
    lwc1 $f8, -0x7D70(gp)
    lw t0, 0x170(sp)
    lw a3, 0x180(sp)
    lwc1 $f12, 0x194(sp)
    lwc1 $f11, 0x190(sp)
    lw a2, 0x160(sp)
    lwc1 $f10, 0x198(sp)
    lw a1, 0x15C(sp)
    sw zero, 0xDC(sp)
    daddu t2, zero, zero
    sw zero, 0xD8(sp)
    daddu t1, zero, zero
    sw zero, 0xD4(sp)
    sw zero, 0xD0(sp)
    sw zero, 0xCC(sp)
    sw zero, 0xC8(sp)
    sw zero, 0xC4(sp)
    b L00212120
    sw zero, 0xC0(sp)
L00212064:
    addu v0, t0, a0
    lbu v0, 0x0(v0)
    beql v0, zero, L00212120
    addiu t1, t1, 0x1
    sll v0, t1, 6
    addu v1, a3, v0
    lwc1 $f6, 0x4(v1)
    lwc1 $f2, 0x0(v1)
    lwc1 $f9, 0x8(v1)
    mula.s $f6, $f12
    madda.s $f2, $f11
    madd.s $f0, $f9, $f10
    c.lt.s $f0, $f8
    bc1f L0021211C
    nop
    lwc1 $f1, 0xD0(sp)
    addu v0, a2, a0
    lwc1 $f0, 0xD4(sp)
    addiu t2, t2, 0x1
    lwc1 $f5, 0xD8(sp)
    add.s $f7, $f1, $f2
    add.s $f6, $f0, $f6
    add.s $f5, $f5, $f9
    swc1 $f7, 0xD0(sp)
    swc1 $f6, 0xD4(sp)
    swc1 $f5, 0xD8(sp)
    lwc1 $f3, 0xDC(sp)
    lwc1 $f5, 0xC(v1)
    lwc1 $f4, 0xC0(sp)
    lwc1 $f2, 0xC4(sp)
    add.s $f3, $f3, $f5
    swc1 $f3, 0xDC(sp)
    lwc1 $f3, 0x0(v0)
    lwc1 $f1, 0xC8(sp)
    lwc1 $f0, 0xCC(sp)
    add.s $f3, $f4, $f3
    swc1 $f3, 0xC0(sp)
    lwc1 $f3, 0x4(v0)
    add.s $f2, $f2, $f3
    swc1 $f2, 0xC4(sp)
    lwc1 $f2, 0x8(v0)
    add.s $f1, $f1, $f2
    swc1 $f1, 0xC8(sp)
    lwc1 $f1, 0xC(v0)
    add.s $f0, $f0, $f1
    swc1 $f0, 0xCC(sp)
L0021211C:
    addiu t1, t1, 0x1
L00212120:
    slt v0, t1, a1
    bnel v0, zero, L00212064
    sll a0, t1, 4
    blezl t2, L00212248
    sb zero, 0x0(s0)
    lwc1 $f2, 0xD4(sp)
    lwc1 $f0, 0xD0(sp)
    lwc1 $f1, 0xD8(sp)
    mula.s $f2, $f2
    madda.s $f0, $f0
    mtc1 zero, $f9
    madd.s $f1, $f1, $f1
    c.eq.s $f1, $f9
    bc1t L00212178
    nop
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    rsqrt.s $f9, $f0, $f1
    nop
    nop
    nop
L00212178:
    lwc1 $f5, 0xDC(sp)
    lui v0, 0x3F80
    mtc1 t2, $f0
    addiu a0, sp, 0xB0
    cvt.s.w $f4, $f0
    addiu a1, sp, 0xD0
    mul.s $f5, $f5, $f9
    swc1 $f5, 0xDC(sp)
    mtc1 v0, $f5
    nop
    div.s $f4, $f5, $f4
    lwc1 $f8, 0xD0(sp)
    lwc1 $f7, 0xD4(sp)
    lwc1 $f6, 0xD8(sp)
    lwc1 $f3, 0xC0(sp)
    lwc1 $f2, 0xC4(sp)
    lwc1 $f1, 0xC8(sp)
    lwc1 $f0, 0xCC(sp)
    mul.s $f8, $f8, $f9
    mul.s $f7, $f7, $f9
    mul.s $f6, $f6, $f9
    mul.s $f3, $f3, $f4
    mul.s $f2, $f2, $f4
    mul.s $f1, $f1, $f4
    mul.s $f0, $f0, $f4
    swc1 $f8, 0xD0(sp)
    swc1 $f7, 0xD4(sp)
    swc1 $f6, 0xD8(sp)
    swc1 $f3, 0xC0(sp)
    swc1 $f2, 0xC4(sp)
    swc1 $f1, 0xC8(sp)
    jal func_001F11E0
    swc1 $f0, 0xCC(sp)
    addiu a0, sp, 0xA0
    addiu a1, s0, 0x10
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0x90
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0xC0
    sw v0, 0xAC(sp)
    jal func_001F11E0
    sw v0, 0xBC(sp)
    addiu a1, s0, 0x20
    addiu a0, sp, 0x80
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    sw v0, 0x9C(sp)
L00212248:
    lw a0, 0x16C(sp)
L0021224C:
    jal func_002123E0
    nop
    addiu a0, sp, 0x160
    jal func_00212320
    daddu a1, zero, zero
    jal func_00211390
    lw a0, 0x17C(sp)
    addiu a0, sp, 0x170
    jal func_002112D0
    daddu a1, zero, zero
    jal func_00211290
    lw a0, 0x18C(sp)
    addiu a0, sp, 0x180
    jal func_002111D0
    daddu a1, zero, zero
    lui v0, 0x85
    addiu a0, sp, 0x350
    addiu v0, v0, 0x1B0
    addiu a1, zero, -0x1
    jal func_001FDD40
    sw v0, 0x1A0(sp)
    addiu a0, sp, 0x1A0
    jal hkpCdPointCollector_Construct3
    daddu a1, zero, zero
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x500
}
#pragma schedule on

