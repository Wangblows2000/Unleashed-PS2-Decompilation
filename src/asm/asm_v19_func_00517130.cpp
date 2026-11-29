/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00517030(void);
extern "C" void func_00518920(void);
extern "C" void func_0067B488(void);
#pragma schedule off
extern "C" asm void func_00517130(void) {
    addiu sp, sp, -0x70
    lui v0, 0xBF80
    sd ra, 0x50(sp)
    mtc1 v0, $f0
    sq s2, 0x40(sp)
    mtc1 zero, $f8
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    daddu s1, a0, zero
    swc1 $f27, 0x1C(sp)
    daddu s0, a2, zero
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f6, 0x4(a2)
    lwc1 $f5, 0x0(a2)
    lwc1 $f4, 0x8(a2)
    mula.s $f6, $f6
    madda.s $f5, $f5
    lwc1 $f3, 0xC(a2)
    madda.s $f4, $f4
    madd.s $f2, $f3, $f3
    div.s $f1, $f0, $f2
    nop
    nop
    c.eq.s $f8, $f2
    bc1fl L005171C0
    neg.s $f0, $f3
    mov.s $f9, $f8
    mov.s $f10, $f8
    b L005171D0
    mov.s $f11, $f8
L005171C0:
    mul.s $f8, $f5, $f1
    mul.s $f9, $f6, $f1
    mul.s $f10, $f4, $f1
    mul.s $f11, $f0, $f1
L005171D0:
    lwc1 $f4, 0xC(a1)
    lwc1 $f7, 0x0(a1)
    lwc1 $f5, 0x8(a1)
    mula.s $f8, $f4
    madda.s $f11, $f7
    lwc1 $f6, 0x4(a1)
    madda.s $f9, $f5
    lwc1 $f0, 0xC(a3)
    msub.s $f22, $f10, $f6
    mula.s $f11, $f6
    msuba.s $f8, $f5
    madda.s $f9, $f4
    madd.s $f21, $f10, $f7
    mula.s $f8, $f6
    madda.s $f11, $f5
    msuba.s $f9, $f7
    madd.s $f20, $f10, $f4
    lwc1 $f3, 0x0(a3)
    mula.s $f8, $f0
    lwc1 $f1, 0x8(a3)
    madda.s $f11, $f3
    lwc1 $f2, 0x4(a3)
    madda.s $f9, $f1
    msub.s $f23, $f10, $f2
    mula.s $f11, $f2
    msuba.s $f8, $f1
    madda.s $f9, $f0
    madd.s $f24, $f10, $f3
    mula.s $f8, $f2
    madda.s $f11, $f1
    msuba.s $f9, $f3
    madd.s $f25, $f10, $f0
    mula.s $f11, $f0
    msuba.s $f8, $f3
    msuba.s $f9, $f2
    msub.s $f26, $f10, $f1
    mula.s $f11, $f4
    msuba.s $f8, $f7
    msuba.s $f9, $f6
    jal func_0067B488
    msub.s $f12, $f10, $f5
    lui v0, 0x4622
    ori v0, v0, 0xF983
    mtc1 v0, $f1
    nop
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s2, $f0
    jal func_00518920
    daddu a0, s2, zero
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    div.s $f3, $f1, $f0
    nop
    mtc1 zero, $f27
    nop
    c.le.s $f0, $f27
    bc1tl L005172F8
    mov.s $f22, $f27
    mtc1 s2, $f0
    lui v0, 0x38C9
    cvt.s.w $f0, $f0
    ori v0, v0, 0xFDB
    mtc1 v0, $f1
    nop
    mul.s $f2, $f1, $f0
    mul.s $f0, $f2, $f22
    mul.s $f22, $f3, $f0
    mul.s $f1, $f2, $f21
    mul.s $f0, $f2, $f20
    mul.s $f20, $f3, $f1
    b L00517300
    mul.s $f21, $f3, $f0
L005172F8:
    mov.s $f20, $f27
    mov.s $f21, $f27
L00517300:
    jal func_0067B488
    mov.s $f12, $f26
    lui v0, 0x4622
    ori v0, v0, 0xF983
    mtc1 v0, $f1
    nop
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 s2, $f0
    jal func_00518920
    daddu a0, s2, zero
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    div.s $f3, $f1, $f0
    nop
    mtc1 zero, $f5
    nop
    c.le.s $f0, $f5
    bc1tl L0051738C
    mov.s $f4, $f5
    mtc1 s2, $f0
    lui v0, 0x38C9
    cvt.s.w $f0, $f0
    ori v0, v0, 0xFDB
    mtc1 v0, $f1
    nop
    mul.s $f2, $f1, $f0
    mul.s $f0, $f2, $f23
    mul.s $f4, $f3, $f0
    mul.s $f1, $f2, $f24
    mul.s $f0, $f2, $f25
    mul.s $f1, $f3, $f1
    b L00517394
    mul.s $f0, $f3, $f0
L0051738C:
    mov.s $f1, $f5
    mov.s $f0, $f5
L00517394:
    add.s $f2, $f20, $f1
    addiu a0, sp, 0x60
    lui v0, 0xBE80
    daddu a1, a0, zero
    add.s $f1, $f21, $f0
    add.s $f3, $f22, $f4
    mtc1 v0, $f4
    nop
    add.s $f0, $f27, $f5
    mul.s $f3, $f4, $f3
    mul.s $f2, $f4, $f2
    mul.s $f1, $f4, $f1
    mul.s $f0, $f4, $f0
    swc1 $f3, 0x60(sp)
    swc1 $f2, 0x64(sp)
    swc1 $f1, 0x68(sp)
    jal func_00517030
    swc1 $f0, 0x6C(sp)
    lwc1 $f9, 0x0(s0)
    lwc1 $f2, 0x6C(sp)
    lwc1 $f5, 0x60(sp)
    lwc1 $f6, 0xC(s0)
    mula.s $f9, $f2
    lwc1 $f8, 0x4(s0)
    lwc1 $f3, 0x68(sp)
    madda.s $f6, $f5
    lwc1 $f4, 0x64(sp)
    lwc1 $f7, 0x8(s0)
    madda.s $f8, $f3
    msub.s $f0, $f7, $f4
    mula.s $f6, $f4
    msuba.s $f9, $f3
    swc1 $f0, 0x0(s1)
    madda.s $f8, $f2
    madd.s $f0, $f7, $f5
    mula.s $f9, $f4
    madda.s $f6, $f3
    msuba.s $f8, $f5
    madd.s $f1, $f7, $f2
    mula.s $f6, $f2
    msuba.s $f9, $f5
    swc1 $f0, 0x4(s1)
    msuba.s $f8, $f4
    msub.s $f0, $f7, $f3
    swc1 $f1, 0x8(s1)
    swc1 $f0, 0xC(s1)
    ld ra, 0x50(sp)
    lwc1 $f27, 0x1C(sp)
    lq s2, 0x40(sp)
    lwc1 $f26, 0x18(sp)
    lq s1, 0x30(sp)
    lwc1 $f25, 0x14(sp)
    lq s0, 0x20(sp)
    lwc1 $f24, 0x10(sp)
    lwc1 $f23, 0xC(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

