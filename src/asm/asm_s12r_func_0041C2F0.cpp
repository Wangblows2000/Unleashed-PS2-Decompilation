/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D94E0(void);
extern "C" void func_000D9520(void);
extern "C" void func_000D9530(void);
extern "C" void Matrix4_Multiply(void);
extern "C" void func_00518E40(void);
extern "C" void func_005339B0(void);
#pragma schedule off
extern "C" asm void func_0041C2F0(void) {
    addiu sp, sp, -0x230
    lui v0, 0x1
    sd ra, 0x60(sp)
    addu v0, a0, v0
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lh s5, -0x5BE0(v0)
    jal func_000D94E0
    daddu s0, a0, zero
    jal func_000D9520
    daddu s4, v0, zero
    lw s2, 0x50(s0)
    blez s5, L0041C3B4
    daddu s3, v0, zero
    b L0041C380
    daddu s1, zero, zero
L0041C340:
    ori at, zero, 0x8420
    addu v0, v0, s0
    addiu a0, sp, 0x1F0
    daddu a1, s3, zero
    jal Matrix4_Multiply
    addu a2, v0, at
    sll v0, s1, 2
    daddu a1, zero, zero
    addu v0, s0, v0
    daddu a2, s2, zero
    lw a0, 0x220(v0)
    addiu a3, sp, 0x1F0
    daddu t0, s4, zero
    jal func_00518E40
    daddu t1, zero, zero
    addiu s1, s1, 0x1
L0041C380:
    slt v0, s1, s5
    bnel v0, zero, L0041C340
    sll v0, s1, 6
    jal func_000D9530
    addiu a0, s0, 0x12C
    daddu a0, s2, zero
    daddu t1, s5, zero
    addiu a1, s0, 0x220
    daddu a2, zero, zero
    addiu a3, zero, 0x105
    daddu t0, zero, zero
    jal func_005339B0
    daddu t2, zero, zero
L0041C3B4:
    lui v0, 0x1
    addu v0, s0, v0
    jal func_000D94E0
    lh s5, -0x4790(v0)
    jal func_000D9520
    daddu s4, v0, zero
    lw s2, 0x70(s0)
    blez s5, L0041C460
    daddu s3, v0, zero
    b L0041C428
    daddu s1, zero, zero
L0041C3E0:
    ori at, zero, 0xB470
    addu v0, v0, s0
    addiu a0, sp, 0x1B0
    daddu a1, s3, zero
    jal Matrix4_Multiply
    addu a2, v0, at
    sll v1, s1, 2
    lui v0, 0x1
    addu v1, s0, v1
    daddu a1, zero, zero
    addu v0, v1, v0
    daddu a2, s2, zero
    lw a0, -0x5BDC(v0)
    addiu a3, sp, 0x1B0
    daddu t0, s4, zero
    jal func_00518E40
    daddu t1, zero, zero
    addiu s1, s1, 0x1
L0041C428:
    slt v0, s1, s5
    bnel v0, zero, L0041C3E0
    sll v0, s1, 6
    jal func_000D9530
    addiu a0, s0, 0x144
    ori at, zero, 0xA424
    daddu a0, s2, zero
    daddu t1, s5, zero
    addu a1, s0, at
    daddu a2, zero, zero
    addiu a3, zero, 0x105
    daddu t0, zero, zero
    jal func_005339B0
    daddu t2, zero, zero
L0041C460:
    lui v0, 0x1
    addu v0, s0, v0
    jal func_000D94E0
    lh s5, -0x3340(v0)
    jal func_000D9520
    daddu s4, v0, zero
    lw s2, 0x90(s0)
    blez s5, L0041C50C
    daddu s3, v0, zero
    b L0041C4D4
    daddu s1, zero, zero
L0041C48C:
    ori at, zero, 0xC8C0
    addu v0, v0, s0
    addiu a0, sp, 0x170
    daddu a1, s3, zero
    jal Matrix4_Multiply
    addu a2, v0, at
    sll v1, s1, 2
    lui v0, 0x1
    addu v1, s0, v1
    daddu a1, zero, zero
    addu v0, v1, v0
    daddu a2, s2, zero
    lw a0, -0x478C(v0)
    addiu a3, sp, 0x170
    daddu t0, s4, zero
    jal func_00518E40
    daddu t1, zero, zero
    addiu s1, s1, 0x1
L0041C4D4:
    slt v0, s1, s5
    bnel v0, zero, L0041C48C
    sll v0, s1, 6
    jal func_000D9530
    addiu a0, s0, 0x15C
    ori at, zero, 0xB874
    daddu a0, s2, zero
    daddu t1, s5, zero
    addu a1, s0, at
    daddu a2, zero, zero
    addiu a3, zero, 0x105
    daddu t0, zero, zero
    jal func_005339B0
    daddu t2, zero, zero
L0041C50C:
    lui v0, 0x1
    addu v0, s0, v0
    jal func_000D94E0
    lh s5, -0x1EF0(v0)
    jal func_000D9520
    daddu s4, v0, zero
    lw s2, 0xB0(s0)
    blez s5, L0041C5B8
    daddu s3, v0, zero
    b L0041C580
    daddu s1, zero, zero
L0041C538:
    ori at, zero, 0xDD10
    addu v0, v0, s0
    addiu a0, sp, 0x130
    daddu a1, s3, zero
    jal Matrix4_Multiply
    addu a2, v0, at
    sll v1, s1, 2
    lui v0, 0x1
    addu v1, s0, v1
    daddu a1, zero, zero
    addu v0, v1, v0
    daddu a2, s2, zero
    lw a0, -0x333C(v0)
    addiu a3, sp, 0x130
    daddu t0, s4, zero
    jal func_00518E40
    daddu t1, zero, zero
    addiu s1, s1, 0x1
L0041C580:
    slt v0, s1, s5
    bnel v0, zero, L0041C538
    sll v0, s1, 6
    jal func_000D9530
    addiu a0, s0, 0x174
    ori at, zero, 0xCCC4
    daddu a0, s2, zero
    daddu t1, s5, zero
    addu a1, s0, at
    daddu a2, zero, zero
    addiu a3, zero, 0x105
    daddu t0, zero, zero
    jal func_005339B0
    daddu t2, zero, zero
L0041C5B8:
    lui v0, 0x1
    addu v0, s0, v0
    jal func_000D94E0
    lh s5, -0x14C0(v0)
    jal func_000D9520
    daddu s4, v0, zero
    lw s2, 0xD0(s0)
    blez s5, L0041C664
    daddu s3, v0, zero
    b L0041C62C
    daddu s1, zero, zero
L0041C5E4:
    ori at, zero, 0xE940
    addu v0, v0, s0
    addiu a0, sp, 0xF0
    daddu a1, s3, zero
    jal Matrix4_Multiply
    addu a2, v0, at
    sll v1, s1, 2
    lui v0, 0x1
    addu v1, s0, v1
    daddu a1, zero, zero
    addu v0, v1, v0
    daddu a2, s2, zero
    lw a0, -0x1EEC(v0)
    addiu a3, sp, 0xF0
    daddu t0, s4, zero
    jal func_00518E40
    daddu t1, zero, zero
    addiu s1, s1, 0x1
L0041C62C:
    slt v0, s1, s5
    bnel v0, zero, L0041C5E4
    sll v0, s1, 6
    jal func_000D9530
    addiu a0, s0, 0x18C
    ori at, zero, 0xE114
    daddu a0, s2, zero
    daddu t1, s5, zero
    addu a1, s0, at
    daddu a2, zero, zero
    addiu a3, zero, 0x105
    daddu t0, zero, zero
    jal func_005339B0
    daddu t2, zero, zero
L0041C664:
    lui v0, 0x1
    addu v0, s0, v0
    jal func_000D94E0
    lh s5, -0xA90(v0)
    jal func_000D9520
    daddu s4, v0, zero
    lw s2, 0xF0(s0)
    blez s5, L0041C710
    daddu s3, v0, zero
    b L0041C6D8
    daddu s1, zero, zero
L0041C690:
    ori at, zero, 0xF370
    addu v0, v0, s0
    addiu a0, sp, 0xB0
    daddu a1, s3, zero
    jal Matrix4_Multiply
    addu a2, v0, at
    sll v1, s1, 2
    lui v0, 0x1
    addu v1, s0, v1
    daddu a1, zero, zero
    addu v0, v1, v0
    daddu a2, s2, zero
    lw a0, -0x14BC(v0)
    addiu a3, sp, 0xB0
    daddu t0, s4, zero
    jal func_00518E40
    daddu t1, zero, zero
    addiu s1, s1, 0x1
L0041C6D8:
    slt v0, s1, s5
    bnel v0, zero, L0041C690
    sll v0, s1, 6
    jal func_000D9530
    addiu a0, s0, 0x1A4
    ori at, zero, 0xEB44
    daddu a0, s2, zero
    daddu t1, s5, zero
    addu a1, s0, at
    daddu a2, zero, zero
    addiu a3, zero, 0x105
    daddu t0, zero, zero
    jal func_005339B0
    daddu t2, zero, zero
L0041C710:
    lui v0, 0x1
    addu v0, s0, v0
    jal func_000D94E0
    lh s5, -0x60(v0)
    jal func_000D9520
    daddu s4, v0, zero
    lw s2, 0x110(s0)
    blez s5, L0041C7BC
    daddu s3, v0, zero
    b L0041C784
    daddu s1, zero, zero
L0041C73C:
    ori at, zero, 0xFDA0
    addu v0, v0, s0
    addiu a0, sp, 0x70
    daddu a1, s3, zero
    jal Matrix4_Multiply
    addu a2, v0, at
    sll v1, s1, 2
    lui v0, 0x1
    addu v1, s0, v1
    daddu a1, zero, zero
    addu v0, v1, v0
    daddu a2, s2, zero
    lw a0, -0xA8C(v0)
    addiu a3, sp, 0x70
    daddu t0, s4, zero
    jal func_00518E40
    daddu t1, zero, zero
    addiu s1, s1, 0x1
L0041C784:
    slt v0, s1, s5
    bnel v0, zero, L0041C73C
    sll v0, s1, 6
    jal func_000D9530
    addiu a0, s0, 0x1BC
    ori at, zero, 0xF574
    daddu a0, s2, zero
    addu a1, s0, at
    daddu t1, s5, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x105
    daddu t0, zero, zero
    jal func_005339B0
    daddu t2, zero, zero
L0041C7BC:
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x230
}
#pragma schedule on

