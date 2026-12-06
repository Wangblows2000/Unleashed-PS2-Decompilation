/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001F1180(void);
extern "C" void func_001F11E0(void);
extern "C" void func_001F12D0(void);
extern "C" void func_001F17F0(void);
extern "C" void hkpCdPointCollector_Construct3(void);
extern "C" void func_001FDD40(void);
extern "C" void func_0020F630(void);
extern "C" void func_00210010(void);
extern "C" void func_002100B0(void);
extern "C" void func_002103B0(void);
extern "C" void func_002105C0(void);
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
extern "C" void func_002125B0(void);
extern "C" void func_00213020(void);
extern "C" void func_00213050(void);
extern "C" void func_002130D0(void);
extern "C" void func_002131D0(void);
extern "C" void func_005483E0(void);
extern "C" void func_005484A0(void);
extern "C" void func_0054A410(void);
extern "C" void func_0054A4D0(void);
extern "C" void func_00587870(void);
extern "C" void func_005B1620(void);
extern "C" void func_005F38B0(void);
extern "C" void func_005F38C0(void);
#pragma schedule off
extern "C" asm void func_002106B0(void) {
    addiu sp, sp, -0x870
    lui v0, 0x3400
    sd ra, 0x70(sp)
    lwc1 $f0, -0x7EE4(gp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, a2, zero
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    swc1 $f20, 0x0(sp)
    sw v0, 0x840(sp)
    mov.s $f20, $f12
    sw v0, 0x844(sp)
    lwc1 $f2, 0x44(a0)
    lwc1 $f1, 0x48(a0)
    add.s $f1, $f2, $f1
    addiu a0, sp, 0x4E0
    swc1 $f0, 0x840(sp)
    jal hkpAllCdPointCollector_Construct2
    swc1 $f1, 0x844(sp)
    lui v0, 0x85
    addiu a0, sp, 0x690
    addiu v0, v0, 0x1B0
    daddu a1, zero, zero
    sw v0, 0x4E0(sp)
    jal func_00211530
    sw s4, 0x680(sp)
    lw v0, 0xBC(s4)
    addiu a0, sp, 0x190
    jal hkpAllCdPointCollector_Construct2
    sw v0, 0x820(sp)
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, 0x1B0
    daddu a1, zero, zero
    sw v0, 0x190(sp)
    jal func_00211530
    sw s4, 0x330(sp)
    lw v0, 0xBC(s4)
    addiu a0, sp, 0xE0
    addiu a1, s4, 0xC0
    jal func_001F1180
    sw v0, 0x4D0(sp)
    lwc1 $f3, 0x0(s3)
    daddu a0, s4, zero
    lwc1 $f0, 0xE0(sp)
    lwc1 $f2, 0xE4(sp)
    lwc1 $f1, 0xE8(sp)
    add.s $f3, $f3, $f0
    swc1 $f3, 0x830(sp)
    lwc1 $f3, 0x4(s3)
    lwc1 $f0, 0xEC(sp)
    add.s $f2, $f3, $f2
    swc1 $f2, 0x834(sp)
    lwc1 $f2, 0x8(s3)
    add.s $f1, $f2, $f1
    swc1 $f1, 0x838(sp)
    lwc1 $f1, 0xC(s3)
    add.s $f0, $f1, $f0
    jal func_00213020
    swc1 $f0, 0x83C(sp)
    lw a0, 0x8(v0)
    beqz a0, L002107CC
    sw a0, 0x86C(sp)
    jal func_005F38B0
    nop
L002107CC:
    jal func_00213020
    daddu a0, s4, zero
    lw s0, 0x8(v0)
    beqz s0, L002107F4
    sw s0, 0x868(sp)
    jal func_0054A410
    addiu a0, s0, 0x98
    lw v0, 0x54(s0)
    jal func_0054A410
    addiu a0, v0, 0x8
L002107F4:
    jal func_00213020
    daddu a0, s4, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x830
    addiu a3, sp, 0x4E0
    lw t9, 0x3C(t9)
    jalr ra, t9
    addiu t0, sp, 0x190
    lw s0, 0x868(sp)
    beql s0, zero, L00210840
    lw a0, 0x86C(sp)
    lw v0, 0x54(s0)
    jal func_0054A4D0
    addiu a0, v0, 0x8
    jal func_0054A4D0
    addiu a0, s0, 0x98
    lw a0, 0x86C(sp)
L00210840:
    beql a0, zero, L00210854
    lw v0, 0x4F4(sp)
    jal func_005F38C0
    nop
    lw v0, 0x4F4(sp)
L00210854:
    slt v0, zero, v0
    beql v0, zero, L002108FC
    daddu s0, zero, zero
    jal func_00587870
    addiu a0, sp, 0x4E0
    addiu a0, sp, 0xD0
    jal func_001F1180
    addiu a1, s4, 0xC0
    lw v0, 0x4F4(sp)
    lw v1, 0x4F0(sp)
    b L002108C0
    addiu v0, v0, -0x1
L00210884:
    addiu v0, v0, -0x1
    swc1 $f6, 0xC(v1)
    lwc1 $f1, 0xD4(sp)
    lwc1 $f0, 0x14(v1)
    lwc1 $f3, 0xD0(sp)
    lwc1 $f2, 0x10(v1)
    mula.s $f1, $f0
    lwc1 $f5, 0x18(v1)
    lwc1 $f4, 0xD8(sp)
    madda.s $f3, $f2
    madd.s $f0, $f4, $f5
    neg.s $f0, $f0
    mul.s $f0, $f6, $f0
    swc1 $f0, 0x1C(v1)
    addiu v1, v1, 0x30
L002108C0:
    bgezl v0, L00210884
    lwc1 $f6, 0x1C(v1)
    daddu s0, zero, zero
    b L002108FC
    nop
L002108D4:
    lw v0, 0x690(sp)
    addu v1, v1, s0
    sll v1, v1, 4
    addu v0, v0, v1
    jal func_001F12D0
    lw a0, 0x28(v0)
    lw a0, 0x680(sp)
    jal func_002131D0
    daddu a1, v0, zero
    addiu s0, s0, 0x1
L002108FC:
    lw v0, 0x694(sp)
    slt v0, s0, v0
    bnel v0, zero, L002108D4
    sll v1, s0, 1
    b L0021093C
    daddu s0, zero, zero
L00210914:
    lw v0, 0x340(sp)
    addu v1, v1, s0
    sll v1, v1, 4
    addu v0, v0, v1
    jal func_001F12D0
    lw a0, 0x28(v0)
    lw a0, 0x330(sp)
    jal func_002131D0
    daddu a1, v0, zero
    addiu s0, s0, 0x1
L0021093C:
    lw v0, 0x344(sp)
    slt v0, s0, v0
    bnel v0, zero, L00210914
    sll v1, s0, 1
    daddu a0, s4, zero
    addiu a1, sp, 0x190
    jal func_0020F630
    addiu a2, sp, 0x4E0
    lw a2, 0xD4(s4)
    lui v0, 0x8000
    lw a1, 0x40(s4)
    addiu v1, zero, -0x10
    lw a0, -0x5018(gp)
    addu a1, a1, a2
    sw v0, 0x188(sp)
    addiu s0, a1, 0xA
    sw zero, 0x180(sp)
    sll v0, s0, 6
    sw zero, 0x184(sp)
    addiu a1, v0, 0x10
    and a1, a1, v1
    lw v0, 0xC(a0)
    lw v1, 0x18(a0)
    addu a2, v0, a1
    sltu at, v1, a2
    bnel at, zero, L002109B0
    lw t9, 0x0(a0)
    b L002109BC
    sw a2, 0xC(a0)
L002109B0:
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
L002109BC:
    sw v0, 0x180(sp)
    lui v0, 0x8000
    or v0, s0, v0
    sw v0, 0x188(sp)
    daddu s0, zero, zero
    lw v0, 0x180(sp)
    sw v0, 0x18C(sp)
    lw s5, 0xD4(s4)
    b L00210A2C
    sw s5, 0x184(sp)
L002109E4:
    sll v1, s0, 1
    addu v1, v1, s0
    lw a1, 0x180(sp)
    sll a2, s0, 6
    lw v0, 0xD0(s4)
    sub.s $f12, $f20, $f0
    sll v1, v1, 4
    addu a1, a1, a2
    daddu a0, s4, zero
    jal func_002100B0
    addu a2, v0, v1
    lwc1 $f12, 0x60(s4)
    daddu a0, s4, zero
    addiu a1, sp, 0x180
    daddu a2, s0, zero
    jal func_002103B0
    addiu a3, s4, 0x70
    addiu s0, s0, 0x1
L00210A2C:
    slt v0, s0, s5
    bnel v0, zero, L002109E4
    lwc1 $f0, 0x0(s1)
    lw v0, 0x188(sp)
    lw a1, 0x184(sp)
    lw v1, 0x40(s4)
    dsll32 a0, v0, 2
    dsrl32 a0, a0, 2
    subu v0, a0, a1
    sltu at, v0, v1
    beql at, zero, L00210A8C
    lui a0, 0x3400
    addu v0, v1, a1
    slt at, a0, v0
    beqz at, L00210A88
    nop
    sll a1, a0, 1
    slt at, v0, a1
    beql at, zero, L00210A7C
    daddu a1, v0, zero
L00210A7C:
    addiu a0, sp, 0x180
    jal func_005483E0
    addiu a2, zero, 0x40
L00210A88:
    lui a0, 0x3400
L00210A8C:
    lui v0, 0x3F80
    sw v0, 0x164(sp)
    lui v1, 0x8000
    sw zero, 0x160(sp)
    addiu v0, zero, -0x10
    sw zero, 0x168(sp)
    sw zero, 0x16C(sp)
    sw a0, 0x150(sp)
    sw a0, 0x154(sp)
    sw a0, 0x158(sp)
    sw a0, 0x15C(sp)
    sw zero, 0x13C(sp)
    sw zero, 0x138(sp)
    sw zero, 0x134(sp)
    sw zero, 0x130(sp)
    lw a1, 0x40(s4)
    lw a2, 0x184(sp)
    lw a0, -0x5018(gp)
    sw v1, 0x128(sp)
    addu s0, a1, a2
    sw zero, 0x120(sp)
    sll v1, s0, 4
    sw zero, 0x124(sp)
    addiu v1, v1, 0x10
    and a1, v1, v0
    lw v0, 0xC(a0)
    lw v1, 0x18(a0)
    addu a2, v0, a1
    sltu at, v1, a2
    bnel at, zero, L00210B10
    lw t9, 0x0(a0)
    b L00210B1C
    sw a2, 0xC(a0)
L00210B10:
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
L00210B1C:
    sw v0, 0x120(sp)
    mtc1 zero, $f0
    lui v0, 0x8000
    lw a0, 0x184(sp)
    or v0, s0, v0
    sw v0, 0x128(sp)
    lw v1, 0x120(sp)
    lw v0, 0x180(sp)
    sw v1, 0x12C(sp)
    lw v1, 0x40(s4)
    sw v0, 0x178(sp)
    addu v0, v1, a0
    sw a0, 0x17C(sp)
    sw v0, 0x124(sp)
    lwc1 $f2, 0x0(s2)
    swc1 $f2, 0x140(sp)
    lwc1 $f1, 0x4(s2)
    mula.s $f1, $f1
    swc1 $f1, 0x144(sp)
    lwc1 $f1, 0x8(s2)
    madda.s $f2, $f2
    madd.s $f2, $f1, $f1
    swc1 $f1, 0x148(sp)
    lwc1 $f1, 0xC(s2)
    c.eq.s $f0, $f2
    swc1 $f1, 0x14C(sp)
    lwc1 $f1, 0x0(s1)
    bc1f L00210B98
    swc1 $f1, 0x170(sp)
    b L00210BB4
    swc1 $f0, 0x174(sp)
L00210B98:
    lwc1 $f1, 0x44(s4)
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    div.s $f1, $f1, $f2
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x174(sp)
L00210BB4:
    sw zero, 0x13C(sp)
    daddu a0, s4, zero
    sw zero, 0x138(sp)
    addiu a1, s4, 0xD0
    sw zero, 0x134(sp)
    addiu a2, sp, 0x130
    sw zero, 0x130(sp)
    lwc1 $f0, 0x70(s4)
    swc1 $f0, 0x160(sp)
    lwc1 $f0, 0x74(s4)
    swc1 $f0, 0x164(sp)
    lwc1 $f0, 0x78(s4)
    swc1 $f0, 0x168(sp)
    lwc1 $f0, 0x7C(s4)
    swc1 $f0, 0x16C(sp)
    lwc1 $f0, 0x80(s4)
    swc1 $f0, 0x150(sp)
    swc1 $f0, 0x154(sp)
    swc1 $f0, 0x158(sp)
    jal func_00213050
    swc1 $f0, 0x15C(sp)
    lw v0, 0x120(sp)
    addiu a0, sp, 0x130
    addiu a1, sp, 0xF0
    jal func_005B1620
    sw v0, 0x114(sp)
    mov.s $f12, $f20
    daddu a0, s4, zero
    jal func_002125B0
    addiu a1, s4, 0xA0
    addiu a0, sp, 0xC0
    jal func_001F1180
    addiu a1, s4, 0xC0
    addiu a0, sp, 0x90
    jal func_001F17F0
    addiu s0, sp, 0xC0
    daddu a1, s0, zero
    addiu a0, sp, 0x90
    jal func_002114E0
    addiu a2, sp, 0xF0
    addiu a0, sp, 0x90
    jal func_002114A0
    daddu a1, a0, zero
    jal func_001F17F0
    addiu a0, sp, 0x80
    lwc1 $f12, -0x7E4C(gp)
    jal func_00211480
    addiu a0, sp, 0x80
    addiu a0, sp, 0x85C
    addiu a1, sp, 0x90
    jal func_002113F0
    addiu a2, sp, 0x80
    addiu a0, sp, 0x85C
    jal func_002113D0
    addiu a1, zero, 0xE
    sltu s0, zero, v0
    bnez s0, L00210F94
    nop
    lwc1 $f4, 0x0(s3)
    daddu a0, s4, zero
    lwc1 $f1, 0xF0(sp)
    lwc1 $f3, 0xF4(sp)
    lwc1 $f2, 0xF8(sp)
    add.s $f4, $f4, $f1
    swc1 $f4, 0x830(sp)
    lwc1 $f4, 0x4(s3)
    lwc1 $f1, 0xFC(sp)
    lwc1 $f0, -0x7E90(gp)
    add.s $f3, $f4, $f3
    swc1 $f3, 0x834(sp)
    lwc1 $f3, 0x8(s3)
    add.s $f2, $f3, $f2
    swc1 $f2, 0x838(sp)
    lwc1 $f2, 0xC(s3)
    add.s $f1, $f2, $f1
    sw zero, 0x4F4(sp)
    swc1 $f0, 0x4E4(sp)
    jal func_00213020
    swc1 $f1, 0x83C(sp)
    lw a0, 0x8(v0)
    beqz a0, L00210D04
    sw a0, 0x864(sp)
    jal func_005F38B0
    nop
L00210D04:
    jal func_00213020
    daddu a0, s4, zero
    lw s5, 0x8(v0)
    beqz s5, L00210D2C
    sw s5, 0x860(sp)
    jal func_0054A410
    addiu a0, s5, 0x98
    lw v0, 0x54(s5)
    jal func_0054A410
    addiu a0, v0, 0x8
L00210D2C:
    jal func_00213020
    daddu a0, s4, zero
    lw t9, 0x0(v0)
    daddu a0, v0, zero
    daddu a1, s3, zero
    addiu a2, sp, 0x830
    addiu a3, sp, 0x4E0
    lw t9, 0x3C(t9)
    jalr ra, t9
    daddu t0, zero, zero
    lw s5, 0x860(sp)
    beql s5, zero, L00210D78
    lw a0, 0x864(sp)
    lw v0, 0x54(s5)
    jal func_0054A4D0
    addiu a0, v0, 0x8
    jal func_0054A4D0
    addiu a0, s5, 0x98
    lw a0, 0x864(sp)
L00210D78:
    beql a0, zero, L00210D8C
    lw v0, 0x4F4(sp)
    jal func_005F38C0
    nop
    lw v0, 0x4F4(sp)
L00210D8C:
    slt v0, zero, v0
    beql v0, zero, L00210F94
    daddiu s0, zero, 0x1
    jal func_00587870
    addiu a0, sp, 0x4E0
    lw v0, 0x4F4(sp)
    lw v1, 0x4F0(sp)
    b L00210DEC
    addiu v0, v0, -0x1
L00210DB0:
    addiu v0, v0, -0x1
    swc1 $f6, 0xC(v1)
    lwc1 $f1, 0xF4(sp)
    lwc1 $f0, 0x14(v1)
    lwc1 $f3, 0xF0(sp)
    lwc1 $f2, 0x10(v1)
    mula.s $f1, $f0
    lwc1 $f5, 0x18(v1)
    lwc1 $f4, 0xF8(sp)
    madda.s $f3, $f2
    madd.s $f0, $f4, $f5
    neg.s $f0, $f0
    mul.s $f0, $f6, $f0
    swc1 $f0, 0x1C(v1)
    addiu v1, v1, 0x30
L00210DEC:
    bgezl v0, L00210DB0
    lwc1 $f6, 0x1C(v1)
    b L00210EC0
    lw a1, 0x4F0(sp)
L00210DFC:
    daddu a3, zero, zero
    addiu v0, v0, -0x1
    b L00210E94
    sw v0, 0x4F4(sp)
L00210E0C:
    sll v0, a3, 1
    sll v1, a1, 1
    lw a2, 0x4F0(sp)
    addu v1, v1, a1
    addu v0, v0, a3
    sll v1, v1, 4
    sll v0, v0, 4
    addu a0, a2, v1
    daddu a3, a1, zero
    lwc1 $f0, 0x0(a0)
    addu v1, a2, v0
    swc1 $f0, 0x0(v1)
    lwc1 $f0, 0x4(a0)
    swc1 $f0, 0x4(v1)
    lwc1 $f0, 0x8(a0)
    swc1 $f0, 0x8(v1)
    lwc1 $f0, 0xC(a0)
    swc1 $f0, 0xC(v1)
    lwc1 $f0, 0x10(a0)
    swc1 $f0, 0x10(v1)
    lwc1 $f0, 0x14(a0)
    swc1 $f0, 0x14(v1)
    lwc1 $f0, 0x18(a0)
    swc1 $f0, 0x18(v1)
    lwc1 $f0, 0x1C(a0)
    swc1 $f0, 0x1C(v1)
    lw v0, 0x20(a0)
    sw v0, 0x20(v1)
    lw v0, 0x24(a0)
    sw v0, 0x24(v1)
    lw v0, 0x28(a0)
    sw v0, 0x28(v1)
    lw v0, 0x2C(a0)
    sw v0, 0x2C(v1)
L00210E94:
    lw v0, 0x4F4(sp)
    slt v0, a3, v0
    bnel v0, zero, L00210E0C
    addiu a1, a3, 0x1
    lw v0, 0x4F4(sp)
    slt v0, zero, v0
    bnez v0, L00210EBC
    nop
    b L00210ED4
    daddiu s0, zero, 0x1
L00210EBC:
    lw a1, 0x4F0(sp)
L00210EC0:
    jal func_00210010
    daddu a0, s4, zero
    addiu v1, zero, -0x1
    bnel v0, v1, L00210DFC
    lw v0, 0x4F4(sp)
L00210ED4:
    lw v0, 0x4F4(sp)
    blez v0, L00210F94
    nop
    lw s5, 0x4F0(sp)
    daddu a0, s4, zero
    jal func_002130D0
    daddu a1, s5, zero
    lw v0, 0xD8(s4)
    lw v1, 0xD4(s4)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    bnel v1, v0, L00210F18
    lw a0, 0xD4(s4)
    addiu a0, s4, 0xD0
    jal func_005484A0
    addiu a1, zero, 0x30
    lw a0, 0xD4(s4)
L00210F18:
    addiu v1, a0, 0x1
    sll v0, a0, 1
    sw v1, 0xD4(s4)
    addu v0, v0, a0
    sll v1, v0, 4
    lw v0, 0xD0(s4)
    lwc1 $f0, 0x0(s5)
    addu v1, v0, v1
    swc1 $f0, 0x0(v1)
    lwc1 $f0, 0x4(s5)
    swc1 $f0, 0x4(v1)
    lwc1 $f0, 0x8(s5)
    swc1 $f0, 0x8(v1)
    lwc1 $f0, 0xC(s5)
    swc1 $f0, 0xC(v1)
    lwc1 $f0, 0x10(s5)
    swc1 $f0, 0x10(v1)
    lwc1 $f0, 0x14(s5)
    swc1 $f0, 0x14(v1)
    lwc1 $f0, 0x18(s5)
    swc1 $f0, 0x18(v1)
    lwc1 $f0, 0x1C(s5)
    swc1 $f0, 0x1C(v1)
    lw v0, 0x20(s5)
    sw v0, 0x20(v1)
    lw v0, 0x24(s5)
    sw v0, 0x24(v1)
    lw v0, 0x28(s5)
    sw v0, 0x28(v1)
    lw v0, 0x2C(s5)
    sw v0, 0x2C(v1)
L00210F94:
    beql s0, zero, L00210FF0
    daddu a1, s3, zero
    lwc1 $f1, 0x0(s3)
    lwc1 $f0, 0xF0(sp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x0(s3)
    lwc1 $f1, 0x4(s3)
    lwc1 $f0, 0xF4(sp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x4(s3)
    lwc1 $f1, 0x8(s3)
    lwc1 $f0, 0xF8(sp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0x8(s3)
    lwc1 $f1, 0xC(s3)
    lwc1 $f0, 0xFC(sp)
    add.s $f0, $f1, $f0
    swc1 $f0, 0xC(s3)
    lwc1 $f1, 0x0(s1)
    lwc1 $f0, 0x110(sp)
    sub.s $f0, $f1, $f0
    b L00211010
    swc1 $f0, 0x0(s1)
L00210FF0:
    daddu a0, s4, zero
    addiu a2, sp, 0xF0
    addiu a3, sp, 0x4E0
    jal func_002105C0
    addiu t0, sp, 0x830
    lwc1 $f1, 0x0(s1)
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x0(s1)
L00211010:
    addiu a0, sp, 0xB0
    jal func_001F11E0
    addiu a1, sp, 0xF0
    addiu a1, s4, 0xC0
    addiu a0, sp, 0xA0
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x100(sp)
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    swc1 $f0, 0x0(s2)
    lwc1 $f0, 0x104(sp)
    swc1 $f0, 0x4(s2)
    lwc1 $f0, 0x108(sp)
    swc1 $f0, 0x8(s2)
    lwc1 $f0, 0x10C(sp)
    swc1 $f0, 0xC(s2)
    jal func_00211390
    lw a0, 0x12C(sp)
    addiu a0, sp, 0x120
    jal func_002112D0
    daddu a1, zero, zero
    jal func_00211290
    lw a0, 0x18C(sp)
    addiu a0, sp, 0x180
    jal func_002111D0
    daddu a1, zero, zero
    lui v0, 0x85
    addiu a0, sp, 0x340
    addiu v0, v0, 0x1B0
    addiu a1, zero, -0x1
    jal func_001FDD40
    sw v0, 0x190(sp)
    addiu a0, sp, 0x190
    jal hkpCdPointCollector_Construct3
    daddu a1, zero, zero
    lui v0, 0x85
    addiu a0, sp, 0x690
    addiu v0, v0, 0x1B0
    addiu a1, zero, -0x1
    jal func_001FDD40
    sw v0, 0x4E0(sp)
    addiu a0, sp, 0x4E0
    jal hkpCdPointCollector_Construct3
    daddu a1, zero, zero
    ld ra, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x870
}
#pragma schedule on

