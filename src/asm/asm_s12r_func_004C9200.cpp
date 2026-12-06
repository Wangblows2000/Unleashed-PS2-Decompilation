/* ASM FALLBACK: 1 C attempt did not reproduce the original */
#include "common.h"
extern "C" void func_000D6BD0(void);
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_00100740(void);
extern "C" void func_0016B850(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_001ED790(void);
extern "C" void func_001F93C0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94E0(void);
extern "C" void func_001F97A0(void);
extern "C" void func_001F9C80(void);
extern "C" void func_001F9D00(void);
extern "C" void func_001F9E80(void);
extern "C" void func_001F9F90(void);
extern "C" void func_001FA0A0(void);
extern "C" void func_001FA0B0(void);
extern "C" void func_001FA490(void);
extern "C" void GimRing_Construct2(void);
extern "C" void func_004C96F0(void);
extern "C" void func_004C9760(void);
extern "C" void func_00516E40(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_004C9200(void) {
    addiu sp, sp, -0x1C0
    daddu a1, zero, zero
    sd ra, 0x50(sp)
    daddu a2, zero, zero
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a0, -0x5028(gp)
    lw s1, -0x5830(gp)
    jal func_001ED790
    daddu s0, zero, zero
    jal func_0016B850
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal func_00100740
    daddu a0, v0, zero
    bnez v0, L004C9504
    nop
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1AC(sp)
    lui v0, 0x85
    lw a0, -0x5028(gp)
    addiu v0, v0, -0x10C8
    daddu a1, zero, zero
    sw v0, 0x18C(sp)
    daddu a2, zero, zero
    addiu v0, sp, 0x1A0
    sw zero, 0x180(sp)
    jal func_001ED790
    sw v0, 0x190(sp)
    lw t9, 0x1C(v0)
    daddu a0, v0, zero
    lw t9, 0x104(t9)
    jalr ra, t9
    addiu a1, sp, 0x180
    lui a2, 0x8A
    addiu a0, sp, 0x170
    addiu a1, sp, 0x1A0
    jal func_000ED2F0
    addiu a2, a2, -0x79D0
    lwc1 $f13, 0x178(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x170(sp)
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x178
    mov.s $f20, $f0
    jal func_00517E30
    sw v0, 0x10C(sp)
    lui a2, 0x8A
    addiu a0, sp, 0xF0
    addiu a1, sp, 0x100
    jal func_000ED2F0
    addiu a2, a2, -0x79D0
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x170
    jal func_000DB420
    addiu a2, sp, 0xF0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    lwc1 $f12, 0x170(sp)
    sw v0, 0xEC(sp)
    lwc1 $f13, 0x178(sp)
    sw v0, 0xFC(sp)
    jal func_0067B4B8
    sw v0, 0x10C(sp)
    sub.s $f4, $f0, $f20
    lui a0, 0x7C
    lui v1, 0x7C
    mov.s $f21, $f0
    lwc1 $f0, 0x3380(v1)
    c.le.s $f4, $f0
    bc1t L004C9364
    lwc1 $f3, 0x3380(a0)
    lui v1, 0x4000
    mtc1 zero, $f0
    mtc1 v1, $f1
    nop
    adda.s $f0, $f4
    b L004C938C
    msub.s $f4, $f1, $f3
L004C9364:
    neg.s $f0, $f3
    c.lt.s $f4, $f0
    bc1fl L004C9390
    lwc1 $f1, -0x5824(gp)
    lui v1, 0x4000
    mtc1 zero, $f0
    mtc1 v1, $f1
    nop
    adda.s $f0, $f4
    madd.s $f4, $f1, $f3
L004C938C:
    lwc1 $f1, -0x5824(gp)
L004C9390:
    lwc1 $f2, -0x7F10(gp)
    mul.s $f0, $f2, $f1
    c.le.s $f4, $f0
    bc1tl L004C93D0
    neg.s $f0, $f1
    lui v1, 0x4000
    daddiu s0, zero, 0x1
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f20
    msub.s $f0, $f2, $f1
    b L004C9408
    add.s $f21, $f4, $f0
L004C93D0:
    mul.s $f0, $f2, $f0
    c.lt.s $f4, $f0
    bc1fl L004C940C
    lui v1, 0x4000
    lui v1, 0x4000
    daddiu s0, zero, 0x1
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 zero, $f0
    nop
    adda.s $f0, $f20
    madd.s $f0, $f2, $f1
    add.s $f21, $f4, $f0
L004C9408:
    lui v1, 0x4000
L004C940C:
    mtc1 v1, $f1
    nop
    mul.s $f0, $f1, $f3
    c.le.s $f21, $f0
    bc1tl L004C9438
    lui v1, 0xC000
    mtc1 zero, $f0
    nop
    adda.s $f0, $f21
    b L004C9460
    msub.s $f21, $f1, $f3
L004C9438:
    mtc1 v1, $f0
    nop
    mul.s $f0, $f0, $f3
    c.lt.s $f21, $f0
    bc1f L004C9460
    nop
    mtc1 zero, $f0
    nop
    adda.s $f0, $f21
    madd.s $f21, $f1, $f3
L004C9460:
    beqz s0, L004C94E8
    nop
    lui a1, 0x7C
    addiu a0, sp, 0x130
    jal func_001FA490
    addiu a1, a1, 0x2DE0
    mov.s $f12, $f21
    jal func_001F9F90
    addiu a0, sp, 0x130
    lwc1 $f1, 0x17C(s2)
    addiu a0, sp, 0x170
    lwc1 $f0, -0x4654(gp)
    addiu a1, sp, 0x130
    swc1 $f1, 0x174(sp)
    sw zero, 0x170(sp)
    jal func_001F94E0
    swc1 $f0, 0x178(sp)
    lui a2, 0x8A
    addiu a0, sp, 0xD0
    addiu a1, sp, 0x170
    jal func_000ED300
    addiu a2, a2, -0x79D0
    addiu a0, sp, 0x1B0
    jal func_001F97A0
    addiu a1, sp, 0xD0
    lwc1 $f0, 0x1B0(sp)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    swc1 $f0, 0x178(s2)
    lwc1 $f0, 0x1B4(sp)
    swc1 $f0, 0x17C(s2)
    lwc1 $f0, 0x1B8(sp)
    swc1 $f0, 0x180(s2)
    sw v1, 0xDC(sp)
L004C94E8:
    lui a0, 0x85
    lui v1, 0x85
    addiu a0, a0, -0x5D40
    addiu v1, v1, -0x59D0
    sw v1, 0x18C(sp)
    sw a0, 0x17C(sp)
    sw a0, 0x1AC(sp)
L004C9504:
    beql s0, zero, L004C96D0
    ld ra, 0x50(sp)
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x178
    jal func_00517E30
    sw v0, 0xCC(sp)
    daddu a0, s2, zero
    addiu a1, sp, 0x120
    jal func_004C9760
    addiu a2, sp, 0xC0
    lui v0, 0x85
    addiu a0, s2, 0xC0
    addiu v0, v0, -0x5D40
    lwc1 $f0, 0x120(sp)
    sw v0, 0xCC(sp)
    swc1 $f0, 0x184(s2)
    lwc1 $f0, 0x124(sp)
    swc1 $f0, 0x188(s2)
    lwc1 $f0, 0x128(sp)
    swc1 $f0, 0x18C(s2)
    lwc1 $f0, 0x12C(sp)
    jal func_001FA0A0
    swc1 $f0, 0x190(s2)
    lui v0, 0x85
    addiu a0, sp, 0xB0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x178
    jal func_00517E30
    sw v0, 0xBC(sp)
    addiu a0, s2, 0xC0
    jal func_001FA0B0
    addiu a1, sp, 0xB0
    lui v0, 0x85
    addiu a0, sp, 0xA0
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x184
    jal func_00516E40
    sw v0, 0xBC(sp)
    addiu a0, s2, 0xC0
    jal func_001F9E80
    addiu a1, sp, 0xA0
    b L004C96BC
    daddu s1, zero, zero
L004C95B8:
    addu v1, s2, v1
    addiu s0, v1, 0x1B0
    lw v1, 0x1B0(v1)
    beql v1, zero, L004C96BC
    addiu s1, s1, 0x1
    lhu v0, 0x4(v1)
    addiu a0, sp, 0x90
    addiu a1, s2, 0xC0
    ori v0, v0, 0x1
    jal func_001F9D00
    sh v0, 0x4(v1)
    addiu a0, sp, 0x80
    jal func_001F9C80
    addiu a1, s2, 0xC0
    addiu a0, sp, 0x70
    jal func_001F93C0
    addiu a1, sp, 0x80
    bltzl s1, L004C9610
    srl v1, s1, 1
    mtc1 s1, $f0
    b L004C9628
    cvt.s.w $f1, $f0
L004C9610:
    andi v0, s1, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f1, $f0
    add.s $f1, $f1, $f1
L004C9628:
    lwc1 $f0, 0x1A0(s2)
    addiu a0, sp, 0x60
    addiu a1, sp, 0x70
    jal func_0016F6D0
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0x110
    addiu a1, sp, 0x90
    jal func_000ED300
    addiu a2, sp, 0x60
    lui v0, 0x85
    daddu a0, s2, zero
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x110
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    sw v0, 0x8C(sp)
    jal func_004C96F0
    sw v0, 0x9C(sp)
    jal func_000D6BD0
    addiu a0, zero, 0x1B0
    beqz v0, L004C96A8
    daddu s3, v0, zero
    daddu a0, s3, zero
    addiu a1, sp, 0x110
    jal GimRing_Construct2
    daddu a2, zero, zero
    lui a0, 0x86
    lui v1, 0x86
    addiu a0, a0, -0x3DF0
    addiu v1, v1, -0x3DC0
    sw a0, 0x1C(s3)
    sw v1, 0x48(s3)
L004C96A8:
    lui v1, 0x85
    sw s3, 0x0(s0)
    addiu v1, v1, -0x5D40
    sw v1, 0x11C(sp)
    addiu s1, s1, 0x1
L004C96BC:
    lw v1, 0x19C(s2)
    sltu v1, s1, v1
    bnel v1, zero, L004C95B8
    sll v1, s1, 2
    ld ra, 0x50(sp)
L004C96D0:
    lwc1 $f21, 0x4(sp)
    lq s3, 0x40(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1C0
}
#pragma schedule on

