/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000FED00(void);
extern "C" void func_000FEDA0(void);
extern "C" void func_000FEED0(void);
extern "C" void func_000FEF70(void);
extern "C" void func_000FEFB0(void);
extern "C" void func_000FF040(void);
extern "C" void func_000FF050(void);
extern "C" void func_00516E00(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_00680488(void);
#pragma schedule off
extern "C" asm void func_001020D0(void) {
    addiu sp, sp, -0x90
    sd ra, 0x60(sp)
    lwc1 $f0, -0x7EF8(gp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f22, 0x17C(a1)
    c.le.s $f22, $f0
    bc1t L0010211C
    daddu s2, a2, zero
    b L00102124
    lwc1 $f21, 0x180(s3)
L0010211C:
    mov.s $f22, $f0
    lwc1 $f21, 0x180(s3)
L00102124:
    lwc1 $f0, -0x7EF8(gp)
    c.le.s $f21, $f0
    bc1tl L00102134
    mov.s $f21, $f0
L00102134:
    jal func_00680488
    nop
    andi a0, v0, 0x7FFF
    lui v0, 0x3800
    mtc1 v0, $f1
    bltzl a0, L0010215C
    srl v1, a0, 1
    mtc1 a0, $f0
    b L00102174
    cvt.s.w $f0, $f0
L0010215C:
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00102174:
    jal func_000FF040
    mul.s $f20, $f1, $f0
    lwc1 $f1, 0x8(s2)
    lwc1 $f0, 0x0(s2)
    mula.s $f1, $f1
    jal func_00516E00
    madd.s $f12, $f0, $f0
    lwc1 $f12, 0x0(s2)
    lwc1 $f13, 0x8(s2)
    jal func_0067B4B8
    mov.s $f23, $f0
    lwc1 $f2, -0x7EBC(gp)
    lwc1 $f1, 0x4(s2)
    mov.s $f13, $f23
    mul.s $f0, $f2, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_0067B4B8
    neg.s $f12, $f1
    lwc1 $f1, -0x7EBC(gp)
    daddu a0, s0, zero
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_000FEF70
    nop
    jal func_000FEFB0
    daddu a0, s0, zero
    mtc1 zero, $f2
    lui a0, 0x4780
    adda.s $f2, $f22
    lui v1, 0x43B4
    lwc1 $f2, 0x178(s3)
    lw v0, 0x170(s3)
    sub.s $f3, $f21, $f22
    cvt.s.w $f2, $f2
    mtc1 a0, $f1
    nop
    mul.s $f1, $f1, $f2
    mtc1 v1, $f0
    nop
    div.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    madd.s $f21, $f20, $f3
    bnez v0, L00102280
    sll s1, s0, 1
    jal func_00680488
    nop
    andi v0, v0, 0x7FFF
    sll v1, s0, 11
    srl a0, v0, 4
    mult a0, s1, a0
    lw v0, -0x7550(gp)
    subu v1, a0, v1
    srl s0, v1, 11
    jalr ra, v0
    daddu a0, s0, zero
    mul.s $f0, $f21, $f0
    lw v0, -0x7554(gp)
    daddu a0, s0, zero
    sw zero, 0x74(sp)
    jalr ra, v0
    swc1 $f0, 0x70(sp)
    mul.s $f0, $f21, $f0
    b L00102304
    swc1 $f0, 0x78(sp)
L00102280:
    jal func_00680488
    nop
    andi v0, v0, 0x7FFF
    sll s4, s0, 11
    srl v0, v0, 4
    mult v0, s1, v0
    subu v0, v0, s4
    jal func_00680488
    srl s0, v0, 11
    andi v1, v0, 0x7FFF
    srl v1, v1, 4
    lw v0, -0x7554(gp)
    mult v1, s1, v1
    subu v1, v1, s4
    srl s1, v1, 11
    jalr ra, v0
    daddu a0, s1, zero
    mul.s $f22, $f21, $f0
    lw v0, -0x7550(gp)
    jalr ra, v0
    daddu a0, s0, zero
    mul.s $f0, $f22, $f0
    lw v0, -0x7550(gp)
    daddu a0, s1, zero
    jalr ra, v0
    swc1 $f0, 0x70(sp)
    mul.s $f0, $f21, $f0
    lw v0, -0x7554(gp)
    daddu a0, s0, zero
    jalr ra, v0
    swc1 $f0, 0x74(sp)
    mul.s $f0, $f22, $f0
    swc1 $f0, 0x78(sp)
L00102304:
    addiu a0, sp, 0x80
    jal func_000FED00
    addiu a1, sp, 0x70
    jal func_000FF050
    nop
    jal func_000FEDA0
    addiu a0, sp, 0x80
    lwc1 $f23, 0x8(s2)
    lwc1 $f21, 0x0(s2)
    lwc1 $f22, 0x4(s2)
    mula.s $f23, $f23
    jal func_00516E00
    madd.s $f12, $f21, $f21
    mov.s $f12, $f21
    mov.s $f13, $f23
    jal func_0067B4B8
    mov.s $f21, $f0
    lwc1 $f1, -0x7EBC(gp)
    neg.s $f12, $f22
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_0067B4B8
    mov.s $f13, $f21
    lwc1 $f1, -0x7EBC(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s1, $f0
    jal func_000FEF70
    daddu a0, s0, zero
    lwc1 $f0, 0x188(s3)
    lui v0, 0x4780
    mtc1 v0, $f2
    lui v0, 0x43B4
    cvt.s.w $f0, $f0
    mul.s $f0, $f2, $f0
    mtc1 v0, $f1
    nop
    div.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    lwc1 $f0, 0x18C(s3)
    cvt.s.w $f0, $f0
    mul.s $f0, $f2, $f0
    div.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    subu v0, v0, v1
    mtc1 v0, $f0
    nop
    cvt.s.w $f0, $f0
    mul.s $f0, $f20, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    jal func_00680488
    addu s0, v1, v0
    andi v0, v0, 0x7FFF
    sll a0, s0, 1
    srl v0, v0, 4
    sll v1, s0, 11
    mult a0, a0, v0
    subu v1, a0, v1
    lw v0, -0x7550(gp)
    srl s0, v1, 11
    jalr ra, v0
    daddu a0, s0, zero
    lw v0, -0x7554(gp)
    daddu a0, s0, zero
    jalr ra, v0
    mov.s $f21, $f0
    mov.s $f20, $f0
    mula.s $f20, $f20
    jal func_00516E00
    madd.s $f12, $f21, $f21
    mov.s $f13, $f20
    mov.s $f12, $f21
    jal func_0067B4B8
    mov.s $f20, $f0
    lwc1 $f2, -0x7EBC(gp)
    mtc1 zero, $f1
    mov.s $f13, $f20
    mul.s $f0, $f2, $f0
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_0067B4B8
    neg.s $f12, $f1
    jal func_000FEF70
    daddu a0, s0, zero
    lwc1 $f2, 0x194(s3)
    lui v0, 0x4780
    mtc1 v0, $f1
    lui v0, 0x43B4
    cvt.s.w $f2, $f2
    mul.s $f1, $f1, $f2
    mtc1 v0, $f0
    nop
    div.s $f0, $f1, $f0
    nop
    cvt.w.s $f0, $f0
    mfc1 s0, $f0
    jal func_00680488
    nop
    andi v0, v0, 0x7FFF
    srl v0, v0, 4
    mult v0, s0, v0
    srl v0, v0, 10
    jal func_000FEF70
    subu a0, v0, s0
    jal func_00680488
    nop
    lwc1 $f3, 0x1A0(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x1A4(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L001024E8
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00102504
    cvt.s.w $f0, $f0
L001024E8:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00102504:
    mul.s $f1, $f1, $f0
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    jal func_00680488
    madd.s $f20, $f2, $f1
    lwc1 $f3, 0x198(s3)
    andi a0, v0, 0x7FFF
    lwc1 $f0, 0x19C(s3)
    lui v0, 0x3800
    mtc1 v0, $f1
    bltz a0, L00102544
    sub.s $f2, $f0, $f3
    mtc1 a0, $f0
    b L00102560
    cvt.s.w $f0, $f0
L00102544:
    srl v1, a0, 1
    andi v0, a0, 0x1
    or v1, v1, v0
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    add.s $f0, $f0, $f0
L00102560:
    mul.s $f1, $f1, $f0
    lui v0, 0x3F80
    mtc1 zero, $f0
    nop
    adda.s $f0, $f3
    mov.s $f13, $f20
    mtc1 v0, $f12
    jal func_000FEED0
    madd.s $f14, $f2, $f1
    negu v0, s1
    ld ra, 0x60(sp)
    lq s4, 0x50(sp)
    lwc1 $f23, 0xC(sp)
    lq s3, 0x40(sp)
    lwc1 $f22, 0x8(sp)
    lq s2, 0x30(sp)
    lwc1 $f21, 0x4(sp)
    lq s1, 0x20(sp)
    lwc1 $f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x90
}
#pragma schedule on

