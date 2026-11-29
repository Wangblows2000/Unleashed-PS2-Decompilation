/* ASM FALLBACK: 2 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_001EF1E0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00364F90(void);
extern "C" void func_003689C0(void);
extern "C" void func_00368DF0(void);
extern "C" void func_004E8DF0(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067AFC8(void);
extern "C" void func_0067B2A0(void);
#pragma schedule off
extern "C" asm void func_004EA840(void) {
    addiu sp, sp, -0x70
    lui v0, 0x85
    sd ra, 0x40(sp)
    addiu v0, v0, -0x5D40
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a0, zero
    swc1 $f23, 0xC(sp)
    addiu a0, sp, 0x50
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    jal func_001F94C0
    sw v0, 0x5C(sp)
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004EA8D4
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004EA8C4
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x8A
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, -0x76E0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L004EA8C4:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004EA8D4:
    jal func_000E19A0
    nop
    lhu v1, 0x7B4(s1)
    daddu s0, v0, zero
    addiu v0, zero, 0xCD9
    beq v1, v0, L004EADF8
    addiu a0, zero, 0x1
    beqz v1, L004EA900
    nop
    b L004EAE7C
    nop
L004EA900:
    jal func_00364F90
    nop
    jal func_003689C0
    daddu a0, v0, zero
    sw v0, 0x7A4(s1)
    addiu a0, sp, 0x60
    lw a2, 0x478(s1)
    lw s2, 0x28(s1)
    jal func_004E8DF0
    daddu a1, s1, zero
    lw a2, 0x7A4(s1)
    addiu a0, sp, 0x68
    jal func_004E8DF0
    daddu a1, s1, zero
    mtc1 s2, $f0
    lui a0, 0x3F80
    cvt.s.w $f0, $f0
    lui v0, 0x7C
    lui v1, 0x7C
    lwc1 $f1, 0x68(sp)
    swc1 $f1, 0x514(s1)
    mtc1 a0, $f1
    nop
    div.s $f2, $f1, $f0
    lwc1 $f3, 0x6C(sp)
    lwc1 $f0, 0x3380(v0)
    swc1 $f3, 0x518(s1)
    lwc1 $f3, 0x60(sp)
    swc1 $f3, 0x51C(s1)
    lwc1 $f3, 0x64(sp)
    swc1 $f3, 0x520(s1)
    swc1 $f2, 0x524(s1)
    swc1 $f2, 0x528(s1)
    lwc1 $f4, 0x514(s1)
    lwc1 $f2, 0x51C(s1)
    lwc1 $f3, 0x518(s1)
    sub.s $f2, $f2, $f4
    abs.s $f2, $f2
    c.le.s $f2, $f0
    bc1t L004EA9DC
    lwc1 $f1, 0x3380(v1)
    mtc1 zero, $f0
    nop
    c.lt.s $f4, $f0
    bc1fl L004EA9CC
    adda.s $f0, $f4
    adda.s $f0, $f4
    lui v0, 0x4000
    mtc1 v0, $f0
    b L004EA9DC
    madd.s $f4, $f0, $f1
L004EA9CC:
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    msub.s $f4, $f0, $f1
L004EA9DC:
    swc1 $f4, 0x514(s1)
    lui v0, 0x4080
    swc1 $f3, 0x518(s1)
    sw zero, 0x528(s1)
    sw zero, 0x678(s1)
    sw v0, 0x674(s1)
    lw v1, 0x7A4(s1)
    sll v0, v1, 3
    subu v0, v0, v1
    sll v0, v0, 4
    addu v0, s1, v0
    jal func_001F93A0
    addiu a0, v0, 0x50
    lw v1, 0x478(s1)
    mov.s $f21, $f0
    sll v0, v1, 3
    subu v0, v0, v1
    sll v0, v0, 4
    addu v0, s1, v0
    jal func_001F93A0
    addiu a0, v0, 0x50
    c.eq.s $f21, $f0
    bc1t L004EAA5C
    mov.s $f20, $f0
    add.s $f1, $f21, $f0
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    div.s $f0, $f1, $f0
    nop
    nop
    nop
L004EAA5C:
    lwc1 $f1, -0x7744(gp)
    swc1 $f0, 0x68C(s1)
    add.s $f0, $f0, $f1
    jal func_00364F90
    swc1 $f0, 0x68C(s1)
    jal func_00368DF0
    daddu a0, v0, zero
    addiu v1, zero, 0x3
    beql v0, v1, L004EAB74
    lw a0, 0x7A4(s1)
    addiu a0, zero, 0x2
    beql v0, a0, L004EAAE4
    lw a0, 0x7A4(s1)
    addiu v1, zero, 0x1
    beql v0, v1, L004EAAA4
    lw v1, 0x7A4(s1)
    b L004EAC50
    lui v0, 0x4080
L004EAAA4:
    bnel v1, zero, L004EAABC
    addiu v0, zero, 0x2
    lw v0, 0x478(s1)
    beql v0, a0, L004EAAD4
    lwc1 $f1, 0x68C(s1)
    addiu v0, zero, 0x2
L004EAABC:
    bne v1, v0, L004EAC4C
    nop
    lw v0, 0x478(s1)
    bnez v0, L004EAC4C
    nop
    lwc1 $f1, 0x68C(s1)
L004EAAD4:
    lwc1 $f0, -0x7670(gp)
    add.s $f0, $f1, $f0
    b L004EAC4C
    swc1 $f0, 0x68C(s1)
L004EAAE4:
    bnel a0, zero, L004EAB00
    addiu v0, zero, 0x4
    lw v1, 0x478(s1)
    addiu v0, zero, 0x4
    beql v1, v0, L004EAB18
    lwc1 $f1, 0x68C(s1)
    addiu v0, zero, 0x4
L004EAB00:
    bnel a0, v0, L004EAB30
    lw a0, 0x7A4(s1)
    lw v0, 0x478(s1)
    bnez v0, L004EAB2C
    nop
    lwc1 $f1, 0x68C(s1)
L004EAB18:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    add.s $f0, $f1, $f0
    swc1 $f0, 0x68C(s1)
L004EAB2C:
    lw a0, 0x7A4(s1)
L004EAB30:
    bnel a0, zero, L004EAB4C
    addiu v0, zero, 0x2
    lw v1, 0x478(s1)
    addiu v0, zero, 0x2
    beql v1, v0, L004EAB64
    lwc1 $f1, 0x68C(s1)
    addiu v0, zero, 0x2
L004EAB4C:
    bne a0, v0, L004EAC4C
    nop
    lw v0, 0x478(s1)
    bnez v0, L004EAC4C
    nop
    lwc1 $f1, 0x68C(s1)
L004EAB64:
    lwc1 $f0, -0x7670(gp)
    add.s $f0, $f1, $f0
    b L004EAC4C
    swc1 $f0, 0x68C(s1)
L004EAB74:
    bnel a0, zero, L004EAB90
    addiu v0, zero, 0x2
    lw v1, 0x478(s1)
    addiu v0, zero, 0x2
    beql v1, v0, L004EABA8
    lwc1 $f1, 0x68C(s1)
    addiu v0, zero, 0x2
L004EAB90:
    bnel a0, v0, L004EABB8
    lw a0, 0x7A4(s1)
    lw v0, 0x478(s1)
    bnez v0, L004EABB4
    nop
    lwc1 $f1, 0x68C(s1)
L004EABA8:
    lwc1 $f0, -0x76D0(gp)
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x68C(s1)
L004EABB4:
    lw a0, 0x7A4(s1)
L004EABB8:
    addiu v0, zero, 0x1
    bnel a0, v0, L004EABD8
    addiu v0, zero, 0x2
    lw v1, 0x478(s1)
    addiu v0, zero, 0x2
    beql v1, v0, L004EABF4
    lwc1 $f1, 0x68C(s1)
    addiu v0, zero, 0x2
L004EABD8:
    bnel a0, v0, L004EAC04
    lw a0, 0x7A4(s1)
    lw v1, 0x478(s1)
    addiu v0, zero, 0x1
    bne v1, v0, L004EAC00
    nop
    lwc1 $f1, 0x68C(s1)
L004EABF4:
    lwc1 $f0, -0x76D0(gp)
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x68C(s1)
L004EAC00:
    lw a0, 0x7A4(s1)
L004EAC04:
    addiu v0, zero, 0x3
    bnel a0, v0, L004EAC24
    addiu v0, zero, 0x2
    lw v1, 0x478(s1)
    addiu v0, zero, 0x2
    beql v1, v0, L004EAC40
    lwc1 $f1, 0x68C(s1)
    addiu v0, zero, 0x2
L004EAC24:
    bne a0, v0, L004EAC4C
    nop
    lw v1, 0x478(s1)
    addiu v0, zero, 0x3
    bne v1, v0, L004EAC4C
    nop
    lwc1 $f1, 0x68C(s1)
L004EAC40:
    lwc1 $f0, -0x76D0(gp)
    sub.s $f0, $f1, $f0
    swc1 $f0, 0x68C(s1)
L004EAC4C:
    lui v0, 0x4080
L004EAC50:
    mtc1 v0, $f2
    lui v0, 0x4000
    add.s $f1, $f21, $f20
    mtc1 v0, $f0
    lwc1 $f4, 0x68C(s1)
    lwc1 $f3, -0x7744(gp)
    mula.s $f0, $f1
    add.s $f0, $f3, $f4
    msub.s $f0, $f2, $f0
    swc1 $f0, 0x680(s1)
    sub.s $f0, $f20, $f21
    swc1 $f0, 0x684(s1)
    b L004EAE68
    swc1 $f21, 0x688(s1)
L004EAC88:
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.lt.s $f4, $f0
    bc1tl L004EACAC
    lwc1 $f1, 0x514(s1)
    lwc1 $f21, 0x520(s1)
    b L004EACE4
    lwc1 $f20, 0x51C(s1)
L004EACAC:
    lwc1 $f0, 0x51C(s1)
    mtc1 zero, $f3
    nop
    adda.s $f3, $f1
    sub.s $f0, $f0, $f1
    madd.s $f20, $f4, $f0
    lwc1 $f2, 0x518(s1)
    lwc1 $f1, 0x520(s1)
    lwc1 $f0, 0x524(s1)
    adda.s $f3, $f2
    sub.s $f1, $f1, $f2
    add.s $f0, $f4, $f0
    madd.s $f21, $f4, $f1
    swc1 $f0, 0x528(s1)
L004EACE4:
    lwc1 $f1, 0x678(s1)
    lui v0, 0x3F80
    lw v1, 0x28(s1)
    mtc1 v0, $f0
    nop
    cvt.s.w $f2, $f1
    addiu v0, v1, -0x1
    mtc1 v0, $f1
    nop
    cvt.s.w $f1, $f1
    div.s $f4, $f2, $f1
    nop
    nop
    c.lt.s $f4, $f0
    bc1tl L004EAD34
    lwc1 $f3, 0x680(s1)
    lwc1 $f1, 0x688(s1)
    lwc1 $f0, 0x684(s1)
    b L004EAD50
    add.s $f23, $f1, $f0
L004EAD34:
    sub.s $f2, $f4, $f0
    lwc1 $f1, 0x684(s1)
    mul.s $f3, $f3, $f4
    mula.s $f1, $f4
    lwc1 $f0, 0x688(s1)
    madd.s $f1, $f2, $f3
    add.s $f23, $f0, $f1
L004EAD50:
    lwc1 $f0, -0x76C8(gp)
    mov.s $f12, $f21
    jal func_0067AFC8
    add.s $f23, $f23, $f0
    mov.s $f22, $f0
    jal func_0067B2A0
    mov.s $f12, $f20
    mul.s $f0, $f23, $f0
    mul.s $f0, $f0, $f22
    mov.s $f12, $f21
    jal func_0067B2A0
    swc1 $f0, 0x50(sp)
    mul.s $f0, $f23, $f0
    lui v0, 0xBF80
    mtc1 v0, $f1
    nop
    mul.s $f0, $f1, $f0
    mov.s $f12, $f21
    jal func_0067AFC8
    swc1 $f0, 0x54(sp)
    mov.s $f12, $f20
    jal func_0067AFC8
    mov.s $f20, $f0
    mul.s $f0, $f23, $f0
    mul.s $f0, $f0, $f20
    swc1 $f0, 0x58(sp)
    lw v1, 0x678(s1)
    lw v0, 0x20(s1)
    sll v1, v1, 2
    addu v0, v0, v1
    lw a0, 0x0(v0)
    jal func_001EF1E0
    addiu a1, sp, 0x50
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x44C0(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    addiu v0, zero, 0xCD9
    daddu a0, zero, zero
    sh v0, 0x7B4(s1)
L004EADF8:
    dsll32 v0, a0, 24
    dsra32 v0, v0, 24
    beqz v0, L004EAE28
    nop
    lwc1 $f2, 0x690(s1)
    lwc1 $f1, 0x674(s1)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1t L004EAE3C
    swc1 $f1, 0x674(s1)
L004EAE28:
    lui v1, 0x85
    addiu v0, zero, 0x1
    addiu v1, v1, -0x5D40
    b L004EAE90
    sw v1, 0x5C(sp)
L004EAE3C:
    lw v1, 0x678(s1)
    lui v0, 0x4080
    addiu v1, v1, 0x1
    sw v1, 0x678(s1)
    sw v0, 0x674(s1)
    lw v0, 0x0(s0)
    andi v0, v0, 0x1
    beql v0, zero, L004EAE6C
    lw v1, 0x678(s1)
    lui v0, 0x3F80
    sw v0, 0x674(s1)
L004EAE68:
    lw v1, 0x678(s1)
L004EAE6C:
    lw v0, 0x28(s1)
    slt v0, v1, v0
    bnel v0, zero, L004EAC88
    lwc1 $f4, 0x528(s1)
L004EAE7C:
    lui v0, 0x85
    sh zero, 0x7B4(s1)
    addiu v0, v0, -0x5D40
    sw v0, 0x5C(sp)
    addiu v0, zero, 0x3
L004EAE90:
    ld ra, 0x40(sp)
    lwc1 $f23, 0xC(sp)
    lq s2, 0x30(sp)
    lwc1 $f22, 0x8(sp)
    lq s1, 0x20(sp)
    lwc1 $f21, 0x4(sp)
    lq s0, 0x10(sp)
    lwc1 $f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
#pragma schedule on

