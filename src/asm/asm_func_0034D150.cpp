/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000ED2F0(void);
extern "C" void func_001F97A0(void);
extern "C" void func_00343680(void);
extern "C" void func_00343AF0(void);
extern "C" void func_00343B10(void);
extern "C" void func_00343B60(void);
extern "C" void func_00343BB0(void);
extern "C" void func_00343C80(void);
extern "C" void func_00345370(void);
extern "C" void func_0034DA10(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067AFC8(void);
extern "C" void func_0067B2A0(void);
#pragma schedule off
extern "C" asm void func_0034D150(void) {
    addiu sp, sp, -0x1E0
    sd ra, 0xB0(sp)
    mtc1 zero, $f0
    sq fp, 0xA0(sp)
    sq s7, 0x90(sp)
    sq s6, 0x80(sp)
    sq s5, 0x70(sp)
    daddu s6, a2, zero
    sq s4, 0x60(sp)
    daddu s5, a0, zero
    sq s3, 0x50(sp)
    daddu s4, a1, zero
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, 0x10(a0)
    mov.s $f22, $f12
    mov.s $f20, $f13
    beqz v0, L0034D9CC
    mov.s $f21, $f14
    addiu a1, v0, -0xA
    jal func_00343B10
    daddu a0, s4, zero
    lw a1, 0x0(v0)
    daddu s2, v0, zero
    jal func_00343B60
    daddu a0, s4, zero
    daddu fp, v0, zero
    jal func_00343AF0
    daddu a0, s4, zero
    daddu a0, s4, zero
    jal func_00343680
    daddu a1, v0, zero
    daddu s1, v0, zero
    lbu v0, 0x0(s5)
    beql v0, zero, L0034D9C4
    lwc1 $f1, 0x14(s5)
    lw v1, 0xC(s5)
    lui v0, 0xFF00
    daddu a0, s4, zero
    and v0, v1, v0
    srl s0, v0, 24
    sll v0, s0, 24
    jal func_00343C80
    subu s3, v1, v0
    mtc1 s0, $f1
    nop
    cvt.s.w $f1, $f1
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    bgezl v0, L0034D244
    slti at, v0, 0x100
    b L0034D250
    daddu v0, zero, zero
L0034D244:
    bnel at, zero, L0034D254
    sll v0, v0, 24
    addiu v0, zero, 0xFF
L0034D250:
    sll v0, v0, 24
L0034D254:
    addiu a0, zero, -0x100
    addu v0, s3, v0
    addiu v1, sp, 0x1D0
    sll a1, v0, 8
    srl v0, v0, 24
    and a0, a1, a0
    andi v0, v0, 0xFF
    or s0, a0, v0
    beqz v1, L0034D298
    addiu v0, zero, 0xC
L0034D27C:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0034D27C
    nop
L0034D298:
    lwc1 $f1, 0x14(s5)
    lui v0, 0x4000
    mtc1 v0, $f3
    andi v1, s6, 0xFF
    lwc1 $f2, 0x18(s1)
    addiu v0, zero, 0x1
    div.s $f1, $f1, $f3
    mtc1 zero, $f0
    nop
    adda.s $f0, $f2
    sub.s $f0, $f22, $f2
    madd.s $f0, $f21, $f0
    add.s $f2, $f1, $f0
    swc1 $f2, 0x1D0(sp)
    lwc1 $f1, 0x18(s5)
    div.s $f0, $f1, $f3
    nop
    add.s $f0, $f20, $f0
    bne v1, v0, L0034D2FC
    swc1 $f0, 0x1D4(sp)
    sub.s $f0, $f0, $f1
    lwc1 $f1, 0x1C(s5)
    add.s $f1, $f2, $f1
    swc1 $f0, 0x1D4(sp)
    swc1 $f1, 0x1D0(sp)
L0034D2FC:
    bnel v1, zero, L0034D360
    addiu v1, sp, 0x170
    lw v1, 0x4(s1)
    addiu v0, zero, 0x2
    beql v1, v0, L0034D350
    lwc1 $f1, 0x18(s5)
    addiu v0, zero, 0x1
    beql v1, v0, L0034D330
    lwc1 $f1, 0x18(s5)
    beqz v1, L0034D35C
    nop
    b L0034D35C
    nop
L0034D330:
    lui v0, 0x4000
    mtc1 v0, $f2
    lwc1 $f0, 0x1D4(sp)
    div.s $f1, $f1, $f2
    nop
    sub.s $f0, $f0, $f1
    b L0034D35C
    swc1 $f0, 0x1D4(sp)
L0034D350:
    lwc1 $f0, 0x1D4(sp)
    sub.s $f0, $f0, $f1
    swc1 $f0, 0x1D4(sp)
L0034D35C:
    addiu v1, sp, 0x170
L0034D360:
    beqz v1, L0034D384
    addiu v0, zero, 0x30
L0034D368:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0034D368
    nop
L0034D384:
    lwc1 $f0, 0x14(s5)
    lui v0, 0x4000
    mtc1 v0, $f6
    lwc1 $f7, 0x1D0(sp)
    div.s $f5, $f0, $f6
    mtc1 zero, $f2
    lwc1 $f3, 0x8(s5)
    adda.s $f2, $f7
    lwc1 $f4, 0x1D4(sp)
    msub.s $f0, $f5, $f3
    swc1 $f0, 0x170(sp)
    lwc1 $f0, 0x18(s5)
    adda.s $f2, $f4
    div.s $f1, $f0, $f6
    msub.s $f0, $f1, $f3
    swc1 $f0, 0x174(sp)
    adda.s $f2, $f7
    madd.s $f0, $f5, $f3
    swc1 $f0, 0x17C(sp)
    adda.s $f2, $f4
    msub.s $f0, $f1, $f3
    swc1 $f0, 0x180(sp)
    adda.s $f2, $f7
    msub.s $f0, $f5, $f3
    swc1 $f0, 0x188(sp)
    adda.s $f2, $f4
    madd.s $f0, $f1, $f3
    swc1 $f0, 0x18C(sp)
    adda.s $f2, $f7
    madd.s $f0, $f5, $f3
    swc1 $f0, 0x194(sp)
    adda.s $f2, $f4
    madd.s $f0, $f1, $f3
    swc1 $f0, 0x198(sp)
    lwc1 $f20, 0x28(s1)
    c.eq.s $f20, $f2
    bc1tl L0034D590
    lwc1 $f1, 0x4(s5)
    lwc1 $f2, 0x20(s1)
    lwc1 $f0, 0x24(s1)
    lwc1 $f3, 0x18(s1)
    div.s $f2, $f2, $f6
    add.s $f2, $f3, $f2
    div.s $f0, $f0, $f6
    lwc1 $f1, 0x1C(s1)
    mov.s $f12, $f20
    sub.s $f24, $f7, $f2
    nop
    add.s $f0, $f1, $f0
    jal func_0067B2A0
    sub.s $f23, $f4, $f0
    mov.s $f21, $f0
    jal func_0067AFC8
    mov.s $f12, $f20
    mula.s $f24, $f0
    mov.s $f12, $f20
    jal func_0067AFC8
    msub.s $f22, $f23, $f21
    mov.s $f21, $f0
    jal func_0067B2A0
    mov.s $f12, $f20
    mula.s $f23, $f21
    lui v0, 0x4000
    madd.s $f3, $f24, $f0
    daddu s3, zero, zero
    lwc1 $f0, 0x20(s1)
    mtc1 v0, $f2
    lwc1 $f1, 0x18(s1)
    div.s $f0, $f0, $f2
    add.s $f0, $f1, $f0
    add.s $f0, $f22, $f0
    swc1 $f0, 0x1D0(sp)
    lwc1 $f0, 0x24(s1)
    lwc1 $f1, 0x1C(s1)
    div.s $f0, $f0, $f2
    add.s $f0, $f1, $f0
    add.s $f0, $f3, $f0
    swc1 $f0, 0x1D4(sp)
L0034D4BC:
    lwc1 $f1, 0x20(s1)
    lui v0, 0x4000
    mtc1 v0, $f3
    sll v1, s3, 1
    addu v1, v1, s3
    div.s $f1, $f1, $f3
    sll v1, v1, 2
    addu v1, v1, sp
    addiu s6, v1, 0x170
    addiu s7, s6, 0x4
    lwc1 $f4, 0x18(s1)
    lwc1 $f0, 0x0(s6)
    lwc1 $f2, 0x1C(s1)
    add.s $f1, $f4, $f1
    sub.s $f24, $f0, $f1
    lwc1 $f1, 0x24(s1)
    mov.s $f12, $f20
    lwc1 $f0, 0x4(s6)
    div.s $f1, $f1, $f3
    nop
    add.s $f1, $f2, $f1
    jal func_0067B2A0
    sub.s $f23, $f0, $f1
    mov.s $f21, $f0
    jal func_0067AFC8
    mov.s $f12, $f20
    mula.s $f24, $f0
    mov.s $f12, $f20
    jal func_0067AFC8
    msub.s $f22, $f23, $f21
    mov.s $f21, $f0
    jal func_0067B2A0
    mov.s $f12, $f20
    mula.s $f23, $f21
    lui v0, 0x4000
    madd.s $f3, $f24, $f0
    addiu s3, s3, 0x1
    lwc1 $f0, 0x20(s1)
    mtc1 v0, $f2
    lwc1 $f1, 0x18(s1)
    sltiu v0, s3, 0x4
    div.s $f0, $f0, $f2
    add.s $f0, $f1, $f0
    add.s $f0, $f22, $f0
    swc1 $f0, 0x0(s6)
    lwc1 $f0, 0x24(s1)
    lwc1 $f1, 0x1C(s1)
    div.s $f0, $f0, $f2
    add.s $f0, $f1, $f0
    add.s $f0, $f3, $f0
    bnez v0, L0034D4BC
    swc1 $f0, 0x0(s7)
    lwc1 $f1, 0x4(s5)
L0034D590:
    mtc1 zero, $f0
    nop
    c.eq.s $f1, $f0
    bc1tl L0034D81C
    lw v0, 0x38(fp)
    add.s $f20, $f20, $f1
    lui v0, 0x4000
    lwc1 $f4, 0x20(s1)
    mtc1 v0, $f5
    lwc1 $f1, 0x24(s1)
    div.s $f4, $f4, $f5
    lwc1 $f6, 0x18(s1)
    div.s $f1, $f1, $f5
    add.s $f4, $f6, $f4
    lwc1 $f3, 0x1D0(sp)
    lwc1 $f2, 0x1C(s1)
    lwc1 $f0, 0x1D4(sp)
    mov.s $f12, $f20
    sub.s $f24, $f3, $f4
    nop
    add.s $f1, $f2, $f1
    jal func_0067B2A0
    sub.s $f23, $f0, $f1
    mov.s $f21, $f0
    jal func_0067AFC8
    mov.s $f12, $f20
    mula.s $f24, $f0
    mov.s $f12, $f20
    jal func_0067AFC8
    msub.s $f22, $f23, $f21
    mov.s $f21, $f0
    jal func_0067B2A0
    mov.s $f12, $f20
    mula.s $f23, $f21
    lui v1, 0x4000
    madd.s $f3, $f24, $f0
    lui v0, 0x85
    lwc1 $f0, 0x20(s1)
    addiu v0, v0, -0x5D40
    mtc1 v1, $f2
    addiu a0, sp, 0x110
    lwc1 $f1, 0x18(s1)
    addiu a1, sp, 0x1C0
    div.s $f0, $f0, $f2
    add.s $f0, $f1, $f0
    add.s $f0, $f22, $f0
    swc1 $f0, 0x1C0(sp)
    lwc1 $f0, 0x24(s1)
    lwc1 $f1, 0x1C(s1)
    div.s $f0, $f0, $f2
    sw v0, 0x11C(sp)
    add.s $f0, $f1, $f0
    add.s $f0, $f3, $f0
    jal func_00517E30
    swc1 $f0, 0x1C4(sp)
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1D0
    jal func_00517E30
    sw v0, 0x10C(sp)
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x110
    jal func_000ED2F0
    addiu a2, sp, 0x100
    addiu a0, sp, 0x1B0
    jal func_001F97A0
    addiu a1, sp, 0xF0
    lwc1 $f0, 0x1B0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    daddu s6, zero, zero
    lwc1 $f1, 0x1B4(sp)
    sw v0, 0xFC(sp)
    swc1 $f0, 0x1C0(sp)
    sw v0, 0x10C(sp)
    lwc1 $f0, 0x1B8(sp)
    sw v0, 0x11C(sp)
    swc1 $f1, 0x1C4(sp)
    swc1 $f0, 0x1C8(sp)
L0034D6D0:
    lwc1 $f1, 0x20(s1)
    lui v0, 0x4000
    mtc1 v0, $f3
    sll v1, s6, 1
    addu v1, v1, s6
    div.s $f1, $f1, $f3
    sll v1, v1, 2
    addu v1, v1, sp
    addiu s3, v1, 0x170
    addiu s7, s3, 0x4
    lwc1 $f4, 0x18(s1)
    lwc1 $f0, 0x0(s3)
    lwc1 $f2, 0x1C(s1)
    add.s $f1, $f4, $f1
    sub.s $f24, $f0, $f1
    lwc1 $f1, 0x24(s1)
    mov.s $f12, $f20
    lwc1 $f0, 0x4(s3)
    div.s $f1, $f1, $f3
    nop
    add.s $f1, $f2, $f1
    jal func_0067B2A0
    sub.s $f23, $f0, $f1
    mov.s $f21, $f0
    jal func_0067AFC8
    mov.s $f12, $f20
    mula.s $f24, $f0
    mov.s $f12, $f20
    jal func_0067AFC8
    msub.s $f22, $f23, $f21
    mov.s $f21, $f0
    jal func_0067B2A0
    mov.s $f12, $f20
    mula.s $f23, $f21
    lui v1, 0x4000
    madd.s $f3, $f24, $f0
    lui v0, 0x85
    lwc1 $f0, 0x20(s1)
    addiu v0, v0, -0x5D40
    mtc1 v1, $f2
    addiu a0, sp, 0xE0
    lwc1 $f1, 0x18(s1)
    daddu a1, s3, zero
    div.s $f0, $f0, $f2
    add.s $f0, $f1, $f0
    add.s $f0, $f22, $f0
    swc1 $f0, 0x0(s3)
    lwc1 $f0, 0x24(s1)
    lwc1 $f1, 0x1C(s1)
    div.s $f0, $f0, $f2
    sw v0, 0xEC(sp)
    add.s $f0, $f1, $f0
    add.s $f0, $f3, $f0
    jal func_00517E30
    swc1 $f0, 0x0(s7)
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x1C0
    jal func_00517E30
    sw v0, 0xDC(sp)
    addiu a0, sp, 0xC0
    addiu a1, sp, 0xE0
    jal func_000ED2F0
    addiu a2, sp, 0xD0
    addiu a0, sp, 0x1A0
    jal func_001F97A0
    addiu a1, sp, 0xC0
    lwc1 $f0, 0x1A0(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    addiu s6, s6, 0x1
    lwc1 $f1, 0x1A4(sp)
    sltiu v0, s6, 0x4
    swc1 $f0, 0x0(s3)
    sw v1, 0xCC(sp)
    lwc1 $f0, 0x1A8(sp)
    sw v1, 0xDC(sp)
    swc1 $f1, 0x0(s7)
    sw v1, 0xEC(sp)
    bnez v0, L0034D6D0
    swc1 $f0, 0x8(s3)
    lw v0, 0x38(fp)
L0034D81C:
    bltzl v0, L0034D830
    srl v1, v0, 1
    mtc1 v0, $f0
    b L0034D848
    cvt.s.w $f1, $f0
L0034D830:
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0034D848:
    lui v1, 0x3F80
    lw v0, 0x3C(fp)
    mtc1 v1, $f0
    nop
    div.s $f9, $f0, $f1
    nop
    nop
    bltz v0, L0034D878
    nop
    mtc1 v0, $f0
    b L0034D894
    cvt.s.w $f1, $f0
L0034D878:
    srl v1, v0, 1
    andi v0, v0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L0034D894:
    lui v0, 0x3F80
    addiu v1, sp, 0x120
    mtc1 v0, $f0
    nop
    div.s $f8, $f0, $f1
    addiu v0, zero, 0x50
    nop
    nop
    beqz v1, L0034D8D8
    nop
L0034D8BC:
    sb zero, 0x0(v1)
    addiu v0, v0, -0x1
    addiu v1, v1, 0x1
    nop
    nop
    bnez v0, L0034D8BC
    nop
L0034D8D8:
    lwc1 $f1, 0x170(sp)
    sw s0, 0x128(sp)
    lwc1 $f0, 0x174(sp)
    lwc1 $f5, 0x17C(sp)
    swc1 $f1, 0x120(sp)
    swc1 $f0, 0x124(sp)
    lwc1 $f0, 0x4(s2)
    lwc1 $f4, 0x180(sp)
    lwc1 $f3, 0x188(sp)
    sub.s $f7, $f0, $f9
    swc1 $f7, 0x12C(sp)
    lwc1 $f6, 0x8(s2)
    lwc1 $f2, 0x18C(sp)
    lwc1 $f1, 0x194(sp)
    swc1 $f5, 0x134(sp)
    sw s0, 0x13C(sp)
    sub.s $f5, $f6, $f8
    swc1 $f4, 0x138(sp)
    swc1 $f5, 0x130(sp)
    lwc1 $f4, 0xC(s2)
    lwc1 $f0, 0x198(sp)
    sub.s $f4, $f4, $f9
    sw s0, 0x150(sp)
    swc1 $f5, 0x144(sp)
    swc1 $f3, 0x148(sp)
    swc1 $f2, 0x14C(sp)
    swc1 $f7, 0x154(sp)
    swc1 $f4, 0x140(sp)
    lwc1 $f2, 0x10(s2)
    sub.s $f2, $f2, $f8
    sw s0, 0x164(sp)
    swc1 $f1, 0x15C(sp)
    swc1 $f0, 0x160(sp)
    swc1 $f4, 0x168(sp)
    swc1 $f2, 0x158(sp)
    swc1 $f2, 0x16C(sp)
    lw a1, 0x0(s2)
    jal func_00345370
    daddu a0, s4, zero
    jal func_00343BB0
    daddu a0, s4, zero
    bltzl s0, L0034D990
    srl a0, s0, 1
    mtc1 s0, $f0
    b L0034D9A8
    cvt.s.w $f12, $f0
L0034D990:
    andi v1, s0, 0x1
    or a0, a0, v1
    mtc1 a0, $f0
    nop
    cvt.s.w $f12, $f0
    add.s $f12, $f12, $f12
L0034D9A8:
    lw a3, 0x0(s2)
    lwc1 $f13, 0x3C(s1)
    daddu a2, v0, zero
    daddu a0, s5, zero
    jal func_0034DA10
    addiu a1, sp, 0x120
    lwc1 $f1, 0x14(s5)
L0034D9C4:
    lwc1 $f0, 0x1C(s5)
    add.s $f0, $f1, $f0
L0034D9CC:
    ld ra, 0xB0(sp)
    lwc1 $f24, 0x10(sp)
    lq fp, 0xA0(sp)
    lwc1 $f23, 0xC(sp)
    lq s7, 0x90(sp)
    lwc1 $f22, 0x8(sp)
    lq s6, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x60(sp)
    lq s3, 0x50(sp)
    lq s2, 0x40(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0x1E0
}
#pragma schedule on

