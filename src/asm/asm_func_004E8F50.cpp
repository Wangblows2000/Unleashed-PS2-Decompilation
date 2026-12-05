/* ASM FALLBACK: no C attempt: user requested the fastest path for the last functions (session 12) */
#include "common.h"
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_002B99D0(void);
extern "C" void func_002B9A10(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5000(void);
extern "C" void func_002C5C30(void);
extern "C" void func_005332D0(void);
extern "C" void func_00539F80(void);
extern "C" void func_00681230(void);
extern "C" void func_00688688(void);
#pragma schedule off
extern "C" asm void func_004E8F50(void) {
    addiu sp, sp, -0x80
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L004E8FBC
    daddu s3, a0, zero
    lb v0, -0x533C(gp)
    bnez v0, L004E8FB0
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
L004E8FB0:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L004E8FBC:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lwc1 $f1, 0x94(v0)
    lui a2, 0x85
    lwc1 $f2, 0x98(v0)
    addiu a2, a2, -0x5D40
    lwc1 $f0, -0x76D0(gp)
    lui v1, 0x3F80
    swc1 $f1, 0x70(sp)
    daddu s0, v0, zero
    abs.s $f1, $f1
    daddiu s2, zero, 0x1
    c.le.s $f1, $f0
    sw a2, 0x7C(sp)
    sw v1, 0x78(sp)
    bc1t L004E9098
    swc1 $f2, 0x74(sp)
    lwc1 $f2, 0x70(sp)
    lwc1 $f1, -0x45C8(gp)
    mtc1 zero, $f0
    lwc1 $f3, -0x7644(gp)
    c.lt.s $f2, $f0
    adda.s $f0, $f1
    madd.s $f0, $f3, $f2
    bc1f L004E9034
    swc1 $f0, -0x45C8(gp)
    lwc1 $f1, 0x690(s3)
    lwc1 $f0, 0x488(s3)
    sub.s $f0, $f0, $f1
    swc1 $f0, 0x488(s3)
L004E9034:
    lwc1 $f1, 0x70(sp)
    mtc1 zero, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L004E9060
    lwc1 $f0, 0x70(sp)
    lwc1 $f1, 0x690(s3)
    lwc1 $f0, 0x488(s3)
    add.s $f0, $f0, $f1
    swc1 $f0, 0x488(s3)
    lwc1 $f0, 0x70(sp)
L004E9060:
    addiu v0, zero, -0x1
    swc1 $f0, 0x48C(s3)
    sw zero, 0x508(s3)
    lw v1, 0x8(s3)
    bnel v1, v0, L004E9098
    daddu s2, zero, zero
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x44AC(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    sw v0, 0x8(s3)
    daddu s2, zero, zero
L004E9098:
    lwc1 $f4, 0x74(sp)
    lwc1 $f0, -0x76D0(gp)
    abs.s $f1, $f4
    c.le.s $f1, $f0
    bc1t L004E91F0
    nop
    lwc1 $f2, -0x45C4(gp)
    lwc1 $f0, -0x7640(gp)
    mtc1 zero, $f1
    lwc1 $f3, -0x7644(gp)
    adda.s $f1, $f2
    neg.s $f0, $f0
    msub.s $f1, $f3, $f4
    c.le.s $f1, $f0
    bc1f L004E90DC
    swc1 $f1, -0x45C4(gp)
    swc1 $f0, -0x45C4(gp)
L004E90DC:
    lwc1 $f1, -0x45C4(gp)
    lwc1 $f0, -0x7640(gp)
    c.lt.s $f1, $f0
    bc1tl L004E90F8
    sw zero, 0x508(s3)
    swc1 $f0, -0x45C4(gp)
    sw zero, 0x508(s3)
L004E90F8:
    lwc1 $f0, -0x7640(gp)
    lwc1 $f1, -0x45C4(gp)
    abs.s $f1, $f1
    c.eq.s $f0, $f1
    bc1fl L004E91C4
    lw v1, 0x8(s3)
    lw s1, 0x8(s3)
    bltzl s1, L004E91F0
    daddu s2, zero, zero
    andi v1, s2, 0xFF
    addiu v0, zero, 0x1
    bne v1, v0, L004E91EC
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004E9184
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004E9174
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004E9174:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L004E9184:
    beql v1, zero, L004E91BC
    addiu v0, zero, -0x1
    lbu v0, 0x0(v1)
    beqz v0, L004E91B8
    nop
    lw v0, 0x4(v1)
    beqz v0, L004E91B8
    nop
    addiu a2, zero, -0x1
    daddu a0, v0, zero
    daddu a1, s1, zero
    jal func_002C5000
    daddu a3, a2, zero
L004E91B8:
    addiu v0, zero, -0x1
L004E91BC:
    b L004E91EC
    sw v0, 0x8(s3)
L004E91C4:
    addiu v0, zero, -0x1
    bne v1, v0, L004E91EC
    nop
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x44AC(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    sw v0, 0x8(s3)
L004E91EC:
    daddu s2, zero, zero
L004E91F0:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    beqz s2, L004E941C
    sw v0, 0x7C(sp)
    lw v1, 0x4(s3)
    addiu v0, zero, 0x2
    bnel v1, v0, L004E923C
    lwc1 $f1, 0x508(s3)
    lwc1 $f1, 0xC4(s0)
    mtc1 zero, $f0
    nop
    swc1 $f1, 0x504(s3)
    lwc1 $f1, 0x510(s3)
    c.eq.s $f0, $f1
    bc1tl L004E9238
    sw zero, 0x510(s3)
    swc1 $f1, 0x508(s3)
    sw zero, 0x510(s3)
L004E9238:
    lwc1 $f1, 0x508(s3)
L004E923C:
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1fl L004E9264
    lbu v0, 0x47C(s3)
    lwc1 $f1, -0x45C8(gp)
    lwc1 $f0, -0x763C(gp)
    sub.s $f0, $f1, $f0
    swc1 $f0, -0x45C8(gp)
    lbu v0, 0x47C(s3)
L004E9264:
    beql v0, zero, L004E9294
    lwc1 $f1, 0x508(s3)
    sb zero, 0x47C(s3)
    lui a1, 0x81
    lw a0, 0x52C(s3)
    addiu a1, a1, 0x4458
    jal func_002B9A10
    addiu a2, zero, 0x3
    lw a0, 0x52C(s3)
    jal func_002B99D0
    addiu a1, zero, 0x1
    lwc1 $f1, 0x508(s3)
L004E9294:
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1tl L004E937C
    lw s0, 0x8(s3)
    lui v0, 0x3E80
    mtc1 v0, $f0
    nop
    c.le.s $f1, $f0
    bc1tl L004E92C8
    lwc1 $f1, 0x508(s3)
    swc1 $f0, 0x508(s3)
    lwc1 $f1, 0x508(s3)
L004E92C8:
    lui v0, 0xBE80
    mtc1 v0, $f0
    nop
    c.lt.s $f1, $f0
    bc1fl L004E92E8
    lwc1 $f2, 0x508(s3)
    swc1 $f0, 0x508(s3)
    lwc1 $f2, 0x508(s3)
L004E92E8:
    lwc1 $f0, -0x45C8(gp)
    mtc1 zero, $f1
    nop
    adda.s $f1, $f2
    add.s $f0, $f0, $f2
    swc1 $f0, -0x45C8(gp)
    lwc1 $f0, 0x50C(s3)
    msub.s $f2, $f2, $f0
    c.le.s $f2, $f1
    bc1t L004E932C
    swc1 $f2, 0x508(s3)
    lwc1 $f0, -0x7874(gp)
    c.le.s $f2, $f0
    bc1fl L004E9350
    lw v1, 0x8(s3)
    b L004E934C
    swc1 $f1, 0x508(s3)
L004E932C:
    c.lt.s $f2, $f1
    bc1f L004E934C
    nop
    lwc1 $f0, -0x7638(gp)
    c.lt.s $f2, $f0
    bc1t L004E934C
    nop
    swc1 $f1, 0x508(s3)
L004E934C:
    lw v1, 0x8(s3)
L004E9350:
    addiu v0, zero, -0x1
    bnel v1, v0, L004E9438
    sltu v0, zero, s2
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x44AC(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    b L004E9434
    sw v0, 0x8(s3)
L004E937C:
    bltzl s0, L004E9414
    addiu v0, zero, -0x1
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004E93DC
    lw v1, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004E93CC
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x76D0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004E93CC:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v1, -0x4D0C(gp)
L004E93DC:
    beqz v1, L004E9410
    nop
    lbu v0, 0x0(v1)
    beqz v0, L004E9410
    nop
    lw v0, 0x4(v1)
    beqz v0, L004E9410
    nop
    addiu a2, zero, -0x1
    daddu a0, v0, zero
    daddu a1, s0, zero
    jal func_002C5000
    daddu a3, a2, zero
L004E9410:
    addiu v0, zero, -0x1
L004E9414:
    b L004E9434
    sw v0, 0x8(s3)
L004E941C:
    lw v1, 0x4(s3)
    addiu v0, zero, 0x2
    bne v1, v0, L004E9434
    nop
    lwc1 $f0, 0xC4(s0)
    swc1 $f0, 0x504(s3)
L004E9434:
    sltu v0, zero, s2
L004E9438:
    lui v1, 0x7C
    xori a2, v0, 0x1
    lui v0, 0x7C
    sb a2, 0x47D(s3)
    lwc1 $f2, 0x3380(v0)
    lwc1 $f1, 0x3380(v1)
    lwc1 $f12, -0x45C8(gp)
    lui v0, 0x4000
    mtc1 v0, $f0
    b L004E9468
    mul.s $f0, $f0, $f2
L004E9464:
    sub.s $f12, $f12, $f0
L004E9468:
    c.lt.s $f12, $f2
    nop
    nop
    nop
    bc1f L004E9464
    nop
    lui v0, 0x4000
    mtc1 v0, $f0
    nop
    mul.s $f2, $f0, $f1
    b L004E949C
    neg.s $f0, $f1
L004E9498:
    add.s $f12, $f12, $f2
L004E949C:
    c.le.s $f12, $f0
    nop
    nop
    nop
    bc1t L004E9498
    nop
    jal func_00688688
    swc1 $f12, -0x45C8(gp)
    lui a1, 0x81
    daddu a2, v0, zero
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x44D0
    addiu a0, zero, 0x2
    addiu a1, zero, 0x5
    jal func_005332D0
    addiu a2, sp, 0x50
    jal func_00688688
    lwc1 $f12, -0x45C4(gp)
    lui a1, 0x81
    daddu a2, v0, zero
    addiu a0, sp, 0x50
    jal func_00681230
    addiu a1, a1, 0x44E0
    addiu a0, zero, 0x2
    addiu a1, zero, 0x6
    jal func_005332D0
    addiu a2, sp, 0x50
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x80
}
#pragma schedule on

