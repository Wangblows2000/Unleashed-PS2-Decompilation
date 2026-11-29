/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_0024F090(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_003D3A20(void) {
    addiu sp, sp, -0x90
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    beqz a2, L003D3A54
    swc1 $f20, 0x0(sp)
    jal func_0024F090
    nop
L003D3A54:
    lw v1, -0x4A30(gp)
    daddu s1, zero, zero
    b L003D3B90
    addiu s2, v1, 0x50
    lbu v1, 0x1C8(s2)
L003D3A68:
    bnel v1, zero, L003D3B8C
    addiu s1, s1, 0x1
    blezl s4, L003D3BA0
    ld ra, 0x60(sp)
    addiu v0, zero, 0x3
    addiu s4, s4, -0x1
    sb v0, 0x1C8(s2)
    addiu v1, zero, 0x1
    lui v0, 0x4120
    sb v1, 0x1C9(s2)
    addiu a0, sp, 0x80
    sw v0, 0x1C4(s2)
    addiu a1, s2, 0x160
    daddu a2, s3, zero
    jal func_000DB420
    sw zero, 0x1C0(s2)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_00680488
    sw v0, 0x8C(sp)
    mtc1 v0, $f0
    lui a0, 0x3000
    cvt.s.w $f1, $f0
    lui v1, 0x4080
    lui v0, 0x4000
    mtc1 a0, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    jal func_00680488
    sub.s $f20, $f1, $f0
    mtc1 v0, $f0
    lui a1, 0x3000
    cvt.s.w $f1, $f0
    lui a0, 0x4080
    lui v1, 0x4000
    lui v0, 0x40B0
    daddu s0, zero, zero
    mtc1 a1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 a0, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x170(s2)
    sw v0, 0x174(s2)
    swc1 $f20, 0x178(s2)
L003D3B3C:
    lui v0, 0x89
    sll v1, s0, 2
    addiu v0, v0, 0x1300
    addiu a0, sp, 0x70
    addu v0, v0, v1
    addiu a2, s2, 0x160
    lwc1 $f0, 0x0(v0)
    addu v1, s2, v1
    sll v0, s0, 4
    addu a1, s2, v0
    jal func_000DB420
    swc1 $f0, 0x180(v1)
    lui v1, 0x85
    addiu s0, s0, 0x1
    addiu v1, v1, -0x5D40
    sw v1, 0x7C(sp)
    slti v1, s0, 0x10
    bnez v1, L003D3B3C
    nop
    addiu s1, s1, 0x1
L003D3B8C:
    addiu s2, s2, 0x1D0
L003D3B90:
    slti v1, s1, 0x20
    bnel v1, zero, L003D3A68
    lbu v1, 0x1C8(s2)
    ld ra, 0x60(sp)
L003D3BA0:
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

