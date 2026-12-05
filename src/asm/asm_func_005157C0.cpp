/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_00518130(void);
extern "C" void func_00518230(void);
extern "C" void func_0067B078(void);
#pragma schedule off
extern "C" asm void func_005157C0(void) {
    addiu sp, sp, -0x80
    daddu v1, a0, zero
    sd ra, 0x50(sp)
    lui v0, 0x8A
    sq s1, 0x40(sp)
    addiu a0, sp, 0x60
    sq s0, 0x30(sp)
    daddu s1, a1, zero
    swc1 $f29, 0x24(sp)
    swc1 $f28, 0x20(sp)
    swc1 $f27, 0x1C(sp)
    swc1 $f26, 0x18(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lwc1 $f21, -0x386C(v0)
    mov.s $f27, $f12
    mov.s $f24, $f13
    mov.s $f29, $f14
    lui v0, 0x8A
    lwc1 $f20, -0x3870(v0)
    lwc1 $f12, 0x0(v1)
    lwc1 $f13, 0x4(v1)
    lwc1 $f14, 0x8(v1)
    jal func_00518130
    daddu s0, zero, zero
    addiu a0, sp, 0x70
    daddu a1, s1, zero
    jal func_00518230
    addiu a2, sp, 0x60
    lwc1 $f2, 0x8(s1)
    lwc1 $f1, 0x18(s1)
    lwc1 $f0, 0x28(s1)
    mul.s $f26, $f27, $f2
    mul.s $f23, $f24, $f1
    mul.s $f22, $f29, $f0
    jal func_0067B078
    mov.s $f12, $f26
    mov.s $f25, $f0
    jal func_0067B078
    mov.s $f12, $f23
    add.s $f25, $f25, $f0
    jal func_0067B078
    mov.s $f12, $f22
    add.s $f4, $f0, $f25
    neg.s $f1, $f21
    add.s $f0, $f1, $f4
    lwc1 $f3, 0x78(sp)
    c.le.s $f3, $f0
    bc1fl L00516078
    addiu v0, zero, 0x10
    neg.s $f2, $f20
    sub.s $f0, $f2, $f4
    c.lt.s $f3, $f0
    bc1fl L005158B8
    sub.s $f0, $f1, $f4
    addiu v0, zero, 0x10
    b L00516078
    nop
L005158B8:
    c.le.s $f3, $f0
    bc1tl L005158CC
    add.s $f0, $f2, $f4
    ori s0, s0, 0x104
    add.s $f0, $f2, $f4
L005158CC:
    c.lt.s $f3, $f0
    bc1fl L005158E0
    lwc1 $f2, 0x0(s1)
    ori s0, s0, 0x208
    lwc1 $f2, 0x0(s1)
L005158E0:
    lw v1, -0x42A0(gp)
    lwc1 $f1, 0x10(s1)
    addiu v0, zero, 0x1
    lwc1 $f0, 0x20(s1)
    mul.s $f28, $f27, $f2
    mul.s $f25, $f24, $f1
    beq v1, v0, L00515E38
    mul.s $f21, $f29, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F4C(v0)
    lwc1 $f1, -0x3F50(v1)
    mula.s $f26, $f0
    jal func_0067B078
    madd.s $f12, $f28, $f1
    lui v0, 0x8A
    lwc1 $f1, -0x3F50(v0)
    mov.s $f20, $f0
    lui v0, 0x8A
    lwc1 $f0, -0x3F4C(v0)
    mula.s $f23, $f0
    jal func_0067B078
    madd.s $f12, $f25, $f1
    add.s $f20, $f20, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F4C(v0)
    lwc1 $f1, -0x3F50(v1)
    mula.s $f22, $f0
    jal func_0067B078
    madd.s $f12, $f21, $f1
    add.s $f4, $f0, $f20
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, 0x78(sp)
    lwc1 $f0, -0x3F4C(v0)
    lwc1 $f3, 0x70(sp)
    lwc1 $f2, -0x3F50(v1)
    mula.s $f1, $f0
    madd.s $f1, $f3, $f2
    c.le.s $f1, $f4
    bc1tl L00515994
    neg.s $f0, $f4
    b L00516078
    addiu v0, zero, 0x10
L00515994:
    c.le.s $f1, $f0
    bc1t L005159A4
    nop
    ori s0, s0, 0x1000
L005159A4:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F44(v0)
    lwc1 $f1, -0x3F48(v1)
    mula.s $f26, $f0
    jal func_0067B078
    madd.s $f12, $f28, $f1
    lui v0, 0x8A
    lwc1 $f1, -0x3F48(v0)
    mov.s $f20, $f0
    lui v0, 0x8A
    lwc1 $f0, -0x3F44(v0)
    mula.s $f23, $f0
    jal func_0067B078
    madd.s $f12, $f25, $f1
    add.s $f20, $f20, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F44(v0)
    lwc1 $f1, -0x3F48(v1)
    mula.s $f22, $f0
    jal func_0067B078
    madd.s $f12, $f21, $f1
    add.s $f4, $f0, $f20
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, 0x78(sp)
    lwc1 $f0, -0x3F44(v0)
    lwc1 $f3, 0x70(sp)
    lwc1 $f2, -0x3F48(v1)
    mula.s $f1, $f0
    madd.s $f1, $f3, $f2
    c.le.s $f1, $f4
    bc1tl L00515A38
    neg.s $f0, $f4
    b L00516078
    addiu v0, zero, 0x10
L00515A38:
    c.le.s $f1, $f0
    bc1t L00515A48
    nop
    ori s0, s0, 0x2000
L00515A48:
    lui v0, 0x8A
    lwc1 $f2, 0x4(s1)
    lwc1 $f1, -0x3F60(v0)
    mul.s $f27, $f27, $f2
    lui v0, 0x8A
    lwc1 $f0, -0x3F5C(v0)
    mula.s $f26, $f0
    madd.s $f12, $f27, $f1
    lwc1 $f1, 0x14(s1)
    lwc1 $f0, 0x24(s1)
    mul.s $f24, $f24, $f1
    jal func_0067B078
    mul.s $f20, $f29, $f0
    lui v0, 0x8A
    lwc1 $f1, -0x3F60(v0)
    mov.s $f29, $f0
    lui v0, 0x8A
    lwc1 $f0, -0x3F5C(v0)
    mula.s $f23, $f0
    jal func_0067B078
    madd.s $f12, $f24, $f1
    add.s $f29, $f29, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F5C(v0)
    lwc1 $f1, -0x3F60(v1)
    mula.s $f22, $f0
    jal func_0067B078
    madd.s $f12, $f20, $f1
    add.s $f4, $f0, $f29
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, 0x78(sp)
    lwc1 $f0, -0x3F5C(v0)
    lwc1 $f3, 0x74(sp)
    lwc1 $f2, -0x3F60(v1)
    mula.s $f1, $f0
    madd.s $f1, $f3, $f2
    c.le.s $f1, $f4
    bc1tl L00515AF4
    neg.s $f0, $f4
    b L00516078
    addiu v0, zero, 0x10
L00515AF4:
    c.le.s $f1, $f0
    bc1t L00515B04
    nop
    ori s0, s0, 0x4000
L00515B04:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F54(v0)
    lwc1 $f1, -0x3F58(v1)
    mula.s $f26, $f0
    jal func_0067B078
    madd.s $f12, $f27, $f1
    lui v0, 0x8A
    lwc1 $f1, -0x3F58(v0)
    mov.s $f29, $f0
    lui v0, 0x8A
    lwc1 $f0, -0x3F54(v0)
    mula.s $f23, $f0
    jal func_0067B078
    madd.s $f12, $f24, $f1
    add.s $f29, $f29, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F54(v0)
    lwc1 $f1, -0x3F58(v1)
    mula.s $f22, $f0
    jal func_0067B078
    madd.s $f12, $f20, $f1
    add.s $f4, $f0, $f29
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f1, 0x78(sp)
    lwc1 $f0, -0x3F54(v0)
    lwc1 $f3, 0x74(sp)
    lwc1 $f2, -0x3F58(v1)
    mula.s $f1, $f0
    madd.s $f1, $f3, $f2
    c.le.s $f1, $f4
    bc1tl L00515B98
    neg.s $f0, $f4
    b L00516078
    addiu v0, zero, 0x10
L00515B98:
    c.le.s $f1, $f0
    bc1t L00515BA8
    nop
    ori s0, s0, 0x8000
L00515BA8:
    bnel s0, zero, L00515BB8
    andi v0, s0, 0x3E
    b L00516078
    addiu v0, zero, 0x2
L00515BB8:
    bnel v0, zero, L00516078
    andi v0, s0, 0x3E
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F2C(v0)
    lwc1 $f1, -0x3F30(v1)
    mula.s $f26, $f0
    jal func_0067B078
    madd.s $f12, $f28, $f1
    lui v0, 0x8A
    lwc1 $f1, -0x3F30(v0)
    mov.s $f29, $f0
    lui v0, 0x8A
    lwc1 $f0, -0x3F2C(v0)
    mula.s $f23, $f0
    jal func_0067B078
    madd.s $f12, $f25, $f1
    add.s $f29, $f29, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F2C(v0)
    lwc1 $f1, -0x3F30(v1)
    mula.s $f22, $f0
    jal func_0067B078
    madd.s $f12, $f21, $f1
    lui v0, 0x8A
    lui v1, 0x8A
    add.s $f0, $f0, $f29
    lwc1 $f2, 0x78(sp)
    lwc1 $f1, -0x3F2C(v0)
    lwc1 $f4, 0x70(sp)
    lwc1 $f3, -0x3F30(v1)
    mula.s $f2, $f1
    neg.s $f0, $f0
    madd.s $f1, $f4, $f3
    c.le.s $f1, $f0
    bc1t L00515C58
    nop
    lui v0, 0x1
    or s0, s0, v0
L00515C58:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F24(v0)
    lwc1 $f1, -0x3F28(v1)
    mula.s $f26, $f0
    jal func_0067B078
    madd.s $f12, $f28, $f1
    lui v0, 0x8A
    lwc1 $f1, -0x3F28(v0)
    mov.s $f28, $f0
    lui v0, 0x8A
    lwc1 $f0, -0x3F24(v0)
    mula.s $f23, $f0
    jal func_0067B078
    madd.s $f12, $f25, $f1
    add.s $f25, $f28, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F24(v0)
    lwc1 $f1, -0x3F28(v1)
    mula.s $f22, $f0
    jal func_0067B078
    madd.s $f12, $f21, $f1
    lui v0, 0x8A
    lui v1, 0x8A
    add.s $f0, $f0, $f25
    lwc1 $f2, 0x78(sp)
    lwc1 $f1, -0x3F24(v0)
    lwc1 $f4, 0x70(sp)
    lwc1 $f3, -0x3F28(v1)
    mula.s $f2, $f1
    neg.s $f0, $f0
    madd.s $f1, $f4, $f3
    c.le.s $f1, $f0
    bc1t L00515CF0
    nop
    lui v0, 0x2
    or s0, s0, v0
L00515CF0:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F3C(v0)
    lwc1 $f1, -0x3F40(v1)
    mula.s $f26, $f0
    jal func_0067B078
    madd.s $f12, $f27, $f1
    lui v0, 0x8A
    lwc1 $f1, -0x3F40(v0)
    mov.s $f21, $f0
    lui v0, 0x8A
    lwc1 $f0, -0x3F3C(v0)
    mula.s $f23, $f0
    jal func_0067B078
    madd.s $f12, $f24, $f1
    add.s $f21, $f21, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F3C(v0)
    lwc1 $f1, -0x3F40(v1)
    mula.s $f22, $f0
    jal func_0067B078
    madd.s $f12, $f20, $f1
    lui v0, 0x8A
    lui v1, 0x8A
    add.s $f0, $f0, $f21
    lwc1 $f2, 0x78(sp)
    lwc1 $f1, -0x3F3C(v0)
    lwc1 $f4, 0x74(sp)
    lwc1 $f3, -0x3F40(v1)
    mula.s $f2, $f1
    neg.s $f0, $f0
    madd.s $f1, $f4, $f3
    c.le.s $f1, $f0
    bc1t L00515D88
    nop
    lui v0, 0x4
    or s0, s0, v0
L00515D88:
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F34(v0)
    lwc1 $f1, -0x3F38(v1)
    mula.s $f26, $f0
    jal func_0067B078
    madd.s $f12, $f27, $f1
    lui v0, 0x8A
    lwc1 $f1, -0x3F38(v0)
    mov.s $f21, $f0
    lui v0, 0x8A
    lwc1 $f0, -0x3F34(v0)
    mula.s $f23, $f0
    jal func_0067B078
    madd.s $f12, $f24, $f1
    add.s $f21, $f21, $f0
    lui v0, 0x8A
    lui v1, 0x8A
    lwc1 $f0, -0x3F34(v0)
    lwc1 $f1, -0x3F38(v1)
    mula.s $f22, $f0
    jal func_0067B078
    madd.s $f12, $f20, $f1
    lui v0, 0x8A
    lui v1, 0x8A
    add.s $f0, $f0, $f21
    lwc1 $f2, 0x78(sp)
    lwc1 $f1, -0x3F34(v0)
    lwc1 $f4, 0x74(sp)
    lwc1 $f3, -0x3F38(v1)
    mula.s $f2, $f1
    neg.s $f0, $f0
    madd.s $f1, $f4, $f3
    c.le.s $f1, $f0
    bc1tl L00515E24
    lui v0, 0xF
    lui v0, 0x8
    or s0, s0, v0
    lui v0, 0xF
L00515E24:
    and v0, s0, v0
    bnez v0, L00516074
    nop
    b L00516078
    addiu v0, zero, 0x20
L00515E38:
    jal func_0067B078
    mov.s $f12, $f28
    mov.s $f12, $f25
    jal func_0067B078
    mov.s $f20, $f0
    add.s $f20, $f20, $f0
    jal func_0067B078
    mov.s $f12, $f21
    lui v1, 0x8A
    lui v0, 0x8A
    add.s $f2, $f0, $f20
    lwc1 $f3, 0x70(sp)
    lwc1 $f1, -0x3F50(v1)
    lwc1 $f0, -0x3F4C(v0)
    sub.s $f1, $f3, $f1
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f2
    bc1tl L00515E8C
    neg.s $f4, $f2
    b L00516078
    addiu v0, zero, 0x10
L00515E8C:
    c.le.s $f0, $f4
    bc1t L00515E9C
    nop
    ori s0, s0, 0x1000
L00515E9C:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F48(v1)
    lwc1 $f0, -0x3F44(v0)
    sub.s $f1, $f3, $f1
    sub.s $f0, $f1, $f0
    c.lt.s $f0, $f4
    bc1f L00515EC8
    nop
    b L00516078
    addiu v0, zero, 0x10
L00515EC8:
    c.lt.s $f0, $f2
    bc1fl L00515EDC
    lwc1 $f2, 0x4(s1)
    ori s0, s0, 0x2000
    lwc1 $f2, 0x4(s1)
L00515EDC:
    lwc1 $f1, 0x14(s1)
    lwc1 $f0, 0x24(s1)
    mul.s $f12, $f27, $f2
    mul.s $f20, $f24, $f1
    jal func_0067B078
    mul.s $f21, $f29, $f0
    mov.s $f12, $f20
    jal func_0067B078
    mov.s $f20, $f0
    add.s $f20, $f20, $f0
    jal func_0067B078
    mov.s $f12, $f21
    lui v1, 0x8A
    lui v0, 0x8A
    add.s $f5, $f0, $f20
    lwc1 $f4, 0x74(sp)
    lwc1 $f1, -0x3F60(v1)
    lwc1 $f0, -0x3F5C(v0)
    sub.s $f1, $f4, $f1
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f5
    bc1tl L00515F40
    neg.s $f3, $f5
    b L00516078
    addiu v0, zero, 0x10
L00515F40:
    c.le.s $f0, $f3
    bc1t L00515F50
    nop
    ori s0, s0, 0x4000
L00515F50:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F58(v1)
    lwc1 $f0, -0x3F54(v0)
    sub.s $f1, $f4, $f1
    sub.s $f0, $f1, $f0
    c.lt.s $f0, $f3
    bc1f L00515F7C
    nop
    b L00516078
    addiu v0, zero, 0x10
L00515F7C:
    c.lt.s $f0, $f5
    bc1f L00515F8C
    nop
    ori s0, s0, 0x8000
L00515F8C:
    bnel s0, zero, L00515F9C
    andi v0, s0, 0x3E
    b L00516078
    addiu v0, zero, 0x2
L00515F9C:
    bnez v0, L00516074
    nop
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F40(v1)
    lwc1 $f0, -0x3F3C(v0)
    sub.s $f1, $f4, $f1
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f5
    bc1t L00515FD0
    nop
    lui v0, 0x4
    or s0, s0, v0
L00515FD0:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f2, -0x3F38(v1)
    lwc1 $f1, -0x3F34(v0)
    neg.s $f0, $f5
    sub.s $f2, $f4, $f2
    sub.s $f1, $f2, $f1
    c.lt.s $f1, $f0
    bc1f L00516000
    nop
    lui v0, 0x8
    or s0, s0, v0
L00516000:
    lui v0, 0x8A
    lwc1 $f1, -0x3F30(v0)
    lwc1 $f2, 0x70(sp)
    lui v0, 0x8A
    sub.s $f1, $f2, $f1
    lwc1 $f0, -0x3F2C(v0)
    sub.s $f0, $f1, $f0
    c.le.s $f0, $f5
    bc1t L00516030
    nop
    lui v0, 0x1
    or s0, s0, v0
L00516030:
    lui v1, 0x8A
    lui v0, 0x8A
    lwc1 $f1, -0x3F28(v1)
    lwc1 $f0, -0x3F24(v0)
    sub.s $f1, $f2, $f1
    sub.s $f0, $f1, $f0
    c.lt.s $f0, $f3
    bc1fl L00516060
    lui v0, 0xF
    lui v0, 0x2
    or s0, s0, v0
    lui v0, 0xF
L00516060:
    and v0, s0, v0
    bnez v0, L00516074
    nop
    b L00516078
    addiu v0, zero, 0x20
L00516074:
    andi v0, s0, 0x3E
L00516078:
    ld ra, 0x50(sp)
    lwc1 $f29, 0x24(sp)
    lq s1, 0x40(sp)
    lwc1 $f28, 0x20(sp)
    lq s0, 0x30(sp)
    lwc1 $f27, 0x1C(sp)
    lwc1 $f26, 0x18(sp)
    lwc1 $f25, 0x14(sp)
    lwc1 $f24, 0x10(sp)
    lwc1 $f23, 0xC(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

