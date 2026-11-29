/* ASM FALLBACK: C attempts reached 166/193 words; FP register coloring in the quad setup did not reproduce */
#include "common.h"
extern "C" void func_000DA3B0(void);
extern "C" void func_000DAB50(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525710(void);
extern "C" void func_00525760(void);
extern "C" void func_00525A30(void);
extern "C" void func_00525EC0(void);
#pragma schedule off
extern "C" asm void func_0047E200(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lui a0, 0x89
    jal func_000DAB50
    addiu a0, a0, 0x7FE0
    jal func_00525660
    daddu a0, zero, zero
    daddu a0, zero, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_00525710
    daddu a3, zero, zero
    addiu s0, s0, 0x20
    daddu s3, zero, zero
L0047E24C:
    lbu v1, 0x154(s0)
    beql v1, zero, L0047E4DC
    addiu s3, s3, 0x1
    lbu v1, 0x155(s0)
    beqz v1, L0047E4D8
    nop
    daddu s1, zero, zero
    lbu v1, 0x154(s0)
L0047E26C:
    beql v1, zero, L0047E4CC
    addiu s1, s1, 0x1
    lbu v1, 0x155(s0)
    beqz v1, L0047E4C8
    nop
    lui a0, 0x89
    jal func_000DA3B0
    addiu a0, a0, 0x7FE0
    daddu a0, v0, zero
    jal func_005256E0
    daddu a1, s1, zero
    addiu a0, zero, 0x2
    jal func_00525760
    addiu a1, zero, 0x1
    b L0047E4B4
    daddu s2, zero, zero
L0047E2AC:
    beql s2, zero, L0047E2C4
    lbu v1, 0x155(s0)
    addiu v0, zero, 0x1
    beq s1, v0, L0047E4C0
    nop
    lbu v1, 0x155(s0)
L0047E2C4:
    sll a1, s2, 2
    addu a0, s0, a1
    addiu v0, zero, 0x2
    bne v1, v0, L0047E380
    addiu a0, a0, 0xF0
    lwc1 $f1, 0x0(a0)
    mtc1 zero, $f0
    lwc1 $f2, -0x777C(gp)
    adda.s $f0, $f1
    neg.s $f1, $f1
    madd.s $f1, $f2, $f1
    c.lt.s $f1, $f0
    bc1f L0047E300
    swc1 $f1, 0x0(a0)
    swc1 $f0, 0x0(a0)
L0047E300:
    lwc1 $f1, 0xF0(s0)
    lwc1 $f0, -0x7830(gp)
    c.lt.s $f1, $f0
    bc1fl L0047E320
    lwc1 $f1, 0x0(a0)
    sb zero, 0x155(s0)
    b L0047E4C0
    sb zero, 0x154(s0)
L0047E320:
    lui v0, 0x437F
    mtc1 v0, $f2
    lui v0, 0x4F00
    mul.s $f1, $f2, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L0047E354
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L0047E36C
    addiu v0, zero, -0x100
L0047E354:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
    addiu v0, zero, -0x100
L0047E36C:
    sw v0, 0xE4(s0)
    sw v0, 0xD0(s0)
    sw v0, 0xBC(s0)
    b L0047E3D8
    sw v0, 0xA8(s0)
L0047E380:
    lui v0, 0x8A
    lui v1, 0x437F
    addiu v0, v0, -0x8000
    addu a0, v0, a1
    lwc1 $f1, 0x0(a0)
    lui v0, 0x4F00
    mtc1 v1, $f2
    mtc1 v0, $f0
    nop
    mul.s $f1, $f2, $f1
    c.le.s $f0, $f1
    bc1tl L0047E3C4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L0047E3D8
    nop
L0047E3C4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L0047E3D8:
    addiu v1, zero, -0x100
    lui v0, 0x4248
    sw v1, 0xE4(s0)
    mtc1 v0, $f3
    sw v1, 0xD0(s0)
    sw v1, 0xBC(s0)
    sw v1, 0xA8(s0)
    lw v0, 0xE4(s0)
    or v1, v0, a0
    sw v1, 0xE4(s0)
    lw v0, 0xD0(s0)
    or v1, v0, v1
    sw v1, 0xD0(s0)
    lw v0, 0xBC(s0)
    or v1, v0, v1
    sw v1, 0xBC(s0)
    lw v0, 0xA8(s0)
    or v0, v0, v1
    bnez s2, L0047E43C
    sw v0, 0xA8(s0)
    bnez s1, L0047E43C
    nop
    lwc1 $f0, -0x791C(gp)
    b L0047E44C
    mul.s $f3, $f3, $f0
L0047E43C:
    beql s2, zero, L0047E450
    lui v1, 0x3F00
    lwc1 $f0, -0x76D0(gp)
    mul.s $f3, $f3, $f0
L0047E44C:
    lui v1, 0x3F00
L0047E450:
    sll v0, s2, 3
    mtc1 v1, $f0
    addu a3, s0, v0
    mul.s $f1, $f0, $f3
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    addiu a1, s0, 0xA0
    addiu a2, zero, 0x4
    lwc1 $f0, 0x0(a3)
    lwc1 $f2, 0x4(a3)
    mtc1 v0, $f12
    sub.s $f0, $f0, $f1
    sub.s $f2, $f2, $f1
    swc1 $f0, 0xA0(s0)
    swc1 $f2, 0xA4(s0)
    swc1 $f0, 0xB4(s0)
    add.s $f1, $f3, $f2
    add.s $f0, $f3, $f0
    swc1 $f1, 0xB8(s0)
    swc1 $f0, 0xC8(s0)
    swc1 $f2, 0xCC(s0)
    swc1 $f0, 0xDC(s0)
    jal func_00525A30
    swc1 $f1, 0xE0(s0)
    addiu s2, s2, 0x1
L0047E4B4:
    slti v0, s2, 0x14
    bnez v0, L0047E2AC
    nop
L0047E4C0:
    jal func_00525EC0
    nop
L0047E4C8:
    addiu s1, s1, 0x1
L0047E4CC:
    slti v1, s1, 0x2
    bnel v1, zero, L0047E26C
    lbu v1, 0x154(s0)
L0047E4D8:
    addiu s3, s3, 0x1
L0047E4DC:
    slti v1, s3, 0x20
    bnez v1, L0047E24C
    addiu s0, s0, 0x158
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

