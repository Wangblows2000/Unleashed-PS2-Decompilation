/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_002FB720(void);
extern "C" void func_002FB880(void);
extern "C" void func_00340820(void);
#pragma schedule off
extern "C" asm void func_00341F00(void) {
    addiu sp, sp, -0x180
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0xE0(sp)
    sw a1, 0xF0(sp)
    sw a2, 0x100(sp)
    swc1 $f12, 0x110(sp)
    swc1 $f13, 0x120(sp)
    swc1 $f14, 0x130(sp)
    swc1 $f15, 0x140(sp)
    sw a3, 0x150(sp)
    sw t0, 0x160(sp)
    addiu s7, sp, 0xB0
    sw zero, 0x0(s7)
    sw zero, 0x4(s7)
    addiu s6, sp, 0xA8
    sw zero, 0x0(s6)
    sw zero, 0x4(s6)
    lw v0, 0xE0(sp)
    addiu a0, v0, 0x20
    lw a1, 0xF0(sp)
    jal func_002FB720
    nop
    daddu fp, v0, zero
    addiu v0, zero, -0x1
    bne fp, v0, L00342060
    nop
    addiu v0, zero, -0x1
    sw v0, 0xD8(sp)
    lw v0, 0xAC(sp)
    beqz v0, L00341FF4
    nop
    lw s5, 0xAC(sp)
    ld v0, 0x0(s5)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s5)
    bnez v0, L00341FF4
    nop
    daddu a0, s5, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s5)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s5)
    bnez v0, L00341FF4
    nop
    daddu a0, s5, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00341FF4:
    lw v0, 0xB4(sp)
    beqz v0, L00342054
    nop
    lw s4, 0xB4(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s4)
    bnez v0, L00342054
    nop
    daddu a0, s4, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s4)
    bnez v0, L00342054
    nop
    daddu a0, s4, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342054:
    lw v0, 0xD8(sp)
    b L0034228C
    nop
L00342060:
    lw v0, 0xE0(sp)
    addiu v0, v0, 0x34
    sw v0, 0xC8(sp)
    lw v0, 0xC8(sp)
    sll v1, fp, 3
    lw v0, 0x0(v0)
    addu v0, v0, v1
    sw v0, 0xC4(sp)
    lw v0, 0xC4(sp)
    sw v0, 0xCC(sp)
    lw v0, 0xCC(sp)
    lw v0, 0x0(v0)
    sw v0, 0xC0(sp)
    lw v0, 0xC0(sp)
    sw v0, 0xBC(sp)
    lw a0, 0xBC(sp)
    lw a1, 0x100(sp)
    jal func_002FB880
    nop
    sw v0, 0xDC(sp)
    lw v1, 0xDC(sp)
    addiu v0, zero, -0x1
    bne v1, v0, L00342194
    nop
    addiu v0, zero, -0x1
    sw v0, 0xD4(sp)
    lw v0, 0xAC(sp)
    beqz v0, L00342128
    nop
    lw s3, 0xAC(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s3)
    bnez v0, L00342128
    nop
    daddu a0, s3, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s3)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s3)
    bnez v0, L00342128
    nop
    daddu a0, s3, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342128:
    lw v0, 0xB4(sp)
    beqz v0, L00342188
    nop
    lw s2, 0xB4(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s2)
    bnez v0, L00342188
    nop
    daddu a0, s2, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s2)
    bnez v0, L00342188
    nop
    daddu a0, s2, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342188:
    lw v0, 0xD4(sp)
    b L0034228C
    nop
L00342194:
    lw a0, 0xE0(sp)
    daddu a1, fp, zero
    lw a2, 0xDC(sp)
    lwc1 $f12, 0x110(sp)
    lwc1 $f13, 0x120(sp)
    lwc1 $f14, 0x130(sp)
    lwc1 $f15, 0x140(sp)
    lw a3, 0x150(sp)
    lw t0, 0x160(sp)
    daddu t1, zero, zero
    jal func_00340820
    nop
    sw v0, 0xD0(sp)
    lw v0, 0xAC(sp)
    beqz v0, L00342228
    nop
    lw s1, 0xAC(sp)
    ld v0, 0x0(s1)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s1)
    bnez v0, L00342228
    nop
    daddu a0, s1, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s1)
    bnez v0, L00342228
    nop
    daddu a0, s1, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342228:
    lw v0, 0xB4(sp)
    beqz v0, L00342288
    nop
    lw s0, 0xB4(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s0)
    bnez v0, L00342288
    nop
    daddu a0, s0, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s0)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s0)
    bnez v0, L00342288
    nop
    daddu a0, s0, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342288:
    lw v0, 0xD0(sp)
L0034228C:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    addiu sp, sp, 0x180
    jr ra
    nop
}
#pragma schedule on

