/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCC90(void);
extern "C" void func_000F98C0(void);
extern "C" void func_001192E0(void);
extern "C" void func_00119AD0(void);
extern "C" void func_0036D590(void);
extern "C" void func_0036D7A0(void);
extern "C" void func_0036E880(void);
extern "C" void func_0036E8F0(void);
extern "C" void func_00420340(void);
#pragma schedule off
extern "C" asm void func_0036E0E0(void) {
    addiu sp, sp, -0x170
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    jal func_00119AD0
    daddu a0, s1, zero
    daddu s0, v0, zero
    addiu v0, zero, 0x5
    bnel s0, v0, L0036E380
    addiu v0, zero, 0x4
    slti v0, s0, 0x2
    bnez v0, L0036E134
    sw zero, 0x150(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x2
    jal func_001192E0
    addiu a2, sp, 0x150
L0036E134:
    lw a1, 0x150(sp)
    jal func_000DCC90
    addiu a0, sp, 0x128
    slti v0, s0, 0x3
    bnez v0, L0036E15C
    sw zero, 0x14C(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001192E0
    addiu a2, sp, 0x14C
L0036E15C:
    lw a1, 0x14C(sp)
    jal func_000DCC90
    addiu a0, sp, 0x118
    slti v0, s0, 0x4
    bnez v0, L0036E184
    sw zero, 0x148(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x4
    jal func_001192E0
    addiu a2, sp, 0x148
L0036E184:
    lw a1, 0x148(sp)
    jal func_000DCC90
    addiu a0, sp, 0x108
    slti v0, s0, 0x5
    bnez v0, L0036E1AC
    sw zero, 0x144(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x5
    jal func_001192E0
    addiu a2, sp, 0x144
L0036E1AC:
    lw a1, 0x144(sp)
    jal func_000DCC90
    addiu a0, sp, 0xF8
    addiu a0, sp, 0xB8
    jal func_000F98C0
    addiu a1, sp, 0x128
    daddu a0, s2, zero
    addiu a1, sp, 0xB8
    jal func_0036E880
    addiu a2, sp, 0x16C
    addiu a0, sp, 0xB8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xA8
    jal func_000F98C0
    addiu a1, sp, 0x118
    daddu a0, s2, zero
    addiu a1, sp, 0xA8
    jal func_0036D590
    addiu a2, sp, 0x168
    addiu a0, sp, 0xA8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x98
    jal func_000F98C0
    addiu a1, sp, 0x108
    daddu a0, s2, zero
    addiu a1, sp, 0x98
    jal func_0036D7A0
    addiu a2, sp, 0x164
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x88
    jal func_000F98C0
    addiu a1, sp, 0xF8
    daddu a0, s2, zero
    addiu a1, sp, 0x88
    jal func_0036E8F0
    addiu a2, sp, 0x160
    addiu a0, sp, 0x88
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x76
    lw s0, 0x16C(sp)
    lw v0, 0x53C(v0)
    lw s2, 0x164(sp)
    lw s1, 0x168(sp)
    slt v0, s0, v0
    bnez v0, L0036E348
    lw s3, 0x160(sp)
    lui v0, 0x76
    lw v0, 0x540(v0)
    slt v0, v0, s0
    bnel v0, zero, L0036E34C
    addiu a0, sp, 0xF8
    lui v0, 0x76
    lw v0, 0x4E8(v0)
    slt v0, s1, v0
    bnez v0, L0036E348
    nop
    lui v0, 0x76
    lw v0, 0x4EC(v0)
    slt v0, v0, s1
    bnez v0, L0036E348
    nop
    lui v0, 0x76
    lw v0, 0x4F4(v0)
    slt v0, s2, v0
    bnez v0, L0036E348
    nop
    lui v0, 0x76
    lw v0, 0x4F8(v0)
    slt v0, v0, s2
    bnez v0, L0036E348
    nop
    lui v0, 0x76
    lw v0, 0x500(v0)
    slt v0, s3, v0
    bnez v0, L0036E348
    nop
    lui v0, 0x76
    lw v0, 0x504(v0)
    slt v0, v0, s3
    bnez v0, L0036E348
    nop
    jal func_00420340
    nop
    sll a0, s0, 6
    sll v1, s2, 2
    subu a2, a0, s0
    sll a0, s1, 3
    addu a1, a0, s1
    sll a0, a2, 2
    subu a2, a0, a2
    sll a0, a1, 2
    subu a0, a0, a1
    sll a1, a2, 2
    addu a1, v0, a1
    sll v0, a0, 2
    addu v0, a1, v0
    addu v0, v0, v1
    sw s3, 0x36A8(v0)
L0036E348:
    addiu a0, sp, 0xF8
L0036E34C:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x108
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x118
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x128
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0036E728
    daddu v0, zero, zero
L0036E380:
    bnel s0, v0, L0036E5C4
    addiu v0, zero, 0x1
    slti v0, s0, 0x2
    bnez v0, L0036E3A4
    sw zero, 0x140(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x2
    jal func_001192E0
    addiu a2, sp, 0x140
L0036E3A4:
    lw a1, 0x140(sp)
    jal func_000DCC90
    addiu a0, sp, 0xE8
    slti v0, s0, 0x3
    bnez v0, L0036E3CC
    sw zero, 0x13C(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x3
    jal func_001192E0
    addiu a2, sp, 0x13C
L0036E3CC:
    lw a1, 0x13C(sp)
    jal func_000DCC90
    addiu a0, sp, 0xD8
    slti v0, s0, 0x4
    bnez v0, L0036E3F4
    sw zero, 0x138(sp)
    daddu a0, s1, zero
    addiu a1, zero, 0x4
    jal func_001192E0
    addiu a2, sp, 0x138
L0036E3F4:
    lw a1, 0x138(sp)
    jal func_000DCC90
    addiu a0, sp, 0xC8
    jal func_00420340
    nop
    lw s3, 0x5468(v0)
    addiu v0, zero, 0x3
    beql s3, v0, L0036E42C
    addiu a0, sp, 0x78
    addiu v0, zero, 0x2
    beq s3, v0, L0036E428
    nop
    addiu s3, zero, 0x1
L0036E428:
    addiu a0, sp, 0x78
L0036E42C:
    jal func_000F98C0
    addiu a1, sp, 0xE8
    daddu a0, s2, zero
    addiu a1, sp, 0x78
    jal func_0036E880
    addiu a2, sp, 0x15C
    addiu a0, sp, 0x78
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x68
    jal func_000F98C0
    addiu a1, sp, 0xD8
    daddu a0, s2, zero
    addiu a1, sp, 0x68
    jal func_0036D590
    addiu a2, sp, 0x158
    addiu a0, sp, 0x68
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x58
    jal func_000F98C0
    addiu a1, sp, 0xC8
    daddu a0, s2, zero
    addiu a1, sp, 0x58
    jal func_0036D7A0
    addiu a2, sp, 0x154
    addiu a0, sp, 0x58
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x76
    lw s0, 0x15C(sp)
    lw v0, 0x53C(v0)
    lw s1, 0x158(sp)
    slt v0, s0, v0
    bnez v0, L0036E58C
    lw s2, 0x154(sp)
    lui v0, 0x76
    lw v0, 0x540(v0)
    slt v0, v0, s0
    bnez v0, L0036E58C
    nop
    lui v0, 0x76
    lw v0, 0x4E8(v0)
    slt v0, s1, v0
    bnez v0, L0036E58C
    nop
    lui v0, 0x76
    lw v0, 0x4EC(v0)
    slt v0, v0, s1
    bnez v0, L0036E58C
    nop
    lui v0, 0x76
    lw v0, 0x4F4(v0)
    slt v0, s2, v0
    bnez v0, L0036E58C
    nop
    lui v0, 0x76
    lw v0, 0x4F8(v0)
    slt v0, v0, s2
    bnez v0, L0036E58C
    nop
    lui v0, 0x76
    lw v0, 0x500(v0)
    slt v0, s3, v0
    bnez v0, L0036E58C
    nop
    lui v0, 0x76
    lw v0, 0x504(v0)
    slt v0, v0, s3
    bnez v0, L0036E58C
    nop
    jal func_00420340
    nop
    sll a0, s0, 6
    sll v1, s2, 2
    subu a2, a0, s0
    sll a0, s1, 3
    addu a1, a0, s1
    sll a0, a2, 2
    subu a2, a0, a2
    sll a0, a1, 2
    subu a0, a0, a1
    sll a1, a2, 2
    addu a1, v0, a1
    sll v0, a0, 2
    addu v0, a1, v0
    addu v0, v0, v1
    sw s3, 0x36A8(v0)
L0036E58C:
    jal func_00420340
    nop
    sw zero, 0x5468(v0)
    addiu a0, sp, 0xC8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xD8
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xE8
    jal func_000D2760
    addiu a1, zero, -0x1
    b L0036E728
    daddu v0, zero, zero
L0036E5C4:
    bnel s0, v0, L0036E728
    addiu v0, zero, -0x1
    jal func_00420340
    nop
    jal func_00420340
    lw s3, 0x369C(v0)
    bltz s3, L0036E5F0
    lw s2, 0x36A0(v0)
    slti at, s3, 0x7
    bnez at, L0036E5F8
    nop
L0036E5F0:
    b L0036E60C
    daddu s1, zero, zero
L0036E5F8:
    jal func_00420340
    nop
    sll v1, s3, 2
    addu v0, v0, v1
    lw s1, 0x3C94(v0)
L0036E60C:
    jal func_00420340
    nop
    lw s0, 0x5468(v0)
    addiu v0, zero, 0x3
    beq s0, v0, L0036E634
    nop
    addiu v0, zero, 0x2
    beq s0, v0, L0036E634
    nop
    addiu s0, zero, 0x1
L0036E634:
    lui v0, 0x76
    lw v0, 0x53C(v0)
    slt v0, s1, v0
    bnez v0, L0036E718
    nop
    lui v0, 0x76
    lw v0, 0x540(v0)
    slt v0, v0, s1
    bnez v0, L0036E718
    nop
    lui v0, 0x76
    lw v0, 0x4E8(v0)
    slt v0, s3, v0
    bnez v0, L0036E718
    nop
    lui v0, 0x76
    lw v0, 0x4EC(v0)
    slt v0, v0, s3
    bnez v0, L0036E718
    nop
    lui v0, 0x76
    lw v0, 0x4F4(v0)
    slt v0, s2, v0
    bnez v0, L0036E718
    nop
    lui v0, 0x76
    lw v0, 0x4F8(v0)
    slt v0, v0, s2
    bnez v0, L0036E718
    nop
    lui v0, 0x76
    lw v0, 0x500(v0)
    slt v0, s0, v0
    bnez v0, L0036E718
    nop
    lui v0, 0x76
    lw v0, 0x504(v0)
    slt v0, v0, s0
    bnez v0, L0036E718
    nop
    jal func_00420340
    nop
    sll a0, s1, 6
    sll v1, s2, 2
    subu a2, a0, s1
    sll a0, s3, 3
    addu a1, a0, s3
    sll a0, a2, 2
    subu a2, a0, a2
    sll a0, a1, 2
    subu a0, a0, a1
    sll a1, a2, 2
    addu a1, v0, a1
    sll v0, a0, 2
    addu v0, a1, v0
    addu v0, v0, v1
    sw s0, 0x36A8(v0)
L0036E718:
    jal func_00420340
    nop
    sw zero, 0x5468(v0)
    daddu v0, zero, zero
L0036E728:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x170
}
#pragma schedule on

