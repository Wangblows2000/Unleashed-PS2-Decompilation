/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0067B358(void);
#pragma schedule off
extern "C" asm void func_00106580(void) {
    addiu sp, sp, -0xB0
    sd ra, 0xA0(sp)
    sq s7, 0x90(sp)
    sq s6, 0x80(sp)
    sq s5, 0x70(sp)
    sq s4, 0x60(sp)
    sq s3, 0x50(sp)
    daddu s4, a1, zero
    sq s2, 0x40(sp)
    daddu s3, a2, zero
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, 0x4(a2)
    beqz v0, L001065EC
    daddu s2, a3, zero
    lwc1 $f1, -0x754C(gp)
    lwc1 $f0, 0x8(s3)
    cvt.s.w $f1, $f1
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 s2, $f0
L001065EC:
    mtc1 s2, $f0
    addiu s1, zero, 0x1
    cvt.s.w $f21, $f0
    lwc1 $f1, 0x38(s3)
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    nop
    nop
    div.s $f24, $f0, $f21
    lwc1 $f1, 0x38(s3)
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    lui v0, 0x4270
    lw a0, 0x38(s3)
    mtc1 v0, $f1
    nop
    div.s $f22, $f0, $f1
    lw v0, -0x7554(gp)
    nop
    nop
    jalr ra, v0
    nop
    lwc1 $f3, 0x10(s3)
    lui v0, 0x3F80
    mtc1 v0, $f2
    lw a0, 0x38(s3)
    lui v0, 0x3F00
    mul.s $f3, $f3, $f0
    mtc1 s2, $f0
    nop
    cvt.s.w $f0, $f0
    mul.s $f3, $f0, $f3
    add.s $f0, $f2, $f3
    mul.s $f0, $f3, $f0
    mtc1 v0, $f1
    nop
    mul.s $f1, $f1, $f0
    lw v0, -0x7554(gp)
    lwc1 $f0, 0x60(s3)
    div.s $f25, $f0, $f1
    nop
    nop
    jalr ra, v0
    nop
    lwc1 $f3, 0x10(s3)
    lui v1, 0x4270
    mtc1 v1, $f2
    daddu s5, zero, zero
    lui v1, 0x3F80
    mul.s $f0, $f3, $f0
    mul.s $f2, $f2, $f0
    mtc1 v1, $f1
    nop
    add.s $f0, $f1, $f2
    lui v1, 0x3F00
    mul.s $f1, $f2, $f0
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, 0x60(s3)
    lwc1 $f23, 0xC(s3)
    mtc1 zero, $f20
    div.s $f4, $f0, $f1
    swc1 $f23, 0x20(s4)
    swc1 $f24, 0x24(s4)
    b L001068F0
    swc1 $f25, 0x28(s4)
L00106708:
    lui v1, 0x3F80
    mtc1 v1, $f20
    lw v1, 0xB0(s3)
    slt at, s1, v1
    beql at, zero, L00106730
    sub.s $f1, $f20, $f0
    sll v1, s1, 2
    addu v1, s3, v1
    lwc1 $f20, 0x88(v1)
    sub.s $f1, $f20, $f0
L00106730:
    sll v1, s5, 4
    addiu s5, s5, 0x1
    addu v1, s4, v1
    slti at, s5, 0x14
    mtc1 s2, $f0
    nop
    cvt.s.w $f0, $f0
    mul.s $f3, $f0, $f1
    cvt.w.s $f0, $f3
    mfc1 a0, $f0
    beqz at, L00106908
    sw a0, 0x1C(v1)
    lui v1, 0x4270
    lui a1, 0x3F80
    mtc1 v1, $f0
    lui a0, 0x3F00
    mul.s $f2, $f0, $f1
    lw v1, 0xB0(s3)
    slt at, s1, v1
    mtc1 a1, $f0
    nop
    add.s $f0, $f0, $f2
    mul.s $f1, $f2, $f0
    mtc1 a0, $f0
    nop
    mul.s $f0, $f0, $f1
    mula.s $f4, $f0
    madd.s $f1, $f22, $f2
    mtc1 zero, $f0
    nop
    adda.s $f0, $f24
    madd.s $f24, $f25, $f3
    adda.s $f0, $f22
    add.s $f23, $f23, $f1
    beqz at, L001068DC
    madd.s $f22, $f4, $f2
    sll v1, s1, 2
    addu s0, s3, v1
    lwc1 $f0, 0x88(s0)
    c.lt.s $f20, $f0
    bc1tl L001068E0
    sll v1, s5, 4
    lwc1 $f1, 0x38(s0)
    addiu s6, s0, 0x38
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    nop
    nop
    div.s $f24, $f0, $f21
    lwc1 $f1, 0x0(s6)
    lwc1 $f0, -0x7EB8(gp)
    cvt.s.w $f1, $f1
    jal func_0067B358
    mul.s $f12, $f0, $f1
    lui v0, 0x4270
    lw a0, 0x0(s6)
    mtc1 v0, $f1
    nop
    div.s $f22, $f0, $f1
    lw v0, -0x7554(gp)
    nop
    nop
    jalr ra, v0
    nop
    lwc1 $f4, 0x10(s0)
    lui a1, 0x3F80
    mtc1 s2, $f1
    lui v1, 0x3F00
    cvt.s.w $f5, $f1
    lw a0, 0x0(s6)
    lw v0, -0x7554(gp)
    addiu s7, s0, 0x60
    addiu s6, s0, 0x10
    mul.s $f0, $f4, $f0
    mul.s $f4, $f5, $f0
    mtc1 a1, $f3
    nop
    add.s $f0, $f3, $f4
    mul.s $f0, $f4, $f0
    mtc1 v1, $f2
    nop
    mul.s $f0, $f2, $f0
    lwc1 $f1, 0x60(s0)
    div.s $f25, $f1, $f0
    nop
    nop
    jalr ra, v0
    nop
    lwc1 $f3, 0x0(s6)
    lui v1, 0x4270
    mtc1 v1, $f2
    addiu s1, s1, 0x1
    lui v1, 0x3F80
    mul.s $f0, $f3, $f0
    mul.s $f2, $f2, $f0
    mtc1 v1, $f1
    nop
    add.s $f0, $f1, $f2
    lui v1, 0x3F00
    mul.s $f1, $f2, $f0
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    lwc1 $f0, 0x0(s7)
    div.s $f4, $f0, $f1
L001068DC:
    sll v1, s5, 4
L001068E0:
    addu v1, s4, v1
    swc1 $f23, 0x20(v1)
    swc1 $f24, 0x24(v1)
    swc1 $f25, 0x28(v1)
L001068F0:
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    c.lt.s $f20, $f0
    bc1tl L00106708
    mov.s $f0, $f20
L00106908:
    sw s1, 0x18(s4)
    ld ra, 0xA0(sp)
    lwc1 $f25, 0x14(sp)
    lq s7, 0x90(sp)
    lwc1 $f24, 0x10(sp)
    lq s6, 0x80(sp)
    lwc1 $f23, 0xC(sp)
    lq s5, 0x70(sp)
    lwc1 $f22, 0x8(sp)
    lq s4, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s3, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s2, 0x40(sp)
    lq s1, 0x30(sp)
    lq s0, 0x20(sp)
    jr ra
    addiu sp, sp, 0xB0
}
#pragma schedule on

