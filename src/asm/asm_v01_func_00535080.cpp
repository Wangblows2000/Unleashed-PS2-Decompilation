/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00534E70(void);
extern "C" void func_00534F30(void);
extern "C" void func_00538ED0(void);
#pragma schedule off
extern "C" asm void func_00535080(void) {
    addiu sp, sp, -0xE0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, a0, zero
    sq s6, 0x70(sp)
    daddu s7, a1, zero
    sq s5, 0x60(sp)
    addiu a0, zero, 0x6D00
    sq s4, 0x50(sp)
    daddu s5, t0, zero
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a3, zero
    lhu v1, 0xA(a2)
    lui a3, 0x81
    lhu a1, 0x8(a2)
    addiu a3, a3, 0x7C20
    lhu s4, 0xC(a2)
    sq v1, 0xB0(sp)
    lhu v1, 0x1A(a2)
    andi a1, a1, 0xFF00
    lhu s3, 0xE(a2)
    dsll32 v1, v1, 22
    dsrl32 v1, v1, 26
    sw v1, 0xC0(sp)
    sll v1, v1, 3
    addu v1, a3, v1
    lbu s2, 0x0(v1)
    beq a1, a0, L00535208
    daddu s0, zero, zero
    addiu v1, zero, 0x6C00
    beql a1, v1, L0053520C
    addiu t0, zero, 0x10
    addiu v1, zero, 0x6B00
    beql a1, v1, L005351D4
    addiu a3, zero, 0x10
    addiu v1, zero, 0x6A00
    beq a1, v1, L005351D0
    nop
    addiu v1, zero, 0x6900
    beql a1, v1, L0053519C
    sd s0, 0x0(sp)
    addiu v1, zero, 0x6800
    beq a1, v1, L00535198
    nop
    addiu v1, zero, 0x6700
    beql a1, v1, L00535164
    addiu a2, zero, 0x2
    addiu v1, zero, 0x6600
    beq a1, v1, L00535160
    nop
    b L00535240
    lq v1, 0xB0(sp)
L00535160:
    addiu a2, zero, 0x2
L00535164:
    sd s0, 0x0(sp)
    daddu a0, fp, zero
    daddu a1, s7, zero
    addiu a3, zero, 0x10
    addiu t0, zero, 0x8
    daddu t1, a2, zero
    daddu t2, s5, zero
    daddu t3, s1, zero
    jal func_00534F30
    addiu s0, s0, 0x1
    addiu s5, s5, 0x100
    b L0053523C
    addiu s1, s1, 0x20
L00535198:
    sd s0, 0x0(sp)
L0053519C:
    daddu a0, fp, zero
    daddu a1, s7, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x20
    addiu t0, zero, 0x8
    addiu t1, zero, 0x2
    daddu t2, s5, zero
    daddu t3, s1, zero
    jal func_00534F30
    addiu s0, s0, 0x1
    addiu s5, s5, 0x100
    b L0053523C
    addiu s1, s1, 0x40
L005351D0:
    addiu a3, zero, 0x10
L005351D4:
    sd s0, 0x0(sp)
    daddu a0, fp, zero
    daddu a1, s7, zero
    addiu a2, zero, 0x2
    daddu t2, s5, zero
    daddu t0, a3, zero
    daddu t1, a3, zero
    daddu t3, s1, zero
    jal func_00534F30
    addiu s0, s0, 0x1
    addiu s5, s5, 0x200
    b L0053523C
    addiu s1, s1, 0x200
L00535208:
    addiu t0, zero, 0x10
L0053520C:
    sd s0, 0x0(sp)
    daddu a0, fp, zero
    daddu a1, s7, zero
    daddu a2, zero, zero
    addiu a3, zero, 0x20
    daddu t1, t0, zero
    daddu t2, s5, zero
    daddu t3, s1, zero
    jal func_00534F30
    addiu s0, s0, 0x1
    addiu s5, s5, 0x400
    addiu s1, s1, 0x400
L0053523C:
    lq v1, 0xB0(sp)
L00535240:
    beql v1, zero, L005352EC
    lw a2, 0xC0(sp)
    addiu v1, v1, 0x1
    beqz v1, L00535310
    daddu s6, zero, zero
    daddu a0, s2, zero
L00535258:
    daddu a1, s4, zero
    daddu a2, s3, zero
    addiu a3, sp, 0xDC
    jal func_00534E70
    addiu t0, sp, 0xD8
    sd s0, 0x0(sp)
    daddu t2, s5, zero
    lw a2, 0xC0(sp)
    daddu a0, fp, zero
    lw t0, 0xDC(sp)
    daddu a1, s7, zero
    lw t1, 0xD8(sp)
    daddu a3, s2, zero
    daddu t3, s1, zero
    jal func_00538ED0
    addiu s0, s0, 0x1
    mult a0, s4, s3
    addiu v1, zero, -0x10
    daddu s5, v0, zero
    mult a0, s2, a0
    srl s4, s4, 1
    srl a0, a0, 3
    addiu a0, a0, 0xF
    and v1, a0, v1
    beqz s4, L00535320
    addu s1, s1, v1
    srl s3, s3, 1
    beql s3, zero, L00535324
    ld ra, 0xA0(sp)
    lq v1, 0xB0(sp)
    addiu s6, s6, 0x1
    addiu v1, v1, 0x1
    sltu v1, s6, v1
    bnel v1, zero, L00535258
    daddu a0, s2, zero
    b L00535314
    lw a0, 0x0(s7)
L005352EC:
    daddu a0, fp, zero
    daddu a3, s2, zero
    daddu t0, s4, zero
    daddu t1, s3, zero
    daddu t2, s5, zero
    daddu t3, s1, zero
    daddu a1, s7, zero
    jal func_00538ED0
    sd s0, 0x0(sp)
L00535310:
    lw a0, 0x0(s7)
L00535314:
    ld v1, -0x20(a0)
    ori v1, v1, 0x8000
    sd v1, -0x20(a0)
L00535320:
    ld ra, 0xA0(sp)
L00535324:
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
    addiu sp, sp, 0xE0
}
#pragma schedule on

