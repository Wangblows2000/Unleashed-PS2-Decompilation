/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00516F90(void);
extern "C" void func_00517A20(void);
extern "C" void func_00517B50(void);
extern "C" void func_00517C80(void);
extern "C" void func_00518EE0(void);
extern "C" void func_00519600(void);
extern "C" void func_00519F50(void);
extern "C" void func_0051A130(void);
extern "C" void func_0051A310(void);
#pragma schedule off
extern "C" asm void func_0051D070(void) {
    addiu sp, sp, -0x100
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    daddu fp, a2, zero
    sq s6, 0x70(sp)
    daddu s7, a0, zero
    sq s5, 0x60(sp)
    daddu s6, t1, zero
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw s5, 0x100(sp)
    lw a0, 0x0(t3)
    lwc1 $f0, 0xC(t3)
    lw s3, 0x108(sp)
    daddu s0, t2, zero
    mov.s $f20, $f12
    sw a3, 0xCC(sp)
    swc1 $f0, 0x0(a3)
    andi v0, a0, 0xF00
    lwc1 $f0, 0x10(t3)
    sw v0, 0xB0(sp)
    andi v0, a0, 0x2
    sw t0, 0xC8(sp)
    swc1 $f0, 0x4(a3)
    lwc1 $f0, 0x14(t3)
    swc1 $f0, 0x8(a3)
    lwc1 $f0, 0x24(t3)
    swc1 $f0, 0x0(t0)
    lwc1 $f0, 0x28(t3)
    swc1 $f0, 0x4(t0)
    lwc1 $f0, 0x2C(t3)
    beqz v0, L0051D14C
    swc1 $f0, 0x8(t0)
    sw zero, 0xF8(sp)
    lui v0, 0x3F80
    sw zero, 0xF4(sp)
    mtc1 zero, $f1
    sw zero, 0xF0(sp)
    mtc1 v0, $f0
    sw zero, 0x0(s6)
    sw zero, 0x4(s6)
    sw zero, 0x8(s6)
    beqz s0, L0051D1F8
    sw v0, 0xC(s6)
    swc1 $f1, 0x0(s0)
    swc1 $f1, 0x4(s0)
    swc1 $f1, 0x8(s0)
    b L0051D1F8
    swc1 $f0, 0xC(s0)
L0051D14C:
    lw v1, 0x18(t3)
    lui v0, 0x1
    ori v0, v0, 0xC000
    and v0, a0, v0
    beqz v0, L0051D170
    sw v1, 0xF0(sp)
    sw zero, 0xF4(sp)
    b L0051D180
    sw zero, 0xF8(sp)
L0051D170:
    lw v0, 0x1C(t3)
    sw v0, 0xF4(sp)
    lw v0, 0x20(t3)
    sw v0, 0xF8(sp)
L0051D180:
    lw v0, 0xB0(sp)
    addiu v1, zero, 0x400
    beql v0, v1, L0051D1BC
    lw a1, 0xF0(sp)
    addiu v1, zero, 0x100
    beql v0, v1, L0051D1A4
    lw a1, 0xF0(sp)
    b L0051D1D4
    lw a1, 0xF0(sp)
L0051D1A4:
    lw a2, 0xF4(sp)
    lw a3, 0xF8(sp)
    jal func_00517B50
    daddu a0, s6, zero
    b L0051D1E4
    nop
L0051D1BC:
    lw a2, 0xF4(sp)
    lw a3, 0xF8(sp)
    jal func_00517C80
    daddu a0, s6, zero
    b L0051D1E4
    nop
L0051D1D4:
    lw a2, 0xF4(sp)
    lw a3, 0xF8(sp)
    jal func_00517A20
    daddu a0, s6, zero
L0051D1E4:
    beql s0, zero, L0051D1FC
    sw zero, 0x0(s7)
    daddu a0, s0, zero
    jal func_00516F90
    daddu a1, s6, zero
L0051D1F8:
    sw zero, 0x0(s7)
L0051D1FC:
    lw s2, 0x110(sp)
    sw zero, 0x0(s4)
    sw zero, 0x0(fp)
    lw v1, 0xC(s3)
    lw v0, 0x110(sp)
    slt at, v0, v1
    beqz at, L0051D3C0
    nop
    sll v1, v0, 2
    addu v0, v1, v0
    sll s0, v0, 3
L0051D228:
    lw v0, 0x10(s3)
    addu s1, v0, s0
    lw v0, 0x8(s1)
    slt at, s5, v0
    beqz at, L0051D248
    nop
    b L0051D3C0
    sw s2, 0x110(sp)
L0051D248:
    bne v0, s5, L0051D3A8
    nop
    lw v0, 0x0(s1)
    beqz v0, L0051D3A8
    nop
    lwc1 $f0, 0xC(s1)
    c.le.s $f0, $f20
    bc1f L0051D3A8
    nop
    lwc1 $f0, 0x10(s1)
    c.le.s $f20, $f0
    bc1f L0051D3A8
    nop
    lw a1, 0x4(s1)
    lwc1 $f12, 0x14(s1)
    lwc1 $f13, 0x18(s1)
    addiu a0, sp, 0xFC
    jal func_00518EE0
    mov.s $f14, $f20
    beqz v0, L0051D3A8
    nop
    lw v1, 0x0(s1)
    andi v0, v1, 0x7800
    beqz v0, L0051D2D8
    nop
    lwc1 $f12, 0xFC(sp)
    lw a3, 0xB0(sp)
    daddu a0, s1, zero
    addiu a1, sp, 0xF0
    jal func_00519600
    daddu a2, s6, zero
    lw v1, 0x0(s4)
    or v0, v1, v0
    b L0051D3A8
    sw v0, 0x0(s4)
    nop
L0051D2D8:
    andi v0, v1, 0x700
    beqz v0, L0051D308
    nop
    lwc1 $f12, 0xFC(sp)
    lw a1, 0xCC(sp)
    jal func_00519F50
    daddu a0, s1, zero
    lw v1, 0x0(s7)
    or v0, v1, v0
    b L0051D3A8
    sw v0, 0x0(s7)
    nop
L0051D308:
    lui v0, 0x3
    ori v0, v0, 0x8000
    and v0, v1, v0
    beqz v0, L0051D340
    nop
    lwc1 $f12, 0xFC(sp)
    lw a1, 0xC8(sp)
    jal func_0051A130
    daddu a0, s1, zero
    lw v1, 0x0(fp)
    or v0, v1, v0
    b L0051D3A8
    sw v0, 0x0(fp)
    nop
L0051D340:
    lui v0, 0xC
    and v0, v1, v0
    beqz v0, L0051D3A8
    nop
    lwc1 $f12, 0xFC(sp)
    daddu a1, s1, zero
    jal func_0051A310
    addiu a0, sp, 0xD0
    beqz v0, L0051D3A8
    nop
    sw s5, 0xD0(sp)
    swc1 $f20, 0xD4(sp)
    sw s3, 0xDC(sp)
    addiu a0, sp, 0xD0
    sw s2, 0xE0(sp)
    lw a1, 0x10(s3)
    lw v1, -0x4320(gp)
    lw v0, -0x40D8(gp)
    addu a2, a1, s0
    lw a1, 0x0(a2)
    sw a1, 0xE4(sp)
    lw a1, 0x4(a2)
    sw a1, 0xE8(sp)
    jalr ra, v0
    sw v1, 0xEC(sp)
    nop
L0051D3A8:
    lw v0, 0xC(s3)
    addiu s2, s2, 0x1
    slt v0, s2, v0
    bnez v0, L0051D228
    addiu s0, s0, 0x28
    nop
L0051D3C0:
    lw v1, 0x0(s4)
    addiu v0, zero, 0x1
    bnel v1, v0, L0051D438
    lw v0, 0x110(sp)
    lw v0, 0xB0(sp)
    addiu v1, zero, 0x400
    beql v0, v1, L0051D40C
    lw a1, 0xF0(sp)
    addiu v1, zero, 0x100
    beql v0, v1, L0051D3F4
    lw a1, 0xF0(sp)
    b L0051D424
    lw a1, 0xF0(sp)
L0051D3F4:
    lw a2, 0xF4(sp)
    lw a3, 0xF8(sp)
    jal func_00517B50
    daddu a0, s6, zero
    b L0051D434
    nop
L0051D40C:
    lw a2, 0xF4(sp)
    lw a3, 0xF8(sp)
    jal func_00517C80
    daddu a0, s6, zero
    b L0051D434
    nop
L0051D424:
    lw a2, 0xF4(sp)
    lw a3, 0xF8(sp)
    jal func_00517A20
    daddu a0, s6, zero
L0051D434:
    lw v0, 0x110(sp)
L0051D438:
    lwc1 $f20, 0x0(sp)
    ld ra, 0xA0(sp)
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
    addiu sp, sp, 0x100
}
#pragma schedule on

