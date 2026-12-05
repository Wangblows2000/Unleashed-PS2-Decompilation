/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001FDC70(void);
extern "C" void func_0020FDB0(void);
extern "C" void func_0020FDF0(void);
extern "C" void func_00210010(void);
extern "C" void func_002130D0(void);
extern "C" void func_00213140(void);
extern "C" void func_005484A0(void);
#pragma schedule off
extern "C" asm void func_0020F630(void) {
    addiu sp, sp, -0xA0
    lui v0, 0xF
    sd ra, 0x80(sp)
    ori v0, v0, 0x4240
    sq s6, 0x70(sp)
    mtc1 v0, $f0
    sq s5, 0x60(sp)
    addiu v1, zero, 0x1
    sq s4, 0x50(sp)
    lui v0, 0x8000
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s6, a2, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    sb v1, 0xDC(a0)
    lw s0, 0x14(a1)
    addiu v1, zero, -0x10
    lw a0, -0x5018(gp)
    sw v0, 0x98(sp)
    sll v0, s0, 1
    sw zero, 0x90(sp)
    addu v0, v0, s0
    sw zero, 0x94(sp)
    sll v0, v0, 4
    addiu a1, v0, 0x10
    and a1, a1, v1
    lw v0, 0xC(a0)
    lw v1, 0x18(a0)
    addu a2, v0, a1
    sltu at, v1, a2
    bnez at, L0020F6CC
    cvt.s.w $f20, $f0
    b L0020F6DC
    sw a2, 0xC(a0)
L0020F6CC:
    lw t9, 0x0(a0)
    lw t9, 0x1C(t9)
    jalr ra, t9
    nop
L0020F6DC:
    sw v0, 0x90(sp)
    daddu t0, zero, zero
    lui v0, 0x8000
    or v0, s0, v0
    sw v0, 0x98(sp)
    lw v0, 0x90(sp)
    sw v0, 0x9C(sp)
    lw a3, 0x14(s1)
    blez a3, L0020F7B0
    sw a3, 0x94(sp)
    b L0020F7A4
    addiu a2, s1, 0x10
L0020F70C:
    lw v1, 0x0(a2)
    addu a0, v0, t0
    sll a1, a0, 4
    lw v0, 0x90(sp)
    addu a0, v1, a1
    lwc1 $f0, 0x0(a0)
    addu v1, v0, a1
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
    lw v0, 0x90(sp)
    addu v0, v0, a1
    lwc1 $f0, 0x1C(v0)
    c.lt.s $f0, $f20
    bc1fl L0020F7A4
    addiu t0, t0, 0x1
    mov.s $f20, $f0
    addiu t0, t0, 0x1
L0020F7A4:
    slt v0, t0, a3
    bnel v0, zero, L0020F70C
    sll v0, t0, 1
L0020F7B0:
    lw v0, 0xD4(s4)
    b L0020F9E0
    addiu s3, v0, -0x1
L0020F7BC:
    addiu s2, zero, -0x1
    addu v1, v0, s3
    daddu s0, zero, zero
    lw v0, 0xD0(s4)
    sll s5, v1, 4
    lwc1 $f21, -0x7E54(gp)
    b L0020F810
    addu s1, v0, s5
L0020F7DC:
    lw v0, 0x90(sp)
    addu v1, v1, s0
    daddu a0, s4, zero
    sll v1, v1, 4
    daddu a2, s1, zero
    jal func_0020FDF0
    addu a1, v0, v1
    c.lt.s $f0, $f21
    bc1fl L0020F810
    addiu s0, s0, 0x1
    mov.s $f21, $f0
    daddu s2, s0, zero
    addiu s0, s0, 0x1
L0020F810:
    lw v0, 0x94(sp)
    slt v0, s0, v0
    bnel v0, zero, L0020F7DC
    sll v1, s0, 1
    bltzl s2, L0020F94C
    lw v0, 0xD0(s4)
    sll v0, s2, 1
    lw v1, 0x90(sp)
    addu a0, v0, s2
    sll s0, a0, 4
    lw v0, 0x28(s1)
    addu s2, v1, s0
    lw v1, 0x28(s2)
    beql v1, v0, L0020F868
    lwc1 $f0, 0x0(s2)
    daddu a0, s4, zero
    jal func_00213140
    daddu a1, s1, zero
    daddu a0, s4, zero
    jal func_002130D0
    daddu a1, s2, zero
    lwc1 $f0, 0x0(s2)
L0020F868:
    swc1 $f0, 0x0(s1)
    lwc1 $f0, 0x4(s2)
    swc1 $f0, 0x4(s1)
    lwc1 $f0, 0x8(s2)
    swc1 $f0, 0x8(s1)
    lwc1 $f0, 0xC(s2)
    swc1 $f0, 0xC(s1)
    lwc1 $f0, 0x10(s2)
    swc1 $f0, 0x10(s1)
    lwc1 $f0, 0x14(s2)
    swc1 $f0, 0x14(s1)
    lwc1 $f0, 0x18(s2)
    swc1 $f0, 0x18(s1)
    lwc1 $f0, 0x1C(s2)
    swc1 $f0, 0x1C(s1)
    lw v0, 0x20(s2)
    sw v0, 0x20(s1)
    lw v0, 0x24(s2)
    sw v0, 0x24(s1)
    lw v0, 0x28(s2)
    sw v0, 0x28(s1)
    lw v0, 0x2C(s2)
    sw v0, 0x2C(s1)
    lw v0, 0x94(sp)
    lw a0, 0x90(sp)
    addiu a1, v0, -0x1
    sll v0, a1, 1
    addu v1, a0, s0
    addu v0, v0, a1
    sw a1, 0x94(sp)
    sll v0, v0, 4
    addu a0, a0, v0
    lwc1 $f0, 0x0(a0)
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
    b L0020F9DC
    sw v0, 0x2C(v1)
L0020F94C:
    daddu a0, s4, zero
    jal func_00213140
    addu a1, v0, s5
    lw v0, 0xD4(s4)
    addiu v1, v0, -0x1
    sll v0, v1, 1
    sw v1, 0xD4(s4)
    addu v0, v0, v1
    lw v1, 0xD0(s4)
    sll v0, v0, 4
    addu a0, v1, v0
    lwc1 $f0, 0x0(a0)
    addu v1, v1, s5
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
L0020F9DC:
    addiu s3, s3, -0x1
L0020F9E0:
    bgezl s3, L0020F7BC
    sll v0, s3, 1
    b L0020FB7C
    daddu s1, zero, zero
L0020F9F0:
    lw v0, 0x90(sp)
    addu v1, v1, s1
    sll s2, v1, 4
    addu s0, v0, s2
    lwc1 $f0, 0x1C(s0)
    c.eq.s $f20, $f0
    bc1fl L0020FB7C
    addiu s1, s1, 0x1
    daddu a0, s4, zero
    jal func_00210010
    daddu a1, s0, zero
    bltzl v0, L0020FAC4
    lw v0, 0x90(sp)
    sll v1, v0, 1
    lw a0, 0xD0(s4)
    addu v0, v1, v0
    sll v0, v0, 4
    lw v1, 0x28(s0)
    addu s2, a0, v0
    lw v0, 0x28(s2)
    beql v1, v0, L0020FA64
    lwc1 $f0, 0x0(s0)
    daddu a0, s4, zero
    jal func_00213140
    daddu a1, s2, zero
    daddu a0, s4, zero
    jal func_002130D0
    daddu a1, s0, zero
    lwc1 $f0, 0x0(s0)
L0020FA64:
    swc1 $f0, 0x0(s2)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4(s2)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(s2)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0xC(s2)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x10(s2)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x14(s2)
    lwc1 $f0, 0x18(s0)
    swc1 $f0, 0x18(s2)
    lwc1 $f0, 0x1C(s0)
    swc1 $f0, 0x1C(s2)
    lw v0, 0x20(s0)
    sw v0, 0x20(s2)
    lw v0, 0x24(s0)
    sw v0, 0x24(s2)
    lw v0, 0x28(s0)
    sw v0, 0x28(s2)
    lw v0, 0x2C(s0)
    b L0020FB78
    sw v0, 0x2C(s2)
L0020FAC4:
    daddu a0, s4, zero
    jal func_002130D0
    addu a1, v0, s2
    lw v0, 0xD8(s4)
    lw a0, 0x90(sp)
    lw v1, 0xD4(s4)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    bne v1, v0, L0020FAF8
    addu s0, a0, s2
    addiu a0, s4, 0xD0
    jal func_005484A0
    addiu a1, zero, 0x30
L0020FAF8:
    lw a0, 0xD4(s4)
    addiu v1, a0, 0x1
    sll v0, a0, 1
    sw v1, 0xD4(s4)
    addu v0, v0, a0
    sll v1, v0, 4
    lw v0, 0xD0(s4)
    lwc1 $f0, 0x0(s0)
    addu v1, v0, v1
    swc1 $f0, 0x0(v1)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4(v1)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(v1)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0xC(v1)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x10(v1)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x14(v1)
    lwc1 $f0, 0x18(s0)
    swc1 $f0, 0x18(v1)
    lwc1 $f0, 0x1C(s0)
    swc1 $f0, 0x1C(v1)
    lw v0, 0x20(s0)
    sw v0, 0x20(v1)
    lw v0, 0x24(s0)
    sw v0, 0x24(v1)
    lw v0, 0x28(s0)
    sw v0, 0x28(v1)
    lw v0, 0x2C(s0)
    sw v0, 0x2C(v1)
L0020FB78:
    addiu s1, s1, 0x1
L0020FB7C:
    lw v0, 0x94(sp)
    slt v0, s1, v0
    bnel v0, zero, L0020F9F0
    sll v1, s1, 1
    lw v0, 0x14(s6)
    slt v0, zero, v0
    beql v0, zero, L0020FC6C
    lw v0, 0xD4(s4)
    lw s0, 0x10(s6)
    daddu a0, s4, zero
    jal func_00210010
    daddu a1, s0, zero
    addiu v1, zero, -0x1
    bne v0, v1, L0020FC68
    nop
    daddu a0, s4, zero
    jal func_002130D0
    daddu a1, s0, zero
    lw v0, 0xD8(s4)
    lw v1, 0xD4(s4)
    dsll32 v0, v0, 2
    dsrl32 v0, v0, 2
    bnel v1, v0, L0020FBEC
    lw a0, 0xD4(s4)
    addiu a0, s4, 0xD0
    jal func_005484A0
    addiu a1, zero, 0x30
    lw a0, 0xD4(s4)
L0020FBEC:
    addiu v1, a0, 0x1
    sll v0, a0, 1
    sw v1, 0xD4(s4)
    addu v0, v0, a0
    sll v1, v0, 4
    lw v0, 0xD0(s4)
    lwc1 $f0, 0x0(s0)
    addu v1, v0, v1
    swc1 $f0, 0x0(v1)
    lwc1 $f0, 0x4(s0)
    swc1 $f0, 0x4(v1)
    lwc1 $f0, 0x8(s0)
    swc1 $f0, 0x8(v1)
    lwc1 $f0, 0xC(s0)
    swc1 $f0, 0xC(v1)
    lwc1 $f0, 0x10(s0)
    swc1 $f0, 0x10(v1)
    lwc1 $f0, 0x14(s0)
    swc1 $f0, 0x14(v1)
    lwc1 $f0, 0x18(s0)
    swc1 $f0, 0x18(v1)
    lwc1 $f0, 0x1C(s0)
    swc1 $f0, 0x1C(v1)
    lw v0, 0x20(s0)
    sw v0, 0x20(v1)
    lw v0, 0x24(s0)
    sw v0, 0x24(v1)
    lw v0, 0x28(s0)
    sw v0, 0x28(v1)
    lw v0, 0x2C(s0)
    sw v0, 0x2C(v1)
L0020FC68:
    lw v0, 0xD4(s4)
L0020FC6C:
    b L0020FD64
    addiu s3, v0, -0x1
L0020FC74:
    daddu s2, zero, zero
    addu v0, v0, s3
    addiu s1, s3, -0x1
    b L0020FCBC
    sll s0, v0, 4
L0020FC88:
    sll v0, s1, 1
    addu v0, v0, s1
    daddu a0, s4, zero
    sll v0, v0, 4
    addu a2, v1, v0
    jal func_0020FDF0
    addu a1, v1, s0
    lwc1 $f1, -0x7EF8(gp)
    c.lt.s $f0, $f1
    bc1fl L0020FCBC
    addiu s1, s1, -0x1
    b L0020FCC4
    daddiu s2, zero, 0x1
L0020FCBC:
    bgezl s1, L0020FC88
    lw v1, 0xD0(s4)
L0020FCC4:
    beql s2, zero, L0020FD64
    addiu s3, s3, -0x1
    lw v0, 0xD0(s4)
    daddu a0, s4, zero
    jal func_00213140
    addu a1, v0, s0
    lw v0, 0xD4(s4)
    addiu v1, v0, -0x1
    sll v0, v1, 1
    sw v1, 0xD4(s4)
    addu v0, v0, v1
    lw v1, 0xD0(s4)
    sll v0, v0, 4
    addu a0, v1, v0
    lwc1 $f0, 0x0(a0)
    addu v1, v1, s0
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
    addiu s3, s3, -0x1
L0020FD64:
    bgtzl s3, L0020FC74
    sll v0, s3, 1
    jal func_0020FDB0
    lw a0, 0x9C(sp)
    addiu a0, sp, 0x90
    jal func_001FDC70
    daddu a1, zero, zero
    ld ra, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s6, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xA0
}
#pragma schedule on

