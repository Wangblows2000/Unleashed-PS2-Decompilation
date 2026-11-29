/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BE0(void);
extern "C" void func_0010F2D0(void);
extern "C" void func_00115100(void);
extern "C" void func_00539630(void);
extern "C" void func_00539830(void);
extern "C" void func_00681DD8(void);
#pragma schedule off
extern "C" asm void func_001152B0(void) {
    addiu sp, sp, -0xC0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v0, 0x68(a0)
    bnez v0, L001152F4
    daddu s4, a0, zero
    b L00115564
    daddu v0, zero, zero
L001152F4:
    lw s0, 0xC(v0)
    bnel s0, zero, L00115308
    lw s3, 0x8(s0)
    b L00115564
    daddu v0, zero, zero
L00115308:
    daddu s1, zero, zero
    b L00115384
    daddu s5, zero, zero
L00115314:
    lui a1, 0x7B
    addiu a1, a1, -0x5640
    addiu a2, zero, 0x2
    jal func_00681DD8
    daddu a0, s2, zero
    bnel v0, zero, L0011533C
    lb v1, 0x0(s2)
    addiu v1, zero, 0x1
    b L00115350
    addiu s2, s2, 0x2
L0011533C:
    addiu v0, zero, 0x5F
    bnel v1, v0, L00115350
    daddu v1, zero, zero
    addiu v1, zero, 0x1
    addiu s2, s2, 0x1
L00115350:
    addiu v0, zero, 0x1
    bnel v1, v0, L00115380
    addiu s5, s5, 0x1
    lb v1, 0x0(s2)
    slti v0, v1, 0x30
    bnez v0, L0011537C
    nop
    slti at, v1, 0x3A
    beqz at, L0011537C
    nop
    addiu s1, s1, 0x1
L0011537C:
    addiu s5, s5, 0x1
L00115380:
    addiu s3, s3, 0x8
L00115384:
    lw v0, 0x4(s0)
    slt v0, s5, v0
    bnel v0, zero, L00115314
    lw s2, 0x4(s3)
    bgtzl s1, L001153A4
    lw a0, 0x64(s4)
    b L00115564
    daddu v0, zero, zero
L001153A4:
    beql a0, zero, L001153C0
    sll v0, s1, 6
    lui a1, 0x11
    jal func_00539630
    addiu a1, a1, 0x4C90
    sw zero, 0x64(s4)
    sll v0, s1, 6
L001153C0:
    jal func_000D6BE0
    addiu a0, v0, 0x10
    lui a1, 0x11
    lui a2, 0x11
    daddu a0, v0, zero
    addiu a1, a1, 0x4C40
    addiu a2, a2, 0x4C90
    addiu a3, zero, 0x40
    jal func_00539830
    daddu t0, s1, zero
    bnez v0, L001153F8
    sw v0, 0x64(s4)
    b L00115564
    daddu v0, zero, zero
L001153F8:
    sw s1, 0x60(s4)
    lw v0, -0x5288(gp)
    lw s2, 0x64(s4)
    lw s3, 0x8(s0)
    lw s7, 0x18(v0)
    b L00115550
    daddu s6, zero, zero
L00115414:
    lui a1, 0x7B
    addiu a1, a1, -0x5640
    addiu a2, zero, 0x2
    jal func_00681DD8
    daddu a0, s4, zero
    bnel v0, zero, L0011543C
    lb v1, 0x0(s4)
    addiu v1, zero, 0x1
    b L00115450
    addiu s4, s4, 0x2
L0011543C:
    addiu v0, zero, 0x5F
    bnel v1, v0, L00115450
    daddu v1, zero, zero
    addiu v1, zero, 0x1
    addiu s4, s4, 0x1
L00115450:
    addiu v0, zero, 0x1
    bnel v1, v0, L0011554C
    addiu s6, s6, 0x1
    lb v1, 0x0(s4)
    slti v0, v1, 0x30
    bnez v0, L00115548
    nop
    slti at, v1, 0x3A
    beqz at, L00115548
    nop
    beqz s4, L001154C0
    daddu s5, zero, zero
    b L001154B8
    lb v0, 0x0(s4)
L00115488:
    bnel v1, zero, L001154C4
    lw v0, 0x0(s3)
    slti at, v0, 0x3A
    beqz at, L001154C0
    nop
    addiu v1, v0, -0x30
    addiu s4, s4, 0x1
    sll v0, s5, 2
    addu v0, v0, s5
    sll v0, v0, 1
    addu s5, v1, v0
    lb v0, 0x0(s4)
L001154B8:
    bnel v0, zero, L00115488
    slti v1, v0, 0x30
L001154C0:
    lw v0, 0x0(s3)
L001154C4:
    daddu a0, s5, zero
    jal func_00115100
    sh v0, 0x2(s2)
    beqz v0, L00115548
    nop
    lw s4, 0x4(v0)
    lwc1 $f20, 0x8(v0)
    lw fp, 0xC(v0)
    lw v0, 0x10(v0)
    beqz s7, L00115508
    sq v0, 0xB0(sp)
    daddu a0, s7, zero
    jal func_0010F2D0
    daddu a1, s4, zero
    beql v0, zero, L0011550C
    sh s5, 0x0(s2)
    lwc1 $f20, 0x4(v0)
L00115508:
    sh s5, 0x0(s2)
L0011550C:
    sw s4, 0x4(s2)
    beqz fp, L00115524
    sw zero, 0xC(s2)
    lw v0, 0xC(s2)
    ori v0, v0, 0x1
    sw v0, 0xC(s2)
L00115524:
    lq v0, 0xB0(sp)
    beql v0, zero, L00115540
    mul.s $f0, $f20, $f20
    lw v0, 0xC(s2)
    ori v0, v0, 0x2
    sw v0, 0xC(s2)
    mul.s $f0, $f20, $f20
L00115540:
    swc1 $f0, 0x10(s2)
    addiu s2, s2, 0x40
L00115548:
    addiu s6, s6, 0x1
L0011554C:
    addiu s3, s3, 0x8
L00115550:
    lw v0, 0x4(s0)
    slt v0, s6, v0
    bnel v0, zero, L00115414
    lw s4, 0x4(s3)
    daddu v0, s1, zero
L00115564:
    ld ra, 0xA0(sp)
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

