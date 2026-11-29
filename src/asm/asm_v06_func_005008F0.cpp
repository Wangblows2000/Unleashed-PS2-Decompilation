/* ASM FALLBACK: C attempts left a q/constant register swap in the GIF packet loop */
#include "common.h"
extern "C" void func_00538290(void);
extern "C" void func_00538330(void);
extern "C" void func_00538340(void);
#pragma schedule off
extern "C" asm void func_005008F0(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, t0, zero
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    bltz a2, L00500924
    swc1 $f20, 0x0(sp)
    mtc1 a2, $f0
    b L00500940
    cvt.s.w $f1, $f0
L00500924:
    srl v1, a2, 1
    andi v0, a2, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00500940:
    lui v1, 0x4000
    lui v0, 0xBF80
    mtc1 v1, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    bltz a3, L00500970
    mul.s $f23, $f0, $f1
    mtc1 a3, $f0
    b L0050098C
    cvt.s.w $f1, $f0
L00500970:
    srl v1, a3, 1
    andi v0, a3, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0050098C:
    lui v1, 0x4000
    lui v0, 0xBF80
    mtc1 v1, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    bltz a2, L005009BC
    mul.s $f22, $f0, $f1
    mtc1 a2, $f0
    b L005009D8
    cvt.s.w $f1, $f0
L005009BC:
    srl v1, a2, 1
    andi v0, a2, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L005009D8:
    bltzl s1, L005009EC
    srl v1, s1, 1
    mtc1 s1, $f0
    b L00500A04
    cvt.s.w $f0, $f0
L005009EC:
    andi v0, s1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00500A04:
    nop
    nop
    div.s $f21, $f1, $f0
    nop
    nop
    bltz a3, L00500A2C
    nop
    mtc1 a3, $f0
    b L00500A48
    cvt.s.w $f20, $f0
L00500A2C:
    srl v1, a3, 1
    andi v0, a3, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f20, $f0
    add.s $f20, $f20, $f20
L00500A48:
    sll v0, s1, 5
    daddu a0, a1, zero
    addiu a1, v0, 0x40
    jal func_00538290
    daddu a2, zero, zero
    daddu s0, v0, zero
    daddu a1, zero, zero
    jal func_00538330
    daddu a0, s0, zero
    sll a0, s1, 1
    lui v1, 0x1003
    dsll32 a1, a0, 0
    ori v1, v1, 0x4000
    dsll32 a0, v1, 0
    lui a2, 0x4180
    ori v1, zero, 0x8000
    dsrl32 a1, a1, 0
    or v1, v1, a0
    or v1, a1, v1
    addiu a0, zero, 0x4
    sd v1, 0x0(v0)
    addiu a1, v0, 0x10
    lui v1, 0xBF80
    sd a0, 0x8(v0)
    mtc1 v1, $f0
    lui a0, 0x4500
    mul.s $f4, $f0, $f20
    lui v0, 0x4F00
    mtc1 a2, $f3
    mtc1 a0, $f2
    mtc1 v0, $f1
    b L00500BCC
    lui v1, 0x8000
L00500ACC:
    mul.s $f0, $f3, $f0
    c.le.s $f1, $f0
    bc1tl L00500AEC
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    b L00500B00
    add.s $f0, $f2, $f22
L00500AEC:
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    or v0, v0, v1
    add.s $f0, $f2, $f22
L00500B00:
    mul.s $f0, $f3, $f0
    c.le.s $f1, $f0
    bc1t L00500B20
    sw v0, 0x0(a1)
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    b L00500B38
    add.s $f23, $f23, $f21
L00500B20:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    or v0, v0, v1
    add.s $f23, $f23, $f21
L00500B38:
    sw v0, 0x4(a1)
    sw zero, 0x8(a1)
    sw zero, 0xC(a1)
    add.s $f0, $f2, $f23
    mul.s $f0, $f3, $f0
    c.le.s $f1, $f0
    bc1t L00500B68
    add.s $f22, $f22, $f20
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    b L00500B80
    add.s $f0, $f2, $f22
L00500B68:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    or v0, v0, v1
    add.s $f0, $f2, $f22
L00500B80:
    mul.s $f0, $f3, $f0
    c.le.s $f1, $f0
    bc1t L00500BA0
    sw v0, 0x10(a1)
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    b L00500BB8
    sw v0, 0x14(a1)
L00500BA0:
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    or v0, v0, v1
    sw v0, 0x14(a1)
L00500BB8:
    add.s $f22, $f22, $f4
    sw zero, 0x18(a1)
    addiu s1, s1, -0x1
    sw zero, 0x1C(a1)
    addiu a1, a1, 0x20
L00500BCC:
    bnel s1, zero, L00500ACC
    add.s $f0, $f2, $f23
    jal func_00538340
    daddu a0, s0, zero
    daddu v0, s0, zero
    ld ra, 0x30(sp)
    lq s1, 0x20(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x10(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

