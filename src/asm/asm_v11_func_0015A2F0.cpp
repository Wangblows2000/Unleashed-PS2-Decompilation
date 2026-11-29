/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0011C860(void);
extern "C" void func_0067DAE8(void);
extern "C" void func_00680D18(void);
#pragma schedule off
extern "C" asm void func_0015A2F0(void) {
    addiu sp, sp, -0x50
    addiu v0, zero, 0x5C
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a2, 0x8(a0)
    daddu s0, a0, zero
    lb a0, 0x0(a2)
    bne a0, v0, L0015A85C
    nop
    addiu v1, a2, 0x1
    addiu a0, zero, 0x42
    sw v1, 0x8(s0)
    lb v0, 0x1(a2)
    beq v0, a0, L0015A724
    nop
    addiu a0, zero, 0x62
    beq v0, a0, L0015A724
    nop
    addiu a0, zero, 0x75
    beql v0, a0, L0015A690
    dsll32 s1, v0, 24
    addiu a0, zero, 0x6C
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x50
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x70
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x43
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x63
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x58
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x78
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x44
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x64
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x53
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x73
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x57
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x77
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x41
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x61
    beq v0, a0, L0015A68C
    nop
    addiu a0, zero, 0x76
    beql v0, a0, L0015A618
    addiu v0, v1, 0x1
    addiu a0, zero, 0x66
    beql v0, a0, L0015A5A4
    addiu v0, v1, 0x1
    addiu a0, zero, 0x72
    beql v0, a0, L0015A530
    addiu v0, v1, 0x1
    addiu a0, zero, 0x74
    beql v0, a0, L0015A4BC
    addiu v0, v1, 0x1
    addiu a0, zero, 0x6E
    beql v0, a0, L0015A448
    addiu v0, v1, 0x1
    b L0015A7C4
    lw v1, 0x8(s0)
L0015A448:
    sw v0, 0x8(s0)
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015A484
    lw a1, 0x1C(s0)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
    lw a1, 0x1C(s0)
L0015A484:
    addiu v1, zero, 0xA
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s0)
    sll a1, a1, 4
    lw a0, 0x14(s0)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s0)
    b L0015A924
    addiu v0, v0, -0x1
L0015A4BC:
    sw v0, 0x8(s0)
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015A4F8
    lw a1, 0x1C(s0)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
    lw a1, 0x1C(s0)
L0015A4F8:
    addiu v1, zero, 0x9
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s0)
    sll a1, a1, 4
    lw a0, 0x14(s0)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s0)
    b L0015A924
    addiu v0, v0, -0x1
L0015A530:
    sw v0, 0x8(s0)
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015A56C
    lw a1, 0x1C(s0)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
    lw a1, 0x1C(s0)
L0015A56C:
    addiu v1, zero, 0xD
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s0)
    sll a1, a1, 4
    lw a0, 0x14(s0)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s0)
    b L0015A924
    addiu v0, v0, -0x1
L0015A5A4:
    sw v0, 0x8(s0)
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015A5E0
    lw a1, 0x1C(s0)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
    lw a1, 0x1C(s0)
L0015A5E0:
    addiu v1, zero, 0xC
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s0)
    sll a1, a1, 4
    lw a0, 0x14(s0)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s0)
    b L0015A924
    addiu v0, v0, -0x1
L0015A618:
    sw v0, 0x8(s0)
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015A654
    lw a1, 0x1C(s0)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
    lw a1, 0x1C(s0)
L0015A654:
    addiu v1, zero, 0xB
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s0)
    sll a1, a1, 4
    lw a0, 0x14(s0)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s0)
    b L0015A924
    addiu v0, v0, -0x1
L0015A68C:
    dsll32 s1, v0, 24
L0015A690:
    lw v0, 0x8(s0)
    addiu v0, v0, 0x1
    sw v0, 0x8(s0)
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beqz at, L0015A6D0
    dsra32 s1, s1, 24
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
L0015A6D0:
    lw a2, 0x1C(s0)
    dsll32 a1, s1, 24
    addiu v1, zero, 0x106
    addiu v0, zero, -0x1
    dsra32 a1, a1, 24
    addiu a0, a2, 0x1
    sw a0, 0x1C(s0)
    sll a2, a2, 4
    lw a0, 0x14(s0)
    addu a0, a0, a2
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v0, 0x1C(s0)
    lw a0, 0x14(s0)
    addiu v0, v0, -0x1
    sll v1, v0, 4
    addu v1, v1, a0
    b L0015A924
    sw a1, 0x4(v1)
L0015A724:
    bnez a1, L0015A7C0
    nop
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015A764
    lw a1, 0x1C(s0)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
    lw a1, 0x1C(s0)
L0015A764:
    addiu v1, zero, 0x10C
    addiu v0, zero, -0x1
    addiu a0, a1, 0x1
    sw a0, 0x1C(s0)
    sll a1, a1, 4
    lw a0, 0x14(s0)
    addu a0, a0, a1
    sw v1, 0x0(a0)
    sw v0, 0x4(a0)
    sw v0, 0x8(a0)
    sw v0, 0xC(a0)
    lw v1, 0x8(s0)
    lw v0, 0x1C(s0)
    lw a0, 0x14(s0)
    lb a1, 0x0(v1)
    addiu v0, v0, -0x1
    sll v1, v0, 4
    addu v1, v1, a0
    sw a1, 0x4(v1)
    lw v1, 0x8(s0)
    addiu v1, v1, 0x1
    b L0015A924
    sw v1, 0x8(s0)
L0015A7C0:
    lw v1, 0x8(s0)
L0015A7C4:
    dsll32 s2, v0, 24
    addiu s1, zero, -0x1
    dsra32 s2, s2, 24
    addiu v0, zero, 0x102
    daddu s3, s1, zero
    addiu v1, v1, 0x1
    bne s2, v0, L0015A7F0
    sw v1, 0x8(s0)
    lw s3, 0x20(s0)
    addiu v0, s3, 0x1
    sw v0, 0x20(s0)
L0015A7F0:
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015A828
    lw a0, 0x1C(s0)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
    lw a0, 0x1C(s0)
L0015A828:
    addiu v0, zero, -0x1
    addiu v1, a0, 0x1
    sw v1, 0x1C(s0)
    sll a0, a0, 4
    lw v1, 0x14(s0)
    addu v1, v1, a0
    sw s2, 0x0(v1)
    sw v0, 0x4(v1)
    sw s3, 0x8(v1)
    sw s1, 0xC(v1)
    lw v0, 0x1C(s0)
    b L0015A924
    addiu v0, v0, -0x1
L0015A85C:
    jal func_0067DAE8
    nop
    bnel v0, zero, L0015A894
    lw v1, 0x8(s0)
    lw v1, 0x30(s0)
    beql v1, zero, L0015A888
    lw a0, 0x2C(s0)
    lui v0, 0x7B
    addiu v0, v0, -0x3320
    sw v0, 0x0(v1)
    lw a0, 0x2C(s0)
L0015A888:
    jal func_00680D18
    addiu a1, zero, -0x1
    lw v1, 0x8(s0)
L0015A894:
    addiu s1, zero, -0x1
    addiu v0, zero, 0x102
    daddu s3, s1, zero
    lb s2, 0x0(v1)
    addiu v1, v1, 0x1
    bne s2, v0, L0015A8BC
    sw v1, 0x8(s0)
    lw s3, 0x20(s0)
    addiu v0, s3, 0x1
    sw v0, 0x20(s0)
L0015A8BC:
    lw v0, 0x1C(s0)
    lw v1, 0x18(s0)
    addiu v0, v0, 0x1
    slt at, v1, v0
    beql at, zero, L0015A8F4
    lw a0, 0x1C(s0)
    sll v0, v1, 1
    sll a1, v1, 4
    sw v0, 0x18(s0)
    lw a0, 0x14(s0)
    jal func_0011C860
    sll a2, v1, 5
    sw v0, 0x14(s0)
    lw a0, 0x1C(s0)
L0015A8F4:
    addiu v0, zero, -0x1
    addiu v1, a0, 0x1
    sw v1, 0x1C(s0)
    sll a0, a0, 4
    lw v1, 0x14(s0)
    addu v1, v1, a0
    sw s2, 0x0(v1)
    sw v0, 0x4(v1)
    sw s3, 0x8(v1)
    sw s1, 0xC(v1)
    lw v0, 0x1C(s0)
    addiu v0, v0, -0x1
L0015A924:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

