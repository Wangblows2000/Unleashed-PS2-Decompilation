/* ASM FALLBACK: C attempts did not reproduce the original (dead delay-slot source copies kept) */
#include "common.h"
extern "C" void func_0010D330(void);
extern "C" void func_00167510(void);
extern "C" void func_001D99F0(void);
extern "C" void func_001DB1A0(void);
extern "C" void func_001E98B0(void);
#pragma schedule off
extern "C" asm void func_001D9750(void) {
    addiu sp, sp, -0x50
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    bnel v0, zero, L001D99D4
    ld ra, 0x20(sp)
    lw a0, 0x114(s0)
    addiu a1, sp, 0x4C
    addiu a2, sp, 0x48
    jal func_00167510
    addiu a3, zero, 0x136
    beql v0, zero, L001D9820
    lw a0, -0x5034(gp)
    jal func_001E98B0
    lw a0, 0x4C(sp)
    bltzl v0, L001D97B4
    srl a0, v0, 1
    mtc1 v0, $f0
    b L001D97CC
    cvt.s.w $f2, $f0
    srl a0, v0, 1
L001D97B4:
    andi v1, v0, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L001D97CC:
    lwc1 $f1, 0x48(sp)
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L001D9800
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L001D9814
    nop
    sub.s $f0, $f1, $f0
L001D9800:
    lui v1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v1
L001D9814:
    b L001D9824
    lw v1, 0xE08(s0)
    lw a0, -0x5034(gp)
L001D9820:
    lw v1, 0xE08(s0)
L001D9824:
    sltu v1, v1, a0
    bnel v1, zero, L001D991C
    lw a0, 0x114(s0)
    b L001D99D0
    nop
    lw a0, 0x114(s0)
L001D983C:
    addiu a1, sp, 0x44
    addiu a2, sp, 0x40
    jal func_00167510
    addiu a3, zero, 0x135
    beql v0, zero, L001D98E0
    lw a1, -0x5034(gp)
    jal func_001E98B0
    lw a0, 0x44(sp)
    bltzl v0, L001D9874
    srl v1, v0, 1
    mtc1 v0, $f0
    b L001D988C
    cvt.s.w $f2, $f0
    srl v1, v0, 1
L001D9874:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L001D988C:
    lwc1 $f1, 0x40(sp)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L001D98C0
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a1, $f0
    b L001D98D4
    nop
    sub.s $f0, $f1, $f0
L001D98C0:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
L001D98D4:
    b L001D98E4
    lw v1, 0xE08(s0)
    lw a1, -0x5034(gp)
L001D98E0:
    lw v1, 0xE08(s0)
L001D98E4:
    lui v0, 0x76
    addiu v0, v0, -0x3070
    subu v1, v1, a1
    sll v1, v1, 2
    addu v0, v0, v1
    lw s1, 0x0(v0)
    jal func_001DB1A0
    daddu a0, s0, zero
    sltu at, v0, s1
    bnez at, L001D99D0
    nop
    jal func_001D99F0
    daddu a0, s0, zero
    lw a0, 0x114(s0)
L001D991C:
    addiu a1, sp, 0x3C
    addiu a2, sp, 0x38
    jal func_00167510
    addiu a3, zero, 0x136
    beql v0, zero, L001D99C0
    lw a0, -0x5034(gp)
    jal func_001E98B0
    lw a0, 0x3C(sp)
    bltzl v0, L001D9954
    srl a0, v0, 1
    mtc1 v0, $f0
    b L001D996C
    cvt.s.w $f2, $f0
    srl a0, v0, 1
L001D9954:
    andi v1, v0, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L001D996C:
    lwc1 $f1, 0x38(sp)
    lui v1, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L001D99A0
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L001D99B4
    nop
    sub.s $f0, $f1, $f0
L001D99A0:
    lui v1, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v1
L001D99B4:
    b L001D99C4
    lw v1, 0xE08(s0)
    lw a0, -0x5034(gp)
L001D99C0:
    lw v1, 0xE08(s0)
L001D99C4:
    sltu v1, v1, a0
    bnel v1, zero, L001D983C
    lw a0, 0x114(s0)
L001D99D0:
    ld ra, 0x20(sp)
L001D99D4:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

