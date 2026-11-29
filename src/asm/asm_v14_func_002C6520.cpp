/* ASM FALLBACK: C attempts did not reproduce the original (FPU register allocation) */
#include "common.h"
extern "C" void func_002C2510(void);
extern "C" void func_00516560(void);
extern "C" void func_00516E00(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B4A0(void);
extern "C" void func_0067B4B8(void);
extern "C" void func_0069A0B0(void);
extern "C" void func_0069A2E0(void);
#pragma schedule off
extern "C" asm void func_002C6520(void) {
    addiu sp, sp, -0x70
    sd ra, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f23, 0xC(sp)
    daddu s0, a2, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a0, -0x52C4(gp)
    lw t9, 0x0(a0)
    lw t9, 0x30(t9)
    jalr ra, t9
    mov.s $f21, $f12
    lwc1 $f1, 0x4(s0)
    lw s3, 0xBC(v0)
    lwc1 $f0, 0xB0(v0)
    lwc1 $f3, 0x0(s0)
    lwc1 $f2, 0xAC(v0)
    sub.s $f22, $f1, $f0
    lwc1 $f0, 0xB4(v0)
    lwc1 $f1, 0x8(s0)
    sub.s $f20, $f3, $f2
    sub.s $f23, $f1, $f0
    neg.s $f12, $f20
    jal func_0067B4B8
    mov.s $f13, $f23
    mula.s $f22, $f22
    madda.s $f20, $f20
    jal func_00516E00
    madd.s $f12, $f23, $f23
    lwc1 $f1, -0x7830(gp)
    c.le.s $f0, $f1
    bc1tl L002C6620
    daddu s4, zero, zero
    nop
    nop
    div.s $f12, $f22, $f0
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f12, $f0
    bc1tl L002C65EC
    lui v0, 0xBF80
    b L002C6620
    ori s4, zero, 0xC000
L002C65EC:
    mtc1 v0, $f0
    nop
    c.le.s $f12, $f0
    bc1f L002C6608
    nop
    b L002C6620
    addiu s4, zero, 0x4000
L002C6608:
    jal func_0067B4A0
    nop
    lwc1 $f1, -0x7ED0(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s4, $f0
L002C6620:
    lw v0, -0x5028(gp)
    lwc1 $f3, 0x4(s0)
    lwc1 $f5, 0x0(s0)
    lwc1 $f1, 0x8(s0)
    lwc1 $f2, 0xF4(v0)
    lwc1 $f4, 0xF0(v0)
    lwc1 $f0, 0xF8(v0)
    sub.s $f2, $f3, $f2
    sub.s $f4, $f5, $f4
    mula.s $f2, $f2
    sub.s $f0, $f1, $f0
    madda.s $f4, $f4
    jal func_00516E00
    madd.s $f12, $f0, $f0
    lw v0, -0x4D0C(gp)
    mov.s $f22, $f0
    bnez v0, L002C66B0
    mov.s $f20, $f0
    lb v0, -0x5344(gp)
    bnez v0, L002C66A4
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x88
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, 0x5A80
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L002C66A4:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
L002C66B0:
    lw v0, -0x4D0C(gp)
    lw v0, 0x4(v0)
    lwc1 $f0, 0x24(v0)
    cvt.s.w $f0, $f0
    c.lt.s $f22, $f0
    bc1fl L002C66D8
    sub.s $f20, $f20, $f0
    mtc1 zero, $f20
    b L002C6704
    subu s3, s4, s3
L002C66D8:
    mtc1 zero, $f0
    nop
    c.le.s $f21, $f0
    bc1t L002C6700
    nop
    lui v0, 0x447A
    mtc1 v0, $f0
    nop
    mul.s $f0, $f0, $f20
    div.s $f20, $f0, $f21
L002C6700:
    subu s3, s4, s3
L002C6704:
    bgezl s1, L002C6714
    slti at, s1, 0x65
    daddu s1, zero, zero
    slti at, s1, 0x65
L002C6714:
    bnel at, zero, L002C6724
    lw a0, -0x52C4(gp)
    addiu s1, zero, 0x64
    lw a0, -0x52C4(gp)
L002C6724:
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    nop
    lui v1, 0x3F80
    daddu a0, s0, zero
    mtc1 v1, $f12
    jal func_00516560
    daddu a1, v0, zero
    addiu v1, zero, 0x10
    bnel v0, v1, L002C6774
    daddu a1, s1, zero
    bgez s1, L002C6764
    sra a1, s1, 1
    addiu v0, s1, 0x1
    sra a1, v0, 1
L002C6764:
    jal func_0069A2E0
    daddu a0, s2, zero
    b L002C6780
    andi v1, s3, 0xFFFF
L002C6774:
    jal func_0069A2E0
    daddu a0, s2, zero
    andi v1, s3, 0xFFFF
L002C6780:
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    cvt.s.w $f2, $f0
    lwc1 $f1, -0x7A50(gp)
    mtc1 v0, $f0
    nop
    mul.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L002C67BC
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a1, $f0
    b L002C67D4
    andi a1, a1, 0xFFFF
L002C67BC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a1, $f0
    nop
    or a1, a1, v0
    andi a1, a1, 0xFFFF
L002C67D4:
    lui v0, 0x4F00
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f20
    bc1tl L002C67FC
    sub.s $f0, $f20, $f0
    cvt.w.s $f0, $f20
    mfc1 a2, $f0
    b L002C6814
    andi a2, a2, 0xFFFF
L002C67FC:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a2, $f0
    nop
    or a2, a2, v0
    andi a2, a2, 0xFFFF
L002C6814:
    jal func_0069A0B0
    daddu a0, s2, zero
    ld ra, 0x60(sp)
    lwc1 $f23, 0xC(sp)
    lq s4, 0x50(sp)
    lwc1 $f22, 0x8(sp)
    lq s3, 0x40(sp)
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

