/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000ED2F0(void);
extern "C" void func_000ED300(void);
extern "C" void func_0016F6D0(void);
extern "C" void func_0016F6F0(void);
extern "C" void func_0016FF70(void);
extern "C" void func_001EF220(void);
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F9760(void);
extern "C" void func_002482F0(void);
extern "C" void func_00248520(void);
extern "C" void func_002485E0(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C400(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002600C0(void);
extern "C" void func_002676B0(void);
extern "C" void func_0026BEA0(void);
extern "C" void func_002AF160(void);
extern "C" void func_002AF2C0(void);
extern "C" void func_002AF310(void);
extern "C" void func_002BECE0(void);
extern "C" void func_002BEE80(void);
extern "C" void func_002BEF80(void);
extern "C" void func_003ED6F0(void);
#pragma schedule off
extern "C" asm void func_0026B670(void) {
    addiu sp, sp, -0x1F0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 $f21, 0x4(sp)
    addiu a0, s1, 0x19E0
    swc1 $f20, 0x0(sp)
    jal func_002BECE0
    daddu s0, zero, zero
    addiu a0, sp, 0xF0
    addiu a1, s2, 0x160
    jal func_000DB420
    addiu a2, s1, 0x1B30
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xFC(sp)
    lw a1, 0x8(s2)
    bnel a1, zero, L0026B850
    addiu a0, zero, 0x1
    daddu a0, s1, zero
    jal func_002482F0
    daddu a1, zero, zero
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s1, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1EC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1DC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1CC(sp)
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x1BC(sp)
    addiu a0, s1, 0x19E0
    addiu a1, sp, 0x1D0
    addiu a2, sp, 0x1E0
    addiu a3, sp, 0x1B0
    jal func_002BEF80
    addiu t0, sp, 0x1C0
    daddu a0, s1, zero
    jal func_002482F0
    daddu a1, zero, zero
    lui a2, 0x7D
    daddu a0, v0, zero
    addiu a1, sp, 0x1D0
    jal func_002AF160
    addiu a2, a2, -0x57E0
    daddu a0, s1, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    lui a2, 0x7D
    daddu a0, v0, zero
    addiu a1, sp, 0x1E0
    jal func_002AF160
    addiu a2, a2, -0x57E0
    daddu a0, s1, zero
    addiu a1, zero, 0x44
    jal func_0024BF30
    daddu a2, zero, zero
    lui v0, 0x4040
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s1, 0x860
    lhu v1, 0x438(s1)
    lui v0, 0x3F80
    mtc1 v0, $f1
    lwc1 $f0, -0x7C78(gp)
    andi v0, v1, 0xFFF9
    sh v0, 0x438(s1)
    lwc1 $f2, 0x1B60(s1)
    sub.s $f1, $f2, $f1
    c.lt.s $f1, $f0
    bc1fl L0026B7F4
    lwc1 $f0, 0x1310(s1)
    mov.s $f1, $f0
    lwc1 $f0, 0x1310(s1)
L0026B7F4:
    addiu v0, zero, 0x1
    addiu a0, sp, 0xE0
    addiu a1, s2, 0x160
    addiu a2, s1, 0x1B30
    div.s $f0, $f1, $f0
    swc1 $f0, 0x6C(s2)
    sw zero, 0x24(s2)
    lw v1, 0x8(s2)
    addiu v1, v1, 0x1
    sw v1, 0x8(s2)
    jal func_000DB420
    sb v0, 0x37F(s1)
    lui a0, 0x85
    addiu v1, zero, 0x1
    addiu a0, a0, -0x5D40
    sw a0, 0xEC(sp)
    sb zero, 0x37E(s1)
    sb v1, 0x40(s2)
    sw a0, 0x1BC(sp)
    sw a0, 0x1CC(sp)
    sw a0, 0x1DC(sp)
    b L0026BA58
    sw a0, 0x1EC(sp)
L0026B850:
    bnel a1, a0, L0026B900
    addiu v1, zero, 0x2
    jal func_002600C0
    addiu a0, s1, 0x860
    lwc1 $f1, -0x7D78(gp)
    c.lt.s $f0, $f1
    bc1fl L0026B884
    addiu v0, zero, 0x2
    jal func_0024C300
    daddu a0, s1, zero
    beql v0, zero, L0026BA5C
    lbu v1, 0x37C(s1)
    addiu v0, zero, 0x2
L0026B884:
    daddu a0, s1, zero
    jal func_001EF220
    sw v0, 0x8(s2)
    daddu a2, v0, zero
    addiu a0, sp, 0x1A0
    jal func_000ED2F0
    addiu a1, s1, 0x1B30
    lwc1 $f1, 0x1A4(sp)
    addiu a0, sp, 0x1A0
    lwc1 $f0, -0x7C74(gp)
    add.s $f0, $f1, $f0
    jal func_001F93A0
    swc1 $f0, 0x1A4(sp)
    lwc1 $f1, -0x7C78(gp)
    c.lt.s $f0, $f1
    bc1fl L0026B8D0
    lwc1 $f1, 0x1310(s1)
    mov.s $f0, $f1
    lwc1 $f1, 0x1310(s1)
L0026B8D0:
    lui v0, 0xC
    daddu a0, s1, zero
    ori a1, v0, 0x6A9
    div.s $f0, $f0, $f1
    nop
    swc1 $f0, 0x6C(s2)
    jal func_0024ADA0
    sw zero, 0x24(s2)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026BA58
    sw v1, 0x1AC(sp)
L0026B900:
    bnel a1, v1, L0026B9A4
    addiu v1, zero, 0x3
    lwc1 $f2, 0x3E0(s1)
    lui v0, 0x3F80
    lwc1 $f1, 0x24(s2)
    mtc1 v0, $f0
    nop
    add.s $f2, $f1, $f2
    swc1 $f2, 0x24(s2)
    lwc1 $f1, 0x6C(s2)
    div.s $f20, $f2, $f1
    nop
    nop
    c.lt.s $f20, $f0
    bc1tl L0026B960
    daddu a0, s1, zero
    addiu v0, zero, 0x3
    daddu a0, s1, zero
    sw v0, 0x8(s2)
    mov.s $f20, $f0
    lui v0, 0xD
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    daddu a0, s1, zero
L0026B960:
    jal func_002482F0
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_002AF2C0
    mov.s $f12, $f20
    daddu a0, s1, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    jal func_002AF2C0
    mov.s $f12, $f20
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s1, 0x860
    b L0026BA58
    addiu s0, zero, 0x1
L0026B9A4:
    bnel a1, v1, L0026B9B8
    addiu v1, zero, 0x4
    daddu s0, a0, zero
    b L0026BA58
    sb zero, 0x37C(s1)
L0026B9B8:
    bnel a1, v1, L0026B9E4
    lw v1, 0x8(s2)
    daddu a0, s1, zero
    addiu a1, zero, 0x3E
    jal func_0024BF30
    daddu a2, zero, zero
    lui v0, 0xD
    daddu a0, s1, zero
    jal func_0024ADA0
    ori a1, v0, 0x6A9
    lw v1, 0x8(s2)
L0026B9E4:
    slti at, v1, 0x8
    bnez at, L0026BA58
    nop
    daddu a0, s1, zero
    jal func_002482F0
    daddu a1, zero, zero
    jal func_002AF310
    daddu a0, v0, zero
    daddu a0, s1, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    jal func_002AF310
    daddu a0, v0, zero
    daddu a0, s2, zero
    addiu a1, zero, 0xE
    jal func_002676B0
    daddu a2, s1, zero
    sw zero, 0x140(s2)
    daddu a0, s1, zero
    sw zero, 0x144(s2)
    addiu a1, zero, 0x1
    daddu a2, zero, zero
    jal func_002485E0
    sw zero, 0x148(s2)
    jal func_002BEE80
    addiu a0, s1, 0x19E0
    addiu v1, v0, -0x4000
    b L0026BE6C
    sw v1, 0x3CC(s1)
L0026BA58:
    lbu v1, 0x37C(s1)
L0026BA5C:
    beql v1, zero, L0026BA84
    lw v1, 0x8(s2)
    addiu a0, sp, 0xD0
    addiu a1, s2, 0x140
    jal func_000DB420
    addiu a2, s1, 0x14C0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026BAD4
    sw v1, 0xDC(sp)
L0026BA84:
    slti v1, v1, 0x3
    bnel v1, zero, L0026BAD8
    lw v1, 0x8(s2)
    addiu a0, sp, 0x190
    jal func_0016FF70
    addiu a1, s1, 0x1B40
    lwc1 $f12, -0x7C9C(gp)
    daddu a0, s1, zero
    jal func_00248520
    addiu a1, sp, 0x190
    lwc1 $f1, 0x1B14(s1)
    daddu a0, s2, zero
    lwc1 $f0, -0x7EA0(gp)
    daddu a1, s1, zero
    addiu a2, s2, 0x160
    jal func_0026BEA0
    sub.s $f12, $f1, $f0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x19C(sp)
L0026BAD4:
    lw v1, 0x8(s2)
L0026BAD8:
    slti v1, v1, 0x2
    bnel v1, zero, L0026BBA8
    lw v1, 0x8(s2)
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x18C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x17C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x16C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x15C(sp)
    addiu a0, s1, 0x19E0
    addiu a1, sp, 0x170
    addiu a2, sp, 0x180
    addiu a3, sp, 0x150
    jal func_002BEF80
    addiu t0, sp, 0x160
    daddu a0, s1, zero
    jal func_002482F0
    daddu a1, zero, zero
    lui a2, 0x7D
    daddu a0, v0, zero
    addiu a1, sp, 0x170
    jal func_002AF160
    addiu a2, a2, -0x57E0
    daddu a0, s1, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    lui a2, 0x7D
    daddu a0, v0, zero
    addiu a1, sp, 0x180
    jal func_002AF160
    addiu a2, a2, -0x57E0
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x15C(sp)
    sw v1, 0x16C(sp)
    sw v1, 0x17C(sp)
    sw v1, 0x18C(sp)
    lw v1, 0x8(s2)
L0026BBA8:
    slti v1, v1, 0x3
    bnez v1, L0026BDE4
    nop
    lwc1 $f21, 0x12E8(s1)
    jal func_001EF220
    daddu a0, s1, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x140
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x14C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x130
    addiu v0, v0, -0x5D40
    addiu a1, s2, 0x160
    jal func_001F9760
    sw v0, 0x13C(sp)
    lwc1 $f2, 0x134(sp)
    lui v0, 0x3FC0
    lwc1 $f1, 0x144(sp)
    mtc1 v0, $f0
    nop
    sub.s $f1, $f2, $f1
    c.le.s $f1, $f0
    bc1tl L0026BC7C
    addiu a0, sp, 0x120
    sub.s $f1, $f1, $f0
    lui v1, 0x4000
    lui v0, 0x3F80
    mtc1 v1, $f0
    nop
    div.s $f1, $f1, $f0
    nop
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L0026BC4C
    lui v0, 0x3FC0
    mov.s $f1, $f0
    lui v0, 0x3FC0
L0026BC4C:
    addiu a0, sp, 0xC0
    mtc1 v0, $f0
    addiu a1, s1, 0x1B40
    jal func_0016F6D0
    mul.s $f12, $f0, $f1
    addiu a0, sp, 0x130
    jal func_001F92E0
    addiu a1, sp, 0xC0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xCC(sp)
    addiu a0, sp, 0x120
L0026BC7C:
    addiu a1, sp, 0x130
    jal func_000ED2F0
    addiu a2, sp, 0x140
    jal func_001F93A0
    addiu a0, sp, 0x120
    mov.s $f20, $f0
    addiu a0, sp, 0x110
    addiu a1, sp, 0x120
    jal func_0016F6F0
    mov.s $f12, $f20
    lwc1 $f12, -0x7C70(gp)
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, s1, 0x440
    addiu a0, sp, 0xA0
    addiu a1, sp, 0x110
    jal func_0016F6D0
    mov.s $f12, $f21
    addiu a0, sp, 0x90
    addiu a1, sp, 0xB0
    jal func_000ED300
    addiu a2, sp, 0xA0
    lwc1 $f0, 0x12EC(s1)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x100
    addiu a1, sp, 0x90
    addiu a2, sp, 0x80
    sw v0, 0x8C(sp)
    swc1 $f0, 0x84(sp)
    sw zero, 0x80(sp)
    jal func_000ED300
    sw zero, 0x88(sp)
    lwc1 $f12, -0x75BC(gp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x8C(sp)
    mul.s $f0, $f21, $f12
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    c.le.s $f20, $f0
    bc1t L0026BD48
    sw v0, 0xBC(sp)
    addiu a0, sp, 0x70
    addiu a1, s2, 0x140
    jal func_000DB420
    addiu a2, sp, 0x100
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L0026BD80
    sw v1, 0x7C(sp)
L0026BD48:
    addiu a0, sp, 0x60
    jal func_0016F6F0
    addiu a1, sp, 0x120
    addiu a0, sp, 0x50
    addiu a1, s2, 0x140
    jal func_000DB420
    addiu a2, sp, 0x60
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x5C(sp)
    sw v1, 0x6C(sp)
    lw v1, 0x8(s2)
    addiu v1, v1, 0x1
    sw v1, 0x8(s2)
L0026BD80:
    lw a0, 0x8(s2)
    addiu v1, zero, 0x3
    bne a0, v1, L0026BDC8
    nop
    lui v1, 0x3F80
    mtc1 v1, $f0
    nop
    c.lt.s $f20, $f0
    bc1f L0026BDC8
    nop
    jal func_0024C400
    daddu a0, s1, zero
    addiu a1, zero, 0x3E
    beq v0, a1, L0026BDC8
    nop
    daddu a0, s1, zero
    jal func_0024BF30
    daddu a2, zero, zero
L0026BDC8:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x10C(sp)
    sw v1, 0x11C(sp)
    sw v1, 0x12C(sp)
    sw v1, 0x13C(sp)
    sw v1, 0x14C(sp)
L0026BDE4:
    beql s0, zero, L0026BE70
    ld ra, 0x40(sp)
    lwc1 $f12, 0x3E0(s1)
    jal func_003ED6F0
    addiu a0, s1, 0x34B0
    beqz v0, L0026BE6C
    nop
    daddu a0, s2, zero
    daddu a1, zero, zero
    jal func_002676B0
    daddu a2, s1, zero
    daddu a0, s1, zero
    jal func_002482F0
    daddu a1, zero, zero
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s1, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s1, zero
    jal func_002482F0
    daddu a1, zero, zero
    jal func_002AF310
    daddu a0, v0, zero
    daddu a0, s1, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    jal func_002AF310
    daddu a0, v0, zero
    sb zero, 0x37F(s1)
L0026BE6C:
    ld ra, 0x40(sp)
L0026BE70:
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x1F0
}
#pragma schedule on

