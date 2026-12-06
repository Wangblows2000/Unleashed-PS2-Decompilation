/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_000D9350(void);
extern "C" void func_000D9360(void);
extern "C" void func_000DB420(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E18A0(void);
extern "C" void func_001DA790(void);
extern "C" void func_001F8A30(void);
extern "C" void func_001F93A0(void);
extern "C" void Vec3_Normalize(void);
extern "C" void func_001F94C0(void);
extern "C" void func_001F96E0(void);
extern "C" void func_001FA2C0(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FA620(void);
extern "C" void func_0024C420(void);
extern "C" void func_0024E9D0(void);
extern "C" void func_00267360(void);
extern "C" void func_00267870(void);
extern "C" void func_003EBBD0(void);
extern "C" void func_003EBC20(void);
extern "C" void func_003ECCC0(void);
extern "C" void func_003ECCD0(void);
extern "C" void func_003EE500(void);
extern "C" void func_005182E0(void);
extern "C" void func_00518920(void);
extern "C" void func_005189C0(void);
extern "C" void func_00539F80(void);
extern "C" void func_0067B4B8(void);
#pragma schedule off
extern "C" asm void func_00248B80(void) {
    addiu sp, sp, -0x3F0
    sd ra, 0x90(sp)
    sq s4, 0x80(sp)
    sq s3, 0x70(sp)
    sq s2, 0x60(sp)
    daddu s3, a0, zero
    sq s1, 0x50(sp)
    sq s0, 0x40(sp)
    swc1 $f21, 0x34(sp)
    swc1 $f20, 0x30(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L00248BFC
    mov.s $f21, $f12
    lb v0, -0x533C(gp)
    bnez v0, L00248BF0
    nop
    lui a0, 0x87
    jal func_000E1670
    addiu a0, a0, 0x4C40
    lui a0, 0x87
    lui a1, 0xE
    lui a2, 0x88
    addiu a0, a0, 0x4C40
    addiu a1, a1, 0x16E0
    jal func_00539F80
    addiu a2, a2, 0xFC0
    addiu v0, zero, 0x1
    sb v0, -0x533C(gp)
L00248BF0:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L00248BFC:
    lw a0, -0x52B0(gp)
    daddu a1, zero, zero
    jal func_000E18A0
    addiu a2, zero, 0x3
    daddu s0, v0, zero
    jal func_0024E9D0
    daddu a0, s3, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L00248C34
    lw v0, 0xA54(s3)
    jal func_003EBC20
    addiu a0, s3, 0x2EC0
    b L00248C60
    nop
L00248C34:
    bnel v0, v1, L00248C58
    addiu a0, s3, 0x2EC0
    lwc1 $f12, 0x3E0(s3)
    addiu a0, s3, 0x2EC0
    lwc1 $f13, 0x13F4(s3)
    jal func_003EBBD0
    addiu a1, s0, 0xA4
    b L00248C60
    nop
L00248C58:
    jal func_003EBC20
    nop
L00248C60:
    lui v0, 0x85
    addiu a0, sp, 0x3E0
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x3EC(sp)
    daddu a0, s3, zero
    jal func_0024C420
    addiu a1, sp, 0x3E0
    lwc1 $f2, 0xA0(s0)
    lwc1 $f1, 0x9C(s0)
    lwc1 $f0, -0x7B48(gp)
    mula.s $f2, $f2
    madd.s $f20, $f1, $f1
    c.le.s $f20, $f0
    bc1t L00248FA8
    lw s2, 0x3CC(s3)
    addiu a0, sp, 0x3E0
    addiu a1, s3, 0x1DA0
    jal func_001F96E0
    daddu s1, zero, zero
    lwc1 $f1, 0x1354(s3)
    c.lt.s $f0, $f1
    bc1tl L00248CC8
    lwc1 $f1, 0xA0(s0)
    addiu s1, zero, 0x1
    lwc1 $f1, 0xA0(s0)
L00248CC8:
    lui v0, 0x85
    lwc1 $f0, 0x9C(s0)
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x3D0
    sw v0, 0x3DC(sp)
    swc1 $f0, 0x3D0(sp)
    swc1 $f1, 0x3D8(sp)
    jal Vec3_Normalize
    sw zero, 0x3D4(sp)
    lwc1 $f0, 0x3D8(sp)
    lwc1 $f13, 0x3D0(sp)
    jal func_0067B4B8
    neg.s $f12, $f0
    lwc1 $f1, -0x7B4C(gp)
    lw a0, -0x6C28(gp)
    mul.s $f0, $f1, $f0
    sll v0, a0, 1
    cvt.w.s $f0, $f0
    mfc1 v1, $f0
    nop
    andi a1, v1, 0xFFFF
    addu v1, a1, a0
    andi v1, v1, 0x1FFF
    slt at, v1, v0
    beql at, zero, L00248D70
    lwc1 $f1, 0x404(s3)
    subu v1, v1, a0
    sll v0, v1, 1
    addu v1, v0, v1
    bgez v1, L00248D4C
    sra v0, v1, 3
    addiu v0, v1, 0x7
    sra v0, v0, 3
L00248D4C:
    addu s4, a1, v0
    jal func_005189C0
    daddu a0, s4, zero
    daddu a0, s4, zero
    jal func_00518920
    swc1 $f0, 0x3D0(sp)
    neg.s $f0, $f0
    swc1 $f0, 0x3D8(sp)
    lwc1 $f1, 0x404(s3)
L00248D70:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L00248D8C
    addiu a0, sp, 0x3D0
    addiu s1, zero, 0x1
    addiu a0, sp, 0x3D0
L00248D8C:
    jal func_001F96E0
    addiu a1, s3, 0x1DB0
    lwc1 $f1, 0x1358(s3)
    c.lt.s $f0, $f1
    bc1fl L00248DAC
    addiu a0, sp, 0x1D0
    addiu s1, zero, 0x1
    addiu a0, sp, 0x1D0
L00248DAC:
    addiu a1, s3, 0x1DB0
    jal func_000DB420
    addiu a2, sp, 0x3D0
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s1, L00248F90
    sw v0, 0x1DC(sp)
    lw a0, -0x52C4(gp)
    lw t9, 0x0(a0)
    lw t9, 0x24(t9)
    jalr ra, t9
    nop
    daddu a1, v0, zero
    jal func_005182E0
    addiu a0, sp, 0x390
    jal func_000D9350
    nop
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x350
    jal func_000D9360
    nop
    daddu a1, v0, zero
    jal func_001FA490
    addiu a0, sp, 0x310
    addiu a0, sp, 0x300
    addiu a1, sp, 0x390
    jal func_001FA620
    addiu a2, sp, 0x3D0
    addiu a0, sp, 0x2F0
    addiu a1, sp, 0x350
    jal func_001FA620
    addiu a2, sp, 0x3D0
    addiu a0, sp, 0x2E0
    addiu a1, sp, 0x310
    jal func_001FA620
    addiu a2, sp, 0x3D0
    lui v0, 0x85
    addiu a0, sp, 0x2D0
    addiu v0, v0, -0x5D40
    addiu a1, sp, 0x350
    sw v0, 0x1CC(sp)
    addiu a2, sp, 0x1C0
    lui v0, 0x3F80
    sw zero, 0x1C0(sp)
    sw v0, 0x1C4(sp)
    jal func_001FA620
    sw zero, 0x1C8(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x2C0
    sw v1, 0x1CC(sp)
    addiu a1, sp, 0x350
    sw v1, 0x1BC(sp)
    addiu a2, sp, 0x1B0
    sw v0, 0x1B8(sp)
    sw zero, 0x1B0(sp)
    jal func_001FA620
    sw zero, 0x1B4(sp)
    lui v1, 0x85
    lui v0, 0x3F80
    addiu v1, v1, -0x5D40
    addiu a0, sp, 0x2B0
    sw v1, 0x1BC(sp)
    addiu a1, sp, 0x350
    sw v1, 0x1AC(sp)
    addiu a2, sp, 0x1A0
    sw v0, 0x1A4(sp)
    sw zero, 0x1A0(sp)
    jal func_001FA620
    sw zero, 0x1A8(sp)
    lwc1 $f1, 0x2B4(sp)
    lui v0, 0x85
    lwc1 $f0, -0x7B98(gp)
    addiu v0, v0, -0x5D40
    c.lt.s $f1, $f0
    bc1t L00248EF8
    sw v0, 0x1AC(sp)
    lwc1 $f0, -0x7C9C(gp)
    c.lt.s $f0, $f1
    bc1fl L00248F1C
    lwc1 $f0, 0x304(sp)
L00248EF8:
    lwc1 $f13, 0x300(sp)
    jal func_0067B4B8
    lwc1 $f12, 0x308(sp)
    lwc1 $f1, -0x7B4C(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    b L00248F40
    addiu s2, v0, 0x4000
L00248F1C:
    lwc1 $f13, 0x300(sp)
    jal func_0067B4B8
    neg.s $f12, $f0
    lwc1 $f1, -0x7B4C(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    addiu s2, v0, 0x4000
L00248F40:
    addiu a0, sp, 0x190
    addiu a1, s3, 0x1DA0
    jal func_000DB420
    addiu a2, sp, 0x3E0
    lui v0, 0x85
    addiu a0, s3, 0x1DC0
    addiu v0, v0, -0x5D40
    daddu a1, s2, zero
    sw v0, 0x19C(sp)
    jal func_003ECCD0
    addiu a2, sp, 0x300
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    sw v0, 0x2BC(sp)
    sw v0, 0x2CC(sp)
    sw v0, 0x2DC(sp)
    sw v0, 0x2EC(sp)
    sw v0, 0x2FC(sp)
    b L00248F98
    sw v0, 0x30C(sp)
L00248F90:
    jal func_003ECCC0
    addiu a0, s3, 0x1DC0
L00248F98:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    b L00248FEC
    sw v0, 0x3DC(sp)
L00248FA8:
    addiu a0, sp, 0x180
    addiu a1, s3, 0x1DA0
    jal func_000DB420
    addiu a2, sp, 0x3E0
    lui v0, 0x85
    lui a2, 0x7C
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x170
    sw v0, 0x18C(sp)
    addiu a1, s3, 0x1DB0
    jal func_000DB420
    addiu a2, a2, 0x2DD0
    lui v0, 0x85
    addiu a0, s3, 0x1DC0
    addiu v0, v0, -0x5D40
    jal func_003ECCC0
    sw v0, 0x17C(sp)
L00248FEC:
    lwc1 $f1, 0xA0(s0)
    lw a0, 0x0(s0)
    lwc1 $f0, -0x7C9C(gp)
    addiu v0, zero, 0x1
    lwc1 $f2, 0x9C(s0)
    andi v1, a0, 0x4
    c.le.s $f1, $f0
    bc1f L00249014
    sd v1, 0x0(sp)
    daddu v0, zero, zero
L00249014:
    lwc1 $f0, -0x7B98(gp)
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    c.lt.s $f1, $f0
    bc1t L00249030
    sd v1, 0x8(sp)
    daddu v0, zero, zero
L00249030:
    lwc1 $f0, -0x7C9C(gp)
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    c.le.s $f2, $f0
    bc1f L0024904C
    sd v1, 0x10(sp)
    daddu v0, zero, zero
L0024904C:
    lwc1 $f0, -0x7B98(gp)
    andi v1, v0, 0xFF
    addiu v0, zero, 0x1
    c.lt.s $f2, $f0
    bc1t L00249068
    sd v1, 0x18(sp)
    daddu v0, zero, zero
L00249068:
    andi v0, v0, 0xFF
    andi a2, a0, 0x8
    andi a3, a0, 0x20
    andi t0, a0, 0x10
    andi t1, a0, 0x40
    andi t2, a0, 0x1
    andi t3, a0, 0x2
    sd v0, 0x20(sp)
    mov.s $f12, $f20
    addiu a0, s3, 0xA50
    jal func_00267360
    daddu a1, s2, zero
    addiu a0, s3, 0xA50
    jal func_00267870
    daddu a1, s3, zero
    addiu a0, sp, 0x160
    addiu a1, s3, 0x440
    addiu a2, s3, 0xB90
    jal func_000DB420
    sw zero, 0x3D8(s3)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x16C(sp)
    lw v1, 0x430(s3)
    beql v1, zero, L00249558
    lwc1 $f1, 0x404(s3)
    lwc1 $f0, -0x75BC(gp)
    lui v0, 0x4120
    mtc1 v0, $f1
    lui v1, 0x3F80
    mtc1 v1, $f2
    lhu a2, 0x40C(s3)
    mul.s $f0, $f1, $f0
    addiu a0, s3, 0x434
    addiu a1, zero, 0x800
    div.s $f20, $f2, $f0
    nop
    nop
    jal func_003EE500
    nop
    beql v0, zero, L00249124
    lhu a2, 0x40C(s3)
    lw v1, 0x3CC(s3)
    lw v0, 0x3D4(s3)
    addu v0, v1, v0
    b L00249310
    sw v0, 0x3CC(s3)
L00249124:
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x8
    beql v0, zero, L00249208
    lbu v0, 0x37F(s3)
    lwc1 $f0, 0x910(s3)
    addiu a0, sp, 0x260
    addiu a1, sp, 0x2A0
    swc1 $f0, 0x2A0(sp)
    lwc1 $f0, 0x914(s3)
    swc1 $f0, 0x2A4(sp)
    lwc1 $f0, 0x918(s3)
    swc1 $f0, 0x2A8(sp)
    lwc1 $f0, 0x91C(s3)
    jal func_001F8A30
    swc1 $f0, 0x2AC(sp)
    lui a2, 0x88
    addiu a0, sp, 0x250
    addiu a1, sp, 0x260
    jal func_001DA790
    addiu a2, a2, 0xF30
    lui v1, 0x88
    lui v0, 0x88
    lwc1 $f0, 0xF38(v1)
    lwc1 $f13, 0xF30(v0)
    jal func_0067B4B8
    neg.s $f12, $f0
    lwc1 $f2, -0x7B4C(gp)
    lwc1 $f1, 0x258(sp)
    lwc1 $f13, 0x250(sp)
    mul.s $f0, $f2, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    addiu s0, v0, 0x4000
    jal func_0067B4B8
    neg.s $f12, $f1
    lwc1 $f1, -0x7B4C(gp)
    mul.s $f0, $f1, $f0
    cvt.w.s $f0, $f0
    mfc1 v0, $f0
    nop
    addiu v0, v0, 0x4000
    subu v0, v0, s0
    andi a0, v0, 0xFFFF
    andi v0, a0, 0x8000
    beql v0, zero, L002491F0
    lw v1, 0x3CC(s3)
    addiu v0, a0, -0x8000
    addiu a0, v0, -0x8000
    lw v1, 0x3CC(s3)
L002491F0:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addu v1, v1, a0
    sw v1, 0x3CC(s3)
    b L00249310
    sw v0, 0x25C(sp)
L00249208:
    bnel v0, zero, L00249314
    lhu a2, 0x40C(s3)
    lbu v0, 0x380(s3)
    bnez v0, L00249310
    nop
    lbu v0, 0x382(s3)
    bnez v0, L00249310
    nop
    lbu v0, 0x383(s3)
    bnez v0, L00249310
    nop
    lbu v0, 0xA97(s3)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    bnez v0, L00249310
    nop
    lw v1, 0x264C(s3)
    lui v0, 0x1
    lw a0, 0x3CC(s3)
    xor v0, v1, v0
    subu a0, s2, a0
    sltu v0, zero, v0
    beqz v0, L00249270
    andi a1, a0, 0xFFFF
    b L002492B0
    lw a0, 0x264C(s3)
L00249270:
    lbu v0, 0x37C(s3)
    beql v0, zero, L00249290
    lbu v1, 0xAA0(s3)
    lbu v0, 0x37E(s3)
    beql v0, zero, L002492B0
    lw a0, 0x1340(s3)
    b L002492B0
    lw a0, 0x1344(s3)
L00249290:
    addiu v0, zero, 0x1
    bnel v1, v0, L002492A4
    lbu v0, 0x37E(s3)
    b L002492B0
    addiu a0, zero, 0x2000
L002492A4:
    beql v0, zero, L002492B0
    lw a0, 0x1348(s3)
    lw a0, 0x134C(s3)
L002492B0:
    andi v0, a1, 0x8000
    beql v0, zero, L002492DC
    slt at, a0, a1
    addiu v1, a1, -0x8000
    negu v0, a0
    addiu a1, v1, -0x8000
    slt at, a1, v0
    beqz at, L002492E8
    nop
    b L002492E8
    daddu a1, v0, zero
L002492DC:
    beqz at, L002492E8
    nop
    daddu a1, a0, zero
L002492E8:
    mtc1 a0, $f0
    lw v0, 0x3CC(s3)
    mtc1 a1, $f1
    nop
    cvt.s.w $f0, $f0
    addu v0, v0, a1
    sw v0, 0x3CC(s3)
    cvt.s.w $f1, $f1
    div.s $f0, $f1, $f0
    swc1 $f0, 0x3D8(s3)
L00249310:
    lhu a2, 0x40C(s3)
L00249314:
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x2
    beql v0, zero, L00249500
    lhu a2, 0x40C(s3)
    lhu a2, 0x40C(s3)
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x2000
    bnez v0, L002494FC
    nop
    lhu a2, 0x40C(s3)
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x100
    beql v0, zero, L0024938C
    lhu a2, 0x40C(s3)
    lwc1 $f0, 0xBC0(s3)
    lwc1 $f1, 0x900(s3)
    mtc1 zero, $f2
    lwc1 $f3, -0x7BD8(gp)
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    swc1 $f0, 0xBC0(s3)
    lwc1 $f0, 0xBC8(s3)
    lwc1 $f1, 0x908(s3)
    adda.s $f2, $f0
    madd.s $f0, $f3, $f1
    b L002494FC
    swc1 $f0, 0xBC8(s3)
L0024938C:
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x1000
    beql v0, zero, L00249400
    lui v0, 0x85
    lui v0, 0x85
    addiu a0, sp, 0x240
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x24C(sp)
    lwc1 $f1, 0x908(s3)
    addiu a0, sp, 0x240
    lwc1 $f0, 0x900(s3)
    mul.s $f1, $f20, $f1
    sw zero, 0x244(sp)
    mul.s $f0, $f20, $f0
    swc1 $f1, 0x248(sp)
    jal func_001F93A0
    swc1 $f0, 0x240(sp)
    lwc1 $f1, 0x1E50(s3)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    mul.s $f1, $f1, $f0
    swc1 $f1, 0x440(s3)
    lwc1 $f1, 0x1E58(s3)
    mul.s $f0, $f1, $f0
    swc1 $f0, 0x448(s3)
    b L002494FC
    sw v0, 0x24C(sp)
L00249400:
    addiu a0, sp, 0x230
    addiu v0, v0, -0x5D40
    jal func_001F94C0
    sw v0, 0x23C(sp)
    lhu a2, 0x40C(s3)
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x400
    beql v0, zero, L00249458
    lhu a2, 0x40C(s3)
    lw a1, 0x3D0(s3)
    jal func_001FA2C0
    addiu a0, sp, 0x120
    addiu a0, sp, 0x1F0
    jal func_001FA490
    addiu a1, sp, 0x120
    lwc1 $f0, 0x908(s3)
    mul.s $f0, $f20, $f0
    sw zero, 0x230(sp)
    sw zero, 0x234(sp)
    b L002494CC
    swc1 $f0, 0x238(sp)
L00249458:
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x4000
    beql v0, zero, L0024949C
    daddu a1, s2, zero
    lw a1, 0x3CC(s3)
    jal func_001FA2C0
    addiu a0, sp, 0xE0
    addiu a0, sp, 0x1F0
    jal func_001FA490
    addiu a1, sp, 0xE0
    lwc1 $f0, 0x908(s3)
    mul.s $f0, $f20, $f0
    sw zero, 0x230(sp)
    sw zero, 0x234(sp)
    b L002494CC
    swc1 $f0, 0x238(sp)
L0024949C:
    jal func_001FA2C0
    addiu a0, sp, 0xA0
    addiu a0, sp, 0x1F0
    jal func_001FA490
    addiu a1, sp, 0xA0
    lwc1 $f1, 0x908(s3)
    lwc1 $f0, 0x900(s3)
    mul.s $f1, $f20, $f1
    sw zero, 0x234(sp)
    mul.s $f0, $f20, $f0
    swc1 $f1, 0x238(sp)
    swc1 $f0, 0x230(sp)
L002494CC:
    addiu a0, sp, 0x1E0
    addiu a1, sp, 0x1F0
    jal func_001DA790
    addiu a2, sp, 0x230
    lwc1 $f0, 0x1E0(sp)
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    swc1 $f0, 0x440(s3)
    lwc1 $f0, 0x1E8(sp)
    swc1 $f0, 0x448(s3)
    sw v0, 0x1EC(sp)
    sw v0, 0x23C(sp)
L002494FC:
    lhu a2, 0x40C(s3)
L00249500:
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x4
    beqz v0, L00249554
    nop
    lhu a2, 0x40C(s3)
    addiu a0, s3, 0x434
    jal func_003EE500
    addiu a1, zero, 0x100
    beql v0, zero, L0024954C
    lwc1 $f0, 0x904(s3)
    lwc1 $f1, 0xBC4(s3)
    lwc1 $f3, 0x904(s3)
    mtc1 zero, $f0
    lwc1 $f2, -0x7BD8(gp)
    adda.s $f0, $f1
    madd.s $f0, $f2, $f3
    b L00249554
    swc1 $f0, 0xBC4(s3)
L0024954C:
    mul.s $f0, $f20, $f0
    swc1 $f0, 0x444(s3)
L00249554:
    lwc1 $f1, 0x404(s3)
L00249558:
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1t L00249574
    nop
    sub.s $f0, $f1, $f21
    swc1 $f0, 0x404(s3)
L00249574:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0x3EC(sp)
    ld ra, 0x90(sp)
    lwc1 $f21, 0x34(sp)
    lq s4, 0x80(sp)
    lwc1 $f20, 0x30(sp)
    lq s3, 0x70(sp)
    lq s2, 0x60(sp)
    lq s1, 0x50(sp)
    lq s0, 0x40(sp)
    jr ra
    addiu sp, sp, 0x3F0
}
#pragma schedule on

