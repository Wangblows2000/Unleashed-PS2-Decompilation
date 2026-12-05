/* ASM FALLBACK: no C attempt: uses pcpyld (MMI 128-bit mask) which C cannot produce */
#include "common.h"
extern "C" void func_005017D0(void);
extern "C" void func_005017E0(void);
extern "C" void func_005371A0(void);
extern "C" void func_005371B0(void);
extern "C" void func_00537200(void);
extern "C" void func_005380D0(void);
extern "C" void func_005381F0(void);
extern "C" void func_00539380(void);
extern "C" void func_0067EB10(void);
#pragma schedule off
extern "C" asm void func_00507230(void) {
    addiu sp, sp, -0x60
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lwc1 $f0, 0x0(a2)
    daddu s0, a3, zero
    lwc1 $f2, 0x4(a2)
    lwc1 $f1, 0x8(a2)
    swc1 $f0, 0x40(sp)
    lwc1 $f0, 0xC(a2)
    swc1 $f2, 0x44(sp)
    swc1 $f1, 0x48(sp)
    jal func_005017E0
    swc1 $f0, 0x4C(sp)
    jal func_00537200
    daddu s2, v0, zero
    jal func_005381F0
    daddu a0, s2, zero
    bnel s0, zero, L0050729C
    ori v0, zero, 0xFFFF
    daddu a0, s1, zero
    jal func_00539380
    daddu a1, zero, zero
    b L00507348
    addiu v1, zero, 0x5
L0050729C:
    lw t0, 0xC(s0)
    dsll v0, v0, 16
    ld a1, 0x10(s1)
    addiu v1, zero, -0x1
    ori v0, v0, 0xFFFF
    pcpyld v0, v1, v0
    lw a3, 0x8(s0)
    lw a2, 0x4(s0)
    and a1, a1, v0
    lw a0, 0x0(s0)
    sll t0, t0, 24
    sll v1, a3, 16
    sll v0, a2, 8
    lui a3, 0x8A
    or a2, t0, v1
    or a2, v0, a2
    lui v1, 0x8A
    or a2, a0, a2
    lui v0, 0x77
    ld a0, -0x4560(v0)
    dsll32 a2, a2, 0
    dsrl32 a2, a2, 0
    dsll32 a2, a2, 0
    lui v0, 0x8A
    sd a0, 0x4368(v0)
    or v0, a1, a2
    daddu a0, zero, zero
    sd v0, 0x4360(v1)
    lui a2, 0x8A
    lui v0, 0x77
    ld t1, 0x18(s1)
    ld t0, -0x4530(v0)
    lui v1, 0x77
    ld v1, -0x4550(v1)
    lui a1, 0x8A
    sd t1, 0x4380(a3)
    sd t0, 0x4388(a2)
    lui v0, 0x8A
    ld a2, 0x20(s1)
    sd a2, 0x4390(a1)
    jal func_005380D0
    sd v1, 0x4398(v0)
    addiu v1, zero, 0x5
L00507348:
    lui v0, 0x8A
    sd v1, 0x43B0(v0)
    daddu a0, zero, zero
    lui v0, 0x77
    ld v1, -0x4570(v0)
    lui v0, 0x8A
    jal func_005380D0
    sd v1, 0x43B8(v0)
    lw v0, 0x0(s1)
    srl v0, v0, 1
    bltzl v0, L00507384
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0050739C
    cvt.s.w $f3, $f0
L00507384:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f3, $f0
    add.s $f3, $f3, $f3
L0050739C:
    lw v0, 0x4(s1)
    srl v0, v0, 1
    bltzl v0, L005073B8
    srl v1, v0, 1
    mtc1 v0, $f0
    b L005073D0
    cvt.s.w $f2, $f0
L005073B8:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    add.s $f2, $f2, $f2
L005073D0:
    lui v0, 0x3F00
    lui a0, 0x4500
    mtc1 v0, $f0
    lui v1, 0x4180
    neg.s $f1, $f3
    lui v0, 0x4F00
    sub.s $f1, $f1, $f0
    mtc1 a0, $f0
    nop
    add.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L00507428
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a2, $f0
    b L00507440
    lui v1, 0x3F00
L00507428:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
    lui v1, 0x3F00
L00507440:
    lui v0, 0x77
    mtc1 v1, $f0
    sw a2, -0x75B0(v0)
    neg.s $f1, $f2
    lui a0, 0x4500
    sub.s $f1, $f1, $f0
    lui v1, 0x4180
    lui v0, 0x4F00
    mtc1 a0, $f0
    nop
    add.s $f1, $f0, $f1
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L0050749C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L005074B0
    nop
L0050749C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L005074B0:
    lui v0, 0x77
    lui v1, 0x4500
    sw a0, -0x75AC(v0)
    mtc1 v1, $f1
    lui v0, 0x3F00
    lui v1, 0x4180
    mtc1 v0, $f0
    nop
    sub.s $f0, $f3, $f0
    lui v0, 0x4F00
    add.s $f1, $f1, $f0
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L0050750C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a1, $f0
    b L00507520
    nop
L0050750C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
L00507520:
    lui v0, 0x77
    lui v1, 0x77
    sw a0, -0x758C(v0)
    lui v0, 0x77
    sw a1, -0x7590(v1)
    sw a2, -0x7570(v0)
    lui v1, 0x4180
    lui v0, 0x4500
    mtc1 v0, $f1
    lui v0, 0x3F00
    mtc1 v0, $f0
    nop
    sub.s $f0, $f2, $f0
    lui v0, 0x4F00
    add.s $f1, $f1, $f0
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L0050758C
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a0, $f0
    b L005075A0
    nop
L0050758C:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a0, $f0
    nop
    or a0, a0, v0
L005075A0:
    lui v0, 0x77
    lui v1, 0x77
    sw a1, -0x7550(v0)
    daddu t0, zero, zero
    lui v0, 0x77
    sw a0, -0x756C(v1)
    sw a0, -0x754C(v0)
    lui v1, 0x77
    lw s0, -0x5700(gp)
    lw a3, 0x40(sp)
    lw a2, 0x44(sp)
    lw a1, 0x48(sp)
    lw a0, 0x4C(sp)
    b L005075F4
    addiu v1, v1, -0x75C0
L005075DC:
    addu v0, v1, v0
    addiu t0, t0, 0x1
    sw a3, 0x0(v0)
    sw a2, 0x4(v0)
    sw a1, 0x8(v0)
    sw a0, 0xC(v0)
L005075F4:
    slt v0, t0, s0
    bnel v0, zero, L005075DC
    sll v0, t0, 5
    lui v0, 0x8A
    addiu v1, zero, 0x1A
    sd zero, 0x4420(v0)
    addiu a0, zero, 0x48
    lui v0, 0x8A
    sd v1, 0x4428(v0)
    lui v0, 0x8A
    addiu v1, zero, 0x1B
    sd a0, 0x4430(v0)
    lui v0, 0x8A
    daddu a0, zero, zero
    jal func_005380D0
    sd v1, 0x4438(v0)
    jal func_005371A0
    daddu a0, zero, zero
    lui v1, 0x2002
    dsll32 a2, s0, 0
    ori v1, v1, 0x4000
    ori a0, zero, 0x8000
    dsll32 a1, v1, 0
    dsra32 a2, a2, 0
    or a0, a0, a1
    addiu v1, zero, 0x41
    or a0, a2, a0
    lui a1, 0x77
    sd a0, 0x0(v0)
    addiu s1, v0, 0x10
    sll a2, s0, 5
    daddu a0, s1, zero
    sd v1, 0x8(v0)
    jal func_0067EB10
    addiu a1, a1, -0x75C0
    sll v0, s0, 5
    jal func_005371B0
    addu a0, s1, v0
    jal func_005017D0
    nop
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

