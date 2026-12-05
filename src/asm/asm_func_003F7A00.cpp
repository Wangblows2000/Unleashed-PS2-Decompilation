/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000DA3B0(void);
extern "C" void func_000DAB50(void);
extern "C" void func_00516E00(void);
extern "C" void func_00525660(void);
extern "C" void func_005256E0(void);
extern "C" void func_00525710(void);
extern "C" void func_00525760(void);
extern "C" void func_00525A30(void);
extern "C" void func_00525EC0(void);
#pragma schedule off
extern "C" asm void func_003F7A00(void) {
    addiu sp, sp, -0x60
    sd ra, 0x50(sp)
    sq s2, 0x40(sp)
    sq s1, 0x30(sp)
    sq s0, 0x20(sp)
    swc1 $f25, 0x14(sp)
    swc1 $f24, 0x10(sp)
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, -0x49C8(gp)
    lbu v1, 0x0(v1)
    beqz v1, L003F7D88
    daddu s2, a0, zero
    lbu v1, 0xB1C(s2)
    beql v1, zero, L003F7D8C
    ld ra, 0x50(sp)
    lui a0, 0x89
    jal func_000DAB50
    addiu a0, a0, 0x15C0
    jal func_00525660
    daddu a0, zero, zero
    daddu a0, zero, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_00525710
    daddu a3, zero, zero
    lwc1 $f24, 0xB14(s2)
    lui v1, 0x4360
    mtc1 v1, $f1
    lui a0, 0x4380
    lwc1 $f25, 0xB10(s2)
    addiu s1, s2, 0x20
    sub.s $f0, $f24, $f1
    daddu s0, zero, zero
    mtc1 a0, $f3
    mula.s $f0, $f0
    sub.s $f0, $f3, $f25
    add.s $f21, $f3, $f0
    sub.s $f0, $f1, $f24
    sub.s $f2, $f25, $f3
    add.s $f20, $f1, $f0
    b L003F7D7C
    madd.s $f22, $f2, $f2
L003F7AB4:
    mtc1 v0, $f12
    jal func_00516E00
    nop
    mov.s $f23, $f0
    jal func_00516E00
    mov.s $f12, $f22
    lb v1, -0x49BC(gp)
    bnel v1, zero, L003F7AF8
    sub.s $f1, $f23, $f0
    lwc1 $f1, 0xB18(s2)
    lui a0, 0x4400
    mtc1 a0, $f2
    addiu v1, zero, 0x1
    mul.s $f1, $f2, $f1
    sb v1, -0x49BC(gp)
    swc1 $f1, -0x49C0(gp)
    sub.s $f1, $f23, $f0
L003F7AF8:
    lui v1, 0x4400
    lui a0, 0x3F80
    div.s $f8, $f1, $f23
    lwc1 $f2, 0xB18(s2)
    mtc1 v1, $f3
    lwc1 $f1, 0x144(s1)
    mul.s $f2, $f3, $f2
    mul.s $f0, $f0, $f2
    mul.s $f0, $f1, $f0
    div.s $f6, $f0, $f23
    lwc1 $f5, 0x140(s1)
    mtc1 a0, $f4
    lwc1 $f0, -0x49C0(gp)
    sub.s $f4, $f4, $f5
    mula.s $f5, $f21
    madd.s $f7, $f4, $f25
    mula.s $f5, $f20
    c.le.s $f6, $f0
    bc1t L003F7B4C
    madd.s $f3, $f4, $f24
    mov.s $f6, $f0
L003F7B4C:
    lwc1 $f1, 0x148(s1)
    lui v1, 0x3FC0
    lwc1 $f2, -0x7F28(gp)
    mtc1 v1, $f0
    nop
    mul.s $f1, $f1, $f8
    mul.s $f1, $f0, $f1
    lwc1 $f0, -0x7E4C(gp)
    c.lt.s $f1, $f0
    bc1t L003F7D88
    mul.s $f2, $f6, $f2
    lui v1, 0x437F
    lui v0, 0x4F00
    mtc1 v1, $f0
    nop
    mul.s $f1, $f0, $f1
    mtc1 v0, $f0
    nop
    c.le.s $f0, $f1
    bc1tl L003F7BB0
    sub.s $f0, $f1, $f0
    cvt.w.s $f0, $f1
    mfc1 a3, $f0
    b L003F7BC8
    sltiu at, a3, 0x100
L003F7BB0:
    lui v0, 0x8000
    cvt.w.s $f0, $f0
    mfc1 a3, $f0
    nop
    or a3, a3, v0
    sltiu at, a3, 0x100
L003F7BC8:
    bnel at, zero, L003F7BD8
    daddu a2, zero, zero
    addiu a3, zero, 0xFF
    daddu a2, zero, zero
L003F7BD8:
    addiu a0, zero, -0x100
L003F7BDC:
    sll v0, a2, 2
    addu v0, v0, a2
    sll v0, v0, 2
    addiu a2, a2, 0x1
    addu a1, s1, v0
    sw a0, 0x8(a1)
    slti v0, a2, 0x4
    sw a0, 0x58(a1)
    sw a0, 0xA8(a1)
    sw a0, 0xF8(a1)
    lw v1, 0x8(a1)
    or v1, v1, a3
    sw v1, 0x8(a1)
    lw v1, 0x58(a1)
    or v1, v1, a3
    sw v1, 0x58(a1)
    lw v1, 0xA8(a1)
    or v1, v1, a3
    sw v1, 0xA8(a1)
    lw v1, 0xF8(a1)
    or v1, v1, a3
    bnez v0, L003F7BDC
    sw v1, 0xF8(a1)
    sub.s $f4, $f3, $f2
    lui v0, 0x4000
    lui a0, 0x89
    addiu a0, a0, 0x15C0
    add.s $f3, $f2, $f4
    sub.s $f5, $f7, $f6
    mtc1 zero, $f0
    swc1 $f5, 0x0(s1)
    swc1 $f3, 0x4(s1)
    mtc1 v0, $f1
    nop
    adda.s $f0, $f4
    madd.s $f2, $f1, $f2
    adda.s $f0, $f5
    madd.s $f0, $f1, $f6
    swc1 $f5, 0x14(s1)
    add.s $f1, $f6, $f5
    swc1 $f2, 0x18(s1)
    swc1 $f1, 0x28(s1)
    swc1 $f3, 0x2C(s1)
    swc1 $f1, 0x3C(s1)
    swc1 $f2, 0x40(s1)
    swc1 $f5, 0x50(s1)
    swc1 $f4, 0x54(s1)
    swc1 $f5, 0x64(s1)
    swc1 $f3, 0x68(s1)
    swc1 $f1, 0x78(s1)
    swc1 $f4, 0x7C(s1)
    swc1 $f1, 0x8C(s1)
    swc1 $f3, 0x90(s1)
    swc1 $f1, 0xA0(s1)
    swc1 $f4, 0xA4(s1)
    swc1 $f1, 0xB4(s1)
    swc1 $f3, 0xB8(s1)
    swc1 $f0, 0xC8(s1)
    swc1 $f4, 0xCC(s1)
    swc1 $f0, 0xDC(s1)
    swc1 $f3, 0xE0(s1)
    swc1 $f1, 0xF0(s1)
    swc1 $f3, 0xF4(s1)
    swc1 $f1, 0x104(s1)
    swc1 $f2, 0x108(s1)
    swc1 $f0, 0x118(s1)
    swc1 $f3, 0x11C(s1)
    swc1 $f0, 0x12C(s1)
    jal func_000DA3B0
    swc1 $f2, 0x130(s1)
    lw a1, 0x14C(s1)
    jal func_005256E0
    daddu a0, v0, zero
    addiu a0, zero, 0x2
    jal func_00525760
    addiu a1, zero, 0x1
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    mtc1 v0, $f12
    daddu a1, s1, zero
    jal func_00525A30
    addiu a2, zero, 0x4
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    mtc1 v0, $f12
    addiu a1, s1, 0x50
    jal func_00525A30
    addiu a2, zero, 0x4
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    mtc1 v0, $f12
    addiu a1, s1, 0xA0
    jal func_00525A30
    addiu a2, zero, 0x4
    lui v0, 0xBF80
    addiu a0, zero, 0x1
    mtc1 v0, $f12
    addiu a1, s1, 0xF0
    jal func_00525A30
    addiu a2, zero, 0x4
    jal func_00525EC0
    nop
    addiu s0, s0, 0x1
    addiu s1, s1, 0x150
L003F7D7C:
    slti v1, s0, 0x8
    bnel v1, zero, L003F7AB4
    lui v0, 0x47E2
L003F7D88:
    ld ra, 0x50(sp)
L003F7D8C:
    lwc1 $f25, 0x14(sp)
    lq s2, 0x40(sp)
    lwc1 $f24, 0x10(sp)
    lq s1, 0x30(sp)
    lwc1 $f23, 0xC(sp)
    lq s0, 0x20(sp)
    lwc1 $f22, 0x8(sp)
    lwc1 $f21, 0x4(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x60
}
#pragma schedule on

