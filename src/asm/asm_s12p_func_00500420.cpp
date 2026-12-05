/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00538290(void);
extern "C" void func_00538330(void);
extern "C" void func_00538340(void);
#pragma schedule off
extern "C" asm void func_00500420(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s1, 0x40(sp)
    sq s0, 0x30(sp)
    daddu s1, t2, zero
    swc1 $f28, 0x20(sp)
    swc1 $f27, 0x1C(sp)
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    mtc1 zero, $f28
    bltz t0, L0050046C
    swc1 $f20, 0x0(sp)
    mtc1 t0, $f0
    b L00500488
    cvt.s.w $f1, $f0
L0050046C:
    srl v1, t0, 1
    andi v0, t0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00500488:
    bltzl s1, L0050049C
    srl v1, s1, 1
    mtc1 s1, $f0
    b L005004B4
    cvt.s.w $f0, $f0
L0050049C:
    andi v0, s1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L005004B4:
    nop
    nop
    div.s $f27, $f1, $f0
    nop
    nop
    bltz t1, L005004DC
    nop
    mtc1 t1, $f0
    b L005004F8
    cvt.s.w $f26, $f0
L005004DC:
    srl v1, t1, 1
    andi v0, t1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f26, $f0
    add.s $f26, $f26, $f26
L005004F8:
    bltzl a2, L0050050C
    srl v1, a2, 1
    mtc1 a2, $f0
    b L00500524
    cvt.s.w $f1, $f0
L0050050C:
    andi v0, a2, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00500524:
    lui v1, 0x4000
    lui v0, 0xBF80
    mtc1 v1, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    bltz a3, L00500554
    mul.s $f25, $f0, $f1
    mtc1 a3, $f0
    b L00500570
    cvt.s.w $f1, $f0
L00500554:
    srl v1, a3, 1
    andi v0, a3, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00500570:
    lui v1, 0x4000
    lui v0, 0xBF80
    mtc1 v1, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    bltz a2, L005005A0
    mul.s $f24, $f0, $f1
    mtc1 a2, $f0
    b L005005BC
    cvt.s.w $f1, $f0
L005005A0:
    srl v1, a2, 1
    andi v0, a2, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L005005BC:
    bltzl s1, L005005D0
    srl v1, s1, 1
    mtc1 s1, $f0
    b L005005E8
    cvt.s.w $f0, $f0
L005005D0:
    andi v0, s1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L005005E8:
    nop
    nop
    div.s $f23, $f1, $f0
    nop
    nop
    bltz a3, L00500610
    nop
    mtc1 a3, $f0
    b L0050062C
    cvt.s.w $f22, $f0
L00500610:
    srl v1, a3, 1
    andi v0, a3, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f22, $f0
    add.s $f22, $f22, $f22
L0050062C:
    andi v0, t1, 0xFFFF
    slti at, v0, 0x101
    mtc1 zero, $f21
    beql at, zero, L00500650
    lui v0, 0x4400
    lui v0, 0x4380
    mtc1 v0, $f20
    b L00500658
    andi v0, t0, 0xFFFF
L00500650:
    mtc1 v0, $f20
    andi v0, t0, 0xFFFF
L00500658:
    slti at, v0, 0x101
    beql at, zero, L00500674
    slti at, v0, 0x201
    lui v0, 0x4380
    mtc1 v0, $f21
    b L005006A0
    sll v0, s1, 6
L00500674:
    beql at, zero, L0050068C
    slti at, v0, 0x401
    lui v0, 0x4400
    mtc1 v0, $f21
    b L0050069C
    nop
L0050068C:
    beqz at, L0050069C
    nop
    lui v0, 0x4480
    mtc1 v0, $f21
L0050069C:
    sll v0, s1, 6
L005006A0:
    daddu a0, a1, zero
    addiu a1, v0, 0x40
    jal func_00538290
    daddu a2, zero, zero
    daddu s0, v0, zero
    daddu a1, zero, zero
    jal func_00538330
    daddu a0, s0, zero
    lui t2, 0x3E80
    sll a0, s1, 1
    mtc1 t2, $f3
    lui v1, 0x2003
    div.s $f7, $f3, $f20
    dsll32 a1, a0, 0
    ori v1, v1, 0x4000
    lui t0, 0x4180
    dsll32 a0, v1, 0
    lui a3, 0x4500
    ori v1, zero, 0x8000
    lui a2, 0x4F00
    or v1, v1, a0
    dsrl32 a1, a1, 0
    or v1, a1, v1
    addiu a0, zero, 0x42
    sd v1, 0x0(v0)
    addiu a1, v0, 0x10
    sd a0, 0x8(v0)
    lui v1, 0xBF80
    lui v0, 0xFFF
    lui t1, 0x3F80
    lui a0, 0x8000
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f22
    lui v1, 0x3F00
    mtc1 v1, $f0
    add.s $f2, $f26, $f3
    ori v1, v0, 0xFFFF
    mtc1 t0, $f6
    mtc1 a3, $f5
    mtc1 a2, $f4
    nop
    nop
    div.s $f3, $f2, $f20
    nop
    nop
    b L00500898
    nop
L00500760:
    nop
    div.s $f2, $f2, $f21
    swc1 $f2, 0x0(a1)
    add.s $f2, $f5, $f25
    mul.s $f2, $f6, $f2
    swc1 $f7, 0x4(a1)
    sw t1, 0x8(a1)
    c.le.s $f4, $f2
    bc1t L00500798
    sw t1, 0xC(a1)
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    b L005007B0
    add.s $f2, $f5, $f24
L00500798:
    sub.s $f2, $f2, $f4
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    nop
    or v0, v0, a0
    add.s $f2, $f5, $f24
L005007B0:
    mul.s $f2, $f6, $f2
    c.le.s $f4, $f2
    bc1t L005007D0
    sw v0, 0x10(a1)
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    b L005007E8
    add.s $f28, $f28, $f27
L005007D0:
    sub.s $f2, $f2, $f4
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    nop
    or v0, v0, a0
    add.s $f28, $f28, $f27
L005007E8:
    sw v0, 0x14(a1)
    sw v1, 0x18(a1)
    sw zero, 0x1C(a1)
    add.s $f2, $f28, $f0
    div.s $f2, $f2, $f21
    swc1 $f2, 0x20(a1)
    add.s $f25, $f25, $f23
    add.s $f2, $f5, $f25
    mul.s $f2, $f6, $f2
    swc1 $f3, 0x24(a1)
    sw t1, 0x28(a1)
    add.s $f24, $f24, $f22
    c.le.s $f4, $f2
    bc1t L00500834
    sw t1, 0x2C(a1)
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    b L0050084C
    add.s $f2, $f5, $f24
L00500834:
    sub.s $f2, $f2, $f4
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    nop
    or v0, v0, a0
    add.s $f2, $f5, $f24
L0050084C:
    mul.s $f2, $f6, $f2
    c.le.s $f4, $f2
    bc1t L0050086C
    sw v0, 0x30(a1)
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    b L00500884
    sw v0, 0x34(a1)
L0050086C:
    sub.s $f2, $f2, $f4
    cvt.w.s $f2, $f2
    mfc1 v0, $f2
    nop
    or v0, v0, a0
    sw v0, 0x34(a1)
L00500884:
    add.s $f24, $f24, $f1
    sw v1, 0x38(a1)
    addiu s1, s1, -0x1
    sw zero, 0x3C(a1)
    addiu a1, a1, 0x40
L00500898:
    bnel s1, zero, L00500760
    add.s $f2, $f28, $f0
    jal func_00538340
    daddu a0, s0, zero
    daddu v0, s0, zero
    ld ra, 0x50(sp)
    lq s1, 0x40(sp)
    lwc1 $f28, 0x20(sp)
    lq s0, 0x30(sp)
    lwc1 $f27, 0x1C(sp)
    lwc1 $f26, 0x18(sp)
    lwc1 $f25, 0x14(sp)
    lwc1 $f24, 0x10(sp)
    lwc1 $f23, 0xC(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

