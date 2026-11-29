/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0039A4B0(void);
extern "C" void func_0039B510(void);
extern "C" void func_0039B730(void);
extern "C" void func_0039B850(void);
#pragma schedule off
extern "C" asm void func_0039A1A0(void) {
    addiu sp, sp, -0xB0
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    daddu s7, a0, zero
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lh v0, 0x4(a2)
    mov.s $f20, $f12
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    c.lt.s $f20, $f0
    bc1f L0039A1FC
    daddu s5, a2, zero
    b L0039A21C
    mov.s $f20, $f0
L0039A1FC:
    lh v0, 0x6(s5)
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    c.lt.s $f0, $f20
    bc1f L0039A21C
    nop
    mov.s $f20, $f0
L0039A21C:
    daddu a2, a1, zero
    daddu a0, s7, zero
    jal func_0039A4B0
    daddu a1, s5, zero
    lw s4, 0xC(s7)
    lw s3, 0x10(s7)
    lw s2, 0x14(s7)
    lw s1, 0x18(s7)
    lw v1, 0xC(s5)
    lw s0, 0x1C(s7)
    lw s6, 0x20(s7)
    slt at, zero, v1
    lw s7, 0x24(s7)
    beqz at, L0039A280
    daddu fp, zero, zero
L0039A258:
    lw a0, 0x0(s4)
    addiu v1, zero, -0x1
    bnel a0, v1, L0039A3D8
    daddu a0, s4, zero
L0039A268:
    lw v1, 0xC(s5)
    addiu fp, fp, 0x1
    slt v1, fp, v1
    bnez v1, L0039A258
    addiu s4, s4, 0x40
    nop
L0039A280:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039A2B8
    daddu s4, zero, zero
L0039A290:
    lw a0, 0x0(s3)
    addiu v1, zero, -0x1
    bne a0, v1, L0039A3E8
    nop
L0039A2A0:
    lw v1, 0xC(s5)
    addiu s4, s4, 0x1
    slt v1, s4, v1
    bnez v1, L0039A290
    addiu s3, s3, 0x28
    nop
L0039A2B8:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039A2F0
    daddu s3, zero, zero
L0039A2C8:
    lw a0, 0x0(s2)
    addiu v1, zero, -0x1
    bne a0, v1, L0039A400
    nop
L0039A2D8:
    lw v1, 0xC(s5)
    addiu s3, s3, 0x1
    slt v1, s3, v1
    bnez v1, L0039A2C8
    addiu s2, s2, 0x28
    nop
L0039A2F0:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039A328
    daddu s2, zero, zero
L0039A300:
    lw a0, 0x0(s1)
    addiu v1, zero, -0x1
    bne a0, v1, L0039A418
    nop
L0039A310:
    lw v1, 0xC(s5)
    addiu s2, s2, 0x1
    slt v1, s2, v1
    bnez v1, L0039A300
    addiu s1, s1, 0x28
    nop
L0039A328:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039A360
    daddu s1, zero, zero
L0039A338:
    lw a0, 0x0(s0)
    addiu v1, zero, -0x1
    bne a0, v1, L0039A430
    nop
L0039A348:
    lw v1, 0xC(s5)
    addiu s1, s1, 0x1
    slt v1, s1, v1
    bnez v1, L0039A338
    addiu s0, s0, 0x28
    nop
L0039A360:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039A398
    daddu s0, zero, zero
L0039A370:
    lw a0, 0x0(s6)
    addiu v1, zero, -0x1
    bne a0, v1, L0039A448
    nop
L0039A380:
    lw v1, 0xC(s5)
    addiu s0, s0, 0x1
    slt v1, s0, v1
    bnez v1, L0039A370
    addiu s6, s6, 0x28
    nop
L0039A398:
    lw v1, 0xC(s5)
    slt at, zero, v1
    beqz at, L0039A3D0
    daddu s0, zero, zero
L0039A3A8:
    lw a0, 0x0(s7)
    addiu v1, zero, -0x1
    bne a0, v1, L0039A460
    nop
L0039A3B8:
    lw v1, 0xC(s5)
    addiu s0, s0, 0x1
    slt v1, s0, v1
    bnez v1, L0039A3A8
    addiu s7, s7, 0x28
    nop
L0039A3D0:
    b L0039A478
    nop
L0039A3D8:
    jal func_0039B510
    mov.s $f12, $f20
    b L0039A268
    nop
L0039A3E8:
    daddu a0, s3, zero
    jal func_0039B730
    mov.s $f12, $f20
    b L0039A2A0
    nop
    nop
L0039A400:
    daddu a0, s2, zero
    jal func_0039B730
    mov.s $f12, $f20
    b L0039A2D8
    nop
    nop
L0039A418:
    daddu a0, s1, zero
    jal func_0039B730
    mov.s $f12, $f20
    b L0039A310
    nop
    nop
L0039A430:
    daddu a0, s0, zero
    jal func_0039B850
    mov.s $f12, $f20
    b L0039A348
    nop
    nop
L0039A448:
    daddu a0, s6, zero
    jal func_0039B850
    mov.s $f12, $f20
    b L0039A380
    nop
    nop
L0039A460:
    daddu a0, s7, zero
    jal func_0039B850
    mov.s $f12, $f20
    b L0039A3B8
    nop
    nop
L0039A478:
    ld ra, 0xA0(sp)
    lq fp, 0x90(sp)
    lwc1 $f20, 0x0(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

