/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DA1A0(void);
extern "C" void func_000DA330(void);
extern "C" void func_000DAC00(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_000FDA10(void);
extern "C" void func_002C5C30(void);
extern "C" void func_0047E560(void);
extern "C" void func_0047E720(void);
extern "C" void func_00516E00(void);
extern "C" void func_00518920(void);
extern "C" void func_005189C0(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_0047DD80(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a0, 0x2B4C(a0)
    bnel a0, zero, L0047DDE0
    addiu v1, zero, 0x1
    addiu a0, s2, 0x2B20
    addiu a1, zero, 0x12A2
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    lw v1, 0x2B4C(s2)
    addiu v1, v1, 0x1
    b L0047E1C8
    sw v1, 0x2B4C(s2)
L0047DDE0:
    bnel a0, v1, L0047DE80
    addiu v1, zero, 0x2
    jal func_000FD610
    addiu a0, s2, 0x2B20
    beql v0, zero, L0047DE14
    daddu v1, zero, zero
    jal func_000FD720
    addiu a0, s2, 0x2B20
    beqz v0, L0047DE10
    nop
    b L0047DE14
    daddiu v1, zero, 0x1
L0047DE10:
    daddu v1, zero, zero
L0047DE14:
    beql v1, zero, L0047E1CC
    ld ra, 0x50(sp)
    lui a0, 0x89
    addiu a1, zero, 0x2
    jal func_000DA1A0
    addiu a0, a0, 0x7FE0
    daddu s0, zero, zero
    addiu a0, s2, 0x2B20
L0047DE34:
    jal func_000FDA10
    daddu a1, s0, zero
    lw a2, 0x14(v0)
    lui a0, 0x89
    addiu a0, a0, 0x7FE0
    daddu a1, s0, zero
    jal func_000DA330
    daddu a3, zero, zero
    addiu s0, s0, 0x1
    slti v0, s0, 0x2
    bnel v0, zero, L0047DE34
    addiu a0, s2, 0x2B20
    lui a0, 0x89
    jal func_000DAC00
    addiu a0, a0, 0x7FE0
    lw v1, 0x2B4C(s2)
    addiu v1, v1, 0x1
    b L0047E1C8
    sw v1, 0x2B4C(s2)
L0047DE80:
    bne a0, v1, L0047E1C8
    nop
    lbu v1, -0x475C(gp)
    beqz v1, L0047E1C8
    nop
    lui v1, 0x4270
    addiu s0, s2, 0x20
    mtc1 v1, $f0
    daddu s1, zero, zero
    div.s $f21, $f12, $f0
    lui v1, 0x41E0
    mtc1 v1, $f0
    nop
    mul.s $f20, $f0, $f21
L0047DEB8:
    lbu v1, 0x154(s0)
    beql v1, zero, L0047E100
    addiu s1, s1, 0x1
    lbu v1, 0x155(s0)
    beqz v1, L0047E0FC
    nop
    lwc1 $f0, 0x150(s0)
    add.s $f0, $f0, $f21
    swc1 $f0, 0x150(s0)
    lwc1 $f1, 0x144(s0)
    lwc1 $f0, -0x4764(gp)
    lwc1 $f3, 0x140(s0)
    lwc1 $f2, -0x4768(gp)
    sub.s $f22, $f0, $f1
    sub.s $f23, $f2, $f3
    mula.s $f22, $f22
    jal func_00516E00
    madd.s $f12, $f23, $f23
    nop
    nop
    div.s $f23, $f23, $f0
    div.s $f22, $f22, $f0
    lwc1 $f1, 0x150(s0)
    lwc1 $f0, -0x7668(gp)
    c.lt.s $f1, $f0
    bc1tl L0047DFA8
    lwc1 $f3, 0x140(s0)
    mov.s $f12, $f22
    jal func_0067B4B8
    mov.s $f13, $f23
    lwc1 $f1, -0x7664(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    cvt.s.w $f0, $f0
    cvt.w.s $f0, $f0
    mfc1 s3, $f0
    jal func_005189C0
    daddu a0, s3, zero
    lwc1 $f2, 0x148(s0)
    lui v0, 0x4080
    mtc1 zero, $f1
    daddu a0, s3, zero
    mtc1 v0, $f3
    nop
    adda.s $f1, $f2
    madd.s $f0, $f3, $f0
    jal func_00518920
    swc1 $f0, 0x148(s0)
    lwc1 $f3, 0x14C(s0)
    lui v0, 0x4080
    mtc1 zero, $f2
    lwc1 $f1, -0x7830(gp)
    mtc1 v0, $f4
    adda.s $f2, $f3
    madd.s $f0, $f4, $f0
    c.le.s $f0, $f1
    bc1t L0047DFA4
    swc1 $f0, 0x14C(s0)
    swc1 $f1, 0x14C(s0)
L0047DFA4:
    lwc1 $f3, 0x140(s0)
L0047DFA8:
    lui v0, 0x4120
    lwc1 $f5, 0x148(s0)
    mtc1 zero, $f6
    nop
    adda.s $f6, $f3
    madd.s $f3, $f5, $f20
    swc1 $f3, 0x140(s0)
    lwc1 $f3, 0x144(s0)
    lwc1 $f5, 0x14C(s0)
    mtc1 v0, $f0
    adda.s $f6, $f3
    lui v0, 0x4170
    madd.s $f3, $f5, $f20
    add.s $f0, $f3, $f0
    swc1 $f3, 0x144(s0)
    swc1 $f0, 0x144(s0)
    lwc1 $f3, 0x150(s0)
    mtc1 v0, $f4
    lwc1 $f0, 0x140(s0)
    lui v0, 0x420C
    mul.s $f3, $f4, $f3
    adda.s $f6, $f0
    mul.s $f0, $f23, $f3
    lwc1 $f1, -0x791C(gp)
    mtc1 v0, $f2
    madd.s $f0, $f1, $f0
    swc1 $f0, 0x140(s0)
    lwc1 $f0, 0x144(s0)
    adda.s $f6, $f0
    madd.s $f0, $f22, $f3
    swc1 $f0, 0x144(s0)
    lwc1 $f3, -0x4768(gp)
    lwc1 $f1, 0x140(s0)
    sub.s $f0, $f3, $f2
    c.lt.s $f1, $f0
    bc1tl L0047E0B0
    lbu v1, 0x155(s0)
    add.s $f0, $f2, $f3
    c.le.s $f1, $f0
    bc1f L0047E0AC
    nop
    lwc1 $f0, -0x4764(gp)
    lwc1 $f1, 0x144(s0)
    c.lt.s $f1, $f0
    bc1t L0047E0AC
    nop
    add.s $f0, $f2, $f0
    c.le.s $f1, $f0
    bc1f L0047E0AC
    nop
    lbu v1, 0x155(s0)
    addiu v0, zero, 0x1
    bnel v1, v0, L0047E0A8
    addiu v0, zero, 0x2
    lbu v0, -0x475C(gp)
    beqz v0, L0047E0A4
    nop
    lui v0, 0x26
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
L0047E0A4:
    addiu v0, zero, 0x2
L0047E0A8:
    sb v0, 0x155(s0)
L0047E0AC:
    lbu v1, 0x155(s0)
L0047E0B0:
    addiu v0, zero, 0x1
    bnel v1, v0, L0047E0F4
    daddu a0, s2, zero
    addiu v1, zero, 0x13
L0047E0C0:
    sll v0, v1, 3
    addu v0, s0, v0
    addiu v1, v1, -0x1
    lwc1 $f0, -0x8(v0)
    swc1 $f0, 0x0(v0)
    lwc1 $f0, -0x4(v0)
    bgtz v1, L0047E0C0
    swc1 $f0, 0x4(v0)
    lwc1 $f0, 0x140(s0)
    swc1 $f0, 0x0(s0)
    lwc1 $f0, 0x144(s0)
    swc1 $f0, 0x4(s0)
    daddu a0, s2, zero
L0047E0F4:
    jal func_0047E720
    daddu a1, s0, zero
L0047E0FC:
    addiu s1, s1, 0x1
L0047E100:
    slti v1, s1, 0x20
    bnez v1, L0047DEB8
    addiu s0, s0, 0x158
    lw a0, -0x4760(gp)
    blez a0, L0047E1C8
    nop
    lw v1, -0x4758(gp)
    bnel v1, zero, L0047E1B4
    lw v1, -0x4758(gp)
    addiu v0, zero, 0x190
    addiu a1, a0, -0x1
    mtc1 v0, $f0
    addiu a0, zero, 0x154
    cvt.s.w $f4, $f0
    addiu v1, zero, 0x7D
    addiu v0, zero, 0x186
    sw a1, -0x4760(gp)
    mtc1 a0, $f0
    nop
    cvt.s.w $f3, $f0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    mtc1 v0, $f0
    nop
    cvt.s.w $f1, $f0
    mtc1 a1, $f0
    nop
    cvt.s.w $f12, $f0
    lwc1 $f0, -0x7660(gp)
    lwc1 $f5, -0x791C(gp)
    mul.s $f2, $f2, $f0
    mul.s $f0, $f1, $f0
    mul.s $f4, $f4, $f5
    mul.s $f3, $f3, $f5
    cvt.w.s $f4, $f4
    cvt.w.s $f3, $f3
    cvt.w.s $f1, $f2
    cvt.w.s $f0, $f0
    cvt.s.w $f13, $f4
    cvt.s.w $f14, $f1
    cvt.s.w $f15, $f3
    jal func_0047E560
    cvt.s.w $f16, $f0
    lw v1, -0x4758(gp)
L0047E1B4:
    addiu a0, v1, 0x1
    slti v1, v1, 0xC
    bnez v1, L0047E1C8
    sw a0, -0x4758(gp)
    sw zero, -0x4758(gp)
L0047E1C8:
    ld ra, 0x50(sp)
L0047E1CC:
    lwc1 $f23, 0xC(sp)
    lq s3, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

