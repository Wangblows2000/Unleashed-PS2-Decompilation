/* ASM FALLBACK: scheduled sqrt.s sequences interleaved with madd; asmgen c1 words replaced by sqrt.s mnemonics (bytes verified) */
#include "common.h"
extern "C" void func_001F9760(void);
extern "C" void func_002C5C30(void);
extern "C" void func_004E7920(void);
extern "C" void func_004E7B50(void);
extern "C" void func_0067B488(void);
extern "C" void func_0067B4A0(void);
#pragma schedule off
extern "C" asm void func_004EF080(void) {
    addiu sp, sp, -0x60
    addiu v0, zero, 0x2
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x67C(a0)
    beq v1, v0, L004EF300
    daddu s0, a0, zero
    addiu v0, zero, 0x1
    beql v1, v0, L004EF120
    lui v0, 0x81
    beql v1, zero, L004EF0C0
    lui v0, 0x77
    b L004EF368
    daddu a0, s0, zero
L004EF0C0:
    lui v1, 0x77
    lwc1 $f1, -0x7F78(v0)
    ld a0, -0x7F80(v1)
    lui v0, 0x77
    lui v1, 0x77
    lwc1 $f0, -0x7F90(v0)
    sd a0, 0x50(sp)
    swc1 $f1, 0x58(sp)
    lwc1 $f4, -0x7F8C(v1)
    lui v0, 0x77
    lwc1 $f3, -0x7F88(v0)
    lwc1 $f2, 0x50(sp)
    lwc1 $f1, 0x54(sp)
    swc1 $f0, 0x7B8(s0)
    swc1 $f4, 0x7BC(s0)
    swc1 $f3, 0x7C0(s0)
    swc1 $f2, 0x7C4(s0)
    lwc1 $f0, 0x58(sp)
    swc1 $f1, 0x7C8(s0)
    swc1 $f0, 0x7CC(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    b L004EF364
    sw v0, 0x67C(s0)
L004EF120:
    daddu a1, zero, zero
    lw a0, 0x44BC(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    lw v1, 0x478(s0)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x30
    sw v0, 0x3C(sp)
    sll v0, v1, 3
    subu v0, v0, v1
    sll v0, v0, 4
    addu v0, s0, v0
    jal func_001F9760
    addiu a1, v0, 0x40
    lwc1 $f3, 0x38(sp)
    lwc1 $f2, 0x30(sp)
    lwc1 $f0, 0x34(sp)
    mula.s $f3, $f3
    madd.s $f1, $f2, $f2
    mula.s $f0, $f0
    sqrt.s $f0, $f1
    div.s $f12, $f3, $f0
    madda.s $f2, $f2
    nop
    madd.s $f0, $f3, $f3
    sqrt.s $f21, $f0
    nop
    nop
    jal func_0067B488
    nop
    mov.s $f20, $f0
    lwc1 $f0, 0x34(sp)
    div.s $f12, $f0, $f21
    nop
    nop
    jal func_0067B4A0
    nop
    lwc1 $f2, 0x30(sp)
    mtc1 zero, $f1
    nop
    c.lt.s $f2, $f1
    bc1fl L004EF1E8
    lui v0, 0xBF80
    lui v0, 0xBF80
    mtc1 v0, $f1
    nop
    mul.s $f20, $f20, $f1
    lui v0, 0xBF80
L004EF1E8:
    lui v1, 0x7C
    mtc1 v0, $f1
    lwc1 $f5, -0x45C8(gp)
    lui v0, 0x7C
    mul.s $f0, $f0, $f1
    sub.s $f2, $f20, $f5
    lwc1 $f1, 0x3380(v0)
    abs.s $f2, $f2
    lwc1 $f4, -0x45C4(gp)
    c.le.s $f2, $f1
    bc1t L004EF254
    lwc1 $f3, 0x3380(v1)
    lwc1 $f2, -0x45C8(gp)
    mtc1 zero, $f1
    nop
    c.lt.s $f2, $f1
    bc1fl L004EF244
    adda.s $f1, $f5
    adda.s $f1, $f5
    lui v0, 0x4000
    mtc1 v0, $f1
    b L004EF254
    madd.s $f5, $f1, $f3
L004EF244:
    lui v0, 0x4000
    mtc1 v0, $f1
    nop
    msub.s $f5, $f1, $f3
L004EF254:
    swc1 $f5, -0x45C8(gp)
    lui v0, 0x4180
    swc1 $f4, -0x45C4(gp)
    lui a3, 0x85
    swc1 $f4, -0x45BC(gp)
    lui a1, 0x77
    swc1 $f5, -0x45C0(gp)
    lui a2, 0x77
    lwc1 $f2, 0x690(s0)
    lui a0, 0x77
    mtc1 v0, $f1
    lui v1, 0x77
    lui v0, 0x77
    addiu a3, a3, -0x5D40
    div.s $f1, $f2, $f1
    swc1 $f5, 0x514(s0)
    lwc1 $f2, -0x45C4(gp)
    swc1 $f2, 0x518(s0)
    swc1 $f20, 0x51C(s0)
    swc1 $f0, 0x520(s0)
    swc1 $f1, 0x524(s0)
    swc1 $f1, 0x528(s0)
    lwc1 $f3, -0x7F58(a1)
    sw a3, 0x3C(sp)
    lwc1 $f2, -0x7F70(a0)
    lwc1 $f1, -0x7F6C(v1)
    ld a1, -0x7F60(a2)
    lwc1 $f0, -0x7F68(v0)
    sd a1, 0x40(sp)
    swc1 $f2, 0x7B8(s0)
    swc1 $f3, 0x48(sp)
    swc1 $f1, 0x7BC(s0)
    swc1 $f0, 0x7C0(s0)
    lwc1 $f2, 0x40(sp)
    lwc1 $f1, 0x44(sp)
    lwc1 $f0, 0x48(sp)
    swc1 $f2, 0x7C4(s0)
    swc1 $f1, 0x7C8(s0)
    swc1 $f0, 0x7CC(s0)
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    b L004EF364
    sw v0, 0x67C(s0)
L004EF300:
    lw v1, 0x478(s0)
    addiu v0, zero, 0x7
    bnel v1, v0, L004EF338
    lui v0, 0x77
    lui v0, 0x77
    lui v1, 0x77
    lwc1 $f2, -0x7F50(v0)
    lwc1 $f1, -0x7F4C(v1)
    lui v0, 0x77
    lwc1 $f0, -0x7F48(v0)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    b L004EF358
    swc1 $f0, 0x7C0(s0)
L004EF338:
    lui v1, 0x77
    lwc1 $f2, -0x7F40(v0)
    lwc1 $f1, -0x7F3C(v1)
    lui v0, 0x77
    lwc1 $f0, -0x7F38(v0)
    swc1 $f2, 0x7B8(s0)
    swc1 $f1, 0x7BC(s0)
    swc1 $f0, 0x7C0(s0)
L004EF358:
    lw v0, 0x67C(s0)
    addiu v0, v0, 0x1
    sw v0, 0x67C(s0)
L004EF364:
    daddu a0, s0, zero
L004EF368:
    jal func_004E7920
    nop
    daddu a0, s0, zero
    jal func_004E7B50
    daddu a1, zero, zero
    ld ra, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

