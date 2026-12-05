/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D6550(void);
extern "C" void func_005081D0(void);
extern "C" void func_0051ED40(void);
extern "C" void func_0051ED60(void);
extern "C" void func_0051F1D0(void);
extern "C" void func_0051F1E0(void);
extern "C" void func_00535E10(void);
extern "C" void func_00536000(void);
extern "C" void func_00538760(void);
extern "C" void func_005388B0(void);
extern "C" void func_00539240(void);
#pragma schedule off
extern "C" asm void func_00508250(void) {
    addiu sp, sp, -0x90
    addiu v0, zero, 0x1B
    sd ra, 0x70(sp)
    sq s1, 0x60(sp)
    sq s0, 0x50(sp)
    lw v1, 0x8(a1)
    beq v1, v0, L005082B0
    daddu s1, a1, zero
    addiu v0, zero, 0xA
    beql v1, v0, L005082B4
    addiu s0, zero, 0x10
    addiu v0, zero, 0x2
    beq v1, v0, L005082A4
    nop
    addiu v0, zero, 0x1
    beql v1, v0, L005082B4
    addiu s0, zero, 0x18
    beql v1, zero, L005082B4
    addiu s0, zero, 0x20
    b L005082B4
    nop
L005082A4:
    addiu s0, zero, 0x10
    b L005082B4
    nop
L005082B0:
    addiu s0, zero, 0x8
L005082B4:
    addiu v0, zero, 0x1B
    beql v1, v0, L00508328
    xori v0, s0, 0x18
    jal func_005081D0
    lhu a0, 0x4(s1)
    lhu a0, 0x6(s1)
    jal func_005081D0
    daddu v1, v0, zero
    daddu a0, v1, zero
    daddu a1, v0, zero
    daddu a2, s0, zero
    daddu a3, zero, zero
    jal func_00538760
    daddu t0, zero, zero
    jal func_0051F1D0
    addiu a0, v0, 0x2000
    addiu a0, v0, 0x1FFF
    addiu v1, zero, -0x2000
    sw v0, 0x0(s1)
    bnez v0, L00508324
    and a1, a0, v1
L00508308:
    nop
    nop
    nop
    nop
    nop
    b L00508308
    nop
L00508324:
    xori v0, s0, 0x18
L00508328:
    sd zero, 0x0(sp)
    sltu t1, zero, v0
    sd zero, 0x8(sp)
    sd zero, 0x10(sp)
    addiu v0, zero, 0x1
    sd v0, 0x18(sp)
    addiu a0, s1, 0x10
    sd zero, 0x20(sp)
    daddu t2, zero, zero
    sd v0, 0x28(sp)
    sd v0, 0x30(sp)
    sd zero, 0x38(sp)
    sd zero, 0x40(sp)
    lhu a3, 0x4(s1)
    lhu t0, 0x6(s1)
    lw a2, 0x8(s1)
    jal func_005388B0
    daddu t3, zero, zero
    jal func_0051ED40
    addiu a0, zero, 0x1
    daddu a0, v0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_000D6550
    daddu a3, zero, zero
    sw v0, 0x74(s1)
    daddu a2, v0, zero
    addiu a0, s1, 0x70
    jal func_0051ED60
    addiu a1, zero, 0x1
    lw v1, 0x70(s1)
    addiu v0, zero, 0x1B
    ld a2, 0x10(s1)
    ld a1, 0x18(s1)
    lw a3, 0x4(v1)
    ld a0, 0x20(s1)
    ld v1, 0x28(s1)
    sd a2, 0x10(a3)
    sd a1, 0x18(a3)
    sd a0, 0x20(a3)
    sd v1, 0x28(a3)
    lw v1, 0x70(s1)
    lhu a0, 0x4(s1)
    lw v1, 0x4(v1)
    sh a0, 0xC(v1)
    lw v1, 0x70(s1)
    lhu a0, 0x6(s1)
    lw v1, 0x4(v1)
    sh a0, 0xE(v1)
    lw v1, 0x8(s1)
    bnel v1, v0, L005084CC
    lw v0, 0x70(s1)
    lw v1, 0x70(s1)
    addiu v0, zero, 0x6400
    addiu a0, sp, 0x88
    lw s0, 0x4(v1)
    sh v0, 0x8(s0)
    lw a2, 0x44(s0)
    jal func_00535E10
    daddu a1, s0, zero
    lw a1, 0x34(s0)
    daddu a0, s0, zero
    lhu t0, 0x4A(s0)
    lhu t1, 0x48(s0)
    lw a2, 0x88(sp)
    lw a3, 0x8C(sp)
    jal func_00536000
    daddu t2, zero, zero
    lui v0, 0xFFF8
    ld a1, 0x18(s0)
    ori v0, v0, 0x1F
    ld a0, 0x18(s1)
    dsll32 v1, v0, 0
    ori v0, zero, 0xFFFF
    dsll a1, a1, 13
    dsll v0, v0, 16
    dsrl32 a1, a1, 18
    ori v0, v0, 0xFFFF
    or v0, v0, v1
    andi v1, a1, 0x3FFF
    and v0, a0, v0
    dsll32 v1, v1, 5
    or v0, v0, v1
    sd v0, 0x18(s1)
    addiu v1, zero, -0x79
    lbu a1, 0x1E(s0)
    addiu v0, zero, -0xE1
    lbu a0, 0x1E(s1)
    dsll32 a1, a1, 25
    and v1, a0, v1
    dsrl32 a0, a1, 28
    andi a0, a0, 0xF
    sll a0, a0, 3
    or v1, v1, a0
    sb v1, 0x1E(s1)
    lbu a0, 0x1F(s0)
    lbu v1, 0x1F(s1)
    dsll32 a0, a0, 24
    and v0, v1, v0
    dsrl32 v1, a0, 29
    andi v1, v1, 0x7
    sll v1, v1, 5
    or v0, v0, v1
    sb v0, 0x1F(s1)
    lw v0, 0x70(s1)
L005084CC:
    addiu a0, s1, 0x30
    lw s0, 0x4(v0)
    ld v0, 0x18(s0)
    lhu t1, 0xC(s0)
    lhu t2, 0xE(s0)
    sd v0, 0x80(sp)
    dsll v0, v0, 30
    lbu a1, 0x83(sp)
    dsrl32 v0, v0, 28
    lhu v1, 0x82(sp)
    dsll32 a2, v0, 0
    lhu v0, 0x80(sp)
    dsll32 a1, a1, 26
    dsll32 v1, v1, 22
    dsra32 a2, a2, 0
    dsrl32 a1, a1, 28
    dsrl32 a3, v1, 26
    andi v0, v0, 0x3FFF
    jal func_00539240
    sll t0, v0, 8
    lui v1, 0xFFF8
    ld a2, 0x18(s0)
    ori v1, v1, 0x1F
    ld a1, 0x68(s1)
    dsll32 a0, v1, 0
    ori v1, zero, 0xFFFF
    dsll a2, a2, 13
    dsll v1, v1, 16
    dsrl32 a2, a2, 18
    ori v1, v1, 0xFFFF
    or v1, v1, a0
    andi a0, a2, 0x3FFF
    and v1, a1, v1
    dsll32 a0, a0, 5
    addiu a2, zero, -0x79
    or v1, v1, a0
    addiu a1, zero, -0x81
    sd v1, 0x68(s1)
    addiu a0, zero, -0x20
    lbu t0, 0x1E(s0)
    addiu v1, zero, -0xE1
    lbu a3, 0x6E(s1)
    dsll32 t0, t0, 25
    and a2, a3, a2
    dsrl32 a3, t0, 28
    andi a3, a3, 0xF
    sll a3, a3, 3
    or a2, a2, a3
    sb a2, 0x6E(s1)
    lbu a3, 0x1E(s0)
    lbu a2, 0x6E(s1)
    dsll32 a3, a3, 24
    and a1, a2, a1
    dsrl32 a2, a3, 31
    andi a2, a2, 0x1
    sll a2, a2, 7
    or a1, a1, a2
    sb a1, 0x6E(s1)
    lbu a2, 0x1F(s0)
    lbu a1, 0x6F(s1)
    andi a2, a2, 0x1F
    and a0, a1, a0
    or a0, a0, a2
    sb a0, 0x6F(s1)
    lbu a1, 0x1F(s0)
    lbu a0, 0x6F(s1)
    dsll32 a1, a1, 24
    and v1, a0, v1
    dsrl32 a0, a1, 29
    andi a0, a0, 0x7
    sll a0, a0, 5
    or v1, v1, a0
    sb v1, 0x6F(s1)
    lw a0, 0x0(s1)
    beql a0, zero, L00508608
    ld ra, 0x70(sp)
    jal func_0051F1E0
    nop
    ld ra, 0x70(sp)
L00508608:
    lq s1, 0x60(sp)
    lq s0, 0x50(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

