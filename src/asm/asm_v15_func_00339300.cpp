/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0010D300(void);
extern "C" void func_001ED790(void);
extern "C" void func_00218D20(void);
extern "C" void func_00332690(void);
extern "C" void func_00333270(void);
extern "C" void func_003383F0(void);
extern "C" void func_00338B20(void);
extern "C" void func_00681230(void);
#pragma schedule off
extern "C" asm void func_00339300(void) {
    addiu sp, sp, -0x90
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    jal func_00332690
    sq s0, 0x0(sp)
    lui v0, 0x4561
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1tl L00339338
    swc1 $f0, 0x130(s1)
    lwc1 $f0, -0x7EF4(gp)
    swc1 $f0, 0x130(s1)
L00339338:
    daddu a1, zero, zero
    lw a0, -0x5028(gp)
    jal func_001ED790
    daddu a2, zero, zero
    daddu s0, v0, zero
    beql s0, zero, L00339960
    daddu a0, s1, zero
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    beql v0, zero, L003393F4
    daddu a0, s1, zero
    lui v0, 0x88
    lw v1, -0x850(v0)
    mtc1 zero, $f0
    addiu v0, zero, 0x58
    beql v1, v0, L003393E8
    lui v0, 0x43E1
    addiu v0, zero, 0x57
    beql v1, v0, L003393DC
    lui v0, 0x43D2
    addiu v0, zero, 0x4C
    beql v1, v0, L003393D0
    lui v0, 0x4396
    addiu v0, zero, 0x46
    beql v1, v0, L003393C4
    lui v0, 0x4396
    addiu v0, zero, 0x3A
    beql v1, v0, L003393B8
    lui v0, 0x4396
    b L003393EC
    nop
L003393B8:
    mtc1 v0, $f0
    b L003393EC
    nop
L003393C4:
    mtc1 v0, $f0
    b L003393EC
    nop
L003393D0:
    mtc1 v0, $f0
    b L003393EC
    nop
L003393DC:
    mtc1 v0, $f0
    b L003393EC
    nop
L003393E8:
    mtc1 v0, $f0
L003393EC:
    b L00339400
    lwc1 $f2, -0x6518(gp)
L003393F4:
    jal func_00333270
    nop
    lwc1 $f2, -0x6518(gp)
L00339400:
    lwc1 $f1, -0x651C(gp)
    mul.s $f3, $f2, $f1
    c.le.s $f3, $f0
    bc1fl L0033941C
    lui v0, 0x4F00
    b L003394D0
    addiu t0, zero, 0x3E7
L0033941C:
    mtc1 v0, $f1
    nop
    c.le.s $f1, $f0
    bc1tl L00339440
    sub.s $f1, $f0, $f1
    cvt.w.s $f1, $f0
    mfc1 a0, $f1
    b L00339454
    nop
L00339440:
    lui v0, 0x8000
    cvt.w.s $f1, $f1
    mfc1 a0, $f1
    nop
    or a0, a0, v0
L00339454:
    bltzl a0, L00339468
    srl v1, a0, 1
    mtc1 a0, $f1
    b L00339480
    cvt.s.w $f1, $f1
L00339468:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f1
    nop
    cvt.s.w $f1, $f1
    add.s $f1, $f1, $f1
L00339480:
    sub.s $f2, $f0, $f1
    lui v1, 0x447A
    lui v0, 0x4F00
    mtc1 v1, $f1
    nop
    mul.s $f2, $f1, $f2
    mtc1 v0, $f1
    nop
    c.le.s $f1, $f2
    bc1tl L003394BC
    sub.s $f1, $f2, $f1
    cvt.w.s $f1, $f2
    mfc1 t0, $f1
    b L003394D0
    nop
L003394BC:
    lui v0, 0x8000
    cvt.w.s $f1, $f1
    mfc1 t0, $f1
    nop
    or t0, t0, v0
L003394D0:
    c.le.s $f3, $f0
    bc1fl L003394E4
    lui v0, 0x4F00
    b L00339528
    addiu a3, zero, 0x3B
L003394E4:
    mtc1 v0, $f1
    nop
    c.le.s $f1, $f0
    bc1tl L00339508
    sub.s $f1, $f0, $f1
    cvt.w.s $f1, $f0
    mfc1 v1, $f1
    b L00339520
    addiu v0, zero, 0x3C
L00339508:
    lui v0, 0x8000
    cvt.w.s $f1, $f1
    mfc1 v1, $f1
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L00339520:
    divu v1, v0
    mfhi a3
L00339528:
    c.le.s $f3, $f0
    bc1fl L0033953C
    lui v1, 0x4270
    b L00339594
    addiu a2, zero, 0x3B
L0033953C:
    lui v0, 0x4F00
    mtc1 v1, $f1
    nop
    div.s $f1, $f0, $f1
    nop
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00339574
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 v1, $f0
    b L0033958C
    addiu v0, zero, 0x3C
L00339574:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    or v1, v1, v0
    addiu v0, zero, 0x3C
L0033958C:
    divu v1, v0
    mfhi a2
L00339594:
    lw a1, -0x6520(gp)
    jal func_00681230
    addiu a0, sp, 0x70
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, s1, 0x1A4
    addiu a1, a1, 0x50C0
    addiu a2, a2, 0x5330
    jal func_00218D20
    addiu a3, sp, 0x70
    lui v0, 0x85
    sw zero, 0x50(sp)
    addiu v0, v0, 0x4738
    daddu a0, s0, zero
    sw v0, 0x5C(sp)
    lw t9, 0x1C(s0)
    lw t9, 0x150(t9)
    jalr ra, t9
    addiu a1, sp, 0x50
    lwc1 $f3, -0x6550(gp)
    mtc1 zero, $f0
    nop
    c.lt.s $f3, $f0
    bc1fl L00339600
    lui v0, 0x3F80
    neg.s $f3, $f3
    lui v0, 0x3F80
L00339600:
    mtc1 v0, $f0
    nop
    c.lt.s $f3, $f0
    bc1tl L0033961C
    lwc1 $f1, 0x60(sp)
    mov.s $f3, $f0
    lwc1 $f1, 0x60(sp)
L0033961C:
    lbu v0, -0x4C00(gp)
    lwc1 $f0, 0x64(sp)
    cvt.s.w $f2, $f1
    cvt.s.w $f0, $f0
    beqz v0, L00339640
    mul.s $f1, $f0, $f3
    lwc1 $f0, -0x64BC(gp)
    lwc1 $f2, -0x64C0(gp)
    mul.s $f1, $f0, $f3
L00339640:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f2
    bc1tl L00339668
    sub.s $f0, $f2, $f0
    cvt.w.s $f0, $f2
    mfc1 a0, $f0
    b L0033967C
    nop
L00339668:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L0033967C:
    bltzl a0, L00339690
    srl v1, a0, 1
    mtc1 a0, $f0
    b L003396A8
    cvt.s.w $f0, $f0
L00339690:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L003396A8:
    swc1 $f0, 0x148(s1)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003396D4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L003396E8
    nop
L003396D4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L003396E8:
    bltzl a0, L003396FC
    srl v1, a0, 1
    mtc1 a0, $f0
    b L00339714
    cvt.s.w $f1, $f0
L003396FC:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L00339714:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L0033973C
    swc1 $f1, 0x14C(s1)
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L00339754
    nop
L0033973C:
    sub.s $f0, $f1, $f0
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
L00339754:
    lui a1, 0x7D
    addiu a0, sp, 0x70
    jal func_00681230
    addiu a1, a1, 0x5178
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, s1, 0x1A4
    addiu a1, a1, 0x50E0
    addiu a2, a2, 0x5340
    jal func_00218D20
    addiu a3, sp, 0x70
    lui v0, 0x85
    sw zero, 0x30(sp)
    addiu v0, v0, -0x59D0
    daddu a0, s0, zero
    sw v0, 0x5C(sp)
    lui v0, 0x85
    addiu v0, v0, 0x4728
    sw v0, 0x3C(sp)
    lw t9, 0x1C(s0)
    lw t9, 0x154(t9)
    jalr ra, t9
    addiu a1, sp, 0x30
    lwc1 $f3, -0x654C(gp)
    mtc1 zero, $f0
    nop
    c.lt.s $f3, $f0
    bc1fl L003397D0
    lui v0, 0x3F80
    neg.s $f3, $f3
    lui v0, 0x3F80
L003397D0:
    mtc1 v0, $f0
    nop
    c.lt.s $f3, $f0
    bc1tl L003397EC
    lwc1 $f1, 0x40(sp)
    mov.s $f3, $f0
    lwc1 $f1, 0x40(sp)
L003397EC:
    lbu v0, -0x4BFC(gp)
    lwc1 $f0, 0x44(sp)
    cvt.s.w $f2, $f1
    cvt.s.w $f0, $f0
    beqz v0, L00339810
    mul.s $f1, $f0, $f3
    lwc1 $f0, -0x64B4(gp)
    lwc1 $f2, -0x64B8(gp)
    mul.s $f1, $f0, $f3
L00339810:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f2
    bc1tl L00339838
    sub.s $f0, $f2, $f0
    cvt.w.s $f0, $f2
    mfc1 a0, $f0
    b L0033984C
    nop
L00339838:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L0033984C:
    bltzl a0, L00339860
    srl v1, a0, 1
    mtc1 a0, $f0
    b L00339878
    cvt.s.w $f0, $f0
L00339860:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00339878:
    swc1 $f0, 0x13C(s1)
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003398A4
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L003398B8
    nop
L003398A4:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L003398B8:
    bltzl a0, L003398CC
    srl v1, a0, 1
    mtc1 a0, $f0
    b L003398E4
    cvt.s.w $f1, $f0
L003398CC:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L003398E4:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1t L0033990C
    swc1 $f1, 0x140(s1)
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L00339924
    nop
L0033990C:
    sub.s $f0, $f1, $f0
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
L00339924:
    lui a1, 0x7D
    addiu a0, sp, 0x70
    jal func_00681230
    addiu a1, a1, 0x5178
    lui a1, 0x7D
    lui a2, 0x7D
    addiu a0, s1, 0x1A4
    addiu a1, a1, 0x50F0
    addiu a2, a2, 0x5350
    jal func_00218D20
    addiu a3, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x59D0
    sw v0, 0x3C(sp)
    daddu a0, s1, zero
L00339960:
    jal func_003383F0
    nop
    jal func_00338B20
    daddu a0, s1, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

