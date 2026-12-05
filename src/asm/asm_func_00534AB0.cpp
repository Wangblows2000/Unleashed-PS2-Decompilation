/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_00534E70(void);
extern "C" void func_00534F30(void);
extern "C" void func_00538C00(void);
#pragma schedule off
extern "C" asm void func_00534AB0(void) {
    addiu sp, sp, -0x120
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    daddu s7, a0, zero
    sq s5, 0x60(sp)
    daddu s6, a1, zero
    sq s4, 0x50(sp)
    addiu a0, zero, 0x6D00
    sq s3, 0x40(sp)
    daddu s5, t0, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    lhu v1, 0xA(a2)
    lui a3, 0x81
    lhu a1, 0x8(a2)
    addiu a3, a3, 0x7C20
    lhu s4, 0xC(a2)
    daddu s0, zero, zero
    sq v1, 0xF0(sp)
    lhu v1, 0x1A(a2)
    andi a1, a1, 0xFF00
    lhu s3, 0xE(a2)
    dsll32 v1, v1, 22
    dsrl32 v1, v1, 26
    sw v1, 0x100(sp)
    sll v1, v1, 3
    addu a2, a3, v1
    lbu v1, 0x1(a2)
    lbu s2, 0x0(a2)
    sq v1, 0xE0(sp)
    lbu v1, 0x2(a2)
    sq v1, 0xD0(sp)
    lhu v1, 0x4(a2)
    sq v1, 0xC0(sp)
    lhu v1, 0x6(a2)
    beq a1, a0, L00534C58
    sq v1, 0xB0(sp)
    addiu v1, zero, 0x6C00
    beql a1, v1, L00534C5C
    addiu t0, zero, 0x10
    addiu v1, zero, 0x6B00
    beql a1, v1, L00534C24
    addiu a3, zero, 0x10
    addiu v1, zero, 0x6A00
    beq a1, v1, L00534C20
    nop
    addiu v1, zero, 0x6900
    beql a1, v1, L00534BEC
    sd s0, 0x0(sp)
    addiu v1, zero, 0x6800
    beq a1, v1, L00534BE8
    nop
    addiu v1, zero, 0x6700
    beql a1, v1, L00534BB4
    addiu a2, zero, 0x2
    addiu v1, zero, 0x6600
    beq a1, v1, L00534BB0
    nop
    b L00534C90
    lq v1, 0xF0(sp)
L00534BB0:
    addiu a2, zero, 0x2
L00534BB4:
    sd s0, 0x0(sp)
    daddu a0, s7, zero
    daddu a1, s6, zero
    addiu a3, zero, 0x10
    addiu t0, zero, 0x8
    daddu t1, a2, zero
    daddu t2, s5, zero
    daddu t3, s1, zero
    jal func_00534F30
    addiu s0, s0, 0x1
    addiu s5, s5, 0x100
    b L00534C8C
    addiu s1, s1, 0x20
L00534BE8:
    sd s0, 0x0(sp)
L00534BEC:
    daddu a0, s7, zero
    daddu a1, s6, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x20
    addiu t0, zero, 0x8
    addiu t1, zero, 0x2
    daddu t2, s5, zero
    daddu t3, s1, zero
    jal func_00534F30
    addiu s0, s0, 0x1
    addiu s5, s5, 0x100
    b L00534C8C
    addiu s1, s1, 0x40
L00534C20:
    addiu a3, zero, 0x10
L00534C24:
    sd s0, 0x0(sp)
    daddu a0, s7, zero
    daddu a1, s6, zero
    addiu a2, zero, 0x2
    daddu t2, s5, zero
    daddu t0, a3, zero
    daddu t1, a3, zero
    daddu t3, s1, zero
    jal func_00534F30
    addiu s0, s0, 0x1
    addiu s5, s5, 0x200
    b L00534C8C
    addiu s1, s1, 0x200
L00534C58:
    addiu t0, zero, 0x10
L00534C5C:
    sd s0, 0x0(sp)
    daddu a0, s7, zero
    daddu a1, s6, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x20
    daddu t1, t0, zero
    daddu t2, s5, zero
    daddu t3, s1, zero
    jal func_00534F30
    addiu s0, s0, 0x1
    addiu s5, s5, 0x400
    addiu s1, s1, 0x400
L00534C8C:
    lq v1, 0xF0(sp)
L00534C90:
    beql v1, zero, L00534DB0
    lq v0, 0xC0(sp)
    addiu v1, v1, 0x1
    beqz v1, L00534E2C
    daddu fp, zero, zero
    lq v0, 0xC0(sp)
L00534CA8:
    sltu at, s4, v0
    bnez at, L00534D18
    nop
    lq v0, 0xB0(sp)
    sltu at, s3, v0
    bnez at, L00534D18
    nop
    lq v0, 0xE0(sp)
    addiu a0, zero, 0x20
    addiu a3, sp, 0x11C
    addiu t0, sp, 0x118
    srlv a1, s4, v0
    lq v0, 0xD0(sp)
    jal func_00534E70
    srlv a2, s3, v0
    sd s0, 0x0(sp)
    daddu t2, s5, zero
    lw t0, 0x11C(sp)
    daddu a0, s7, zero
    lw t1, 0x118(sp)
    daddu a1, s6, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x20
    daddu t3, s1, zero
    jal func_00538C00
    addiu s0, s0, 0x1
    b L00534D60
    daddu s5, v0, zero
L00534D18:
    daddu a0, s2, zero
    daddu a1, s4, zero
    daddu a2, s3, zero
    addiu a3, sp, 0x11C
    jal func_00534E70
    addiu t0, sp, 0x118
    sd s0, 0x0(sp)
    daddu t2, s5, zero
    lw a2, 0x100(sp)
    daddu a0, s7, zero
    lw t0, 0x11C(sp)
    daddu a1, s6, zero
    lw t1, 0x118(sp)
    daddu a3, s2, zero
    daddu t3, s1, zero
    jal func_00538C00
    addiu s0, s0, 0x1
    daddu s5, v0, zero
L00534D60:
    addiu v1, zero, -0x10
    mult a0, s4, s3
    mult a0, s2, a0
    srl s4, s4, 1
    srl a0, a0, 3
    addiu a0, a0, 0xF
    and v1, a0, v1
    beqz s4, L00534E3C
    addu s1, s1, v1
    srl s3, s3, 1
    beql s3, zero, L00534E40
    ld ra, 0xA0(sp)
    lq v1, 0xF0(sp)
    addiu fp, fp, 0x1
    addiu v1, v1, 0x1
    sltu v1, fp, v1
    bnel v1, zero, L00534CA8
    lq v0, 0xC0(sp)
    b L00534E30
    lw a0, 0x0(s6)
L00534DB0:
    sltu at, s4, v0
    bnel at, zero, L00534E08
    lw a2, 0x100(sp)
    lq v0, 0xB0(sp)
    sltu at, s3, v0
    bnez at, L00534E04
    nop
    lq v0, 0xE0(sp)
    daddu a0, s7, zero
    daddu t2, s5, zero
    daddu t3, s1, zero
    daddu a1, s6, zero
    daddu a2, zero, zero
    srlv t0, s4, v0
    addiu a3, zero, 0x20
    lq v0, 0xD0(sp)
    sd s0, 0x0(sp)
    jal func_00538C00
    srlv t1, s3, v0
    b L00534E2C
    nop
L00534E04:
    lw a2, 0x100(sp)
L00534E08:
    daddu a0, s7, zero
    daddu a3, s2, zero
    daddu t0, s4, zero
    daddu t1, s3, zero
    daddu t2, s5, zero
    daddu t3, s1, zero
    daddu a1, s6, zero
    jal func_00538C00
    sd s0, 0x0(sp)
L00534E2C:
    lw a0, 0x0(s6)
L00534E30:
    ld v1, -0x20(a0)
    ori v1, v1, 0x8000
    sd v1, -0x20(a0)
L00534E3C:
    ld ra, 0xA0(sp)
L00534E40:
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
    addiu sp, sp, 0x120
}
#pragma schedule on

