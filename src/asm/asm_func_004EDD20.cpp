/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001F9760(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_00217920(void);
extern "C" void func_002181F0(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_0029F270(void);
extern "C" void func_002B99D0(void);
extern "C" void func_002C0BE0(void);
extern "C" void func_002C2290(void);
extern "C" void func_002C2320(void);
extern "C" void func_002C2510(void);
extern "C" void func_002C5C30(void);
extern "C" void func_00364F90(void);
extern "C" void func_00365270(void);
extern "C" void func_003673F0(void);
extern "C" void func_00367400(void);
extern "C" void func_003689E0(void);
extern "C" void func_00368A80(void);
extern "C" void func_00368AF0(void);
extern "C" void func_00368DF0(void);
extern "C" void func_0036D130(void);
extern "C" void func_0036D1A0(void);
extern "C" void func_00370F60(void);
extern "C" void func_00370F70(void);
extern "C" void func_004E7920(void);
extern "C" void func_004E7B50(void);
extern "C" void func_00539F80(void);
extern "C" void func_0053A030(void);
extern "C" void func_0053A0B0(void);
extern "C" void func_0067B488(void);
extern "C" void func_0067B4A0(void);
#pragma schedule off
extern "C" asm void func_004EDD20(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x40(sp)
    sq s2, 0x30(sp)
    sq s1, 0x20(sp)
    daddu s2, a0, zero
    sq s0, 0x10(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw a2, 0x67C(a0)
    addiu a0, zero, 0x1E
    beq a2, a0, L004EE94C
    nop
    addiu v1, zero, 0x14
    beql a2, v1, L004EE94C
    sw a0, 0x67C(s2)
    addiu v1, zero, 0xE
    beql a2, v1, L004EE6CC
    lw v1, 0x678(s2)
    addiu v1, zero, 0xD
    beql a2, v1, L004EE594
    lw a0, 0x678(s2)
    addiu v1, zero, 0xC
    beql a2, v1, L004EE3CC
    lw v1, 0x678(s2)
    addiu v1, zero, 0xB
    beql a2, v1, L004EE3A4
    lw s0, 0x678(s2)
    addiu a0, zero, 0xA
    beql a2, a0, L004EE340
    sw zero, 0x678(s2)
    addiu v1, zero, 0x8
    beql a2, v1, L004EE31C
    lwc1 $f2, 0x690(s2)
    addiu v1, zero, 0x7
    beql a2, v1, L004EE2B4
    lui v1, 0x76
    addiu v1, zero, 0x6
    beql a2, v1, L004EE254
    lui v1, 0x76
    addiu v1, zero, 0x5
    beq a2, v1, L004EE230
    nop
    addiu v1, zero, 0x4
    beq a2, v1, L004EE204
    nop
    addiu v1, zero, 0x3
    beq a2, v1, L004EE16C
    nop
    addiu v1, zero, 0x2
    beq a2, v1, L004EDFC8
    nop
    addiu a1, zero, 0x1
    beq a2, a1, L004EDEB8
    nop
    beql a2, zero, L004EDE08
    lw a0, 0x52C(s2)
    b L004EE974
    lw v1, 0x67C(s2)
L004EDE08:
    jal func_002B99D0
    nop
    lw a0, 0x52C(s2)
    lw t9, 0x1C(a0)
    lw t9, 0x38(t9)
    jalr ra, t9
    nop
    jal func_00364F90
    nop
    jal func_00370F70
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    beql v0, v1, L004EDEAC
    lw v1, 0x67C(s2)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004EDE98
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004EDE88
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
L004EDE88:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004EDE98:
    addiu a1, zero, 0x43
    lw a0, 0x8(v0)
    jal func_002C0BE0
    daddu a2, zero, zero
    lw v1, 0x67C(s2)
L004EDEAC:
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EDEB8:
    jal func_00364F90
    nop
    jal func_00370F70
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    beq v0, v1, L004EDF34
    nop
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004EDF2C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004EDF1C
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
L004EDF1C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004EDF2C:
    jal func_002C2290
    lw a0, 0x8(v0)
L004EDF34:
    jal func_00364F90
    nop
    jal func_00368DF0
    daddu a0, v0, zero
    sw v0, 0x7A0(s2)
    lui v1, 0x76
    lui v0, 0x76
    addiu a0, s2, 0x7B8
    ld a1, 0x7F60(v0)
    lwc1 $f5, 0x7F50(v1)
    lui v0, 0x76
    sd a1, 0xB0(sp)
    lwc1 $f0, 0x7F68(v0)
    lui v0, 0x76
    lwc1 $f4, 0x7F54(v0)
    swc1 $f0, 0xB8(sp)
    lwc1 $f2, 0xB0(sp)
    lui v0, 0x76
    lwc1 $f3, 0x7F58(v0)
    lwc1 $f1, 0xB4(sp)
    lwc1 $f0, 0xB8(sp)
    swc1 $f5, 0x7B8(s2)
    swc1 $f4, 0x7BC(s2)
    swc1 $f3, 0x7C0(s2)
    swc1 $f2, 0x7C4(s2)
    swc1 $f1, 0x7C8(s2)
    jal func_0053A0B0
    swc1 $f0, 0x7CC(s2)
    beql v0, zero, L004EDFBC
    lw v1, 0x67C(s2)
    daddu a0, s2, zero
    jal func_0053A030
    addiu t9, s2, 0x7B8
    lw v1, 0x67C(s2)
L004EDFBC:
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EDFC8:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    addiu a1, zero, 0x1
    jal func_00365270
    addiu a2, zero, 0x57
    beqz v0, L004EE970
    nop
    addiu a1, zero, 0x1
    sb a1, 0x7B0(s2)
    lw a0, 0x10(s2)
    beql a0, zero, L004EE008
    lw a0, 0x14(s2)
    jal func_0029F270
    nop
    lw a0, 0x14(s2)
L004EE008:
    beqz a0, L004EE018
    nop
    jal func_0029F270
    addiu a1, zero, 0x1
L004EE018:
    jal func_00364F90
    nop
    jal func_00370F70
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    beql v0, v1, L004EE0AC
    lwc1 $f1, -0x45C8(gp)
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004EE08C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004EE07C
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
L004EE07C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004EE08C:
    jal func_002C2320
    lw a0, 0x8(v0)
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_00370F60
    addiu a1, zero, 0x1
    lwc1 $f1, -0x45C8(gp)
L004EE0AC:
    lwc1 $f0, -0x45C0(gp)
    c.eq.s $f1, $f0
    bc1fl L004EE0D4
    lwc1 $f2, 0x690(s2)
    lwc1 $f1, -0x45C4(gp)
    lwc1 $f0, -0x45BC(gp)
    c.eq.s $f1, $f0
    bc1tl L004EE160
    lw v1, 0x67C(s2)
    lwc1 $f2, 0x690(s2)
L004EE0D4:
    lui v1, 0x4100
    mtc1 v1, $f0
    lui a3, 0x76
    lwc1 $f1, -0x45C8(gp)
    lui a2, 0x76
    div.s $f0, $f2, $f0
    lui a1, 0x76
    lui a0, 0x76
    lui v1, 0x76
    swc1 $f1, 0x514(s2)
    lwc1 $f1, -0x45C4(gp)
    swc1 $f1, 0x518(s2)
    lwc1 $f1, -0x45C0(gp)
    swc1 $f1, 0x51C(s2)
    lwc1 $f1, -0x45BC(gp)
    swc1 $f1, 0x520(s2)
    swc1 $f0, 0x524(s2)
    swc1 $f0, 0x528(s2)
    ld a3, 0x7F80(a3)
    lwc1 $f2, 0x7F88(a2)
    lwc1 $f1, 0x7F70(a1)
    lwc1 $f0, 0x7F74(a0)
    lwc1 $f3, 0x7F78(v1)
    sd a3, 0xA0(sp)
    swc1 $f2, 0xA8(sp)
    lwc1 $f2, 0xA0(sp)
    swc1 $f1, 0x7B8(s2)
    swc1 $f0, 0x7BC(s2)
    swc1 $f3, 0x7C0(s2)
    lwc1 $f1, 0xA4(sp)
    swc1 $f2, 0x7C4(s2)
    lwc1 $f0, 0xA8(sp)
    swc1 $f1, 0x7C8(s2)
    swc1 $f0, 0x7CC(s2)
    lw v1, 0x67C(s2)
L004EE160:
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE16C:
    jal func_00364F90
    nop
    jal func_00367400
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    beql v0, v1, L004EE1EC
    lw v1, 0x67C(s2)
    addiu v1, zero, 0x1
    beql v0, v1, L004EE1E0
    lw v1, 0x67C(s2)
    addiu v1, zero, 0x3
    beq v0, v1, L004EE1A8
    nop
    b L004EE1F8
    lw v1, 0x67C(s2)
L004EE1A8:
    jal func_00364F90
    nop
    jal func_0036D1A0
    daddu a0, v0, zero
    beqz v0, L004EE970
    nop
    jal func_00364F90
    nop
    jal func_0036D130
    daddu a0, v0, zero
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE1E0:
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE1EC:
    addiu v1, v1, 0x2
    b L004EE970
    sw v1, 0x67C(s2)
L004EE1F8:
    addiu v1, v1, 0x3
    b L004EE970
    sw v1, 0x67C(s2)
L004EE204:
    jal func_00364F90
    nop
    jal func_00367400
    daddu a0, v0, zero
    addiu v1, zero, 0x2
    bne v0, v1, L004EE970
    nop
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE230:
    jal func_00364F90
    nop
    daddu a0, v0, zero
    jal func_003673F0
    daddu a1, zero, zero
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE254:
    lui a0, 0x76
    lwc1 $f1, 0x7FA8(v1)
    ld a1, 0x7FA0(a0)
    lui v1, 0x76
    lui a0, 0x76
    lwc1 $f0, 0x7F90(v1)
    sd a1, 0x90(sp)
    swc1 $f1, 0x98(sp)
    lwc1 $f4, 0x7F94(a0)
    lui v1, 0x76
    lwc1 $f3, 0x7F98(v1)
    lwc1 $f2, 0x90(sp)
    lwc1 $f1, 0x94(sp)
    swc1 $f0, 0x7B8(s2)
    swc1 $f4, 0x7BC(s2)
    swc1 $f3, 0x7C0(s2)
    swc1 $f2, 0x7C4(s2)
    lwc1 $f0, 0x98(sp)
    swc1 $f1, 0x7C8(s2)
    swc1 $f0, 0x7CC(s2)
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE2B4:
    lui a0, 0x76
    lwc1 $f1, 0x7FC8(v1)
    ld a1, 0x7FC0(a0)
    lui v1, 0x76
    lui a0, 0x76
    lwc1 $f0, 0x7FB0(v1)
    sd a1, 0x80(sp)
    swc1 $f1, 0x88(sp)
    lwc1 $f4, 0x7FB4(a0)
    lui v1, 0x76
    lwc1 $f3, 0x7FB8(v1)
    lwc1 $f2, 0x80(sp)
    lwc1 $f1, 0x84(sp)
    swc1 $f0, 0x7B8(s2)
    lui v1, 0x4000
    swc1 $f4, 0x7BC(s2)
    swc1 $f3, 0x7C0(s2)
    swc1 $f2, 0x7C4(s2)
    lwc1 $f0, 0x88(sp)
    swc1 $f1, 0x7C8(s2)
    swc1 $f0, 0x7CC(s2)
    sw v1, 0x674(s2)
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE31C:
    lwc1 $f1, 0x674(s2)
    mtc1 zero, $f0
    nop
    sub.s $f1, $f1, $f2
    c.le.s $f1, $f0
    bc1f L004EE970
    swc1 $f1, 0x674(s2)
    b L004EE970
    sw a0, 0x67C(s2)
L004EE340:
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE3A0
    sw v1, 0x67C(s2)
L004EE350:
    jal func_00364F90
    nop
    daddu a1, s0, zero
    jal func_00368A80
    daddu a0, v0, zero
    addiu v1, zero, 0x1
    bnel v0, v1, L004EE398
    lw v1, 0x678(s2)
    jal func_00364F90
    nop
    lw a1, 0x678(s2)
    daddu a0, v0, zero
    jal func_003689E0
    addiu a2, zero, 0x2
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE3B0
    sw v1, 0x67C(s2)
L004EE398:
    addiu v1, v1, 0x1
    sw v1, 0x678(s2)
L004EE3A0:
    lw s0, 0x678(s2)
L004EE3A4:
    slti v1, s0, 0x8
    bnez v1, L004EE350
    nop
L004EE3B0:
    lw v1, 0x678(s2)
    slti v1, v1, 0x8
    bnez v1, L004EE970
    nop
    addiu v1, zero, 0x14
    b L004EE970
    sw v1, 0x67C(s2)
L004EE3CC:
    lui v0, 0x85
    addiu v0, v0, -0x5D40
    addiu a0, sp, 0x50
    sw v0, 0x5C(sp)
    sll v0, v1, 3
    subu v0, v0, v1
    sll v0, v0, 4
    addu v0, s2, v0
    jal func_001F9760
    addiu a1, v0, 0x40
    lwc1 $f3, 0x58(sp)
    lwc1 $f2, 0x50(sp)
    lwc1 $f0, 0x54(sp)
    mula.s $f3, $f3
    madd.s $f1, $f2, $f2
    mula.s $f0, $f0
    sqrt.s $f0, $f1
    div.s $f12, $f3, $f0
    madda.s $f2, $f2
    nop
    madd.s $f0, $f3, $f3
    sqrt.s $f21, $f0
    nop
    nop
    jal func_0067B488
    nop
    mov.s $f20, $f0
    lwc1 $f0, 0x54(sp)
    div.s $f12, $f0, $f21
    nop
    nop
    jal func_0067B4A0
    nop
    lwc1 $f2, 0x50(sp)
    mtc1 zero, $f1
    nop
    c.lt.s $f2, $f1
    bc1fl L004EE47C
    lui v1, 0xBF80
    lui v1, 0xBF80
    mtc1 v1, $f1
    nop
    mul.s $f20, $f20, $f1
    lui v1, 0xBF80
L004EE47C:
    lui a0, 0x7C
    mtc1 v1, $f1
    lwc1 $f5, -0x45C8(gp)
    lui v1, 0x7C
    mul.s $f0, $f0, $f1
    sub.s $f2, $f20, $f5
    lwc1 $f1, 0x3380(v1)
    abs.s $f2, $f2
    lwc1 $f4, -0x45C4(gp)
    c.le.s $f2, $f1
    bc1t L004EE4E8
    lwc1 $f3, 0x3380(a0)
    lwc1 $f2, -0x45C8(gp)
    mtc1 zero, $f1
    nop
    c.lt.s $f2, $f1
    bc1fl L004EE4D8
    adda.s $f1, $f5
    adda.s $f1, $f5
    lui v1, 0x4000
    mtc1 v1, $f1
    b L004EE4E8
    madd.s $f5, $f1, $f3
L004EE4D8:
    lui v1, 0x4000
    mtc1 v1, $f1
    nop
    msub.s $f5, $f1, $f3
L004EE4E8:
    swc1 $f5, -0x45C8(gp)
    lui v1, 0x4180
    swc1 $f4, -0x45C4(gp)
    lui t0, 0x85
    swc1 $f4, -0x45BC(gp)
    lui a2, 0x76
    swc1 $f5, -0x45C0(gp)
    lui a3, 0x76
    lwc1 $f2, 0x690(s2)
    lui a1, 0x76
    mtc1 v1, $f1
    lui a0, 0x76
    lui v1, 0x76
    addiu t0, t0, -0x5D40
    div.s $f1, $f2, $f1
    swc1 $f5, 0x514(s2)
    lwc1 $f2, -0x45C4(gp)
    swc1 $f2, 0x518(s2)
    swc1 $f20, 0x51C(s2)
    swc1 $f0, 0x520(s2)
    swc1 $f1, 0x524(s2)
    swc1 $f1, 0x528(s2)
    lwc1 $f3, 0x7FE8(a2)
    sw t0, 0x5C(sp)
    lwc1 $f2, 0x7FD0(a1)
    lwc1 $f1, 0x7FD4(a0)
    ld a2, 0x7FE0(a3)
    lwc1 $f0, 0x7FD8(v1)
    sd a2, 0x70(sp)
    swc1 $f2, 0x7B8(s2)
    swc1 $f3, 0x78(sp)
    swc1 $f1, 0x7BC(s2)
    swc1 $f0, 0x7C0(s2)
    lwc1 $f2, 0x70(sp)
    lwc1 $f1, 0x74(sp)
    lwc1 $f0, 0x78(sp)
    swc1 $f2, 0x7C4(s2)
    swc1 $f1, 0x7C8(s2)
    swc1 $f0, 0x7CC(s2)
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE594:
    addiu v0, zero, 0x1
    sll v1, a0, 3
    subu v1, v1, a0
    sll v1, v1, 4
    addu v1, s2, v1
    sb v0, 0x80(v1)
    addiu s0, v1, 0x30
    lw a1, 0x38(v1)
    jal func_00217920
    addiu a0, s0, 0x58
    lw a2, 0x8(s0)
    lui a3, 0x81
    addiu a0, sp, 0xE8
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE8(sp)
    lw a1, 0x4(s0)
    jal func_00217920
    addiu a0, s0, 0x58
    lw a2, 0x4(s0)
    lui a3, 0x81
    addiu a0, sp, 0xE0
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xE0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xE0(sp)
    jal func_00364F90
    nop
    lw a1, 0x678(s2)
    jal func_00368AF0
    daddu a0, v0, zero
    andi v0, v0, 0xFFFF
    andi v0, v0, 0x38
    beqz v0, L004EE69C
    nop
    addiu v0, zero, 0x2
    sb v0, 0x50(s0)
    lw a1, 0xC(s0)
    jal func_00217920
    addiu a0, s0, 0x58
    lw a2, 0xC(s0)
    lui a3, 0x81
    addiu a0, sp, 0xD8
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4920
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0xD8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD8(sp)
L004EE69C:
    lui v0, 0x81
    daddu a1, zero, zero
    lw a0, 0x44A8(v0)
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    addiu v1, zero, -0x1
    sw v1, 0x8(s2)
    lw v1, 0x67C(s2)
    addiu v1, v1, 0x1
    b L004EE970
    sw v1, 0x67C(s2)
L004EE6CC:
    lui a2, 0x81
    addiu a2, a2, 0x4920
    daddiu s1, zero, 0x1
    sll v0, v1, 3
    subu v0, v0, v1
    sll v0, v0, 4
    addu v0, s2, v0
    lw a1, 0x38(v0)
    addiu s0, v0, 0x30
    jal func_00217440
    addiu a0, s0, 0x58
    beql v0, zero, L004EE758
    lw a1, 0x4(s0)
    lw a1, 0x8(s0)
    lui a2, 0x81
    addiu a0, s0, 0x58
    addiu a2, a2, 0x4920
    jal func_00217530
    daddu s1, zero, zero
    beqz v0, L004EE754
    nop
    lw a2, 0x8(s0)
    lui a3, 0x81
    addiu a0, sp, 0xD0
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xD0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xD0(sp)
L004EE754:
    lw a1, 0x4(s0)
L004EE758:
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217440
    addiu a2, a2, 0x4920
    beql v0, zero, L004EE7C8
    lw a1, 0xC(s0)
    lw a1, 0x4(s0)
    lui a2, 0x81
    addiu a0, s0, 0x58
    addiu a2, a2, 0x4920
    jal func_00217530
    daddu s1, zero, zero
    beqz v0, L004EE7C4
    nop
    lw a2, 0x4(s0)
    lui a3, 0x81
    addiu a0, sp, 0xC8
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xC8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC8(sp)
L004EE7C4:
    lw a1, 0xC(s0)
L004EE7C8:
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217440
    addiu a2, a2, 0x4920
    beqz v0, L004EE880
    nop
    lw v1, 0x8(s2)
    addiu v0, zero, -0x1
    bne v1, v0, L004EE830
    daddu s1, zero, zero
    lw a1, 0xC(s0)
    jal func_002181F0
    addiu a0, s0, 0x58
    lui v0, 0x4248
    mtc1 v0, $f1
    nop
    c.lt.s $f0, $f1
    bc1tl L004EE834
    lw a1, 0xC(s0)
    lui v0, 0x27
    daddu a1, zero, zero
    ori a0, v0, 0x4A9
    daddu a2, zero, zero
    jal func_002C5C30
    daddu a3, zero, zero
    sw v0, 0x8(s2)
L004EE830:
    lw a1, 0xC(s0)
L004EE834:
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217530
    addiu a2, a2, 0x4920
    beqz v0, L004EE880
    nop
    lw a2, 0xC(s0)
    lui a3, 0x81
    addiu a0, sp, 0xC0
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0xC0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0xC0(sp)
L004EE880:
    beqz s1, L004EE970
    nop
    jal func_00364F90
    nop
    lw a1, 0x678(s2)
    daddu a0, v0, zero
    jal func_003689E0
    addiu a2, zero, 0x2
    lwc1 $f2, 0x690(s2)
    lui v1, 0x4100
    mtc1 v1, $f0
    lui a3, 0x77
    lwc1 $f1, -0x45C8(gp)
    lui a2, 0x77
    div.s $f0, $f2, $f0
    lui a1, 0x76
    lui a0, 0x76
    lui v1, 0x76
    addiu t1, zero, -0x1
    addiu t0, zero, 0xB
    swc1 $f1, 0x514(s2)
    lwc1 $f1, -0x45C4(gp)
    swc1 $f1, 0x518(s2)
    lwc1 $f1, -0x45C0(gp)
    swc1 $f1, 0x51C(s2)
    lwc1 $f1, -0x45BC(gp)
    swc1 $f1, 0x520(s2)
    swc1 $f0, 0x524(s2)
    swc1 $f0, 0x528(s2)
    ld a3, -0x8000(a3)
    lwc1 $f2, -0x7FF8(a2)
    lwc1 $f1, 0x7FF0(a1)
    lwc1 $f0, 0x7FF4(a0)
    lwc1 $f3, 0x7FF8(v1)
    sd a3, 0x60(sp)
    swc1 $f2, 0x68(sp)
    lwc1 $f2, 0x60(sp)
    swc1 $f1, 0x7B8(s2)
    swc1 $f0, 0x7BC(s2)
    swc1 $f3, 0x7C0(s2)
    lwc1 $f1, 0x64(sp)
    swc1 $f2, 0x7C4(s2)
    lwc1 $f0, 0x68(sp)
    swc1 $f1, 0x7C8(s2)
    swc1 $f0, 0x7CC(s2)
    sw t1, 0x8(s2)
    lw v1, 0x678(s2)
    addiu v1, v1, 0x1
    sw v1, 0x678(s2)
    b L004EE970
    sw t0, 0x67C(s2)
L004EE94C:
    lui v1, 0x77
    lui a0, 0x77
    lwc1 $f2, -0x7FF0(v1)
    lwc1 $f1, -0x7FEC(a0)
    lui v1, 0x77
    lwc1 $f0, -0x7FE8(v1)
    swc1 $f2, 0x7B8(s2)
    swc1 $f1, 0x7BC(s2)
    swc1 $f0, 0x7C0(s2)
L004EE970:
    lw v1, 0x67C(s2)
L004EE974:
    slti v1, v1, 0x3
    bnel v1, zero, L004EE998
    ld ra, 0x40(sp)
    jal func_004E7920
    daddu a0, s2, zero
    daddu a0, s2, zero
    jal func_004E7B50
    daddu a1, zero, zero
    ld ra, 0x40(sp)
L004EE998:
    lwc1 $f21, 0x4(sp)
    lq s2, 0x30(sp)
    lwc1 $f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

