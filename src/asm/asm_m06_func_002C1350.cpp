/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E7FA0(void);
extern "C" void func_000E7FB0(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C1140(void);
extern "C" void func_002C1300(void);
extern "C" void func_002C1F60(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_002C1350(void) {
    addiu sp, sp, -0x50
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x190(a0)
    bnez v1, L002C1440
    daddu s1, a0, zero
    bnez a1, L002C13EC
    addiu s0, zero, -0x1
    lw v0, 0x18C(s1)
    beql v0, zero, L002C13D0
    addiu v0, zero, -0x1
    sw zero, 0x18C(s1)
    b L002C13FC
    addiu s0, zero, 0xD
L002C138C:
    jal func_00680488
    nop
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x4080
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    addiu s0, v0, 0xD
    addiu v0, zero, -0x1
L002C13D0:
    beq s0, v0, L002C138C
    nop
    lw v0, 0x198(s1)
    beq s0, v0, L002C138C
    nop
    b L002C1400
    daddu a0, s1, zero
L002C13EC:
    addiu v0, zero, 0x1
    bne a1, v0, L002C13FC
    nop
    addiu s0, zero, 0x11
L002C13FC:
    daddu a0, s1, zero
L002C1400:
    daddu a1, s0, zero
    jal func_002C0BE0
    daddu a2, zero, zero
    daddu a0, s1, zero
    daddu a1, zero, zero
    addiu a2, zero, 0x1E
    jal func_002C1F60
    addiu a3, zero, 0x1
    jal func_002C1300
    daddu a0, s1, zero
    addiu v1, zero, 0x1
    sw v1, 0x190(s1)
    lw v1, 0x194(s1)
    sw v1, 0x198(s1)
    b L002C154C
    sw s0, 0x194(s1)
L002C1440:
    bnez a1, L002C14C0
    addiu s0, zero, -0x1
    lw a0, 0x194(s1)
    addiu v1, zero, 0x11
    beql a0, v1, L002C14A4
    addiu v0, zero, -0x1
    b L002C1550
    ld ra, 0x20(sp)
L002C1460:
    jal func_00680488
    nop
    mtc1 v0, $f0
    lui v1, 0x3000
    cvt.s.w $f1, $f0
    lui v0, 0x4080
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    addiu s0, v0, 0xD
    addiu v0, zero, -0x1
L002C14A4:
    beq s0, v0, L002C1460
    nop
    lw v0, 0x198(s1)
    beq s0, v0, L002C1460
    nop
    b L002C14F8
    daddu a0, s1, zero
L002C14C0:
    addiu v1, zero, 0x1
    bne a1, v1, L002C14F4
    nop
    lw a0, 0x194(s1)
    slti v1, a0, 0xD
    bnez v1, L002C154C
    nop
    slti at, a0, 0x11
    bnel at, zero, L002C14F4
    addiu s0, zero, 0x11
    b L002C154C
    nop
    addiu s0, zero, 0x11
L002C14F4:
    daddu a0, s1, zero
L002C14F8:
    addiu a1, zero, 0x1
    addiu a2, zero, 0xA
    jal func_002C1F60
    daddu a3, zero, zero
    addiu v0, zero, 0x2
    sw s0, 0x30(sp)
    sw v0, 0x38(sp)
    addiu v0, zero, 0x3E8
    sw zero, 0x34(sp)
    sw v0, 0x3C(sp)
    sw zero, 0x40(sp)
    jal func_000E7FB0
    sw zero, 0x44(sp)
    jal func_000E7FA0
    daddu a0, v0, zero
    daddu a0, v0, zero
    jal func_002C1140
    addiu a1, sp, 0x30
    lw v1, 0x194(s1)
    sw v1, 0x198(s1)
    sw s0, 0x194(s1)
L002C154C:
    ld ra, 0x20(sp)
L002C1550:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

