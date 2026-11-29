/* ASM FALLBACK: 4 C attempts did not reproduce the original (gp float loads scheduled into prologue) */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000DCDC0(void);
extern "C" void func_000FEAD0(void);
extern "C" void func_00223330(void);
extern "C" void func_00680488(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_00333940(void) {
    addiu sp, sp, -0x80
    sd ra, 0x60(sp)
    lwc1 $f1, -0x6518(gp)
    sq s4, 0x50(sp)
    lwc1 $f0, -0x651C(gp)
    sq s3, 0x40(sp)
    daddu s4, a1, zero
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    mul.s $f2, $f1, $f0
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    mov.s $f20, $f12
    c.le.s $f2, $f20
    bc1f L00333988
    daddu s3, a2, zero
    b L00333A40
    addiu s2, zero, 0x3E7
L00333988:
    lui v0, 0x4F00
    mtc1 v0, $f1
    mov.s $f0, $f20
    c.le.s $f1, $f0
    bc1tl L003339B0
    sub.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    b L003339C4
    nop
L003339B0:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
L003339C4:
    bltzl a1, L003339D8
    srl v1, a1, 1
    mtc1 a1, $f0
    b L003339F0
    cvt.s.w $f0, $f0
L003339D8:
    andi v0, a1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003339F0:
    sub.s $f1, $f20, $f0
    lui v1, 0x447A
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00333A2C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 s2, $f0
    b L00333A40
    nop
L00333A2C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 s2, $f0
    nop
    or s2, s2, v0
L00333A40:
    c.le.s $f2, $f20
    bc1fl L00333A54
    lui v0, 0x4F00
    b L00333A98
    addiu s1, zero, 0x3B
L00333A54:
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f20
    bc1tl L00333A78
    sub.s $f0, $f20, $f0
    cvt.w.s $f0, $f20
    mfc1 v1, $f0
    b L00333A90
    addiu v0, zero, 0x3C
L00333A78:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L00333A90:
    divu v1, v0
    mfhi s1
L00333A98:
    c.le.s $f2, $f20
    bc1fl L00333AAC
    lui v1, 0x4270
    b L00333B04
    addiu s0, zero, 0x3B
L00333AAC:
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    div.s $f1, $f20, $f0
    nop
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00333AE4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L00333AFC
    addiu v0, zero, 0x3C
L00333AE4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L00333AFC:
    divu v1, v0
    mfhi s0
L00333B04:
    c.lt.s $f20, $f13
    bc1fl L00333CA0
    lw a1, -0x6520(gp)
    lw v0, 0x50(a0)
    beql v0, zero, L00333C48
    lui v0, 0x3F80
    lui v1, 0x4270
    mtc1 v1, $f0
    nop
    c.lt.s $f20, $f0
    bc1t L00333B50
    daddu v0, zero, zero
    lui a1, 0x7D
    daddu a0, s3, zero
    addiu a1, a1, 0x5130
    jal func_000DCDC0
    daddu a2, zero, zero
    b L00333B7C
    nop
L00333B50:
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    c.lt.s $f20, $f0
    bc1t L00333B7C
    nop
    lui a1, 0x7D
    daddu a0, s3, zero
    addiu a1, a1, 0x5138
    jal func_000DCDC0
    daddu a2, zero, zero
L00333B7C:
    blez v0, L00333C9C
    nop
    lw v1, 0x0(s3)
    andi v1, v1, 0x1
    beql v1, zero, L00333B9C
    lbu v1, 0x0(s3)
    b L00333BA4
    lw v1, 0x4(s3)
L00333B9C:
    dsll32 v1, v1, 24
    dsrl32 v1, v1, 25
L00333BA4:
    subu a3, v1, v0
    daddu a2, v0, zero
    addiu a0, sp, 0x70
    jal func_00223330
    daddu a1, s3, zero
    daddu a0, s3, zero
    jal func_000FEAD0
    addiu a1, sp, 0x70
    addiu a0, sp, 0x70
    jal func_000D2760
    addiu a1, zero, -0x1
    lui v0, 0x4270
    mtc1 v0, $f0
    nop
    c.lt.s $f20, $f0
    bc1tl L00333C18
    lw v0, 0x0(s3)
    lw v0, 0x0(s3)
    andi v0, v0, 0x1
    beql v0, zero, L00333BFC
    addiu a3, s3, 0x1
    lw a3, 0x8(s3)
L00333BFC:
    lui a1, 0x7D
    daddu a0, s4, zero
    daddu a2, s0, zero
    jal func_00681230
    addiu a1, a1, 0x5140
    b L00333C40
    nop
L00333C18:
    andi v0, v0, 0x1
    beql v0, zero, L00333C28
    addiu t0, s3, 0x1
    lw t0, 0x8(s3)
L00333C28:
    lui a1, 0x7D
    daddu a0, s4, zero
    daddu a2, s0, zero
    daddu a3, s1, zero
    jal func_00681230
    addiu a1, a1, 0x5148
L00333C40:
    b L00333CB8
    ld ra, 0x60(sp)
L00333C48:
    mtc1 v0, $f0
    nop
    c.lt.s $f20, $f0
    bc1tl L00333C74
    lui v0, 0x4270
    jal func_00680488
    nop
    addiu v1, zero, 0x3E8
    divu v0, v1
    mfhi s2
    lui v0, 0x4270
L00333C74:
    mtc1 v0, $f0
    nop
    c.lt.s $f20, $f0
    bc1t L00333C9C
    nop
    jal func_00680488
    nop
    addiu v1, zero, 0x3C
    divu v0, v1
    mfhi s1
L00333C9C:
    lw a1, -0x6520(gp)
L00333CA0:
    daddu a0, s4, zero
    daddu a2, s0, zero
    daddu a3, s1, zero
    jal func_00681230
    daddu t0, s2, zero
    ld ra, 0x60(sp)
L00333CB8:
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

