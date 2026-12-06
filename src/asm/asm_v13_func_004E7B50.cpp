/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000DB420(void);
extern "C" void func_000E1670(void);
extern "C" void func_000E19A0(void);
extern "C" void func_001F94F0(void);
extern "C" void func_00216E60(void);
extern "C" void func_00217440(void);
extern "C" void func_00217530(void);
extern "C" void func_002178B0(void);
extern "C" void func_00217920(void);
extern "C" void func_00217A50(void);
extern "C" void func_00218A10(void);
extern "C" void func_00219030(void);
extern "C" void func_00219160(void);
extern "C" void func_002194A0(void);
extern "C" void CSDLIB_RCPtrAbs_Construct(void);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void);
extern "C" void func_002864C0(void);
extern "C" void func_002865A0(void);
extern "C" void CsdmRCPtr_Assign(void);
extern "C" void func_00287F60(void);
extern "C" void func_0029DDC0(void);
extern "C" void func_002B9750(void);
extern "C" void func_002B9A10(void);
extern "C" void func_002B9A80(void);
extern "C" void CVectorSq_Destruct(void);
extern "C" void func_00317830(void);
extern "C" void func_004E8D80(void);
extern "C" void WorldMap_GetFlagPosition(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004E7B50(void) {
    addiu sp, sp, -0x240
    addiu v0, zero, 0x2710
    sd ra, 0x80(sp)
    mtc1 v0, $f0
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    daddu s6, a1, zero
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    addiu s3, zero, -0x1
    sq s1, 0x20(sp)
    daddu s2, zero, zero
    sq s0, 0x10(sp)
    daddu s1, zero, zero
    swc1 $f23, 0xC(sp)
    swc1 $f22, 0x8(sp)
    swc1 $f21, 0x4(sp)
    swc1 $f20, 0x0(sp)
    lw v0, -0x52B0(gp)
    bnez v0, L004E7BF4
    cvt.s.w $f22, $f0
    lb v0, -0x533C(gp)
    bnez v0, L004E7BE8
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
L004E7BE8:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
L004E7BF4:
    jal func_000E19A0
    lw a0, -0x52B0(gp)
    lwc1 $f1, 0x94(v0)
    lui a0, 0x85
    lwc1 $f0, 0x98(v0)
    addiu a0, a0, -0x5D40
    lui v1, 0x3F80
    sw a0, 0xCC(sp)
    sw v1, 0xC8(sp)
    daddu s5, zero, zero
    swc1 $f1, 0xC0(sp)
    abs.s $f21, $f1
    swc1 $f0, 0xC4(sp)
    abs.s $f20, $f0
    sll v1, s5, 3
L004E7C30:
    subu v1, v1, s5
    sll v1, v1, 4
    addu v1, s4, v1
    addiu s0, v1, 0x30
    lbu v1, 0x80(v1)
    beql v1, zero, L004E8690
    addiu s5, s5, 0x1
    addiu a0, sp, 0xA0
    daddu a1, s4, zero
    daddu a2, s5, zero
    jal WorldMap_GetFlagPosition
    daddu a3, zero, zero
    addiu a0, sp, 0x90
    addiu a1, s0, 0x20
    jal func_000DB420
    addiu a2, sp, 0xA0
    lui v0, 0x85
    addiu a1, sp, 0x230
    addiu v0, v0, -0x5D40
    sw v0, 0x9C(sp)
    sw v0, 0xAC(sp)
    lwc1 $f0, 0x20(s0)
    lui v0, 0x88
    lw a3, -0x3CDC(v0)
    swc1 $f0, 0x220(sp)
    lwc1 $f0, 0x24(s0)
    lui v0, 0x88
    lw t0, -0x3CD8(v0)
    swc1 $f0, 0x224(sp)
    lwc1 $f0, 0x28(s0)
    swc1 $f0, 0x228(sp)
    lw v0, 0x530(s4)
    lw a0, 0xDC(v0)
    jal func_0029DDC0
    addiu a2, sp, 0x220
    lwc1 $f3, 0x230(sp)
    lwc1 $f2, -0x777C(gp)
    lwc1 $f1, -0x7D94(gp)
    swc1 $f3, 0x30(s0)
    lwc1 $f3, 0x234(sp)
    swc1 $f3, 0x34(s0)
    swc1 $f0, 0x38(s0)
    lwc1 $f3, 0x4E8(s4)
    lwc1 $f0, 0x38(s0)
    sub.s $f2, $f2, $f3
    add.s $f1, $f1, $f2
    c.le.s $f0, $f1
    bc1tl L004E8430
    lbu v0, 0x52(s0)
    lbu v0, 0x51(s0)
    bnel v0, zero, L004E7F78
    lwc1 $f1, 0x30(s0)
    jal func_00216E60
    addiu a0, s0, 0x58
    beqz v0, L004E7F74
    nop
    lw a1, 0x8(s0)
    jal func_00217A50
    addiu a0, s0, 0x58
    beql v0, zero, L004E7E64
    addiu a0, sp, 0x210
    addiu v0, zero, 0x1
    addiu a0, sp, 0x218
    sb v0, 0x51(s0)
    sb zero, 0x52(s0)
    jal CSDLIB_RCPtrAbs_Construct
    sw zero, 0x54(s0)
    lui v0, 0x85
    addiu a0, sp, 0x218
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal func_002865A0
    sw v0, 0x218(sp)
    lw a2, 0x8(s0)
    addiu a0, sp, 0x1F8
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x218
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1F8
    lui v0, 0x85
    addiu a0, sp, 0x1F8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1F8(sp)
    jal func_002864C0
    addiu a0, sp, 0x218
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x5770
    lw a2, 0x4(s0)
    addiu a0, sp, 0x1F0
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x218
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1F0
    lui v0, 0x85
    addiu a0, sp, 0x1F0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1F0(sp)
    jal func_002864C0
    addiu a0, sp, 0x218
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x576C
    lbu v1, 0x50(s0)
    addiu v0, zero, 0x2
    bnel v1, v0, L004E7E40
    sw zero, 0x40(s0)
    lw a2, 0xC(s0)
    addiu a0, sp, 0x1E8
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x218
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1E8
    lui v0, 0x85
    addiu a0, sp, 0x1E8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1E8(sp)
    jal func_002864C0
    addiu a0, sp, 0x218
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x5768
    sw zero, 0x40(s0)
L004E7E40:
    lui v0, 0x85
    addiu v0, v0, 0x390
    sw zero, 0x44(s0)
    addiu a0, sp, 0x218
    sw v0, 0x218(sp)
    jal CSDLIB_RCPtrAbs_Construct2
    daddu a1, zero, zero
    b L004E7F74
    nop
L004E7E64:
    jal CSDLIB_RCPtrAbs_Construct
    nop
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal func_002865A0
    sw v0, 0x210(sp)
    lw a2, 0x8(s0)
    addiu a0, sp, 0x1E0
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x210
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1E0
    lui v0, 0x85
    addiu a0, sp, 0x1E0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1E0(sp)
    jal func_002864C0
    addiu a0, sp, 0x210
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x5764
    lw a2, 0x4(s0)
    addiu a0, sp, 0x1D8
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x210
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1D8
    lui v0, 0x85
    addiu a0, sp, 0x1D8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1D8(sp)
    jal func_002864C0
    addiu a0, sp, 0x210
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x5760
    lw a2, 0xC(s0)
    addiu a0, sp, 0x1D0
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x210
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1D0
    lui v0, 0x85
    addiu a0, sp, 0x1D0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1D0(sp)
    jal func_002864C0
    addiu a0, sp, 0x210
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, gp, -0x575C
    lui v0, 0x85
    addiu a0, sp, 0x210
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x210(sp)
L004E7F74:
    lwc1 $f1, 0x30(s0)
L004E7F78:
    lwc1 $f0, 0x40(s0)
    lwc1 $f2, -0x76C8(gp)
    sub.s $f0, $f1, $f0
    abs.s $f0, $f0
    c.lt.s $f0, $f2
    bc1fl L004E7FB4
    lwc1 $f3, 0x4E8(s4)
    lwc1 $f1, 0x34(s0)
    lwc1 $f0, 0x44(s0)
    sub.s $f0, $f1, $f0
    abs.s $f0, $f0
    c.lt.s $f0, $f2
    bc1tl L004E8050
    lw a1, 0x8(s0)
    lwc1 $f3, 0x4E8(s4)
L004E7FB4:
    lui v0, 0x3F00
    lwc1 $f2, 0x38(s0)
    lw a1, 0x8(s0)
    mtc1 zero, $f12
    addiu a0, s0, 0x58
    mtc1 v0, $f0
    add.s $f2, $f3, $f2
    lwc1 $f1, -0x764C(gp)
    adda.s $f12, $f0
    mov.s $f13, $f12
    jal func_00219030
    madd.s $f23, $f1, $f2
    lw a1, 0x8(s0)
    addiu a0, s0, 0x58
    mov.s $f12, $f23
    jal func_00219160
    mov.s $f13, $f23
    lwc1 $f0, 0x38(s0)
    swc1 $f0, 0x48(s0)
    lw a1, 0x8(s0)
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
    lw a1, 0x4(s0)
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
    lw a1, 0xC(s0)
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
    lwc1 $f0, 0x30(s0)
    swc1 $f0, 0x40(s0)
    lwc1 $f0, 0x34(s0)
    swc1 $f0, 0x44(s0)
    lw a1, 0x8(s0)
L004E8050:
    jal func_00217920
    addiu a0, s0, 0x58
    lw a1, 0x4(s0)
    jal func_00217920
    addiu a0, s0, 0x58
    lbu a0, 0x50(s0)
    addiu v1, zero, 0x2
    bne a0, v1, L004E8080
    nop
    lw a1, 0xC(s0)
    jal func_00217920
    addiu a0, s0, 0x58
L004E8080:
    beql s6, zero, L004E82B0
    lbu v1, 0x51(s0)
    lbu v1, 0x50(s0)
    beqz v1, L004E82AC
    nop
    lwc1 $f0, -0x76D0(gp)
    lui v1, 0x85
    lwc1 $f2, 0x34(s0)
    addiu v1, v1, -0x5D40
    lwc1 $f1, 0x30(s0)
    c.lt.s $f21, $f0
    sw v1, 0xBC(sp)
    swc1 $f1, 0xB0(sp)
    swc1 $f2, 0xB4(sp)
    bc1f L004E80CC
    sw zero, 0xB8(sp)
    c.lt.s $f20, $f0
    bc1tl L004E8108
    lw a0, 0x4(s4)
L004E80CC:
    addiu a0, sp, 0xB0
    jal func_001F94F0
    addiu a1, s4, 0x4A0
    lui v1, 0x42C8
    mtc1 v1, $f1
    nop
    c.lt.s $f0, $f1
    bc1fl L004E81B8
    daddu a2, zero, zero
    c.lt.s $f0, $f22
    bc1f L004E817C
    nop
    mov.s $f22, $f0
    b L004E817C
    daddu s3, s5, zero
L004E8108:
    addiu v1, zero, 0x2
    bne a0, v1, L004E817C
    nop
    lw a1, 0x52C(s4)
    jal func_002B9750
    addiu a0, sp, 0x1C8
    jal func_00317830
    addiu a0, sp, 0x1C8
    daddu a1, v0, zero
    jal func_001F94F0
    addiu a0, sp, 0xB0
    mov.s $f23, $f0
    addiu a0, sp, 0x1C8
    jal CVectorSq_Destruct
    addiu a1, zero, -0x1
    lui v1, 0x42C8
    mtc1 v1, $f0
    nop
    c.lt.s $f23, $f0
    bc1f L004E817C
    nop
    c.lt.s $f23, $f22
    bc1f L004E817C
    nop
    lw a0, 0x474(s4)
    addiu v1, zero, -0x1
    bne a0, v1, L004E817C
    mov.s $f22, $f23
    daddu s3, s5, zero
L004E817C:
    daddu a2, zero, zero
    b L004E81B8
    nop
L004E8188:
    addu v1, v1, sp
    lw a0, 0x110(v1)
    lwc1 $f0, 0x30(s0)
    sll v1, a0, 3
    subu v1, v1, a0
    sll v1, v1, 4
    addu v1, s4, v1
    lwc1 $f1, 0x60(v1)
    c.le.s $f0, $f1
    bc1f L004E81C4
    nop
    addiu a2, a2, 0x1
L004E81B8:
    slt v1, a2, s2
    bnel v1, zero, L004E8188
    sll v1, a2, 2
L004E81C4:
    bnel a2, s2, L004E81F4
    addiu a1, s2, -0x1
    sll v1, s2, 2
    addu v1, v1, sp
    addiu s2, s2, 0x1
    b L004E8210
    sw s5, 0x110(v1)
L004E81E0:
    addu v1, v1, sp
    addiu a1, a1, -0x1
    addiu a0, v1, 0x110
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
L004E81F4:
    slt at, a1, a2
    beql at, zero, L004E81E0
    sll v1, a1, 2
    sll v1, a2, 2
    addiu s2, s2, 0x1
    addu v1, v1, sp
    sw s5, 0x110(v1)
L004E8210:
    b L004E8248
    daddu a1, zero, zero
L004E8218:
    addu v1, v1, sp
    lw a0, 0xD0(v1)
    lwc1 $f0, 0x34(s0)
    sll v1, a0, 3
    subu v1, v1, a0
    sll v1, v1, 4
    addu v1, s4, v1
    lwc1 $f1, 0x64(v1)
    c.le.s $f0, $f1
    bc1f L004E8254
    nop
    addiu a1, a1, 0x1
L004E8248:
    slt v1, a1, s1
    bnel v1, zero, L004E8218
    sll v1, a1, 2
L004E8254:
    bnel a1, s1, L004E8284
    addiu a2, s1, -0x1
    sll v1, s1, 2
    addu v1, v1, sp
    addiu s1, s1, 0x1
    b L004E82A0
    sw s5, 0xD0(v1)
L004E8270:
    addu v1, v1, sp
    addiu a2, a2, -0x1
    addiu a0, v1, 0xD0
    lw v1, 0x0(a0)
    sw v1, 0x4(a0)
L004E8284:
    slt at, a2, a1
    beql at, zero, L004E8270
    sll v1, a2, 2
    sll v1, a1, 2
    addiu s1, s1, 0x1
    addu v1, v1, sp
    sw s5, 0xD0(v1)
L004E82A0:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xBC(sp)
L004E82AC:
    lbu v1, 0x51(s0)
L004E82B0:
    beqz v1, L004E868C
    nop
    lw v1, 0x54(s0)
    sll v0, v1, 8
    subu v0, v0, v1
    sra v0, v0, 3
    sw v0, 0x23C(sp)
    lw v0, 0x54(s0)
    addiu v0, v0, 0x1
    sw v0, 0x54(s0)
    lw v0, 0x23C(sp)
    sltiu v0, v0, 0xFF
    bnel v0, zero, L004E82FC
    lw v1, 0x23C(sp)
    addiu v0, zero, 0xFF
    sw v0, 0x23C(sp)
    sb zero, 0x51(s0)
    sw zero, 0x54(s0)
    lw v1, 0x23C(sp)
L004E82FC:
    addiu v0, zero, -0x100
    addiu a0, sp, 0x208
    or v0, v1, v0
    jal CSDLIB_RCPtrAbs_Construct
    sw v0, 0x23C(sp)
    lui v0, 0x85
    addiu a0, sp, 0x208
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal func_002865A0
    sw v0, 0x208(sp)
    lw a2, 0x8(s0)
    addiu a0, sp, 0x1C0
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x208
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1C0
    lui v0, 0x85
    addiu a0, sp, 0x1C0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1C0(sp)
    jal func_002864C0
    addiu a0, sp, 0x208
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, sp, 0x23C
    lw a2, 0x4(s0)
    addiu a0, sp, 0x1B8
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x208
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1B8
    lui v0, 0x85
    addiu a0, sp, 0x1B8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1B8(sp)
    jal func_002864C0
    addiu a0, sp, 0x208
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, sp, 0x23C
    lbu v1, 0x50(s0)
    addiu v0, zero, 0x2
    bne v1, v0, L004E8410
    nop
    lw a2, 0xC(s0)
    addiu a0, sp, 0x1B0
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x208
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1B0
    lui v0, 0x85
    addiu a0, sp, 0x1B0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1B0(sp)
    jal func_002864C0
    addiu a0, sp, 0x208
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, sp, 0x23C
L004E8410:
    lui v0, 0x85
    addiu a0, sp, 0x208
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x208(sp)
    b L004E868C
    nop
L004E8430:
    beql v0, zero, L004E861C
    addiu a0, s0, 0x58
    lw a0, 0x54(s0)
    addiu v0, zero, 0xFF
    sll v1, a0, 8
    subu v1, v1, a0
    sra v1, v1, 2
    subu v0, v0, v1
    sw v0, 0x238(sp)
    lw v0, 0x54(s0)
    addiu v0, v0, 0x1
    sw v0, 0x54(s0)
    lw v0, 0x238(sp)
    bnel v0, zero, L004E84AC
    lw v1, 0x238(sp)
    lw a1, 0x4(s0)
    jal func_002178B0
    addiu a0, s0, 0x58
    lw a1, 0x8(s0)
    jal func_002178B0
    addiu a0, s0, 0x58
    lbu v1, 0x50(s0)
    addiu v0, zero, 0x2
    bnel v1, v0, L004E84A4
    sb zero, 0x52(s0)
    lw a1, 0xC(s0)
    jal func_002178B0
    addiu a0, s0, 0x58
    sb zero, 0x52(s0)
L004E84A4:
    sw zero, 0x54(s0)
    lw v1, 0x238(sp)
L004E84AC:
    addiu v0, zero, -0x100
    addiu a0, sp, 0x200
    or v0, v1, v0
    jal CSDLIB_RCPtrAbs_Construct
    sw v0, 0x238(sp)
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal func_002865A0
    sw v0, 0x200(sp)
    lw a2, 0x8(s0)
    addiu a0, sp, 0x1A8
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x200
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1A8
    lui v0, 0x85
    addiu a0, sp, 0x1A8
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A8(sp)
    jal func_002864C0
    addiu a0, sp, 0x200
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, sp, 0x238
    lw a2, 0x4(s0)
    addiu a0, sp, 0x1A0
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x200
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x1A0
    lui v0, 0x85
    addiu a0, sp, 0x1A0
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x1A0(sp)
    jal func_002864C0
    addiu a0, sp, 0x200
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, sp, 0x238
    lbu v1, 0x50(s0)
    addiu v0, zero, 0x2
    bnel v1, v0, L004E85C4
    lw a1, 0x8(s0)
    lw a2, 0xC(s0)
    addiu a0, sp, 0x198
    jal func_00218A10
    addiu a1, s0, 0x58
    addiu a0, sp, 0x200
    jal CsdmRCPtr_Assign
    addiu a1, sp, 0x198
    lui v0, 0x85
    addiu a0, sp, 0x198
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x198(sp)
    jal func_002864C0
    addiu a0, sp, 0x200
    daddu a0, v0, zero
    jal func_00287F60
    addiu a1, sp, 0x238
    lw a1, 0x8(s0)
L004E85C4:
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
    lw a1, 0x4(s0)
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
    lw a1, 0xC(s0)
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
    lui v0, 0x85
    addiu a0, sp, 0x200
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x200(sp)
    b L004E868C
    nop
L004E861C:
    jal func_00216E60
    nop
    beqz v0, L004E868C
    nop
    lw a1, 0x8(s0)
    jal func_00217A50
    addiu a0, s0, 0x58
    bnez v0, L004E868C
    nop
    sb zero, 0x51(s0)
    addiu v0, zero, 0x1
    sb v0, 0x52(s0)
    sw zero, 0x54(s0)
    lw a1, 0x8(s0)
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
    lw a1, 0x4(s0)
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
    lw a1, 0xC(s0)
    lwc1 $f12, 0x30(s0)
    lwc1 $f13, 0x34(s0)
    jal func_00219030
    addiu a0, s0, 0x58
L004E868C:
    addiu s5, s5, 0x1
L004E8690:
    slti v1, s5, 0x8
    bnel v1, zero, L004E7C30
    sll v1, s5, 3
    bnel s6, zero, L004E86B4
    lbu v1, 0x47C(s4)
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    b L004E8D40
    sw v1, 0xCC(sp)
L004E86B4:
    beql v1, zero, L004E86C4
    lbu v1, 0x47D(s4)
    addiu s3, zero, -0x1
    lbu v1, 0x47D(s4)
L004E86C4:
    bnel v1, zero, L004E89C0
    lw v1, 0x474(s4)
    lwc1 $f2, 0xC0(sp)
    lwc1 $f0, 0x4B0(s4)
    c.eq.s $f0, $f2
    bc1fl L004E86F8
    lwc1 $f0, 0xC4(sp)
    lwc1 $f1, 0x4B4(s4)
    lwc1 $f0, 0xC4(sp)
    c.eq.s $f1, $f0
    bc1tl L004E8748
    lw v1, 0x484(s4)
    lwc1 $f0, 0xC4(sp)
L004E86F8:
    addiu v1, zero, -0x1
    swc1 $f2, 0x4B0(s4)
    bne s3, v1, L004E89BC
    swc1 $f0, 0x4B4(s4)
    lw a0, 0x474(s4)
    bltz a0, L004E89BC
    nop
    b L004E8734
    daddu a1, zero, zero
L004E871C:
    addu v1, v1, sp
    lw v1, 0x110(v1)
    bnel a0, v1, L004E8734
    addiu a1, a1, 0x1
    b L004E89BC
    daddu s3, v1, zero
L004E8734:
    sltu v1, a1, s2
    bnel v1, zero, L004E871C
    sll v1, a1, 2
    b L004E89BC
    nop
L004E8748:
    bnel v1, zero, L004E8814
    sw zero, 0x484(s4)
    lw v0, -0x52B0(gp)
    bnel v0, zero, L004E87A8
    lw a0, -0x52B0(gp)
    lb v0, -0x533C(gp)
    bnez v0, L004E8798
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
L004E8798:
    lui v0, 0x87
    addiu v0, v0, 0x4C40
    sw v0, -0x52B0(gp)
    lw a0, -0x52B0(gp)
L004E87A8:
    jal func_000E19A0
    nop
    lw a0, 0x8(v0)
    andi v1, a0, 0x10
    beql v1, zero, L004E87D0
    andi v1, a0, 0x20
    lw v1, 0x484(s4)
    ori v1, v1, 0x10
    b L004E8814
    sw v1, 0x484(s4)
L004E87D0:
    beql v1, zero, L004E87E8
    andi v1, a0, 0x40
    lw v1, 0x484(s4)
    ori v1, v1, 0x20
    b L004E8814
    sw v1, 0x484(s4)
L004E87E8:
    beql v1, zero, L004E8800
    andi v1, a0, 0x80
    lw v1, 0x484(s4)
    ori v1, v1, 0x40
    b L004E8814
    sw v1, 0x484(s4)
L004E8800:
    beql v1, zero, L004E8818
    lw a1, 0x484(s4)
    lw v1, 0x484(s4)
    ori v1, v1, 0x80
    sw v1, 0x484(s4)
L004E8814:
    lw a1, 0x484(s4)
L004E8818:
    andi v1, a1, 0xC0
    beql v1, zero, L004E88CC
    andi v1, a1, 0x30
    lw a0, 0x474(s4)
    addiu v1, zero, -0x1
    bnel a0, v1, L004E8858
    daddu a2, zero, zero
    beqz s2, L004E89BC
    nop
    b L004E89BC
    lw s3, 0x110(sp)
L004E8844:
    addu v1, v1, sp
    lw v1, 0x110(v1)
    beql a0, v1, L004E8868
    andi v1, a1, 0x40
    addiu a2, a2, 0x1
L004E8858:
    sltu v1, a2, s2
    bnel v1, zero, L004E8844
    sll v1, a2, 2
    andi v1, a1, 0x40
L004E8868:
    beql v1, zero, L004E8898
    andi v1, a1, 0x80
    beq a2, s2, L004E89BC
    nop
    addiu v1, s2, -0x1
    bnel a2, v1, L004E888C
    sll v1, a2, 2
    b L004E89BC
    lw s3, 0x110(sp)
L004E888C:
    addu v1, v1, sp
    b L004E89BC
    lw s3, 0x114(v1)
L004E8898:
    beqz v1, L004E89BC
    nop
    beq a2, s2, L004E89BC
    nop
    bnel a2, zero, L004E88C0
    sll v1, a2, 2
    sll v1, s2, 2
    addu v1, v1, sp
    b L004E89BC
    lw s3, 0x10C(v1)
L004E88C0:
    addu v1, v1, sp
    b L004E89BC
    lw s3, 0x10C(v1)
L004E88CC:
    beql v1, zero, L004E897C
    addiu v1, zero, -0x1
    lw a0, 0x474(s4)
    addiu v1, zero, -0x1
    bnel a0, v1, L004E8908
    daddu a2, zero, zero
    beqz s1, L004E89BC
    nop
    b L004E89BC
    lw s3, 0xD0(sp)
L004E88F4:
    addu v1, v1, sp
    lw v1, 0xD0(v1)
    beql a0, v1, L004E8918
    andi v1, a1, 0x10
    addiu a2, a2, 0x1
L004E8908:
    sltu v1, a2, s1
    bnel v1, zero, L004E88F4
    sll v1, a2, 2
    andi v1, a1, 0x10
L004E8918:
    beql v1, zero, L004E8948
    andi v1, a1, 0x20
    beq a2, s1, L004E89BC
    nop
    addiu v1, s1, -0x1
    bnel a2, v1, L004E893C
    sll v1, a2, 2
    b L004E89BC
    lw s3, 0xD0(sp)
L004E893C:
    addu v1, v1, sp
    b L004E89BC
    lw s3, 0xD4(v1)
L004E8948:
    beqz v1, L004E89BC
    nop
    beq a2, s1, L004E89BC
    nop
    bnel a2, zero, L004E8970
    sll v1, a2, 2
    sll v1, s1, 2
    addu v1, v1, sp
    b L004E89BC
    lw s3, 0xCC(v1)
L004E8970:
    addu v1, v1, sp
    b L004E89BC
    lw s3, 0xCC(v1)
L004E897C:
    bne s3, v1, L004E89BC
    nop
    lw a0, 0x474(s4)
    bltz a0, L004E89BC
    nop
    b L004E89B0
    daddu a1, zero, zero
L004E8998:
    addu v1, v1, sp
    lw v1, 0x110(v1)
    bnel a0, v1, L004E89B0
    addiu a1, a1, 0x1
    b L004E89BC
    daddu s3, v1, zero
L004E89B0:
    sltu v1, a1, s2
    bnel v1, zero, L004E8998
    sll v1, a1, 2
L004E89BC:
    lw v1, 0x474(s4)
L004E89C0:
    beql v1, s3, L004E8BD4
    lw v1, 0x474(s4)
    bltzl v1, L004E8A84
    addiu v1, zero, -0x1
    sll v0, v1, 3
    lui a3, 0x81
    subu v0, v0, v1
    addiu a0, sp, 0x190
    sll v0, v0, 4
    addiu a3, a3, 0x4458
    addu v0, s4, v0
    addiu t0, zero, 0x3
    lw a2, 0x38(v0)
    addiu s0, v0, 0x30
    jal func_002194A0
    addiu a1, s0, 0x58
    lui v0, 0x85
    addiu a0, sp, 0x190
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x190(sp)
    lw a2, 0x4(s0)
    lui a3, 0x81
    addiu a0, sp, 0x188
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x188
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x188(sp)
    lw a2, 0xC(s0)
    lui a3, 0x81
    addiu a0, sp, 0x180
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4458
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x180
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x180(sp)
    addiu v1, zero, -0x1
L004E8A84:
    beq s3, v1, L004E8BD0
    sw s3, 0x474(s4)
    sll v0, s3, 3
    subu v0, v0, s3
    sll v0, v0, 4
    addu v0, s4, v0
    addiu s0, v0, 0x30
    lbu v0, 0x80(v0)
    beql v0, zero, L004E8B68
    daddu a0, s4, zero
    lw a1, 0x4(s0)
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217440
    addiu a2, a2, 0x4458
    beqz v0, L004E8B64
    nop
    lw a2, 0x8(s0)
    lui a3, 0x81
    addiu a0, sp, 0x178
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4460
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x178
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x178(sp)
    lw a2, 0x4(s0)
    lui a3, 0x81
    addiu a0, sp, 0x170
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4460
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x170
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x170(sp)
    lw a2, 0xC(s0)
    lui a3, 0x81
    addiu a0, sp, 0x168
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4460
    jal func_002194A0
    addiu t0, zero, 0x1
    lui v0, 0x85
    addiu a0, sp, 0x168
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x168(sp)
L004E8B64:
    daddu a0, s4, zero
L004E8B68:
    addiu a1, zero, 0x5
    jal func_004E8D80
    daddu a2, zero, zero
    lw a0, 0x470(s4)
    bltz a0, L004E8BD0
    nop
    lw v1, 0x474(s4)
    beq v1, a0, L004E8BD0
    nop
    lw a0, 0x52C(s4)
    lui a1, 0x81
    jal func_002B9A80
    addiu a1, a1, 0x4458
    bnez v0, L004E8BD0
    nop
    lw a0, 0x52C(s4)
    lui a1, 0x81
    jal func_002B9A80
    addiu a1, a1, 0x4468
    bnez v0, L004E8BD0
    nop
    lw a0, 0x52C(s4)
    lui a1, 0x81
    addiu a1, a1, 0x4468
    jal func_002B9A10
    addiu a2, zero, 0x1
L004E8BD0:
    lw v1, 0x474(s4)
L004E8BD4:
    bltz v1, L004E8D34
    nop
    sll v0, v1, 3
    lui a2, 0x81
    subu v0, v0, v1
    addiu a2, a2, 0x4460
    sll v0, v0, 4
    addu v0, s4, v0
    lw a1, 0x38(v0)
    addiu s0, v0, 0x30
    jal func_00217440
    addiu a0, s0, 0x58
    beql v0, zero, L004E8C60
    lw a1, 0x4(s0)
    lw a1, 0x8(s0)
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217530
    addiu a2, a2, 0x4460
    beqz v0, L004E8C5C
    nop
    lw a2, 0x8(s0)
    lui a3, 0x81
    addiu a0, sp, 0x160
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4470
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x160
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x160(sp)
L004E8C5C:
    lw a1, 0x4(s0)
L004E8C60:
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217440
    addiu a2, a2, 0x4460
    beql v0, zero, L004E8CCC
    lw a1, 0xC(s0)
    lw a1, 0x4(s0)
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217530
    addiu a2, a2, 0x4460
    beqz v0, L004E8CC8
    nop
    lw a2, 0x4(s0)
    lui a3, 0x81
    addiu a0, sp, 0x158
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4470
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x158
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x158(sp)
L004E8CC8:
    lw a1, 0xC(s0)
L004E8CCC:
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217440
    addiu a2, a2, 0x4460
    beqz v0, L004E8D34
    nop
    lw a1, 0xC(s0)
    lui a2, 0x81
    addiu a0, s0, 0x58
    jal func_00217530
    addiu a2, a2, 0x4460
    beqz v0, L004E8D34
    nop
    lw a2, 0xC(s0)
    lui a3, 0x81
    addiu a0, sp, 0x150
    addiu a1, s0, 0x58
    addiu a3, a3, 0x4470
    jal func_002194A0
    addiu t0, zero, 0x3
    lui v0, 0x85
    addiu a0, sp, 0x150
    addiu v0, v0, 0x390
    daddu a1, zero, zero
    jal CSDLIB_RCPtrAbs_Construct2
    sw v0, 0x150(sp)
L004E8D34:
    lui v1, 0x85
    addiu v1, v1, -0x5D40
    sw v1, 0xCC(sp)
L004E8D40:
    ld ra, 0x80(sp)
    lwc1 $f23, 0xC(sp)
    lq s6, 0x70(sp)
    lwc1 $f22, 0x8(sp)
    lq s5, 0x60(sp)
    lwc1 $f21, 0x4(sp)
    lq s4, 0x50(sp)
    lwc1 $f20, 0x0(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x240
}
#pragma schedule on

