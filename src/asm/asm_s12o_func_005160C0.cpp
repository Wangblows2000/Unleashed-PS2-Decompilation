/* ASM FALLBACK: 3 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_00518130(void);
extern "C" void func_00518230(void);
#pragma schedule off
extern "C" asm void func_005160C0(void) {
    addiu sp, sp, -0x60
    daddu v1, a0, zero
    sd ra, 0x30(sp)
    lui v0, 0x8A
    sq s1, 0x20(sp)
    addiu a0, sp, 0x40
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f22, -0x386C(v0)
    mov.s $f20, $f12
    lwc1 $f12, 0x0(v1)
    lui v0, 0x8A
    lwc1 $f21, -0x3870(v0)
    lwc1 $f13, 0x4(v1)
    lwc1 $f14, 0x8(v1)
    jal func_00518130
    daddu s0, zero, zero
    daddu a1, s1, zero
    addiu a0, sp, 0x50
    jal func_00518230
    addiu a2, sp, 0x40
    neg.s $f2, $f22
    add.s $f1, $f2, $f20
    lwc1 $f0, 0x58(sp)
    c.le.s $f0, $f1
    bc1fl L00516540
    addiu v0, zero, 0x10
    neg.s $f3, $f21
    sub.s $f1, $f3, $f20
    c.lt.s $f0, $f1
    bc1fl L00516158
    sub.s $f1, $f2, $f20
    addiu v0, zero, 0x10
    b L00516540
    nop
L00516158:
    c.le.s $f0, $f1
    bc1tl L0051616C
    add.s $f1, $f3, $f20
    ori s0, s0, 0x104
    add.s $f1, $f3, $f20
L0051616C:
    c.lt.s $f0, $f1
    bc1fl L00516180
    lw v1, -0x42A0(gp)
    ori s0, s0, 0x208
    lw v1, -0x42A0(gp)
L00516180:
    addiu v0, zero, 0x1
    beq v1, v0, L00516364
    nop
    lui v0, 0x8A
    lwc1 $f2, -0x3F50(v0)
    lwc1 $f3, 0x50(sp)
    lui v0, 0x8A
    lwc1 $f1, -0x3F4C(v0)
    mula.s $f0, $f1
    madd.s $f1, $f3, $f2
    c.le.s $f1, $f20
    bc1tl L005161BC
    neg.s $f5, $f20
    b L00516540
    addiu v0, zero, 0x10
L005161BC:
    c.le.s $f1, $f5
    bc1t L005161CC
    nop
    ori s0, s0, 0x1000
L005161CC:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, -0x3F44(v0)
    lwc1 $f2, -0x3F48(v1)
    mula.s $f0, $f1
    madd.s $f1, $f3, $f2
    c.le.s $f1, $f20
    bc1t L005161F8
    nop
    b L00516540
    addiu v0, zero, 0x10
L005161F8:
    c.le.s $f1, $f5
    bc1t L00516208
    nop
    ori s0, s0, 0x2000
L00516208:
    lui v0, 0x8A
    lwc1 $f2, -0x3F60(v0)
    lwc1 $f4, 0x54(sp)
    lui v0, 0x8A
    lwc1 $f1, -0x3F5C(v0)
    mula.s $f0, $f1
    madd.s $f1, $f4, $f2
    c.le.s $f1, $f20
    bc1t L00516238
    nop
    b L00516540
    addiu v0, zero, 0x10
L00516238:
    c.le.s $f1, $f5
    bc1t L00516248
    nop
    ori s0, s0, 0x4000
L00516248:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, -0x3F54(v0)
    lwc1 $f2, -0x3F58(v1)
    mula.s $f0, $f1
    madd.s $f1, $f4, $f2
    c.le.s $f1, $f20
    bc1t L00516274
    nop
    b L00516540
    addiu v0, zero, 0x10
L00516274:
    c.le.s $f1, $f5
    bc1t L00516284
    nop
    ori s0, s0, 0x8000
L00516284:
    bnel s0, zero, L00516294
    andi v0, s0, 0x3E
    b L00516540
    addiu v0, zero, 0x2
L00516294:
    bnel v0, zero, L00516540
    andi v0, s0, 0x3E
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, -0x3F3C(v0)
    lwc1 $f2, -0x3F40(v1)
    mula.s $f0, $f1
    madd.s $f1, $f4, $f2
    c.le.s $f1, $f5
    bc1t L005162C8
    nop
    lui v0, 0x4
    or s0, s0, v0
L005162C8:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, -0x3F34(v0)
    lwc1 $f2, -0x3F38(v1)
    mula.s $f0, $f1
    madd.s $f1, $f4, $f2
    c.le.s $f1, $f5
    bc1t L005162F4
    nop
    lui v0, 0x8
    or s0, s0, v0
L005162F4:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, -0x3F2C(v0)
    lwc1 $f2, -0x3F30(v1)
    mula.s $f0, $f1
    madd.s $f1, $f3, $f2
    c.le.s $f1, $f5
    bc1t L00516320
    nop
    lui v0, 0x1
    or s0, s0, v0
L00516320:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, -0x3F24(v0)
    lwc1 $f2, -0x3F28(v1)
    mula.s $f0, $f1
    madd.s $f0, $f3, $f2
    c.le.s $f0, $f5
    bc1tl L00516350
    lui v0, 0xF
    lui v0, 0x2
    or s0, s0, v0
    lui v0, 0xF
L00516350:
    and v0, s0, v0
    bnez v0, L0051653C
    nop
    b L00516540
    addiu v0, zero, 0x20
L00516364:
    lui v0, 0x8A
    lwc1 $f1, -0x3F60(v0)
    lwc1 $f4, 0x54(sp)
    lui v0, 0x8A
    sub.s $f1, $f4, $f1
    lwc1 $f0, -0x3F5C(v0)
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f20
    bc1tl L00516394
    neg.s $f3, $f20
    b L00516540
    addiu v0, zero, 0x10
L00516394:
    c.le.s $f0, $f3
    bc1t L005163A4
    nop
    ori s0, s0, 0x4000
L005163A4:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F58(v1)
    lwc1 $f0, -0x3F54(v0)
    sub.s $f1, $f4, $f1
    sub.s $f0, $f1, $f0
    c.lt.s $f0, $f3
    bc1f L005163D0
    nop
    b L00516540
    addiu v0, zero, 0x10
L005163D0:
    c.lt.s $f0, $f20
    bc1f L005163E0
    nop
    ori s0, s0, 0x8000
L005163E0:
    lui v0, 0x8A
    lwc1 $f1, -0x3F50(v0)
    lwc1 $f2, 0x50(sp)
    lui v0, 0x8A
    sub.s $f1, $f2, $f1
    lwc1 $f0, -0x3F4C(v0)
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f20
    bc1t L00516410
    nop
    b L00516540
    addiu v0, zero, 0x10
L00516410:
    c.le.s $f0, $f3
    bc1t L00516420
    nop
    ori s0, s0, 0x1000
L00516420:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F48(v1)
    lwc1 $f0, -0x3F44(v0)
    sub.s $f1, $f2, $f1
    sub.s $f0, $f1, $f0
    c.lt.s $f0, $f3
    bc1f L0051644C
    nop
    b L00516540
    addiu v0, zero, 0x10
L0051644C:
    c.lt.s $f0, $f20
    bc1f L0051645C
    nop
    ori s0, s0, 0x2000
L0051645C:
    bnel s0, zero, L0051646C
    andi v0, s0, 0x3E
    b L00516540
    addiu v0, zero, 0x2
L0051646C:
    bnez v0, L0051653C
    nop
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F40(v1)
    lwc1 $f0, -0x3F3C(v0)
    sub.s $f1, $f4, $f1
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f20
    bc1t L005164A0
    nop
    lui v0, 0x4
    or s0, s0, v0
L005164A0:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F38(v1)
    lwc1 $f0, -0x3F34(v0)
    sub.s $f1, $f4, $f1
    sub.s $f0, $f1, $f0
    c.lt.s $f0, $f3
    bc1f L005164CC
    nop
    lui v0, 0x8
    or s0, s0, v0
L005164CC:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F30(v1)
    lwc1 $f0, -0x3F2C(v0)
    sub.s $f1, $f2, $f1
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f20
    bc1t L005164F8
    nop
    lui v0, 0x1
    or s0, s0, v0
L005164F8:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F28(v1)
    lwc1 $f0, -0x3F24(v0)
    sub.s $f1, $f2, $f1
    sub.s $f0, $f1, $f0
    c.lt.s $f0, $f3
    bc1fl L00516528
    lui v0, 0xF
    lui v0, 0x2
    or s0, s0, v0
    lui v0, 0xF
L00516528:
    and v0, s0, v0
    bnez v0, L0051653C
    nop
    b L00516540
    addiu v0, zero, 0x20
L0051653C:
    andi v0, s0, 0x3E
L00516540:
    ld ra, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

