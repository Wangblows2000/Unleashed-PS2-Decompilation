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
extern "C" void func_001F92E0(void);
extern "C" void func_001F93A0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F94D0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001F9760(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_002482F0(void);
extern "C" void func_00248520(void);
extern "C" void func_002485E0(void);
extern "C" void func_0024ADA0(void);
extern "C" void func_0024BF30(void);
extern "C" void func_0024C2C0(void);
extern "C" void func_0024C300(void);
extern "C" void func_0024C490(void);
extern "C" void func_0025FE00(void);
extern "C" void func_002600C0(void);
extern "C" void func_002676B0(void);
extern "C" void func_002726C0(void);
extern "C" void func_002AF1D0(void);
extern "C" void func_002AF2C0(void);
extern "C" void func_002AF300(void);
extern "C" void func_002AF310(void);
extern "C" void func_003EB6D0(void);
#pragma schedule off
extern "C" asm void func_00269390(void) {
    addiu sp, sp, -0x290
    sd ra, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, a1, zero
    sq s1, 0x20(sp)
    daddu s2, zero, zero
    sq s0, 0x10(sp)
    daddu s1, zero, zero
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v1, 0x8(a0)
    lbu s5, 0x37C(a1)
    bnez v1, L00269498
    daddu s0, zero, zero
    daddu a0, s3, zero
    addiu a1, zero, 0x1C
    jal func_0024BF30
    daddu a2, zero, zero
    lui v0, 0x3FC0
    mtc1 v0, $f12
    jal func_0025FE00
    addiu a0, s3, 0x860
    lw v1, 0x8(s4)
    addiu v0, zero, 0x1
    addiu a0, sp, 0x1A0
    addiu a1, s4, 0x160
    addiu a2, s3, 0x1620
    addiu v1, v1, 0x1
    sw v1, 0x8(s4)
    jal func_000DB420
    sb v0, 0x37F(s3)
    lui v0, 0x85
    addiu a0, sp, 0x280
    addiu v0, v0, -0x5D40
    addiu a1, s3, 0x1630
    sw v0, 0x1AC(sp)
    jal func_001F9760
    sw v0, 0x28C(sp)
    addiu a0, sp, 0x190
    daddu a1, s4, zero
    addiu a2, s4, 0x160
    addiu a3, sp, 0x280
    jal func_002726C0
    daddu t0, zero, zero
    addiu a0, sp, 0x180
    addiu a1, s4, 0x160
    jal func_000DB420
    addiu a2, sp, 0x190
    lui v0, 0x85
    addiu s1, zero, 0x1
    addiu v0, v0, -0x5D40
    sw v0, 0x18C(sp)
    sw v0, 0x19C(sp)
    sw zero, 0x170(s4)
    sw zero, 0x174(s4)
    sw zero, 0x178(s4)
    sb zero, 0x37E(s3)
    sw zero, 0x24(s4)
    sb s1, 0x40(s4)
    sb zero, 0x4D(s4)
    b L002698C4
    sw v0, 0x28C(sp)
L00269498:
    addiu a1, zero, 0x1
    bnel v1, a1, L00269610
    addiu v0, zero, 0x2
    jal func_002600C0
    addiu a0, s3, 0x860
    lwc1 $f1, -0x7CA0(gp)
    c.lt.s $f0, $f1
    bc1fl L002694D0
    addiu a0, sp, 0x270
    jal func_0024C300
    daddu a0, s3, zero
    beql v0, zero, L002698C8
    lbu v0, 0x37C(s3)
    addiu a0, sp, 0x270
L002694D0:
    addiu a1, s3, 0x1650
    jal func_000ED2F0
    addiu a2, s3, 0x1640
    jal Vec3_Normalize
    addiu a0, sp, 0x270
    lui v0, 0x3F80
    mtc1 v0, $f12
    jal func_001F94D0
    addiu a0, sp, 0x270
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    lui a2, 0x7D
    daddu a0, v0, zero
    addiu a1, s3, 0x1650
    addiu a2, a2, -0x57E0
    jal func_002AF1D0
    addiu a3, sp, 0x270
    addiu a0, sp, 0x170
    jal func_0016FF70
    addiu a1, sp, 0x270
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    lui a2, 0x7D
    daddu a0, v0, zero
    addiu a1, s3, 0x1640
    addiu a2, a2, -0x57E0
    jal func_002AF1D0
    addiu a3, sp, 0x170
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x17C(sp)
    lwc1 $f1, -0x6BFC(gp)
    lwc1 $f2, 0x1600(s3)
    lwc1 $f0, -0x7CC4(gp)
    sub.s $f2, $f2, $f1
    c.lt.s $f2, $f0
    bc1fl L002695A8
    lwc1 $f1, 0x12D0(s3)
    mov.s $f2, $f0
    lwc1 $f1, 0x12D0(s3)
L002695A8:
    lui v0, 0x41F0
    mtc1 v0, $f0
    nop
    div.s $f1, $f2, $f1
    mul.s $f0, $f0, $f1
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    slti at, v0, 0x4
    beqz at, L002695DC
    sw v0, 0x14(s4)
    addiu v0, zero, 0x4
    sw v0, 0x14(s4)
L002695DC:
    sw zero, 0xC(s4)
    lui v0, 0xC
    lw v1, 0x8(s4)
    ori a1, v0, 0x6A9
    daddu a0, s3, zero
    addiu v0, v1, 0x1
    sw v0, 0x8(s4)
    jal func_0024ADA0
    sw zero, 0x24(s4)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L002698C4
    sw v0, 0x27C(sp)
L00269610:
    bnel v1, v0, L002696D0
    addiu v0, zero, 0x3
    sb zero, 0x40(s4)
    lw v1, 0x14(s4)
    lw v0, 0xC(s4)
    slt at, v1, v0
    bnel at, zero, L002696A4
    lw v1, 0x8(s4)
    mtc1 v0, $f0
    nop
    cvt.s.w $f1, $f0
    lui v0, 0x3F80
    mtc1 v1, $f0
    nop
    cvt.s.w $f0, $f0
    div.s $f20, $f1, $f0
    nop
    mtc1 v0, $f0
    nop
    c.le.s $f20, $f0
    bc1tl L00269670
    daddu a0, s3, zero
    mov.s $f20, $f0
    daddu a0, s3, zero
L00269670:
    jal func_002482F0
    daddu a1, zero, zero
    daddu a0, v0, zero
    jal func_002AF2C0
    mov.s $f12, $f20
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    jal func_002AF2C0
    mov.s $f12, $f20
    b L002696C8
    addiu s1, zero, 0x1
L002696A4:
    lui v0, 0xD
    ori a1, v0, 0x6A9
    daddu a0, s3, zero
    addiu v0, v1, 0x1
    sw v0, 0x8(s4)
    sw zero, 0xC(s4)
    jal func_0024ADA0
    sb zero, 0x37C(s3)
    addiu s1, zero, 0x1
L002696C8:
    b L002698C4
    daddu s0, s1, zero
L002696D0:
    bnel v1, v0, L00269714
    addiu v0, zero, 0x4
    bnel s5, zero, L0026970C
    sb zero, 0x37C(s3)
    lwc1 $f1, 0x444(s3)
    lui v0, 0x3F80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1t L00269708
    nop
    daddu a0, s3, zero
    jal func_002485E0
    daddu a2, zero, zero
L00269708:
    sb zero, 0x37C(s3)
L0026970C:
    b L002698C4
    addiu s0, zero, 0x1
L00269714:
    bnel v1, v0, L00269758
    addiu v0, zero, 0x5
    jal func_0024C300
    daddu a0, s3, zero
    daddu a0, s3, zero
    addiu a1, zero, 0x18
    jal func_0024BF30
    daddu a2, zero, zero
    lw v0, 0x8(s4)
    addiu a1, zero, 0x1
    daddu a0, s3, zero
    daddu a2, a1, zero
    addiu v0, v0, 0x1
    jal func_0024C490
    sw v0, 0x8(s4)
    b L002698C4
    addiu s0, zero, 0x1
L00269758:
    bnel v1, v0, L0026989C
    addiu a1, zero, 0x6
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    jal func_002AF300
    daddu a0, v0, zero
    mtc1 zero, $f3
    nop
    c.le.s $f0, $f3
    bc1tl L0026983C
    daddu a0, s3, zero
    lwc1 $f1, 0x3E0(s3)
    lui v0, 0x3F00
    mtc1 v0, $f2
    nop
    div.s $f1, $f2, $f1
    nop
    sub.s $f0, $f0, $f1
    c.lt.s $f0, $f3
    bc1f L00269838
    nop
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    jal func_002AF310
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    jal func_002AF310
    daddu a0, v0, zero
L00269838:
    daddu a0, s3, zero
L0026983C:
    jal func_0024C300
    nop
    beql v0, zero, L002698C4
    addiu s0, zero, 0x1
    daddu a0, s3, zero
    addiu a1, zero, 0x12
    jal func_0024BF30
    daddu a2, zero, zero
    lw v0, 0x8(s4)
    daddu a0, s3, zero
    daddu a1, zero, zero
    addiu v0, v0, 0x1
    jal func_002482F0
    sw v0, 0x8(s4)
    jal func_002AF310
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    jal func_002AF310
    daddu a0, v0, zero
    addiu s0, zero, 0x1
    b L002698C4
    nop
L0026989C:
    bne v1, a1, L002698C4
    nop
    jal func_002676B0
    daddu a2, s3, zero
    addiu s2, zero, 0x1
    daddu a0, s3, zero
    daddu a1, s2, zero
    jal func_002485E0
    daddu a2, zero, zero
    daddu s0, s2, zero
L002698C4:
    lbu v0, 0x37C(s3)
L002698C8:
    bnel v0, zero, L00269D34
    addiu v0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x260
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x26C(sp)
    beql s2, zero, L00269910
    lw a1, 0x3CC(s3)
    lui a2, 0x7C
    addiu a0, sp, 0x160
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00269948
    sw v0, 0x16C(sp)
L00269910:
    jal func_001FA2C0
    addiu a0, sp, 0x220
    addiu a0, sp, 0x150
    addiu a1, sp, 0x220
    jal func_001DA790
    addiu a2, s4, 0x170
    addiu a0, sp, 0x140
    addiu a1, sp, 0x260
    jal func_000DB420
    addiu a2, sp, 0x150
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x14C(sp)
    sw v0, 0x15C(sp)
L00269948:
    addiu v0, zero, 0x1
    bnel s1, v0, L00269964
    lw v1, 0x8(s4)
    lhu v0, 0x438(s3)
    andi v0, v0, 0xFFF9
    sh v0, 0x438(s3)
    lw v1, 0x8(s4)
L00269964:
    addiu v0, zero, 0x6
    beql v1, v0, L00269980
    daddu a0, s3, zero
    addiu v0, zero, 0x1
    bnel s2, v0, L002699EC
    slti v0, v1, 0x3
    daddu a0, s3, zero
L00269980:
    jal func_001EF220
    nop
    daddu a1, v0, zero
    addiu a0, sp, 0x210
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x21C(sp)
    addiu a0, sp, 0x130
    addiu a1, s4, 0x160
    jal func_000ED2F0
    addiu a2, sp, 0x210
    lwc1 $f12, 0x3E0(s3)
    addiu a0, sp, 0x120
    jal func_0016F6F0
    addiu a1, sp, 0x130
    addiu a0, sp, 0x110
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0x120
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x11C(sp)
    sw v0, 0x12C(sp)
    sw v0, 0x13C(sp)
    b L00269CCC
    sw v0, 0x21C(sp)
L002699EC:
    bnel v0, zero, L00269CD0
    lw v0, 0x8(s4)
    jal func_001EF220
    daddu a0, s3, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x200
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    jal func_001F9760
    sw v0, 0x20C(sp)
    addiu a0, sp, 0x100
    addiu a1, s4, 0x160
    jal func_000ED300
    addiu a2, sp, 0x260
    addiu a0, sp, 0x1F0
    addiu a1, sp, 0x100
    jal func_000ED2F0
    addiu a2, sp, 0x200
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, -0x5D40
    jal func_001F93A0
    sw v0, 0x10C(sp)
    lui v0, 0x3F80
    mtc1 v0, $f1
    nop
    c.le.s $f0, $f1
    bc1t L00269AA8
    mov.s $f20, $f0
    addiu a0, sp, 0x1F0
    jal func_001F96E0
    addiu a1, s3, 0x1630
    lui v0, 0x3F00
    addiu a0, sp, 0x1E0
    mtc1 v0, $f1
    addiu a1, s3, 0x1630
    jal func_0016F6D0
    mul.s $f12, $f1, $f0
    addiu a0, sp, 0x1F0
    jal func_001F92E0
    addiu a1, sp, 0x1E0
    jal func_001F93A0
    addiu a0, sp, 0x1F0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mov.s $f20, $f0
    sw v0, 0x1EC(sp)
L00269AA8:
    addiu a0, sp, 0x1D0
    addiu a1, sp, 0x1F0
    jal func_0016F6F0
    mov.s $f12, $f20
    lwc1 $f4, 0x3E0(s3)
    lui v0, 0x3F80
    lwc1 $f2, 0x24(s4)
    lwc1 $f1, -0x6BF8(gp)
    lwc1 $f3, -0x7D08(gp)
    add.s $f2, $f2, $f4
    div.s $f4, $f2, $f1
    swc1 $f2, 0x24(s4)
    lwc1 $f2, -0x7C9C(gp)
    mtc1 zero, $f1
    mtc1 v0, $f0
    nop
    adda.s $f1, $f2
    madd.s $f1, $f3, $f4
    c.le.s $f1, $f0
    bc1tl L00269B04
    lwc1 $f0, 0x12D4(s3)
    mov.s $f1, $f0
    lwc1 $f0, 0x12D4(s3)
L00269B04:
    lwc1 $f12, -0x75BC(gp)
    mul.s $f21, $f1, $f0
    mul.s $f0, $f21, $f12
    c.le.s $f20, $f0
    bc1tl L00269C34
    addiu a0, sp, 0x90
    lw v1, 0x8(s4)
    addiu v0, zero, 0x3
    bne v1, v0, L00269C30
    nop
    lwc1 $f12, -0x7D08(gp)
    addiu a0, sp, 0xF0
    jal func_0016F6D0
    addiu a1, s4, 0x140
    addiu a0, sp, 0xE0
    addiu a1, sp, 0x1D0
    jal func_0016F6D0
    mov.s $f12, $f21
    addiu a0, sp, 0xD0
    addiu a1, sp, 0xF0
    jal func_000ED300
    addiu a2, sp, 0xE0
    addiu a0, sp, 0xC0
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0xD0
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, -0x5D40
    addiu a1, s4, 0x140
    sw v0, 0xCC(sp)
    sw v0, 0xDC(sp)
    sw v0, 0xEC(sp)
    sw v0, 0xFC(sp)
    lwc1 $f1, 0x12D8(s3)
    lwc1 $f0, 0x144(s4)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x144(s4)
    jal func_001F9760
    sw v0, 0x1CC(sp)
    jal Vec3_Normalize
    addiu a0, sp, 0x1C0
    c.le.s $f0, $f21
    bc1tl L00269BEC
    lw v0, 0x430(s3)
    mov.s $f12, $f21
    addiu a0, sp, 0xB0
    jal func_0016F6D0
    addiu a1, sp, 0x1C0
    addiu a0, sp, 0xA0
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0xB0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0xAC(sp)
    sw v0, 0xBC(sp)
    lw v0, 0x430(s3)
L00269BEC:
    addiu a1, zero, 0x18
    lh v0, 0x0(v0)
    beq v0, a1, L00269C20
    nop
    lui v0, 0x4040
    mtc1 v0, $f0
    nop
    c.lt.s $f20, $f0
    bc1f L00269C20
    nop
    daddu a0, s3, zero
    jal func_0024BF30
    daddu a2, zero, zero
L00269C20:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00269C90
    sw v0, 0x1CC(sp)
L00269C30:
    addiu a0, sp, 0x90
L00269C34:
    jal func_0016F6F0
    addiu a1, sp, 0x1F0
    addiu a0, sp, 0x80
    addiu a1, s4, 0x140
    jal func_000DB420
    addiu a2, sp, 0x90
    lui v1, 0x85
    addiu v0, zero, 0x3
    addiu v1, v1, -0x5D40
    sw v1, 0x8C(sp)
    sw v1, 0x9C(sp)
    lw v1, 0x8(s4)
    bnel v1, v0, L00269C94
    addiu v0, zero, 0x1
    lwc1 $f12, -0x7CB4(gp)
    addiu v0, v1, 0x1
    daddu a0, s3, zero
    jal func_0024C2C0
    sw v0, 0x8(s4)
    daddu a0, s3, zero
    addiu a1, zero, 0x12
    jal func_0024BF30
    daddu a2, zero, zero
L00269C90:
    addiu v0, zero, 0x1
L00269C94:
    bne s5, v0, L00269CB8
    nop
    lwc1 $f0, 0x140(s4)
    lwc1 $f1, -0x7C98(gp)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x140(s4)
    lwc1 $f0, 0x148(s4)
    mul.s $f0, $f0, $f1
    swc1 $f0, 0x148(s4)
L00269CB8:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1DC(sp)
    sw v0, 0x1FC(sp)
    sw v0, 0x20C(sp)
L00269CCC:
    lw v0, 0x8(s4)
L00269CD0:
    slti v0, v0, 0x3
    bnez v0, L00269D24
    nop
    addiu a0, sp, 0x1B0
    jal func_0016FF70
    addiu a1, s3, 0x1630
    beql s2, zero, L00269D0C
    lwc1 $f12, -0x7C94(gp)
    lui v0, 0x3F80
    daddu a0, s3, zero
    mtc1 v0, $f12
    jal func_00248520
    addiu a1, sp, 0x1B0
    b L00269D18
    nop
L00269D0C:
    daddu a0, s3, zero
    jal func_00248520
    addiu a1, sp, 0x1B0
L00269D18:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x1BC(sp)
L00269D24:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x26C(sp)
    addiu v0, zero, 0x1
L00269D34:
    bnel s0, v0, L00269DD0
    addiu a0, s3, 0x2820
    lbu v0, 0x35(s4)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    bnez v0, L00269DCC
    nop
    daddu a0, s4, zero
    addiu a1, zero, 0x3
    daddu a2, s3, zero
    jal func_002676B0
    sb zero, 0x37F(s3)
    daddu a0, s3, zero
    daddu a1, zero, zero
    jal func_002485E0
    daddu a2, zero, zero
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    daddu a1, zero, zero
    jal func_002AF310
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    mtc1 zero, $f12
    jal func_002AF2C0
    daddu a0, v0, zero
    daddu a0, s3, zero
    jal func_002482F0
    addiu a1, zero, 0x1
    jal func_002AF310
    daddu a0, v0, zero
L00269DCC:
    addiu a0, s3, 0x2820
L00269DD0:
    jal func_003EB6D0
    addiu a1, zero, 0x2
    ld ra, 0x70(sp)
    lwc1 $f21, 0x4(sp)
    lq s5, 0x60(sp)
    lwc1 $f20, 0x0(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x290
}
#pragma schedule on

