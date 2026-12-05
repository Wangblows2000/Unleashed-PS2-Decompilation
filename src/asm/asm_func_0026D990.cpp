/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001DA790(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA620(void);
extern "C" void func_002482F0(void);
extern "C" void func_00248520(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C3F0(void);
extern "C" void func_0024C400(void);
extern "C" void func_0024C490(void);
extern "C" void func_00253AA0(void);
extern "C" void func_00253AC0(void);
extern "C" void func_0025FE00(void);
extern "C" void func_0025FE40(void);
extern "C" void func_002600C0(void);
extern "C" void func_002600E0(void);
extern "C" void func_002676B0(void);
extern "C" void func_0026BEA0(void);
extern "C" void func_0026E600(void);
extern "C" void func_0026E6B0(void);
extern "C" void func_002AF160(void);
extern "C" void func_002AF2C0(void);
extern "C" void func_002AF310(void);
extern "C" void func_003EB6D0(void);
#pragma schedule off
extern "C" asm void func_0026D990(void) {
    addiu sp, sp, -0x330
    sd ra, 0x80(sp)
    lwc1 $f2, -0x7DA8(gp)
    sq s6, 0x70(sp)
    lwc1 $f1, -0x7C3C(gp)
    sq s5, 0x60(sp)
    mtc1 zero, $f0
    sq s4, 0x50(sp)
    daddu s5, zero, zero
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    lui a1, 0x85
    sq s0, 0x10(sp)
    addiu a1, a1, -0x5D40
    swc1 $f21, 0x4(sp)
    daddu s2, zero, zero
    swc1 $f20, 0x0(sp)
    daddu s6, zero, zero
    sw zero, 0x328(sp)
    swc1 $f2, 0x320(sp)
    sw a1, 0x32C(sp)
    swc1 $f1, 0x324(sp)
    lw a0, 0x8(a0)
    daddu s1, zero, zero
    bnez a0, L0026DB98
    addiu s0, zero, 0x1
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    lui v0, 0x85
    addiu a0, sp, 0x310
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x31C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x300
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x30C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2F0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2FC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x2E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x2EC(sp)
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x300
    jal func_000DB420
    addiu a2, s4, 0x6F0
    lui v0, 0x85
    daddu a0, s3, zero
    addiu v0, v0, -0x5D40
    daddu a1, zero, zero
    jal func_002482F0
    sw v0, 0x1DC(sp)
    lui a2, 0x7D
    daddu a0, v0, zero
    addiu a1, sp, 0x300
    jal func_002AF160
    addiu a2, a2, -0x57E0
    lbu v1, 0x4C(s4)
    daddu v0, s0, zero
    bnel v1, v0, L0026DAD0
    daddu a0, s3, zero
    daddu a0, s3, zero
    addiu a1, zero, 0x30
    jal func_0024BF30
    daddu a2, zero, zero
    b L0026DAE0
    lui v0, 0x3FC0
L0026DAD0:
    addiu a1, zero, 0x2F
    jal func_0024BF30
    daddu a2, zero, zero
    lui v0, 0x3FC0
L0026DAE0:
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    lhu v1, 0x438(s3)
    lui v0, 0x3F80
    mtc1 v0, $f1
    lwc1 $f0, -0x7C38(gp)
    andi v0, v1, 0xFFF9
    sh v0, 0x438(s3)
    lwc1 $f2, 0x700(s4)
    sub.s $f1, $f2, $f1
    c.lt.s $f1, $f0
    bc1fl L0026DB20
    lwc1 $f0, 0x1310(s3)
    mov.s $f1, $f0
    lwc1 $f0, 0x1310(s3)
L0026DB20:
    addiu v0, zero, 0x1
    addiu a0, sp, 0x1C0
    addiu a1, s4, 0x160
    addiu a2, s4, 0x6F0
    div.s $f0, $f1, $f0
    swc1 $f0, 0x6C(s4)
    sw zero, 0x24(s4)
    lw v1, 0x8(s4)
    addiu v1, v1, 0x1
    sw v1, 0x8(s4)
    jal func_000DB420
    sb v0, 0x37F(s3)
    lui a0, 0x85
    addiu v1, zero, 0x1
    addiu a0, a0, -0x5D40
    sw a0, 0x1CC(sp)
    sb zero, 0x37E(s3)
    sb v1, 0x40(s4)
    lbu v0, 0x4C(s4)
    bnel v0, v1, L0026DB88
    sw a0, 0x2EC(sp)
    sw a0, 0x2EC(sp)
    sw a0, 0x2FC(sp)
    sw a0, 0x30C(sp)
    b L0026DBC8
    sw a0, 0x31C(sp)
L0026DB88:
    sw a0, 0x2FC(sp)
    sw a0, 0x30C(sp)
    b L0026E240
    sw a0, 0x31C(sp)
L0026DB98:
    bnel a0, s0, L0026DC48
    addiu v1, zero, 0x2
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, -0x7C34(gp)
    c.lt.s $f0, $f1
    bc1fl L0026DBCC
    addiu v0, zero, 0x2
    jal func_0024C300
    daddu a0, s3, zero
    beqz v0, L0026E240
    nop
L0026DBC8:
    addiu v0, zero, 0x2
L0026DBCC:
    daddu a0, s3, zero
    jal func_001EF220
    sw v0, 0x8(s4)
    daddu a2, v0, zero
    addiu a0, sp, 0x2D0
    jal func_000ED2F0
    addiu a1, s4, 0x6F0
    lwc1 $f1, 0x2D4(sp)
    addiu a0, sp, 0x2D0
    lwc1 $f0, -0x7C30(gp)
    add.s $f0, $f1, $f0
    jal func_001F93A0
    swc1 $f0, 0x2D4(sp)
    lwc1 $f1, -0x7C38(gp)
    c.lt.s $f0, $f1
    bc1fl L0026DC18
    lwc1 $f1, 0x1310(s3)
    mov.s $f0, $f1
    lwc1 $f1, 0x1310(s3)
L0026DC18:
    lui v0, 0xC
    daddu a0, s3, zero
    ori a1, v0, 0x6A9
    div.s $f0, $f0, $f1
    nop
    swc1 $f0, 0x6C(s4)
    jal func_0024ADA0
    sw zero, 0x24(s4)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L0026E240
    sw v0, 0x2DC(sp)
L0026DC48:
    bnel a0, v1, L0026DCE8
    addiu v0, zero, 0x3
    lwc1 $f2, 0x3E0(s3)
    lui v0, 0x3F80
    lwc1 $f1, 0x24(s4)
    mtc1 v0, $f0
    nop
    add.s $f2, $f1, $f2
    swc1 $f2, 0x24(s4)
    lwc1 $f1, 0x6C(s4)
    div.s $f20, $f2, $f1
    nop
    nop
    c.lt.s $f20, $f0
    bc1tl L0026DCB8
    daddu a0, s3, zero
    addiu v0, zero, 0x3
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    mov.s $f20, $f0
    lui v0, 0xD
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    daddu a0, s3, zero
    addiu a1, zero, 0x2
    jal func_0024C490
    addiu a2, zero, 0x3
    daddu a0, s3, zero
L0026DCB8:
    jal func_002482F0
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_002AF2C0
    mov.s $f12, $f20
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    daddu s2, zero, zero
    b L0026E240
    addiu s0, zero, 0x2
L0026DCE8:
    bnel a0, v0, L0026DD04
    addiu v0, zero, 0x4
    daddu s2, s0, zero
    daddu s5, s0, zero
    sb zero, 0x37C(s3)
    b L0026E240
    daddu s0, v1, zero
L0026DD04:
    bnel a0, v0, L0026DD5C
    addiu v0, zero, 0x5
    daddu a0, s3, zero
    addiu a1, zero, 0x31
    jal func_0024BF30
    daddu a2, zero, zero
    lui v0, 0xD
    daddu a0, s3, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    jal func_002AF310
    daddu a0, v0, zero
    addiu v0, zero, 0x5
    daddu s2, s0, zero
    sw v0, 0x8(s4)
    daddu s1, s2, zero
    sb zero, 0x4C(s4)
    b L0026E240
    addiu s0, zero, 0x2
L0026DD5C:
    bnel a0, v0, L0026DD94
    addiu v0, zero, 0x6
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L0026DD88
    addiu s2, zero, 0x1
    addiu v0, zero, 0x6
    daddu a0, s4, zero
    jal func_0026E600
    sw v0, 0x8(s4)
    addiu s2, zero, 0x1
L0026DD88:
    addiu s0, zero, 0x2
    b L0026E240
    daddu s1, s2, zero
L0026DD94:
    bnel a0, v0, L0026DDB0
    addiu v0, zero, 0x7
    daddu s2, s0, zero
    daddu s6, s0, zero
    daddu s1, s0, zero
    b L0026E240
    addiu s0, zero, 0x8
L0026DDB0:
    bnel a0, v0, L0026DDF4
    addiu v0, a0, -0x8
    swc1 $f0, 0x140(s4)
    addiu a0, s3, 0x1E00
    swc1 $f0, 0x144(s4)
    swc1 $f0, 0x148(s4)
    sb zero, 0x37F(s3)
    jal func_00253AA0
    swc1 $f0, 0x60(s4)
    daddu a0, s4, zero
    daddu a2, s3, zero
    jal func_002676B0
    addiu a1, zero, 0x3
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026E5C8
    sw v1, 0x32C(sp)
L0026DDF4:
    sltiu at, v0, 0x3
    beql at, zero, L0026DF0C
    addiu v0, zero, 0xB
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, -0x7C60(gp)
    c.lt.s $f0, $f1
    bc1tl L0026DF04
    daddu s1, s0, zero
    lui v0, 0x85
    sw zero, 0x2C0(sp)
    addiu v0, v0, -0x5D40
    sw zero, 0x2C4(sp)
    sw v0, 0x2CC(sp)
    mtc1 zero, $f1
    sw zero, 0x2C8(sp)
    addiu v0, zero, 0x8
    lw v1, 0x8(s4)
    bnel v1, v0, L0026DE54
    addiu v0, zero, 0x9
    lwc1 $f0, 0x1420(s3)
    swc1 $f0, 0x2C4(sp)
    b L0026DE94
    swc1 $f1, 0x60(s4)
L0026DE54:
    bnel v1, v0, L0026DE78
    addiu v0, zero, 0xA
    lwc1 $f1, 0x1424(s3)
    neg.s $f0, $f1
    swc1 $f0, 0x2C0(sp)
    lwc1 $f0, 0x1428(s3)
    swc1 $f0, 0x2C4(sp)
    b L0026DE94
    swc1 $f1, 0x60(s4)
L0026DE78:
    bnel v1, v0, L0026DE98
    addiu a0, sp, 0x280
    lwc1 $f1, 0x1424(s3)
    swc1 $f1, 0x2C0(sp)
    lwc1 $f0, 0x1428(s3)
    swc1 $f0, 0x2C4(sp)
    swc1 $f1, 0x60(s4)
L0026DE94:
    addiu a0, sp, 0x280
L0026DE98:
    jal func_001FA490
    addiu a1, s3, 0x80
    addiu a0, sp, 0x1B0
    addiu a1, sp, 0x280
    jal func_001FA620
    addiu a2, sp, 0x2C0
    addiu a0, sp, 0x1A0
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0x1B0
    lui v0, 0x85
    addiu a0, s3, 0x1E00
    addiu v0, v0, -0x5D40
    sw v0, 0x1AC(sp)
    jal func_00253AA0
    sw v0, 0x1BC(sp)
    daddu a2, s3, zero
    daddu a0, s4, zero
    jal func_002676B0
    addiu a1, zero, 0x14
    jal func_0026E6B0
    daddu a0, s4, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x2CC(sp)
    b L0026E5C8
    sw v1, 0x32C(sp)
L0026DF04:
    b L0026E240
    addiu s0, zero, 0x8
L0026DF0C:
    bnel a0, v0, L0026E0BC
    addiu v0, a0, -0xC
    lbu v0, 0x3B(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    sltu v0, zero, v0
    bnez v0, L0026DF3C
    daddu v1, zero, zero
    lbu v0, 0x3D(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    sltu v0, zero, v0
L0026DF3C:
    bnel v0, zero, L0026DF58
    andi v0, v0, 0xFF
    lbu v0, 0x3E(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    sltu v0, zero, v0
    andi v0, v0, 0xFF
L0026DF58:
    bnel v0, zero, L0026DF68
    lwc1 $f20, -0x7D5C(gp)
    addiu v1, zero, 0x1
    lwc1 $f20, -0x7D5C(gp)
L0026DF68:
    beqz v1, L0026DFE4
    addiu s0, zero, 0x8
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f2, -0x7D28(gp)
    c.lt.s $f0, $f2
    bc1tl L0026DFA0
    lwc1 $f1, -0x7EE4(gp)
    lwc1 $f1, 0x24(s4)
    c.le.s $f2, $f1
    bc1t L0026DF9C
    nop
    addiu s1, zero, 0x1
L0026DF9C:
    lwc1 $f1, -0x7EE4(gp)
L0026DFA0:
    c.lt.s $f1, $f0
    bc1fl L0026DFE8
    mov.s $f12, $f20
    lwc1 $f1, -0x7D28(gp)
    c.lt.s $f0, $f1
    bc1f L0026DFE4
    nop
    jal func_0025FE40
    addiu a0, s3, 0x860
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    sub.s $f2, $f1, $f0
    mtc1 zero, $f1
    lwc1 $f3, -0x7CE4(gp)
    adda.s $f1, $f0
    madd.s $f20, $f3, $f2
L0026DFE4:
    mov.s $f12, $f20
L0026DFE8:
    jal func_0025FE00
    addiu a0, s3, 0x860
    beql s1, zero, L0026E018
    lbu v1, 0x34(s4)
    addiu v0, zero, 0x6
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    addiu a1, zero, 0x2D
    jal func_0024BF30
    daddu a2, zero, zero
    b L0026E0A8
    addiu a0, s3, 0x860
L0026E018:
    addiu v0, zero, 0x1
    andi v1, v1, 0x1
    sltu v1, zero, v1
    beql v1, v0, L0026E044
    lbu v0, 0x3B(s4)
    lbu v0, 0x35(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnez v0, L0026E0A4
    nop
    lbu v0, 0x3B(s4)
L0026E044:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026E060
    lbu v0, 0x3D(s4)
    addiu v0, zero, 0xC
    b L0026E09C
    sw v0, 0x8(s4)
L0026E060:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026E07C
    lbu v0, 0x3E(s4)
    addiu v0, zero, 0xD
    b L0026E09C
    sw v0, 0x8(s4)
L0026E07C:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026E098
    addiu v0, zero, 0xC
    addiu v0, zero, 0xE
    b L0026E09C
    sw v0, 0x8(s4)
L0026E098:
    sw v0, 0x8(s4)
L0026E09C:
    jal func_0024C3F0
    daddu a0, s3, zero
L0026E0A4:
    addiu a0, s3, 0x860
L0026E0A8:
    jal func_002600C0
    nop
    swc1 $f0, 0x24(s4)
    b L0026E240
    addiu s1, zero, 0x1
L0026E0BC:
    sltiu at, v0, 0x3
    beqz at, L0026E240
    nop
    addiu v0, zero, 0xC
    sw a1, 0x27C(sp)
    daddu s0, zero, zero
    swc1 $f0, 0x270(sp)
    swc1 $f0, 0x274(sp)
    bne a0, v0, L0026E108
    swc1 $f0, 0x278(sp)
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L0026E1A8
    addiu v0, zero, 0x1
    lwc1 $f0, 0x1420(s3)
    addiu s0, zero, 0x1
    swc1 $f0, 0x274(sp)
    b L0026E1A4
    sw zero, 0x60(s4)
L0026E108:
    addiu v0, zero, 0xD
    bnel a0, v0, L0026E15C
    addiu v0, zero, 0xE
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, -0x7C2C(gp)
    c.lt.s $f0, $f1
    bc1t L0026E1A4
    nop
    lwc1 $f0, 0x24(s4)
    c.le.s $f1, $f0
    bc1t L0026E1A4
    nop
    lwc1 $f1, 0x1424(s3)
    addiu s0, zero, 0x1
    neg.s $f0, $f1
    swc1 $f0, 0x270(sp)
    lwc1 $f0, 0x1428(s3)
    swc1 $f0, 0x274(sp)
    b L0026E1A4
    swc1 $f1, 0x60(s4)
L0026E15C:
    bne a0, v0, L0026E1A4
    nop
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, -0x7C28(gp)
    c.lt.s $f0, $f1
    bc1t L0026E1A4
    nop
    lwc1 $f0, 0x24(s4)
    c.le.s $f1, $f0
    bc1t L0026E1A4
    nop
    lwc1 $f1, 0x1424(s3)
    addiu s0, zero, 0x1
    swc1 $f1, 0x270(sp)
    lwc1 $f0, 0x1428(s3)
    swc1 $f0, 0x274(sp)
    swc1 $f1, 0x60(s4)
L0026E1A4:
    addiu v0, zero, 0x1
L0026E1A8:
    bnel s0, v0, L0026E220
    addiu a0, s3, 0x860
    addiu a0, sp, 0x230
    jal func_001FA490
    addiu a1, s3, 0x80
    addiu a0, sp, 0x190
    addiu a1, sp, 0x230
    jal func_001FA620
    addiu a2, sp, 0x270
    addiu a0, sp, 0x180
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu a0, s3, 0x1E00
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    jal func_00253AA0
    sw v0, 0x19C(sp)
    daddu a2, s3, zero
    daddu a0, s4, zero
    jal func_002676B0
    addiu a1, zero, 0x14
    jal func_0026E6B0
    daddu a0, s4, zero
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x27C(sp)
    b L0026E5C8
    sw v1, 0x32C(sp)
L0026E220:
    jal func_002600C0
    nop
    lui v0, 0x85
    addiu s1, zero, 0x1
    swc1 $f0, 0x24(s4)
    addiu v0, v0, -0x5D40
    addiu s0, zero, 0x8
    sw v0, 0x27C(sp)
L0026E240:
    beql s6, zero, L0026E318
    daddu a1, s0, zero
    lbu v0, 0x35(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnel v0, zero, L0026E274
    lbu v0, 0x3B(s4)
    addiu v0, zero, 0x7
    daddu a0, s4, zero
    jal func_0026E6B0
    sw v0, 0x8(s4)
    b L0026E314
    nop
L0026E274:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnel v0, zero, L0026E2B0
    addiu v0, zero, 0xB
    lbu v0, 0x3D(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnez v0, L0026E2AC
    nop
    lbu v0, 0x3E(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beql v0, zero, L0026E2DC
    lbu v0, 0x34(s4)
L0026E2AC:
    addiu v0, zero, 0xB
L0026E2B0:
    daddu a0, s3, zero
    sw v0, 0x8(s4)
    addiu a1, zero, 0x33
    jal func_0024BF30
    daddu a2, zero, zero
    lwc1 $f12, -0x7E98(gp)
    jal func_002600E0
    addiu a0, s3, 0x860
    lwc1 $f0, -0x7E98(gp)
    b L0026E314
    swc1 $f0, 0x3F4(s3)
L0026E2DC:
    andi v0, v0, 0x1
    sltu v0, zero, v0
    beqz v0, L0026E314
    nop
    jal func_0026E6B0
    daddu a0, s4, zero
    daddu a0, s4, zero
    daddu a2, s3, zero
    jal func_002676B0
    addiu a1, zero, 0x13
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026E5C8
    sw v1, 0x32C(sp)
L0026E314:
    daddu a1, s0, zero
L0026E318:
    jal func_003EB6D0
    addiu a0, s3, 0x2820
    lbu v1, 0x37C(s3)
    beql v1, zero, L0026E34C
    lw v1, 0x8(s4)
    addiu a0, sp, 0x170
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, s3, 0x14C0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026E39C
    sw v1, 0x17C(sp)
L0026E34C:
    slti v1, v1, 0x3
    bnez v1, L0026E39C
    nop
    addiu a0, sp, 0x220
    jal func_0016FF70
    addiu a1, s4, 0x6E0
    lwc1 $f12, -0x7C48(gp)
    daddu a0, s3, zero
    jal func_00248520
    addiu a1, sp, 0x220
    lwc1 $f1, 0x6F4(s4)
    daddu a0, s4, zero
    lwc1 $f0, -0x7EA0(gp)
    daddu a1, s3, zero
    addiu a2, s4, 0x160
    jal func_0026BEA0
    sub.s $f12, $f1, $f0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x22C(sp)
L0026E39C:
    beqz s1, L0026E3C4
    nop
    addiu a0, s3, 0x1E00
    addiu a1, zero, 0x7
    jal func_00253AC0
    addiu a2, s4, 0x6F0
    sw zero, 0x140(s4)
    sw zero, 0x144(s4)
    b L0026E5BC
    sw zero, 0x148(s4)
L0026E3C4:
    beqz s2, L0026E5BC
    nop
    lwc1 $f20, 0x12E8(s3)
    jal func_001EF220
    daddu a0, s3, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x210
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x130
    jal func_001F8A30
    addiu a1, s4, 0x6D0
    addiu a0, sp, 0x120
    addiu a1, sp, 0x130
    jal func_001DA790
    addiu a2, sp, 0x320
    addiu a0, sp, 0x110
    addiu a1, sp, 0x320
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu a0, sp, 0x100
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x160
    sw v0, 0x11C(sp)
    addiu a2, sp, 0x320
    jal func_000ED300
    sw v0, 0x12C(sp)
    addiu a0, sp, 0x200
    addiu a1, sp, 0x100
    jal func_000ED2F0
    addiu a2, sp, 0x210
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, -0x5D40
    jal func_001F93A0
    sw v0, 0x10C(sp)
    mov.s $f21, $f0
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x200
    jal func_0016F6F0
    mov.s $f12, $f21
    lwc1 $f12, -0x7C24(gp)
    addiu a0, sp, 0xF0
    jal func_0016F6D0
    addiu a1, s3, 0x440
    mov.s $f12, $f20
    addiu a0, sp, 0xE0
    jal func_0016F6D0
    addiu a1, sp, 0x1F0
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xF0
    jal func_000ED300
    addiu a2, sp, 0xE0
    lwc1 $f0, 0x12EC(s3)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0xD0
    addiu a2, sp, 0xC0
    sw v0, 0xCC(sp)
    swc1 $f0, 0xC4(sp)
    sw zero, 0xC0(sp)
    jal func_000ED300
    sw zero, 0xC8(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    jal func_001F93A0
    sw v0, 0xFC(sp)
    lwc1 $f12, -0x75BC(gp)
    mul.s $f20, $f0, $f12
    c.le.s $f21, $f20
    bc1tl L0026E524
    addiu a0, sp, 0xA0
    addiu a1, s4, 0x140
    addiu a0, sp, 0xB0
    jal func_000DB420
    addiu a2, sp, 0x1E0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026E55C
    sw v1, 0xBC(sp)
L0026E524:
    jal func_0016F6F0
    addiu a1, sp, 0x200
    addiu a0, sp, 0x90
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x9C(sp)
    beqz s5, L0026E55C
    sw v1, 0xAC(sp)
    lw v1, 0x8(s4)
    addiu v1, v1, 0x1
    sw v1, 0x8(s4)
L0026E55C:
    beqz s5, L0026E5A4
    nop
    jal func_0024C400
    daddu a0, s3, zero
    addiu v1, zero, 0x30
    bne v0, v1, L0026E5A4
    nop
    lui v1, 0x40E0
    mtc1 v1, $f0
    nop
    mul.s $f0, $f0, $f20
    c.lt.s $f21, $f0
    bc1f L0026E5A4
    nop
    daddu a0, s3, zero
    addiu a1, zero, 0x31
    jal func_0024BF30
    daddu a2, zero, zero
L0026E5A4:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x1EC(sp)
    sw v1, 0x1FC(sp)
    sw v1, 0x20C(sp)
    sw v1, 0x21C(sp)
L0026E5BC:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x32C(sp)
L0026E5C8:
    ld ra, 0x80(sp)
    lwc1 $f21, 0x4(sp)
    lq s6, 0x70(sp)
    lwc1 $f20, 0x0(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x330
}
#pragma schedule on

