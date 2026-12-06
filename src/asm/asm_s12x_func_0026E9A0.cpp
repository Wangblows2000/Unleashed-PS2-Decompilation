/* ASM FALLBACK: 4 C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_002485E0(void);
extern "C" void func_00248680(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C400(void);
extern "C" void func_002600E0(void);
extern "C" void func_00272790(void);
extern "C" void func_00273470(void);
extern "C" void func_002735A0(void);
extern "C" void func_00273890(void);
extern "C" void func_00273B50(void);
extern "C" void func_00274960(void);
extern "C" void func_002BD3C0(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_003EC5A0(void);
extern "C" void func_003EE0D0(void);
extern "C" void func_00516E00(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_0026E9A0(void) {
    addiu sp, sp, -0x130
    sd ra, 0x50(sp)
    sq s3, 0x40(sp)
    sq s2, 0x30(sp)
    daddu s3, a0, zero
    sq s1, 0x20(sp)
    daddu s2, a1, zero
    sq s0, 0x10(sp)
    daddu a0, s2, zero
    jal func_0024C400
    swc1 $f20, 0x0(sp)
    daddu s0, v0, zero
    sw zero, 0x128(sp)
    sw s0, 0x12C(sp)
    mtc1 zero, $f0
    lw v0, 0x8(s3)
    bnez v0, L0026EA44
    daddu s1, zero, zero
    swc1 $f0, 0x24(s3)
    daddu a0, s2, zero
    lw v0, 0x8(s3)
    addiu a1, zero, 0x1
    addiu v0, v0, 0x1
    jal func_00248680
    sw v0, 0x8(s3)
    daddu a0, s2, zero
    addiu a1, zero, 0x32
    jal func_0024BF30
    daddu a2, zero, zero
    addiu v1, zero, 0x1
    lui v0, 0x3F00
    sb v1, 0x4C(s3)
    mtc1 v0, $f12
    jal func_002BD3C0
    addiu a0, s3, 0x590
    lui v0, 0x4F
    daddu a0, s2, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    b L0026EA84
    sw v0, 0x28(s3)
L0026EA44:
    lwc1 $f1, 0x3E0(s2)
    addiu v0, zero, 0x1
    lwc1 $f0, 0x24(s3)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x24(s3)
    lw v1, 0x41C(s2)
    bnel v1, v0, L0026EA88
    lw a1, 0x3CC(s2)
    lwc1 $f1, 0x24(s3)
    lwc1 $f0, -0x7DA8(gp)
    c.lt.s $f1, $f0
    bc1t L0026EA84
    nop
    daddu a0, s2, zero
    jal func_00248680
    daddu a1, zero, zero
L0026EA84:
    lw a1, 0x3CC(s2)
L0026EA88:
    jal func_001FA2C0
    addiu a0, sp, 0xE0
    lui a2, 0x88
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xE0
    jal func_001DA790
    addiu a2, a2, 0xF30
    lw v1, 0x2C(s3)
    bnel v1, zero, L0026EAEC
    lwc1 $f2, 0x68(s3)
    lbu v0, 0x37E(s2)
    bnez v0, L0026EAE8
    nop
    lwc1 $f1, 0x68(s3)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1f L0026EAE8
    nop
    lwc1 $f1, 0x60(s3)
    lwc1 $f0, -0x7EF0(gp)
    mul.s $f0, $f1, $f0
    b L0026EC54
    swc1 $f0, 0x60(s3)
L0026EAE8:
    lwc1 $f2, 0x68(s3)
L0026EAEC:
    mtc1 zero, $f0
    nop
    c.le.s $f2, $f0
    bc1t L0026EB24
    nop
    lwc1 $f0, 0x3DC(s2)
    lui v0, 0x4270
    mtc1 v0, $f1
    nop
    div.s $f0, $f0, $f1
    nop
    sub.s $f0, $f2, $f0
    b L0026EC54
    swc1 $f0, 0x68(s3)
L0026EB24:
    beql v1, zero, L0026EC58
    lw v0, 0x8(s3)
    lwc1 $f1, 0x60(s3)
    lwc1 $f0, 0x1430(s2)
    c.lt.s $f1, $f0
    bc1f L0026EC54
    nop
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0xCC(sp)
    lwc1 $f0, 0x68(s3)
    mtc1 zero, $f2
    nop
    c.le.s $f0, $f2
    bc1tl L0026EB90
    lw a1, 0x8C(s3)
    lwc1 $f1, 0x148(s3)
    addiu a0, sp, 0xC0
    lwc1 $f0, 0x140(s3)
    swc1 $f0, 0xC0(sp)
    swc1 $f2, 0xC4(sp)
    jal Vec3_Normalize
    swc1 $f1, 0xC8(sp)
    b L0026EBD0
    lwc1 $f6, 0x1434(s2)
L0026EB90:
    jal func_001FA2C0
    addiu a0, sp, 0x80
    lui a2, 0x88
    addiu a0, sp, 0x70
    addiu a1, sp, 0x80
    jal func_001DA790
    addiu a2, a2, 0xF30
    addiu a0, sp, 0x60
    addiu a1, sp, 0xC0
    jal func_000DB420
    addiu a2, sp, 0x70
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x6C(sp)
    sw v0, 0x7C(sp)
    lwc1 $f6, 0x1434(s2)
L0026EBD0:
    lui v0, 0x4270
    lwc1 $f5, 0x3DC(s2)
    mtc1 v0, $f4
    lwc1 $f0, 0x140(s3)
    mul.s $f5, $f6, $f5
    div.s $f4, $f5, $f4
    mtc1 zero, $f2
    lwc1 $f3, 0xC0(sp)
    adda.s $f2, $f0
    lwc1 $f1, 0xC8(sp)
    madd.s $f3, $f3, $f4
    swc1 $f3, 0xD0(sp)
    lwc1 $f0, 0x148(s3)
    adda.s $f2, $f0
    madd.s $f0, $f1, $f4
    mula.s $f0, $f0
    swc1 $f0, 0xD8(sp)
    jal func_00516E00
    madd.s $f12, $f3, $f3
    swc1 $f0, 0x60(s3)
    lwc1 $f1, 0x1430(s2)
    lwc1 $f0, 0x60(s3)
    c.le.s $f0, $f1
    bc1tl L0026EC3C
    lwc1 $f0, 0xD0(sp)
    swc1 $f1, 0x60(s3)
    lwc1 $f0, 0xD0(sp)
L0026EC3C:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    swc1 $f0, 0x140(s3)
    lwc1 $f0, 0xD8(sp)
    swc1 $f0, 0x148(s3)
    sw v0, 0xCC(sp)
L0026EC54:
    lw v0, 0x8(s3)
L0026EC58:
    blezl v0, L0026ECAC
    lwc1 $f1, 0x24(s3)
    daddu a0, s3, zero
    daddu a1, s2, zero
    addiu a2, sp, 0x12C
    jal func_00272790
    addiu a3, sp, 0x128
    beqz v0, L0026ECA8
    nop
    lwc1 $f12, -0x7CB0(gp)
    addiu a0, s3, 0x710
    jal func_00274960
    addiu a1, zero, 0x1
    daddu a0, s2, zero
    jal func_00248680
    addiu a1, zero, 0x2
    jal func_003EE0D0
    addiu a0, s3, 0x7F8
    b L0026ED34
    addiu s1, zero, 0x1
L0026ECA8:
    lwc1 $f1, 0x24(s3)
L0026ECAC:
    lwc1 $f0, 0x142C(s2)
    c.le.s $f1, $f0
    bc1t L0026ECC4
    daddu v1, zero, zero
    b L0026ECFC
    addiu v1, zero, 0x1
L0026ECC4:
    lwc1 $f1, 0x144(s3)
    mtc1 zero, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L0026ECFC
    nop
    lwc1 $f1, 0x14B0(s2)
    lui v0, 0x3FC0
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1f L0026ECFC
    nop
    addiu v1, zero, 0x1
L0026ECFC:
    beql v1, zero, L0026ED38
    lw a1, 0x12C(sp)
    lwc1 $f1, 0x60(s3)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0026ED2C
    addiu v0, zero, 0xC
    addiu v0, zero, 0xD
    b L0026ED30
    sw v0, 0x12C(sp)
L0026ED2C:
    sw v0, 0x12C(sp)
L0026ED30:
    sb zero, 0x37F(s2)
L0026ED34:
    lw a1, 0x12C(sp)
L0026ED38:
    beql a1, s0, L0026EE14
    daddu a0, s2, zero
    lw v0, 0x430(s2)
    lhu v0, 0x6(v0)
    andi v0, v0, 0x2
    bnez v0, L0026EE10
    nop
    daddu a0, s2, zero
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f20, 0x128(sp)
    addiu a0, s2, 0x860
    jal func_002600E0
    mov.s $f12, $f20
    swc1 $f20, 0x3F4(s2)
    lw s0, 0x28(s3)
    bltz s0, L0026EE10
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L0026EDD8
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L0026EDC8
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
    addiu a2, a2, 0x1080
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L0026EDC8:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L0026EDD8:
    beql v1, zero, L0026EE0C
    addiu v0, zero, -0x1
    lbu v0, 0x0(v1)
    beqz v0, L0026EE08
    nop
    lw a0, 0x4(v1)
    beqz a0, L0026EE08
    nop
    addiu a2, zero, -0x1
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L0026EE08:
    addiu v0, zero, -0x1
L0026EE0C:
    sw v0, 0x28(s3)
L0026EE10:
    daddu a0, s2, zero
L0026EE14:
    jal func_001EF220
    nop
    lwc1 $f12, 0x4(v0)
    jal func_003EC5A0
    addiu a0, s3, 0x7A4
    beqz v0, L0026EE64
    nop
    daddu a0, s2, zero
    daddu a1, zero, zero
    jal func_002485E0
    daddu a2, zero, zero
    beqz s1, L0026EE64
    nop
    addiu v1, zero, 0x1
    sb v1, 0x398(s2)
    sb zero, 0x47(s3)
    sb zero, 0x381(s2)
    lw v1, 0x2648(s2)
    addiu v1, v1, 0x1
    sw v1, 0x2648(s2)
L0026EE64:
    beql s1, zero, L0026EE80
    daddu a0, s3, zero
    lui v1, 0x85
    sb zero, 0x37F(s2)
    addiu v1, v1, -0x5D40
    b L0026EED4
    sw v1, 0xDC(sp)
L0026EE80:
    daddu a1, s2, zero
    jal func_00273470
    daddu a2, zero, zero
    bnez v0, L0026EEC8
    nop
    daddu a0, s3, zero
    jal func_002735A0
    daddu a1, s2, zero
    bnez v0, L0026EEC8
    nop
    daddu a0, s3, zero
    jal func_00273890
    daddu a1, s2, zero
    bnez v0, L0026EEC8
    nop
    daddu a0, s3, zero
    jal func_00273B50
    daddu a1, s2, zero
L0026EEC8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xDC(sp)
L0026EED4:
    ld ra, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x130
}
#pragma schedule on

