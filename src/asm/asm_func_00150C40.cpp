/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_0010B540(void);
extern "C" void func_001162C0(void);
extern "C" void SQArray_Construct(void);
extern "C" void func_001179D0(void);
extern "C" void func_00118C60(void);
extern "C" void func_00118E10(void);
extern "C" void func_0011E0E0(void);
extern "C" void func_00122A70(void);
extern "C" void func_00123340(void);
extern "C" void func_0012B0E0(void);
extern "C" void func_00135B70(void);
extern "C" void func_00135CF0(void);
extern "C" void func_00135EF0(void);
extern "C" void func_0013EAD0(void);
extern "C" void func_0013EAE0(void);
extern "C" void func_0013EFC0(void);
extern "C" void func_0013F4D0(void);
extern "C" void SQTable_Construct(void);
extern "C" void func_0014B650(void);
extern "C" void func_0014C2E0(void);
extern "C" void func_0014C440(void);
extern "C" void func_0014D0F0(void);
extern "C" void func_0014D740(void);
extern "C" void func_0014DF20(void);
extern "C" void func_0014E090(void);
extern "C" void func_0014E630(void);
extern "C" void func_0014EBD0(void);
extern "C" void func_0014EFB0(void);
extern "C" void func_0014F060(void);
extern "C" void func_0014F210(void);
extern "C" void func_0014F640(void);
extern "C" void func_0014F6F0(void);
extern "C" void func_0014FE80(void);
extern "C" void func_0014FFE0(void);
extern "C" void func_001503E0(void);
extern "C" void func_00150520(void);
extern "C" void func_001508F0(void);
extern "C" void func_001509E0(void);
extern "C" void func_00154A00(void);
extern "C" void func_00154A30(void);
extern "C" void SQGenerator_Construct(void);
extern "C" void func_00154C20(void);
extern "C" void func_00154C30(void);
extern "C" void func_00154E50(void);
extern "C" void func_00154F10(void);
extern "C" void func_001550D0(void);
extern "C" void func_00155790(void);
extern "C" void func_00155F60(void);
extern "C" void func_00156480(void);
extern "C" void func_00156B10(void);
extern "C" void func_00156D70(void);
extern "C" void func_00157010(void);
extern "C" void func_001572A0(void);
extern "C" void func_001575E0(void);
extern "C" void SQVM_Push(void);
#pragma schedule off
extern "C" asm void SQVM_Execute(void) {
    addiu sp, sp, -0x220
    sd ra, 0xA0(sp)
    sq fp, 0x90(sp)
    sq s7, 0x80(sp)
    sq s6, 0x70(sp)
    sq s5, 0x60(sp)
    sq s4, 0x50(sp)
    sq s3, 0x40(sp)
    daddu s4, a0, zero
    sq s2, 0x30(sp)
    daddu s3, t1, zero
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 $f20, 0x0(sp)
    lw v0, 0x84(a0)
    addiu v0, v0, 0x1
    slti at, v0, 0x65
    bnez at, L00150CA0
    sw t2, 0xCC(sp)
    lui a1, 0x7B
    jal func_00135B70
    addiu a1, a1, -0x3C70
    b L001549C0
    daddu v0, zero, zero
L00150CA0:
    sw v0, 0x84(s4)
    addiu v0, s4, 0x84
    sw v0, 0x218(sp)
    addiu v0, zero, 0x2
    beq t3, v0, L00150D4C
    daddu s2, zero, zero
    addiu v0, zero, 0x1
    beql t3, v0, L00150D28
    lw a0, 0x4(a1)
    beql t3, zero, L00150CD4
    lw v0, 0x30(s4)
    b L00150D78
    lw v1, 0x78(s4)
L00150CD4:
    daddu t1, zero, zero
    lw a1, 0x4(a1)
    jal func_0014E630
    subu a2, v0, a3
    bnel v0, zero, L00150D1C
    lw v0, 0x78(s4)
    lw v0, 0x78(s4)
    bnel v0, zero, L00150D08
    lw a0, 0x218(sp)
    daddu a0, s4, zero
    jal func_00154E50
    addiu a1, s4, 0x40
    lw a0, 0x218(sp)
L00150D08:
    daddu v0, zero, zero
    lw v1, 0x0(a0)
    addiu v1, v1, -0x1
    b L001549C0
    sw v1, 0x0(a0)
L00150D1C:
    addiu v1, zero, 0x1
    b L00150D74
    sw v1, 0x2C(v0)
L00150D28:
    jal func_0013F4D0
    daddu a1, s4, zero
    lw v0, 0x78(s4)
    addiu v1, zero, 0x1
    sw v1, 0x2C(v0)
    lw v0, 0x78(s4)
    lw v0, 0x18(v0)
    b L00150D74
    addu s2, s2, v0
L00150D4C:
    lw s2, 0x94(s4)
    lw v1, 0x8C(s4)
    lw v0, 0x78(s4)
    sw v1, 0x2C(v0)
    lw v1, 0x78(s4)
    lhu v0, 0x98(s4)
    sh v0, 0x30(v1)
    lhu v0, 0x9A(s4)
    sh v0, 0x32(v1)
    sw zero, 0x88(s4)
L00150D74:
    lw v1, 0x78(s4)
L00150D78:
    lw s0, 0x0(v1)
    addiu v0, s0, 0x8
    sw v0, 0x0(v1)
    lbu a0, 0x4(s0)
    sltiu at, a0, 0x3D
    beqz at, L00150D74
    nop
    lui v1, 0x7B
    sll v0, a0, 2
    addiu v1, v1, -0x3B40
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    lw v1, 0x50(s4)
    lui v0, 0x100
    ori v0, v0, 0x1
    beq v1, v0, L00150D74
    nop
    lw v0, 0x78(s4)
    lw v1, 0x54(s4)
    lw v0, 0xC(v0)
    beq v1, v0, L00150D74
    nop
    lw a2, 0x0(s0)
    daddu a0, s4, zero
    jal func_00154F10
    addiu a1, zero, 0x6C
    b L00150D74
    nop
    lw v1, 0x78(s4)
    addiu a0, sp, 0x204
    lw v0, 0x0(s0)
    lbu a1, 0x5(s0)
    lw a2, 0x4(v1)
    sll a3, v0, 3
    lw v0, 0x18(s4)
    lw v1, 0x34(s4)
    addu s1, a2, a3
    addu v1, v1, a1
    sll v1, v1, 3
    addu s0, v0, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150E5C
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00150E5C:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x204(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x204(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lbu a1, 0x5(s0)
    lui v0, 0x800
    lw a0, 0x34(s4)
    lw s1, 0x0(s0)
    lw v1, 0x18(s4)
    addu a0, a0, a1
    sll a0, a0, 3
    addu s0, v1, a0
    lw v1, 0x0(s0)
    and v0, v1, v0
    beql v0, zero, L00150EF8
    lui v0, 0x500
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150EF4
    sw v0, 0x4(v1)
    lw a0, 0x4(s0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00150EF4:
    lui v0, 0x500
L00150EF8:
    sw s1, 0x4(s0)
    ori v0, v0, 0x2
    b L00150D74
    sw v0, 0x0(s0)
    lbu a1, 0x5(s0)
    lwc1 $f20, 0x0(s0)
    lw a0, 0x34(s4)
    lui v0, 0x800
    lw v1, 0x18(s4)
    addu a0, a0, a1
    sll a0, a0, 3
    addu s0, v1, a0
    lw v1, 0x0(s0)
    and v0, v1, v0
    beql v0, zero, L00150F64
    lui v0, 0x500
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150F60
    sw v0, 0x4(v1)
    lw a0, 0x4(s0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00150F60:
    lui v0, 0x500
L00150F64:
    swc1 $f20, 0x4(s0)
    ori v0, v0, 0x4
    b L00150D74
    sw v0, 0x0(s0)
    lw v1, 0x78(s4)
    addiu a0, sp, 0x200
    lw v0, 0x0(s0)
    lbu a1, 0x5(s0)
    lw a2, 0x4(v1)
    sll a3, v0, 3
    lw v0, 0x18(s4)
    lw v1, 0x34(s4)
    addu s5, a2, a3
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s6, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s5, 0x4
    lw v1, 0x0(s5)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150FE0
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00150FE0:
    lui v0, 0x800
    and v0, s6, v0
    beql v0, zero, L0015101C
    lw v1, 0x78(s4)
    lw v1, 0x200(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00151018
    sw v0, 0x4(v1)
    lw a0, 0x200(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00151018:
    lw v1, 0x78(s4)
L0015101C:
    addiu a0, sp, 0x1FC
    lbu v0, 0x7(s0)
    lbu a1, 0x6(s0)
    lw a2, 0x4(v1)
    sll a3, v0, 3
    lw v0, 0x18(s4)
    lw v1, 0x34(s4)
    addu s1, a2, a3
    addu v1, v1, a1
    sll v1, v1, 3
    addu s0, v0, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151084
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151084:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1FC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1FC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a2, 0x34(s4)
    addiu a0, sp, 0x1F8
    lw v1, 0x0(s0)
    addiu a1, s4, 0x5C
    lw v0, 0x18(s4)
    lw s5, 0x58(s4)
    addu v1, a2, v1
    sll v1, v1, 3
    jal func_00154C20
    addu s1, v0, v1
    addiu a0, s4, 0x5C
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015111C
    sw v1, 0x58(s4)
    lw v1, 0x5C(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0015111C:
    lui v0, 0x800
    and v0, s5, v0
    beql v0, zero, L00151158
    lw v1, 0x58(s4)
    lw v1, 0x1F8(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00151154
    sw v0, 0x4(v1)
    lw a0, 0x1F8(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00151154:
    lw v1, 0x58(s4)
L00151158:
    lui v0, 0x800
    ori v0, v0, 0x100
    bnel v1, v0, L00151250
    lw a2, 0x34(s4)
    lw v0, 0x78(s4)
    addiu a1, v0, 0x30
    lhu v0, 0x30(v0)
    beqz v0, L00151184
    daddiu s7, zero, 0x1
    jal func_0014F640
    daddu a0, s4, zero
L00151184:
    b L0015122C
    daddu s1, zero, zero
L0015118C:
    addiu a0, sp, 0x1F4
    lbu v1, 0x6(s0)
    lw a2, 0x18(s4)
    addu v0, a1, s1
    sll v0, v0, 3
    addu v1, v1, s1
    addu s5, a2, v0
    addu v0, a1, v1
    lw fp, 0x0(s5)
    sll v0, v0, 3
    addiu a1, s5, 0x4
    jal func_00154C20
    addu s6, a2, v0
    addiu a0, s5, 0x4
    jal func_00154C20
    addiu a1, s6, 0x4
    lw v1, 0x0(s6)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001511F0
    sw v1, 0x0(s5)
    lw v1, 0x4(s5)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001511F0:
    lui v0, 0x800
    and v0, fp, v0
    beql v0, zero, L0015122C
    addiu s1, s1, 0x1
    lw v1, 0x1F4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00151228
    sw v0, 0x4(v1)
    lw a0, 0x1F4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00151228:
    addiu s1, s1, 0x1
L0015122C:
    lbu v0, 0x7(s0)
    slt v0, s1, v0
    bnel v0, zero, L0015118C
    lw a1, 0x34(s4)
    lw v0, 0x78(s4)
    lw s1, 0x24(v0)
    b L001512F0
    lw s6, 0x34(s4)
    lw a2, 0x34(s4)
L00151250:
    addiu a0, sp, 0x1F0
    lw v1, 0x0(s0)
    addiu a1, s4, 0x5C
    lw v0, 0x18(s4)
    daddu s7, zero, zero
    lbu s1, 0x5(s0)
    addu v1, a2, v1
    lw s6, 0x58(s4)
    sll v1, v1, 3
    jal func_00154C20
    addu s5, v0, v1
    addiu a0, s4, 0x5C
    jal func_00154C20
    addiu a1, s5, 0x4
    lw v1, 0x0(s5)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001512AC
    sw v1, 0x58(s4)
    lw v1, 0x5C(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001512AC:
    lui v0, 0x800
    and v0, s6, v0
    beql v0, zero, L001512E8
    lbu v1, 0x6(s0)
    lw v1, 0x1F0(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001512E4
    sw v0, 0x4(v1)
    lw a0, 0x1F0(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001512E4:
    lbu v1, 0x6(s0)
L001512E8:
    lw v0, 0x34(s4)
    addu s6, v0, v1
L001512F0:
    sll v0, s6, 3
    sq v0, 0xB0(sp)
L001512F8:
    lw a0, 0x58(s4)
L001512FC:
    lui v1, 0xA00
    ori v0, v1, 0x8000
    beq a0, v0, L0015195C
    lw s5, 0x30(s4)
    ori v0, v1, 0x80
    beql a0, v0, L00151960
    daddu a0, s4, zero
    ori v0, v1, 0x20
    beq a0, v0, L0015195C
    nop
    lui v1, 0x800
    ori v0, v1, 0x4000
    beql a0, v0, L0015173C
    lui v0, 0x100
    ori v0, v1, 0x200
    beql a0, v0, L001515A4
    lbu a2, 0x7(s0)
    ori v0, v1, 0x100
    beql a0, v0, L00151354
    lbu a3, 0x7(s0)
    b L00151A88
    lw a0, 0x58(s4)
L00151354:
    daddu t0, s6, zero
    lw a1, 0x5C(s4)
    daddu t1, s7, zero
    daddu a0, s4, zero
    jal func_0014E630
    daddu a2, s1, zero
    bnel v0, zero, L00151388
    lw s6, 0x5C(s4)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L001544A0
    lw v1, 0x40(s4)
L00151388:
    lw v0, 0x24(s6)
    lbu v0, 0x20(v0)
    beql v0, zero, L00151568
    lw v1, 0x50(s4)
    lw s7, 0x80(s4)
    jal func_0013EAD0
    addiu a0, zero, 0x7C
    daddu s0, v0, zero
    addiu a0, zero, 0x7C
    jal func_0010B540
    daddu a1, s0, zero
    beql v0, zero, L001513D0
    daddu a0, s0, zero
    daddu a0, v0, zero
    daddu a1, s7, zero
    jal SQGenerator_Construct
    daddu a2, s6, zero
    daddu a0, s0, zero
L001513D0:
    jal func_0013EFC0
    daddu a1, s4, zero
    bnel v0, zero, L001513F4
    daddu a0, s4, zero
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
L001513F4:
    addiu a1, zero, 0x1
    daddu a2, s1, zero
    jal func_0014EBD0
    addiu a3, s4, 0x58
    lui v0, 0x800
    sw s0, 0x124(sp)
    ori v1, v0, 0x400
    and v0, v1, v0
    beqz v0, L00151428
    sw v1, 0x120(sp)
    lw v0, 0x4(s0)
    addiu v0, v0, 0x1
    sw v0, 0x4(s0)
L00151428:
    lw v1, 0x34(s4)
    addiu a0, sp, 0x1EC
    lw v0, 0x18(s4)
    addu v1, v1, s1
    sll v1, v1, 3
    addu s0, v0, v1
    lw s1, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, sp, 0x124
    lw v1, 0x120(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015147C
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0015147C:
    lui v0, 0x800
    and v0, s1, v0
    beql v0, zero, L001514B8
    lw v1, 0x120(sp)
    lw v1, 0x1EC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001514B4
    sw v0, 0x4(v1)
    lw a0, 0x1EC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001514B4:
    lw v1, 0x120(sp)
L001514B8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00151554
    lw v0, 0x30(s4)
    lw v1, 0x124(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00151550
    sw v0, 0x4(v1)
    lw a0, 0x124(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00151550
    nop
L001514F8:
    sll a1, s5, 3
    lui v0, 0x100
    addiu s5, s5, -0x1
    ori v1, v0, 0x1
    addu a1, a0, a1
    lui v0, 0x800
    lw a0, 0x0(a1)
    lwc1 $f0, 0x4(a1)
    sw v1, 0x0(a1)
    and v0, a0, v0
    swc1 $f0, 0x210(sp)
    beqz v0, L00151550
    sw zero, 0x4(a1)
    lw a0, 0x210(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00151550
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00151550:
    lw v0, 0x30(s4)
L00151554:
    slt at, s5, v0
    beql at, zero, L001514F8
    lw a0, 0x18(s4)
    b L00150D74
    nop
L00151568:
    lui v0, 0x100
    ori v0, v0, 0x1
    beq v1, v0, L00150D74
    nop
    lw v0, 0x78(s4)
    lw v1, 0x54(s4)
    lw v0, 0xC(v0)
    beq v1, v0, L00150D74
    nop
    daddu a0, s4, zero
    addiu a1, zero, 0x63
    jal func_00154F10
    daddu a2, zero, zero
    b L00150D74
    nop
L001515A4:
    daddu a3, s6, zero
    lw a1, 0x5C(s4)
    daddu a0, s4, zero
    addiu t0, s4, 0x58
    jal func_001550D0
    addiu t1, sp, 0x21F
    bnel v0, zero, L001515D8
    lbu v0, 0x21F(sp)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
L001515D8:
    beql v0, zero, L001516A0
    addiu v0, zero, -0x1
    addiu v0, zero, 0x1
    addiu a0, sp, 0x1E8
    sw v0, 0x88(s4)
    sw s1, 0x90(s4)
    lw v0, 0x78(s4)
    lw v0, 0x2C(v0)
    sw v0, 0x8C(s4)
    sw s2, 0x94(s4)
    lw v1, 0x78(s4)
    lhu v0, 0x30(v1)
    sh v0, 0x98(s4)
    lhu v0, 0x32(v1)
    sh v0, 0x9A(s4)
    lw s0, 0x0(s3)
    jal func_00154C20
    addiu a1, s3, 0x4
    addiu a0, s3, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151650
    sw v1, 0x0(s3)
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151650:
    lui v0, 0x800
    and v0, s0, v0
    beql v0, zero, L0015168C
    lw a0, 0x218(sp)
    lw v1, 0x1E8(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00151688
    sw v0, 0x4(v1)
    lw a0, 0x1E8(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00151688:
    lw a0, 0x218(sp)
L0015168C:
    addiu v0, zero, 0x1
    lw v1, 0x0(a0)
    addiu v1, v1, -0x1
    b L001549C0
    sw v1, 0x0(a0)
L001516A0:
    beq s1, v0, L00150D74
    nop
    lw v1, 0x34(s4)
    addiu a0, sp, 0x1E4
    lw v0, 0x18(s4)
    addu v1, v1, s1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001516FC
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001516FC:
    lui v0, 0x800
    and v0, s0, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1E4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1E4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
L0015173C:
    sw zero, 0x154(sp)
    ori v0, v0, 0x1
    daddu a0, s4, zero
    sw v0, 0x150(sp)
    addiu a2, sp, 0x150
    lw a1, 0x5C(s4)
    jal func_00154C30
    addiu a3, s4, 0x58
    bnel v0, zero, L001517B4
    lw v1, 0x34(s4)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    lw v1, 0x150(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015449C
    nop
    lw v1, 0x154(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0015449C
    sw v0, 0x4(v1)
    lw a0, 0x154(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0015449C
    nop
L001517B4:
    addiu a0, sp, 0x1E0
    lw v0, 0x18(s4)
    addu v1, v1, s1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s5, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, sp, 0x154
    lw v1, 0x150(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151804
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151804:
    lui v0, 0x800
    and v0, s5, v0
    beql v0, zero, L00151840
    lw v1, 0x58(s4)
    lw v1, 0x1E0(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0015183C
    sw v0, 0x4(v1)
    lw a0, 0x1E0(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0015183C:
    lw v1, 0x58(s4)
L00151840:
    lui v0, 0x100
    ori v0, v0, 0x1
    beq v1, v0, L00151918
    addiu s1, zero, -0x1
    lw v1, 0x18(s4)
    addiu a0, sp, 0x1DC
    lq v0, 0xB0(sp)
    addu s5, v1, v0
    lw fp, 0x0(s5)
    jal func_00154C20
    addiu a1, s5, 0x4
    addiu a0, s5, 0x4
    jal func_00154C20
    addiu a1, sp, 0x154
    lw v1, 0x150(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015189C
    sw v1, 0x0(s5)
    lw v1, 0x4(s5)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0015189C:
    lui v0, 0x800
    and v0, fp, v0
    beql v0, zero, L001518D8
    lw v1, 0x150(sp)
    lw v1, 0x1DC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001518D4
    sw v0, 0x4(v1)
    lw a0, 0x1DC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001518D4:
    lw v1, 0x150(sp)
L001518D8:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001512FC
    lw a0, 0x58(s4)
    lw v1, 0x154(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001512F8
    sw v0, 0x4(v1)
    lw a0, 0x154(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L001512F8
    nop
L00151918:
    lw v1, 0x150(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x154(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x154(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
L0015195C:
    daddu a0, s4, zero
L00151960:
    jal SQVM_Push
    addiu a1, s4, 0x58
    b L00151994
    daddu s5, zero, zero
L00151970:
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu a1, a1, s5
    addu v1, v1, a1
    sll v1, v1, 3
    jal SQVM_Push
    addu a1, v0, v1
    addiu s5, s5, 0x1
L00151994:
    lbu v1, 0x7(s0)
    slt v0, s5, v1
    bnel v0, zero, L00151970
    lbu a1, 0x6(s0)
    lw a1, 0x5C(s4)
    beql a1, zero, L00151A64
    lw a0, 0x58(s4)
    addiu a3, v1, 0x1
    daddu a0, s4, zero
    addiu a2, zero, 0xB
    jal func_001572A0
    addiu t0, s4, 0x58
    beqz v0, L00151A60
    nop
    lw v1, 0x34(s4)
    addiu a0, sp, 0x1D8
    lw v0, 0x18(s4)
    addu v1, v1, s1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151A20
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151A20:
    lui v0, 0x800
    and v0, s0, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1D8(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1D8(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
L00151A60:
    lw a0, 0x58(s4)
L00151A64:
    jal func_0014DF20
    nop
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s4, zero
    jal func_00135B70
    addiu a1, a1, -0x3C50
    b L0015449C
    nop
L00151A88:
    jal func_0014DF20
    nop
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s4, zero
    jal func_00135B70
    addiu a1, a1, -0x3C50
    b L0015449C
    nop
    addiu v0, zero, 0x8
    bnel a0, v0, L00151AD0
    lw a0, 0x34(s4)
    lw v0, 0x78(s4)
    lw v1, 0x0(s0)
    lw v0, 0x4(v0)
    sll v1, v1, 3
    b L00151AE4
    addu s5, v0, v1
L00151AD0:
    lw v1, 0x0(s0)
    lw v0, 0x18(s4)
    addu v1, a0, v1
    sll v1, v1, 3
    addu s5, v0, v1
L00151AE4:
    lbu a1, 0x6(s0)
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    daddu a2, s5, zero
    lw v0, 0x18(s4)
    addiu a3, s4, 0x58
    daddu t0, zero, zero
    addiu t1, zero, 0x1
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    jal func_00155790
    daddu a1, s1, zero
    bnel v0, zero, L00151C8C
    lw v1, 0x0(s1)
    lw v1, 0x0(s1)
    lui v0, 0x800
    ori v0, v0, 0x4000
    bnel v1, v0, L00151C7C
    daddu a1, s5, zero
    lw v0, 0x80(s4)
    daddu a1, s5, zero
    lw a0, 0x84(v0)
    jal func_0014B650
    addiu a2, s4, 0x58
    beqz v0, L00151C78
    nop
    lbu a1, 0x7(s0)
    addiu a0, sp, 0x1D4
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s5, v0, v1
    lw s6, 0x0(s5)
    jal func_00154C20
    addiu a1, s5, 0x4
    addiu a0, s5, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151BA8
    sw v1, 0x0(s5)
    lw v1, 0x4(s5)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151BA8:
    lui v0, 0x800
    and v0, s6, v0
    beql v0, zero, L00151BE4
    lbu a1, 0x5(s0)
    lw v1, 0x1D4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00151BE0
    sw v0, 0x4(v1)
    lw a0, 0x1D4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00151BE0:
    lbu a1, 0x5(s0)
L00151BE4:
    addiu a0, sp, 0x1D0
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151C38
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151C38:
    lui v0, 0x800
    and v0, s0, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1D0(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1D0(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
L00151C78:
    daddu a1, s5, zero
L00151C7C:
    jal func_00135EF0
    daddu a0, s4, zero
    b L0015449C
    nop
L00151C8C:
    lui v0, 0x800
    ori v0, v0, 0x4000
    bne v1, v0, L00151CAC
    nop
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    sll v1, v1, 3
    addu s1, v0, v1
L00151CAC:
    lbu a1, 0x7(s0)
    addiu a0, sp, 0x1CC
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s5, v0, v1
    lw s6, 0x0(s5)
    jal func_00154C20
    addiu a1, s5, 0x4
    addiu a0, s5, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151D04
    sw v1, 0x0(s5)
    lw v1, 0x4(s5)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151D04:
    lui v0, 0x800
    and v0, s6, v0
    beql v0, zero, L00151D40
    lbu a1, 0x5(s0)
    lw v1, 0x1CC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00151D3C
    sw v0, 0x4(v1)
    lw a0, 0x1CC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00151D3C:
    lbu a1, 0x5(s0)
L00151D40:
    addiu a0, sp, 0x1C8
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151D94
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151D94:
    lui v0, 0x800
    and v0, s0, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1C8(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1C8(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lbu a2, 0x6(s0)
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    addiu a3, s4, 0x58
    lw v0, 0x78(s4)
    daddu t0, zero, zero
    lw a1, 0x18(s4)
    addiu t1, zero, 0x1
    addu a2, v1, a2
    lw v1, 0x0(s0)
    sll a2, a2, 3
    lw v0, 0x4(v0)
    addu a1, a1, a2
    sll v1, v1, 3
    jal func_00155790
    addu a2, v0, v1
    bnel v0, zero, L00151E40
    lbu a1, 0x5(s0)
    lw v0, 0x0(s0)
    daddu a0, s4, zero
    lw a1, 0x78(s4)
    sll v1, v0, 3
    lw v0, 0x4(a1)
    jal func_00135EF0
    addu a1, v0, v1
    b L0015449C
    nop
L00151E40:
    addiu a0, sp, 0x1C4
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151E94
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151E94:
    lui v0, 0x800
    and v0, s0, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1C4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1C4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a2, 0x34(s4)
    addiu a0, sp, 0x1C0
    lbu v0, 0x5(s0)
    lw v1, 0x0(s0)
    lw a1, 0x18(s4)
    addu v0, a2, v0
    addu v1, a2, v1
    sll v0, v0, 3
    sll v1, v1, 3
    addu s0, a1, v0
    addu s1, a1, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00151F3C
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00151F3C:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1C0(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1C0(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a2, 0x34(s4)
    daddu a0, s4, zero
    lw a1, 0x0(s0)
    daddu t0, zero, zero
    lbu v1, 0x6(s0)
    lbu v0, 0x7(s0)
    addu a1, a2, a1
    lw a3, 0x18(s4)
    addu v1, a2, v1
    sll a1, a1, 3
    addu v0, a2, v0
    sll v1, v1, 3
    addu a1, a3, a1
    sll v0, v0, 3
    addu a2, a3, v1
    jal func_00156B10
    addu a3, a3, v0
    bnel v0, zero, L00151FDC
    lbu v1, 0x7(s0)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
L00151FDC:
    lbu a2, 0x5(s0)
    beq a2, v1, L00150D74
    nop
    lw v0, 0x34(s4)
    addiu a0, sp, 0x1BC
    lw a1, 0x18(s4)
    addu v1, v0, v1
    addu v0, v0, a2
    sll v1, v1, 3
    sll v0, v0, 3
    addu s1, a1, v1
    addu s0, a1, v0
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152048
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00152048:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1BC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1BC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a2, 0x34(s4)
    daddu a0, s4, zero
    lw a1, 0x0(s0)
    lbu v1, 0x6(s0)
    lbu v0, 0x5(s0)
    addu a1, a2, a1
    lw a3, 0x18(s4)
    addu v1, a2, v1
    sll a1, a1, 3
    addu v0, a2, v0
    sll v1, v1, 3
    addu a1, a3, a1
    sll v0, v0, 3
    addu a2, a3, v1
    jal func_00156D70
    addu a3, a3, v0
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lw a2, 0x34(s4)
    daddu a0, s4, zero
    lw a1, 0x0(s0)
    addiu t0, zero, 0x1
    lbu v1, 0x6(s0)
    lbu v0, 0x7(s0)
    addu a1, a2, a1
    lw a3, 0x18(s4)
    addu v1, a2, v1
    sll a1, a1, 3
    addu v0, a2, v0
    sll v1, v1, 3
    addu a1, a3, a1
    sll v0, v0, 3
    addu a2, a3, v1
    jal func_00155F60
    addu a3, a3, v0
    bnel v0, zero, L00152158
    lbu v1, 0x7(s0)
    lbu a1, 0x6(s0)
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    jal func_00135EF0
    addu a1, v0, v1
    b L0015449C
    nop
L00152158:
    lbu a2, 0x5(s0)
    beq a2, v1, L00150D74
    nop
    lw v0, 0x34(s4)
    addiu a0, sp, 0x1B8
    lw a1, 0x18(s4)
    addu v1, v0, v1
    addu v0, v0, a2
    sll v1, v1, 3
    sll v0, v0, 3
    addu s1, a1, v1
    addu s0, a1, v0
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001521C4
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001521C4:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1B8(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1B8(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a1, 0x34(s4)
    daddu a0, s4, zero
    lw v1, 0x0(s0)
    addiu a3, s4, 0x58
    lbu v0, 0x6(s0)
    daddu t0, zero, zero
    lw a2, 0x18(s4)
    addiu t1, zero, 0x1
    addu v1, a1, v1
    addu v0, a1, v0
    sll v1, v1, 3
    addu a1, a2, v1
    sll v0, v0, 3
    jal func_00155790
    addu a2, a2, v0
    bnel v0, zero, L00152270
    lbu a1, 0x5(s0)
    lbu a1, 0x6(s0)
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    jal func_00135EF0
    addu a1, v0, v1
    b L0015449C
    nop
L00152270:
    addiu a0, sp, 0x1B4
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001522C4
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001522C4:
    lui v0, 0x800
    and v0, s0, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1B4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1B4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lbu a0, 0x6(s0)
    lw a2, 0x34(s4)
    lw v1, 0x18(s4)
    lbu v0, 0x7(s0)
    addu a0, a2, a0
    sll a0, a0, 3
    beqz v0, L0015233C
    addu a1, v1, a0
    lw v0, 0x78(s4)
    lw v1, 0x0(s0)
    lw v0, 0x4(v0)
    sll v1, v1, 3
    b L0015234C
    addu a2, v0, v1
L0015233C:
    lw v0, 0x0(s0)
    addu v0, a2, v0
    sll v0, v0, 3
    addu a2, v1, v0
L0015234C:
    daddu a0, s4, zero
    jal func_001508F0
    addiu a3, sp, 0x21E
    beqz v0, L0015449C
    nop
    lbu v0, 0x21E(sp)
    beql v0, zero, L00152370
    addiu s1, gp, -0x51A0
    addiu s1, gp, -0x51A8
L00152370:
    lbu a1, 0x5(s0)
    addiu a0, sp, 0x1B0
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s0, v0, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001523C8
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001523C8:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1B0(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1B0(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lbu a0, 0x6(s0)
    lw a2, 0x34(s4)
    lw v1, 0x18(s4)
    lbu v0, 0x7(s0)
    addu a0, a2, a0
    sll a0, a0, 3
    beqz v0, L00152440
    addu a1, v1, a0
    lw v0, 0x78(s4)
    lw v1, 0x0(s0)
    lw v0, 0x4(v0)
    sll v1, v1, 3
    b L00152450
    addu a2, v0, v1
L00152440:
    lw v0, 0x0(s0)
    addu v0, a2, v0
    sll v0, v0, 3
    addu a2, v1, v0
L00152450:
    daddu a0, s4, zero
    jal func_001508F0
    addiu a3, sp, 0x21D
    beqz v0, L0015449C
    nop
    lbu v0, 0x21D(sp)
    beql v0, zero, L00152474
    addiu s1, gp, -0x51A8
    addiu s1, gp, -0x51A0
L00152474:
    lbu a1, 0x5(s0)
    addiu a0, sp, 0x1AC
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s0, v0, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001524CC
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001524CC:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1AC(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1AC(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a3, 0x34(s4)
    daddu a0, s4, zero
    lbu v1, 0x6(s0)
    addiu a2, s4, 0x58
    lw v0, 0x0(s0)
    lw t0, 0x18(s4)
    addu v1, a3, v1
    lbu a1, 0x7(s0)
    addu v0, a3, v0
    sll v1, v1, 3
    addu a3, t0, v1
    sll v0, v0, 3
    jal func_0014C440
    addu t0, t0, v0
    bnel v0, zero, L00152560
    lbu a1, 0x5(s0)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
L00152560:
    addiu a0, sp, 0x1A8
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001525B4
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001525B4:
    lui v0, 0x800
    and v0, s0, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x1A8(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x1A8(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a3, 0x34(s4)
    daddu a0, s4, zero
    lbu a2, 0x5(s0)
    lbu v1, 0x6(s0)
    lw v0, 0x0(s0)
    addu a2, a3, a2
    lw t0, 0x18(s4)
    addu v1, a3, v1
    sll a2, a2, 3
    addu v0, a3, v0
    sll v1, v1, 3
    lbu a1, 0x7(s0)
    addu a2, t0, a2
    sll v0, v0, 3
    addu a3, t0, v1
    jal func_0014C2E0
    addu t0, t0, v0
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lw a0, 0x78(s4)
    lui v0, 0x800
    ori v0, v0, 0x400
    lw v1, 0x10(a0)
    bnel v1, v0, L001526AC
    lbu a1, 0x5(s0)
    lw s1, 0x14(a0)
    addiu v0, zero, 0x2
    addiu a0, sp, 0x100
    jal func_00118E10
    sw v0, 0x78(s1)
    addiu a0, s1, 0x20
    daddu a1, zero, zero
    jal func_001179D0
    addiu a2, sp, 0x100
    addiu a0, sp, 0x100
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a0, s1, 0x18
    jal func_00118C60
    addiu a1, gp, -0x51B0
    lbu a1, 0x5(s0)
L001526AC:
    daddu a0, s4, zero
    lw a2, 0x0(s0)
    jal func_0014EBD0
    addiu a3, s4, 0x58
    beqz v0, L00150D74
    nop
    lw s0, 0x0(s3)
    addiu a0, sp, 0x1A4
    jal func_00154C20
    addiu a1, s3, 0x4
    addiu a0, s3, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152704
    sw v1, 0x0(s3)
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00152704:
    lui v0, 0x800
    and v0, s0, v0
    beql v0, zero, L00152740
    lw a0, 0x218(sp)
    lw v1, 0x1A4(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0015273C
    sw v0, 0x4(v1)
    lw a0, 0x1A4(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L0015273C:
    lw a0, 0x218(sp)
L00152740:
    addiu v0, zero, 0x1
    lw v1, 0x0(a0)
    addiu v1, v1, -0x1
    b L001549C0
    sw v1, 0x0(a0)
    b L001527F0
    daddu s5, zero, zero
L0015275C:
    addiu a0, sp, 0x1A0
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu a1, a1, s5
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s6, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, gp, -0x51AC
    lw v1, -0x51B0(gp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001527B4
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001527B4:
    lui v0, 0x800
    and v0, s6, v0
    beql v0, zero, L001527F0
    addiu s5, s5, 0x1
    lw v1, 0x1A0(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001527EC
    sw v0, 0x4(v1)
    lw a0, 0x1A0(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001527EC:
    addiu s5, s5, 0x1
L001527F0:
    lw v0, 0x0(s0)
    slt v0, s5, v0
    bnel v0, zero, L0015275C
    lbu a1, 0x5(s0)
    b L00150D74
    nop
    lbu a1, 0x5(s0)
    addiu a0, sp, 0x19C
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x3C
    lw v1, 0x38(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152860
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00152860:
    lui v0, 0x800
    and v0, s0, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x19C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x19C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw v0, 0x0(s0)
    beql v0, zero, L001528B0
    addiu s1, gp, -0x51A0
    addiu s1, gp, -0x51A8
L001528B0:
    lbu a1, 0x5(s0)
    addiu a0, sp, 0x198
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s0, v0, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152908
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00152908:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x198(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x198(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a2, 0x34(s4)
    addiu a0, sp, 0x194
    lbu v0, 0x5(s0)
    lw v1, 0x0(s0)
    lw a1, 0x18(s4)
    addu v0, a2, v0
    addu v1, a2, v1
    sll v0, v0, 3
    sll v1, v1, 3
    addu s1, a1, v0
    addu s5, a1, v1
    lw s6, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s5, 0x4
    lw v1, 0x0(s5)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L001529B0
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L001529B0:
    lui v0, 0x800
    and v0, s6, v0
    beql v0, zero, L001529EC
    lw a2, 0x34(s4)
    lw v1, 0x194(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001529E8
    sw v0, 0x4(v1)
    lw a0, 0x194(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001529E8:
    lw a2, 0x34(s4)
L001529EC:
    addiu a0, sp, 0x190
    lbu v0, 0x6(s0)
    lbu v1, 0x7(s0)
    lw a1, 0x18(s4)
    addu v0, a2, v0
    addu v1, a2, v1
    sll v0, v0, 3
    sll v1, v1, 3
    addu s0, a1, v0
    addu s1, a1, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152A50
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00152A50:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x190(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x190(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw v0, 0x0(s0)
    lw v1, 0x78(s4)
    sll a0, v0, 3
    lw v0, 0x0(v1)
    addu v0, v0, a0
    b L00150D74
    sw v0, 0x0(v1)
    lbu a1, 0x5(s0)
    lui v0, 0x100
    lw a0, 0x34(s4)
    lw v1, 0x18(s4)
    addu a0, a0, a1
    sll a0, a0, 3
    addu a0, v1, a0
    lw v1, 0x0(a0)
    and v0, v1, v0
    beql v0, zero, L00152B04
    lw v0, 0x4(a0)
    lui v0, 0x500
    ori v0, v0, 0x4
    bne v1, v0, L00152B00
    nop
    lwc1 $f1, 0x4(a0)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1tl L00152B10
    daddiu v0, zero, 0x1
L00152B00:
    lw v0, 0x4(a0)
L00152B04:
    bnel v0, zero, L00152B10
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00152B10:
    bnez v0, L00150D74
    nop
    lw v0, 0x0(s0)
    lw v1, 0x78(s4)
    sll a0, v0, 3
    lw v0, 0x0(v1)
    addu v0, v0, a0
    b L00150D74
    sw v0, 0x0(v1)
    lbu a1, 0x5(s0)
    lui v0, 0x100
    lw a0, 0x34(s4)
    lw v1, 0x18(s4)
    addu a0, a0, a1
    sll a0, a0, 3
    addu a0, v1, a0
    lw v1, 0x0(a0)
    and v0, v1, v0
    beql v0, zero, L00152B8C
    lw v0, 0x4(a0)
    lui v0, 0x500
    ori v0, v0, 0x4
    bne v1, v0, L00152B88
    nop
    lwc1 $f1, 0x4(a0)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1tl L00152B98
    daddiu v0, zero, 0x1
L00152B88:
    lw v0, 0x4(a0)
L00152B8C:
    bnel v0, zero, L00152B98
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00152B98:
    beqz v0, L00150D74
    nop
    lw v0, 0x0(s0)
    lw v1, 0x78(s4)
    sll a0, v0, 3
    lw v0, 0x0(v1)
    addu v0, v0, a0
    b L00150D74
    sw v0, 0x0(v1)
    lw v1, 0x78(s4)
    addiu a0, sp, 0x18C
    lw v0, 0x0(s0)
    lbu a1, 0x5(s0)
    lw a2, 0xC(v1)
    sll a3, v0, 3
    lw v0, 0x18(s4)
    lw v1, 0x34(s4)
    lw a2, 0x28(a2)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, a2, a3
    addu s0, v0, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152C2C
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00152C2C:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x18C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x18C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lbu a1, 0x5(s0)
    lui v0, 0x800
    lw a0, 0x34(s4)
    lw v1, 0x18(s4)
    lw a2, 0x78(s4)
    addu a0, a0, a1
    sll a0, a0, 3
    addu s0, v1, a0
    lw v1, 0x0(s0)
    and v0, v1, v0
    beqz v0, L00152CC4
    lhu s1, 0x30(a2)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00152CC4
    sw v0, 0x4(v1)
    lw a0, 0x4(s0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00152CC4:
    lui v0, 0x500
    sw s1, 0x4(s0)
    ori v0, v0, 0x2
    b L00150D74
    sw v0, 0x0(s0)
    lw a1, 0x34(s4)
    daddu a0, s4, zero
    lbu v1, 0x5(s0)
    lw v0, 0x0(s0)
    lw a2, 0x18(s4)
    addu v1, a1, v1
    lw a3, 0x78(s4)
    addu v0, a1, v0
    sll v1, v1, 3
    addu a1, a2, v1
    sll v0, v0, 3
    jal func_001503E0
    addu a2, a2, v0
    bnez v0, L00150D74
    nop
    b L0015449C
    nop
    lw s6, 0x0(s0)
    lw s5, 0x80(s4)
    jal func_0013EAD0
    addiu a0, zero, 0x2C
    daddu s1, v0, zero
    beql s1, zero, L00152D4C
    lui v0, 0xA00
    daddu a1, s5, zero
    daddu a2, s6, zero
    jal SQTable_Construct
    daddu a0, s1, zero
    lui v0, 0xA00
L00152D4C:
    sw zero, 0x18(s1)
    ori v1, v0, 0x20
    sw s1, 0x11C(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152D74
    sw v1, 0x118(sp)
    lw v0, 0x4(s1)
    addiu v0, v0, 0x1
    sw v0, 0x4(s1)
L00152D74:
    lbu a1, 0x5(s0)
    addiu a0, sp, 0x188
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s0, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, sp, 0x11C
    lw v1, 0x118(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152DCC
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00152DCC:
    lui v0, 0x800
    and v0, s0, v0
    beql v0, zero, L00152E08
    lw v1, 0x118(sp)
    lw v1, 0x188(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00152E04
    sw v0, 0x4(v1)
    lw a0, 0x188(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00152E04:
    lw v1, 0x118(sp)
L00152E08:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x11C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x11C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw s5, 0x80(s4)
    jal func_0013EAD0
    addiu a0, zero, 0x24
    daddu s1, v0, zero
    addiu a0, zero, 0x24
    jal func_0010B540
    daddu a1, s1, zero
    beql v0, zero, L00152E80
    lui v0, 0x800
    daddu a0, v0, zero
    daddu a1, s5, zero
    jal SQArray_Construct
    daddu a2, zero, zero
    lui v0, 0x800
L00152E80:
    sw s1, 0x114(sp)
    ori v1, v0, 0x40
    and v0, v1, v0
    beqz v0, L00152EA0
    sw v1, 0x110(sp)
    lw v0, 0x4(s1)
    addiu v0, v0, 0x1
    sw v0, 0x4(s1)
L00152EA0:
    lbu a1, 0x5(s0)
    addiu a0, sp, 0x184
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s5, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, sp, 0x114
    lw v1, 0x110(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00152EF8
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00152EF8:
    lui v0, 0x800
    and v0, s5, v0
    beql v0, zero, L00152F34
    lw v1, 0x110(sp)
    lw v1, 0x184(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00152F30
    sw v0, 0x4(v1)
    lw a0, 0x184(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00152F30:
    lw v1, 0x110(sp)
L00152F34:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L00152F70
    lbu a0, 0x5(s0)
    lw v1, 0x114(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00152F6C
    sw v0, 0x4(v1)
    lw a0, 0x114(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00152F6C:
    lbu a0, 0x5(s0)
L00152F70:
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    lw s0, 0x0(s0)
    addu v1, v1, a0
    sll v1, v1, 3
    addu v0, v0, v1
    beqz s0, L00152F98
    lw s1, 0x4(v0)
    b L00152FA0
    lw v0, 0x20(s1)
L00152F98:
    addiu s0, zero, 0x4
    lw v0, 0x20(s1)
L00152FA0:
    sll a2, s0, 3
    lw a0, 0x18(s1)
    jal func_0013EAE0
    sll a1, v0, 3
    sw v0, 0x18(s1)
    b L00150D74
    sw s0, 0x20(s1)
    lbu v0, 0x7(s0)
    beql v0, zero, L00152FE0
    lw a0, 0x34(s4)
    lw v0, 0x78(s4)
    lw v1, 0x0(s0)
    lw v0, 0x4(v0)
    sll v1, v1, 3
    b L00152FF4
    addu a1, v0, v1
L00152FE0:
    lw v1, 0x0(s0)
    lw v0, 0x18(s4)
    addu v1, a0, v1
    sll v1, v1, 3
    addu a1, v0, v1
L00152FF4:
    lbu a2, 0x5(s0)
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a2
    sll v1, v1, 3
    addu v0, v0, v1
    lw s0, 0x4(v0)
    jal func_0011E0E0
    addiu a0, sp, 0xF8
    addiu a0, s0, 0x18
    jal func_0012B0E0
    addiu a1, sp, 0xF8
    addiu a0, sp, 0xF8
    jal func_001162C0
    addiu a1, zero, -0x1
    b L00150D74
    nop
    lw a1, 0x34(s4)
    daddu a0, s4, zero
    lw v1, 0x0(s0)
    lbu v0, 0x5(s0)
    lw a2, 0x18(s4)
    addu v1, a1, v1
    addu v0, a1, v0
    sll v1, v1, 3
    addu a1, a2, v1
    sll v0, v0, 3
    jal func_001509E0
    addu a2, a2, v0
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lw a2, 0x0(s0)
    lui v1, 0xFFFF
    lw t0, 0x34(s4)
    daddu a0, s4, zero
    lw v0, 0x18(s4)
    daddu t2, zero, zero
    and a1, a2, v1
    andi v1, a2, 0xFFFF
    srl a1, a1, 16
    addu v1, t0, v1
    addu a1, t0, a1
    sll v1, v1, 3
    lbu a2, 0x5(s0)
    addu t1, v0, v1
    sll a1, a1, 3
    lbu v1, 0x6(s0)
    addu a3, v0, a1
    addu a2, t0, a2
    lbu a1, 0x7(s0)
    sll a2, a2, 3
    addu v1, t0, v1
    addu a2, v0, a2
    sll v1, v1, 3
    jal func_0014F210
    addu t0, v0, v1
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lw a3, 0x34(s4)
    daddu a0, s4, zero
    lbu a2, 0x5(s0)
    lw v1, 0x0(s0)
    lbu v0, 0x6(s0)
    addu a2, a3, a2
    lw t0, 0x18(s4)
    addu v1, a3, v1
    sll a2, a2, 3
    addu v0, a3, v0
    sll v1, v1, 3
    lbu a1, 0x7(s0)
    addu a2, t0, a2
    sll v0, v0, 3
    addu a3, t0, v1
    jal func_0014EFB0
    addu t0, t0, v0
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lb v1, 0x7(s0)
    lui v0, 0x500
    ori v0, v0, 0x2
    daddu a0, s4, zero
    addiu a1, zero, 0x2B
    addiu t1, sp, 0x148
    sw v0, 0x148(sp)
    daddu t2, zero, zero
    sw v1, 0x14C(sp)
    lw a3, 0x34(s4)
    lbu a2, 0x5(s0)
    lw v1, 0x0(s0)
    lbu v0, 0x6(s0)
    addu a2, a3, a2
    lw t0, 0x18(s4)
    addu v1, a3, v1
    sll a2, a2, 3
    addu v0, a3, v0
    sll v1, v1, 3
    addu a2, t0, a2
    sll v0, v0, 3
    addu a3, t0, v1
    jal func_0014F210
    addu t0, t0, v0
    bnel v0, zero, L0015321C
    lw v1, 0x148(sp)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    lw v1, 0x148(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015449C
    nop
    lw v1, 0x14C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0015449C
    sw v0, 0x4(v1)
    lw a0, 0x14C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0015449C
    nop
L0015321C:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x14C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x14C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lb v1, 0x7(s0)
    lui v0, 0x500
    ori v0, v0, 0x2
    daddu a0, s4, zero
    addiu a1, zero, 0x2B
    addiu t0, sp, 0x140
    sw v0, 0x140(sp)
    sw v1, 0x144(sp)
    lw a2, 0x34(s4)
    lbu v1, 0x5(s0)
    lw v0, 0x0(s0)
    lw a3, 0x18(s4)
    addu v1, a2, v1
    addu v0, a2, v0
    sll v1, v1, 3
    addu a2, a3, v1
    sll v0, v0, 3
    jal func_0014EFB0
    addu a3, a3, v0
    bnel v0, zero, L00153300
    lw v1, 0x140(sp)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    lw v1, 0x140(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015449C
    nop
    lw v1, 0x144(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0015449C
    sw v0, 0x4(v1)
    lw a0, 0x144(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0015449C
    nop
L00153300:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x144(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x144(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lb v1, 0x7(s0)
    lui v0, 0x500
    ori v0, v0, 0x2
    daddu a0, s4, zero
    addiu a1, zero, 0x2B
    addiu t1, sp, 0x138
    sw v0, 0x138(sp)
    addiu t2, zero, 0x1
    sw v1, 0x13C(sp)
    lw a3, 0x34(s4)
    lbu a2, 0x5(s0)
    lw v1, 0x0(s0)
    lbu v0, 0x6(s0)
    addu a2, a3, a2
    lw t0, 0x18(s4)
    addu v1, a3, v1
    sll a2, a2, 3
    addu v0, a3, v0
    sll v1, v1, 3
    addu a2, t0, a2
    sll v0, v0, 3
    addu a3, t0, v1
    jal func_0014F210
    addu t0, t0, v0
    bnel v0, zero, L001533F8
    lw v1, 0x138(sp)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    lw v1, 0x138(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015449C
    nop
    lw v1, 0x13C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0015449C
    sw v0, 0x4(v1)
    lw a0, 0x13C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0015449C
    nop
L001533F8:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x13C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x13C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lb v1, 0x7(s0)
    lui v0, 0x500
    ori v0, v0, 0x2
    daddu a0, s4, zero
    addiu a1, zero, 0x2B
    addiu t0, sp, 0x130
    sw v0, 0x130(sp)
    sw v1, 0x134(sp)
    lw a2, 0x34(s4)
    lbu v1, 0x5(s0)
    lw v0, 0x0(s0)
    lw a3, 0x18(s4)
    addu v1, a2, v1
    addu v0, a2, v0
    sll v1, v1, 3
    addu a2, a3, v1
    sll v0, v0, 3
    jal func_0014F060
    addu a3, a3, v0
    bnel v0, zero, L001534DC
    lw v1, 0x130(sp)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    lw v1, 0x130(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015449C
    nop
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L0015449C
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0015449C
    nop
L001534DC:
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x134(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x134(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a3, 0x34(s4)
    daddu a0, s4, zero
    lbu a2, 0x6(s0)
    lw v1, 0x0(s0)
    lbu v0, 0x5(s0)
    addu a2, a3, a2
    lw t0, 0x18(s4)
    addu v1, a3, v1
    sll a2, a2, 3
    addu v0, a3, v0
    sll v1, v1, 3
    lbu a1, 0x7(s0)
    addu a2, t0, a2
    sll v0, v0, 3
    addu a3, t0, v1
    jal func_0014D740
    addu t0, t0, v0
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lw a1, 0x34(s4)
    daddu a0, s4, zero
    lw v1, 0x0(s0)
    addiu a3, s4, 0x58
    lbu v0, 0x6(s0)
    addiu t0, zero, 0x1
    lw a2, 0x18(s4)
    daddu t1, zero, zero
    addu v1, a1, v1
    addu v0, a1, v0
    sll v1, v1, 3
    addu a1, a2, v1
    sll v0, v0, 3
    jal func_00155790
    addu a2, a2, v0
    beql v0, zero, L001535C4
    addiu s1, gp, -0x51A0
    addiu s1, gp, -0x51A8
L001535C4:
    lbu a1, 0x5(s0)
    addiu a0, sp, 0x180
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s0, v0, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015361C
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L0015361C:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x180(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x180(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a3, 0x34(s4)
    lui v1, 0x800
    lw a0, 0x0(s0)
    ori v1, v1, 0x4000
    lw v0, 0x18(s4)
    addu a0, a3, a0
    sll a0, a0, 3
    addu a2, v0, a0
    lw a0, 0x0(a2)
    bnel a0, v1, L001536B0
    lbu v1, 0x6(s0)
    lbu a0, 0x6(s0)
    lui v1, 0xA00
    ori v1, v1, 0x8000
    addu a0, a3, a0
    sll a0, a0, 3
    addu a1, v0, a0
    lw a0, 0x0(a1)
    beql a0, v1, L00153708
    lw a0, 0x4(a1)
    lbu v1, 0x6(s0)
L001536B0:
    addu v1, a3, v1
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_0014DF20
    lw a0, 0x0(v0)
    lw v1, 0x0(s0)
    lw a0, 0x34(s4)
    daddu s0, v0, zero
    lw v0, 0x18(s4)
    addu v1, a0, v1
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_0014DF20
    lw a0, 0x0(v0)
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a3, s0, zero
    daddu a0, s4, zero
    jal func_00135B70
    addiu a1, a1, -0x3C30
    b L0015449C
    nop
L00153708:
    jal func_00123340
    lw a1, 0x4(a2)
    beql v0, zero, L0015371C
    addiu s1, gp, -0x51A0
    addiu s1, gp, -0x51A8
L0015371C:
    lbu a1, 0x5(s0)
    addiu a0, sp, 0x17C
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    addu s0, v0, v1
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00153774
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00153774:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x17C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x17C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a2, 0x34(s4)
    lui v0, 0x100
    lbu v1, 0x6(s0)
    lw a1, 0x18(s4)
    addu v1, a2, v1
    sll v1, v1, 3
    addu s1, a1, v1
    lw v1, 0x0(s1)
    and v0, v1, v0
    beql v0, zero, L0015380C
    lw v0, 0x4(s1)
    lui v0, 0x500
    ori v0, v0, 0x4
    bne v1, v0, L00153808
    nop
    lwc1 $f1, 0x4(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1tl L00153818
    daddiu v0, zero, 0x1
L00153808:
    lw v0, 0x4(s1)
L0015380C:
    bnel v0, zero, L00153818
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00153818:
    beqz v0, L00150D74
    nop
    lbu v0, 0x5(s0)
    addiu a0, sp, 0x178
    addu v0, a2, v0
    sll v0, v0, 3
    addu s5, a1, v0
    lw s6, 0x0(s5)
    jal func_00154C20
    addiu a1, s5, 0x4
    addiu a0, s5, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00153870
    sw v1, 0x0(s5)
    lw v1, 0x4(s5)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00153870:
    lui v0, 0x800
    and v0, s6, v0
    beql v0, zero, L001538AC
    lw v0, 0x0(s0)
    lw v1, 0x178(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001538A8
    sw v0, 0x4(v1)
    lw a0, 0x178(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001538A8:
    lw v0, 0x0(s0)
L001538AC:
    lw v1, 0x78(s4)
    sll a0, v0, 3
    lw v0, 0x0(v1)
    addu v0, v0, a0
    b L00150D74
    sw v0, 0x0(v1)
    lw a2, 0x34(s4)
    lui v0, 0x100
    lbu v1, 0x6(s0)
    lw a1, 0x18(s4)
    addu v1, a2, v1
    sll v1, v1, 3
    addu s1, a1, v1
    lw v1, 0x0(s1)
    and v0, v1, v0
    beql v0, zero, L0015391C
    lw v0, 0x4(s1)
    lui v0, 0x500
    ori v0, v0, 0x4
    bne v1, v0, L00153918
    nop
    lwc1 $f1, 0x4(s1)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1tl L00153928
    daddiu v0, zero, 0x1
L00153918:
    lw v0, 0x4(s1)
L0015391C:
    bnel v0, zero, L00153928
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00153928:
    bnez v0, L00150D74
    nop
    lbu v0, 0x5(s0)
    addiu a0, sp, 0x174
    addu v0, a2, v0
    sll v0, v0, 3
    addu s5, a1, v0
    lw s6, 0x0(s5)
    jal func_00154C20
    addiu a1, s5, 0x4
    addiu a0, s5, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00153980
    sw v1, 0x0(s5)
    lw v1, 0x4(s5)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00153980:
    lui v0, 0x800
    and v0, s6, v0
    beql v0, zero, L001539BC
    lw v0, 0x0(s0)
    lw v1, 0x174(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001539B8
    sw v0, 0x4(v1)
    lw a0, 0x174(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001539B8:
    lw v0, 0x0(s0)
L001539BC:
    lw v1, 0x78(s4)
    sll a0, v0, 3
    lw v0, 0x0(v1)
    addu v0, v0, a0
    b L00150D74
    sw v0, 0x0(v1)
    lw a1, 0x34(s4)
    daddu a0, s4, zero
    lbu v1, 0x5(s0)
    lw v0, 0x0(s0)
    lw a2, 0x18(s4)
    addu v1, a1, v1
    addu v0, a1, v0
    sll v1, v1, 3
    addu a1, a2, v1
    sll v0, v0, 3
    jal func_0014D0F0
    addu a2, a2, v0
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lw a2, 0x34(s4)
    lui v0, 0x100
    lw v1, 0x0(s0)
    lw a1, 0x18(s4)
    addu v1, a2, v1
    sll v1, v1, 3
    addu a0, a1, v1
    lw v1, 0x0(a0)
    and v0, v1, v0
    beql v0, zero, L00153A78
    lw v0, 0x4(a0)
    lui v0, 0x500
    ori v0, v0, 0x4
    bne v1, v0, L00153A74
    nop
    lwc1 $f1, 0x4(a0)
    mtc1 zero, $f0
    nop
    c.eq.s $f0, $f1
    bc1tl L00153A84
    daddiu v0, zero, 0x1
L00153A74:
    lw v0, 0x4(a0)
L00153A78:
    bnel v0, zero, L00153A84
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
L00153A84:
    beql v0, zero, L00153A90
    addiu s1, gp, -0x51A0
    addiu s1, gp, -0x51A8
L00153A90:
    lbu v0, 0x5(s0)
    addiu a0, sp, 0x170
    addu v0, a2, v0
    sll v0, v0, 3
    addu s0, a1, v0
    lw s5, 0x0(s0)
    jal func_00154C20
    addiu a1, s0, 0x4
    addiu a0, s0, 0x4
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00153AE0
    sw v1, 0x0(s0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00153AE0:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x170(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x170(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
    lw a1, 0x34(s4)
    lui v0, 0x500
    lw v1, 0x0(s0)
    ori v0, v0, 0x2
    lw a2, 0x18(s4)
    addu v1, a1, v1
    sll v1, v1, 3
    addu a0, a2, v1
    lw v1, 0x0(a0)
    bnel v1, v0, L00153BB0
    lw a0, 0x0(a0)
    lbu v1, 0x5(s0)
    lui v0, 0x800
    addu v1, a1, v1
    sll v1, v1, 3
    addu s0, a2, v1
    lw v1, 0x0(s0)
    and v0, v1, v0
    beqz v0, L00153B98
    lw s1, 0x4(a0)
    lw v1, 0x4(s0)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00153B98
    sw v0, 0x4(v1)
    lw a0, 0x4(s0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00153B98:
    not v1, s1
    lui v0, 0x500
    sw v1, 0x4(s0)
    ori v0, v0, 0x2
    b L00150D74
    sw v0, 0x0(s0)
L00153BB0:
    jal func_0014DF20
    nop
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s4, zero
    jal func_00135B70
    addiu a1, a1, -0x3C00
    b L0015449C
    nop
    lw v0, 0x0(s0)
    lbu a3, 0x5(s0)
    lw a2, 0x34(s4)
    sll v1, v0, 3
    lw a1, 0x18(s4)
    lw v0, 0x78(s4)
    addu a2, a2, a3
    sll a2, a2, 3
    lw v0, 0xC(v0)
    addu a1, a1, a2
    lw v0, 0x24(v0)
    lw v0, 0x48(v0)
    addu v0, v0, v1
    lw a2, 0x4(v0)
    jal func_0014FFE0
    daddu a0, s4, zero
    bnez v0, L00150D74
    nop
    b L0015449C
    nop
    lw a0, 0x78(s4)
    lui v1, 0x800
    ori v0, v1, 0x400
    addiu a1, a0, 0x10
    lw a0, 0x10(a0)
    bnel a0, v0, L00153DB8
    lw v0, 0x0(a1)
    lw v1, 0x0(s0)
    addiu v0, zero, 0xFF
    beql v1, v0, L00153CE4
    lw v0, 0x78(s4)
    lw a2, 0x34(s4)
    addiu a0, sp, 0x16C
    lw v1, 0x0(s0)
    addiu a1, s4, 0x5C
    lw v0, 0x18(s4)
    lw s5, 0x58(s4)
    addu v1, a2, v1
    sll v1, v1, 3
    jal func_00154C20
    addu s1, v0, v1
    addiu a0, s4, 0x5C
    jal func_00154C20
    addiu a1, s1, 0x4
    lw v1, 0x0(s1)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00153CA8
    sw v1, 0x58(s4)
    lw v1, 0x5C(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00153CA8:
    lui v0, 0x800
    and v0, s5, v0
    beqz v0, L00153CE0
    nop
    lw v1, 0x16C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00153CE0
    sw v0, 0x4(v1)
    lw a0, 0x16C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00153CE0:
    lw v0, 0x78(s4)
L00153CE4:
    lw a0, 0x14(v0)
    jal func_0013EFC0
    daddu a1, s4, zero
    bnel v0, zero, L00153D0C
    lw a0, 0x78(s4)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
L00153D0C:
    addiu v0, zero, 0xFF
    lw v1, 0x0(s0)
    lw a0, 0x18(a0)
    beq v1, v0, L00153E44
    subu s2, s2, a0
    lw a1, 0x34(s4)
    addiu a0, sp, 0x168
    lw v1, 0x0(s0)
    lw v0, 0x18(s4)
    addu v1, a1, v1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s5, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00153D78
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00153D78:
    lui v0, 0x800
    and v0, s5, v0
    beql v0, zero, L00153E48
    lbu a1, 0x5(s0)
    lw v1, 0x168(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00153E44
    sw v0, 0x4(v1)
    lw a0, 0x168(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00153E44
    nop
L00153DB8:
    lwc1 $f0, 0x4(a1)
    sw v0, 0x108(sp)
    swc1 $f0, 0x10C(sp)
    lw v0, 0x108(sp)
    and v0, v0, v1
    beql v0, zero, L00153DE8
    lw a0, 0x108(sp)
    lw v1, 0x10C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    lw a0, 0x108(sp)
L00153DE8:
    jal func_0014DF20
    nop
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s4, zero
    jal func_00135B70
    addiu a1, a1, -0x3BD0
    lw v1, 0x108(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L0015449C
    nop
    lw a0, 0x10C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L0015449C
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L0015449C
    nop
L00153E44:
    lbu a1, 0x5(s0)
L00153E48:
    daddu a0, s4, zero
    lw a2, 0x0(s0)
    jal func_0014EBD0
    addiu a3, s4, 0x58
    beqz v0, L00150D74
    nop
    lw s0, 0x0(s3)
    addiu a0, sp, 0x164
    jal func_00154C20
    addiu a1, s3, 0x4
    addiu a0, s3, 0x4
    jal func_00154C20
    addiu a1, s4, 0x5C
    lw v1, 0x58(s4)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00153EA0
    sw v1, 0x0(s3)
    lw v1, 0x4(s3)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00153EA0:
    lui v0, 0x800
    and v0, s0, v0
    beql v0, zero, L00153EDC
    lw a0, 0x218(sp)
    lw v1, 0x164(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00153ED8
    sw v0, 0x4(v1)
    lw a0, 0x164(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00153ED8:
    lw a0, 0x218(sp)
L00153EDC:
    addiu v0, zero, 0x1
    lw v1, 0x0(a0)
    addiu v1, v1, -0x1
    b L001549C0
    sw v1, 0x0(a0)
    lw a1, 0x34(s4)
    lui v0, 0x800
    lw a0, 0x0(s0)
    ori v0, v0, 0x400
    lw v1, 0x18(s4)
    addu a0, a1, a0
    sll a0, a0, 3
    addu a0, v1, a0
    lw v1, 0x0(a0)
    beql v1, v0, L00153F40
    lbu a2, 0x5(s0)
    jal func_0014DF20
    lw a0, 0x0(a0)
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s4, zero
    jal func_00135B70
    addiu a1, a1, -0x3B90
    b L0015449C
    nop
L00153F40:
    lw a0, 0x4(a0)
    jal func_0013F4D0
    daddu a1, s4, zero
    bnel v0, zero, L00153F68
    lw v0, 0x78(s4)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
L00153F68:
    lw v0, 0x18(v0)
    b L00150D74
    addu s2, s2, v0
    lbu t1, 0x6(s0)
    daddu a0, s4, zero
    lw t0, 0x34(s4)
    addiu t3, sp, 0x214
    lbu a2, 0x5(s0)
    lw v0, 0x18(s4)
    addiu v1, t1, 0x1
    addu a1, t0, t1
    addu v1, t0, v1
    addu a2, t0, a2
    sll a1, a1, 3
    sll a3, a2, 3
    sll v1, v1, 3
    addu a2, v0, a1
    lw t2, 0x0(s0)
    addu a1, v0, a3
    addu a3, v0, v1
    addiu v1, t1, 0x2
    addu v1, t0, v1
    sll v1, v1, 3
    jal func_0014F6F0
    addu t0, v0, v1
    bnel v0, zero, L00153FE8
    lw a0, 0x78(s4)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
L00153FE8:
    lw v1, 0x214(sp)
    lw v0, 0x0(a0)
    sll v1, v1, 3
    addu v0, v0, v1
    b L00150D74
    sw v0, 0x0(a0)
    lbu a1, 0x5(s0)
    addiu v0, zero, 0x2
    lw a0, 0x34(s4)
    lw v1, 0x18(s4)
    addu a0, a0, a1
    sll a0, a0, 3
    addu v1, v1, a0
    lw v1, 0x4(v1)
    lw v1, 0x78(v1)
    bne v1, v0, L00150D74
    nop
    lw v0, 0x0(s0)
    lw v1, 0x78(s4)
    addiu v0, v0, -0x1
    sll a0, v0, 3
    lw v0, 0x0(v1)
    addu v0, v0, a0
    b L00150D74
    sw v0, 0x0(v1)
    lw a2, 0x34(s4)
    daddu a0, s4, zero
    lbu a1, 0x5(s0)
    lw v1, 0x0(s0)
    lbu v0, 0x6(s0)
    addu a1, a2, a1
    lw a3, 0x18(s4)
    addu v1, a2, v1
    sll a1, a1, 3
    addu v0, a2, v0
    sll v1, v1, 3
    addu a1, a3, a1
    sll v0, v0, 3
    addu a2, a3, v1
    jal func_0014FE80
    addu a3, a3, v0
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lw a1, 0x34(s4)
    daddu a0, s4, zero
    lw v1, 0x0(s0)
    lbu v0, 0x5(s0)
    lw a2, 0x18(s4)
    addu v1, a1, v1
    addu v0, a1, v0
    sll v1, v1, 3
    addu a1, a2, v1
    sll v0, v0, 3
    jal func_00156480
    addu a2, a2, v0
    bnez v0, L00150D74
    nop
    lw v1, 0x0(s0)
    lw a0, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, a0, v1
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_0014DF20
    lw a0, 0x0(v0)
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s4, zero
    jal func_00135B70
    addiu a1, a1, -0x3B58
    b L0015449C
    nop
    lw a1, 0x34(s4)
    daddu a0, s4, zero
    lw v1, 0x0(s0)
    lbu v0, 0x5(s0)
    lw a2, 0x18(s4)
    addu v1, a1, v1
    addu v0, a1, v0
    sll v1, v1, 3
    addu a1, a2, v1
    sll v0, v0, 3
    jal func_0014E090
    addu a2, a2, v0
    b L00150D74
    nop
    lw v0, 0x78(s4)
    lbu a2, 0x5(s0)
    lw v1, 0xC(v0)
    lw v1, 0x24(v1)
    lw v0, 0x0(v0)
    addiu a3, v1, 0x58
    subu v0, v0, a3
    bgez v0, L00154180
    sra a1, v0, 3
    addiu v0, v0, 0x7
    sra a1, v0, 3
L00154180:
    lw a0, 0x0(s0)
    lw v1, 0x34(s4)
    lw v0, 0x30(s4)
    addu a0, a0, a1
    sll a0, a0, 3
    addu a0, a3, a0
    sw v0, 0xD4(sp)
    sw v1, 0xD0(sp)
    sw a0, 0xD8(sp)
    sw a2, 0xDC(sp)
    lw v1, 0x70(s4)
    lw v0, 0x74(s4)
    sltu at, v1, v0
    bnel at, zero, L001541CC
    lw v1, 0x70(s4)
    sll a1, v1, 1
    jal func_00154A30
    addiu a0, s4, 0x6C
    lw v1, 0x70(s4)
L001541CC:
    addiu a0, zero, 0x10
    addiu v0, v1, 0x1
    sw v0, 0x70(s4)
    sll v1, v1, 4
    lw v0, 0x6C(s4)
    jal func_0010B540
    addu a1, v0, v1
    beql v0, zero, L00154200
    lw v1, 0x78(s4)
    daddu a0, v0, zero
    jal func_00154A00
    addiu a1, sp, 0xD0
    lw v1, 0x78(s4)
L00154200:
    addiu s2, s2, 0x1
    lw v0, 0x18(v1)
    addiu v0, v0, 0x1
    b L00150D74
    sw v0, 0x18(v1)
    b L0015423C
    daddu a0, zero, zero
L0015421C:
    addiu s2, s2, -0x1
    addiu a0, a0, 0x1
    addiu v0, v0, -0x1
    sw v0, 0x70(s4)
    lw v1, 0x78(s4)
    lw v0, 0x18(v1)
    addiu v0, v0, -0x1
    sw v0, 0x18(v1)
L0015423C:
    lbu v0, 0x5(s0)
    slt v0, a0, v0
    bnel v0, zero, L0015421C
    lw v0, 0x70(s4)
    b L00150D74
    nop
    lbu a1, 0x5(s0)
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    jal func_00135CF0
    addu a1, v0, v1
    b L0015449C
    nop
    lbu a1, 0x5(s0)
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    lbu a3, 0x6(s0)
    addu v1, v1, a1
    lw a2, 0x0(s0)
    sll v1, v1, 3
    jal func_00150520
    addu a1, v0, v1
    bnez v0, L00150D74
    nop
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
    lbu v1, 0x5(s0)
    lui v0, 0x800
    lw a1, 0x34(s4)
    ori v0, v0, 0x4000
    lw a0, 0x0(s0)
    andi a2, v1, 0x2
    lw v1, 0x18(s4)
    addu a0, a1, a0
    sll a0, a0, 3
    addu a1, v1, a0
    lw v1, 0x0(a1)
    bne v1, v0, L001543E8
    sltu s1, zero, a2
    lw v1, 0x4(a1)
    lui v0, 0x100
    ori v0, v0, 0x1
    lw v1, 0x38(v1)
    lw v1, 0x80(v1)
    beql v1, v0, L001543EC
    lw a2, 0x34(s4)
    jal SQVM_Push
    daddu a0, s4, zero
    lbu a1, 0x6(s0)
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    jal SQVM_Push
    addu a1, v0, v1
    lbu a1, 0x7(s0)
    daddu a0, s4, zero
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addu v1, v1, a1
    sll v1, v1, 3
    jal SQVM_Push
    addu a1, v0, v1
    lbu v0, 0x5(s0)
    andi v0, v0, 0x1
    beql v0, zero, L00154384
    addiu a1, gp, -0x51B0
    lbu a0, 0x6(s0)
    lw v1, 0x34(s4)
    lw v0, 0x18(s4)
    addiu a0, a0, -0x1
    addu v1, v1, a0
    sll v1, v1, 3
    addu a1, v0, v1
L00154384:
    jal SQVM_Push
    daddu a0, s4, zero
    lw a3, 0x34(s4)
    daddu a0, s4, zero
    lw a1, 0x0(s0)
    addiu a2, zero, 0x4
    lw v1, 0x18(s4)
    addiu t0, s4, 0x58
    lw v0, 0x30(s4)
    daddu t1, zero, zero
    addu a1, a3, a1
    sll a1, a1, 3
    addu v1, v1, a1
    addiu a3, v0, -0x4
    lw v0, 0x4(v1)
    lw v0, 0x38(v0)
    jal func_00157010
    addiu a1, v0, 0x80
    beqz v0, L001543E8
    nop
    daddu a0, s4, zero
    jal func_001575E0
    addiu a1, zero, 0x4
    b L00150D74
    nop
L001543E8:
    lw a2, 0x34(s4)
L001543EC:
    daddu t0, s1, zero
    lw a1, 0x0(s0)
    daddu a0, s4, zero
    lbu v1, 0x6(s0)
    lbu v0, 0x7(s0)
    addu a1, a2, a1
    lw a3, 0x18(s4)
    addu v1, a2, v1
    sll a1, a1, 3
    addu v0, a2, v0
    sll v1, v1, 3
    addu a1, a3, a1
    sll v0, v0, 3
    addu a2, a3, v1
    jal func_00156B10
    addu a3, a3, v0
    bnel v0, zero, L00154448
    lbu v0, 0x5(s0)
    daddu a0, s4, zero
    jal func_00135CF0
    addiu a1, s4, 0x40
    b L0015449C
    nop
L00154448:
    andi v0, v0, 0x1
    beqz v0, L00150D74
    nop
    lw v1, 0x0(s0)
    lw a1, 0x34(s4)
    lbu a3, 0x6(s0)
    lw a2, 0x18(s4)
    addu a0, a1, v1
    sll a0, a0, 3
    addiu v0, a3, -0x1
    addu v1, a1, a3
    addu a0, a2, a0
    addu v0, a1, v0
    sll v1, v1, 3
    lw a0, 0x4(a0)
    addu a1, a2, v1
    sll v0, v0, 3
    jal func_00122A70
    addu a2, a2, v0
    b L00150D74
    nop
L0015449C:
    lw v1, 0x40(s4)
L001544A0:
    lui v0, 0x800
    sw v1, 0x128(sp)
    lwc1 $f0, 0x44(s4)
    swc1 $f0, 0x12C(sp)
    lw v1, 0x128(sp)
    and v0, v1, v0
    beql v0, zero, L001544D4
    lw v0, 0x78(s4)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
    lw v0, 0x78(s4)
L001544D4:
    lw s0, 0x30(s4)
    beqz v0, L001548F8
    daddu s1, zero, zero
    lw v0, 0x80(s4)
    lbu v0, 0xA1(v0)
    beqz v0, L001544FC
    nop
    daddu a0, s4, zero
    jal func_00154E50
    addiu a1, sp, 0x128
L001544FC:
    beql s2, zero, L00154764
    lw v0, 0xCC(sp)
L00154504:
    lw a1, 0x78(s4)
    lw v0, 0x18(a1)
    blezl v0, L0015469C
    lw v1, 0x8(a1)
    lw v1, 0x70(s4)
    addiu a0, sp, 0x160
    lw v0, 0x6C(s4)
    addiu v1, v1, -0x1
    sll v1, v1, 4
    addu v1, v0, v1
    lw v0, 0x8(v1)
    sw v0, 0x0(a1)
    lw v0, 0x4(v1)
    sw v0, 0x30(s4)
    lw a1, 0x0(v1)
    sw a1, 0x34(s4)
    lw v1, 0xC(v1)
    lw v0, 0x18(s4)
    addu v1, a1, v1
    sll v1, v1, 3
    addu s1, v0, v1
    lw s5, 0x0(s1)
    jal func_00154C20
    addiu a1, s1, 0x4
    addiu a0, s1, 0x4
    jal func_00154C20
    addiu a1, sp, 0x12C
    lw v1, 0x128(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00154594
    sw v1, 0x0(s1)
    lw v1, 0x4(s1)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00154594:
    lui v0, 0x800
    and v0, s5, v0
    beql v0, zero, L001545D0
    lw v0, 0x70(s4)
    lw v1, 0x160(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001545CC
    sw v0, 0x4(v1)
    lw a0, 0x160(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001545CC:
    lw v0, 0x70(s4)
L001545D0:
    addiu s2, s2, -0x1
    addiu v0, v0, -0x1
    sw v0, 0x70(s4)
    lw v1, 0x78(s4)
    lw v0, 0x18(v1)
    addiu v0, v0, -0x1
    b L00154648
    sw v0, 0x18(v1)
L001545F0:
    sll a1, s0, 3
    lui v0, 0x100
    addiu s0, s0, -0x1
    ori v1, v0, 0x1
    addu a1, a0, a1
    lui v0, 0x800
    lw a0, 0x0(a1)
    lwc1 $f0, 0x4(a1)
    sw v1, 0x0(a1)
    and v0, a0, v0
    swc1 $f0, 0x20C(sp)
    beqz v0, L00154648
    sw zero, 0x4(a1)
    lw a0, 0x20C(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L00154648
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00154648:
    lw v0, 0x30(s4)
    slt at, s0, v0
    beql at, zero, L001545F0
    lw a0, 0x18(s4)
    lw v1, 0x128(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00150D74
    nop
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00150D74
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    b L00150D74
    nop
L0015469C:
    lui v0, 0x800
    ori v0, v0, 0x100
    beql v1, v0, L001546B8
    lw v1, 0x10(a1)
    bnel s1, zero, L0015478C
    lw a0, 0x78(s4)
    lw v1, 0x10(a1)
L001546B8:
    lui v0, 0x800
    ori v0, v0, 0x400
    bnel v1, v0, L00154708
    lw v0, 0x78(s4)
    lw s5, 0x14(a1)
    addiu v0, zero, 0x2
    addiu a0, sp, 0xF0
    jal func_00118E10
    sw v0, 0x78(s5)
    addiu a0, s5, 0x20
    daddu a1, zero, zero
    jal func_001179D0
    addiu a2, sp, 0xF0
    addiu a0, sp, 0xF0
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a0, s5, 0x18
    jal func_00118C60
    addiu a1, gp, -0x51B0
    lw v0, 0x78(s4)
L00154708:
    daddu a0, s4, zero
    jal func_0014F640
    addiu a1, v0, 0x30
    lw v0, 0x64(s4)
    addiu v0, v0, -0x1
    beqz v0, L0015474C
    sw v0, 0x64(s4)
    addiu a0, v0, -0x1
    sll v1, a0, 1
    lw v0, 0x60(s4)
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    b L00154750
    sw v0, 0x78(s4)
L0015474C:
    sw zero, 0x78(s4)
L00154750:
    lw v0, 0x64(s4)
    bnez v0, L00154504
    addiu s1, s1, 0x1
    b L00154788
    nop
L00154764:
    beqz v0, L00154788
    nop
    lw v0, 0x80(s4)
    lbu v0, 0xA1(v0)
    bnez v0, L00154788
    nop
    daddu a0, s4, zero
    jal func_00154E50
    addiu a1, sp, 0x128
L00154788:
    lw a0, 0x78(s4)
L0015478C:
    beql a0, zero, L001548EC
    lw v0, 0x30(s4)
    lw v1, 0x10(a0)
L00154798:
    lui v0, 0x800
    ori v0, v0, 0x400
    bne v1, v0, L001547E4
    lw s1, 0x2C(a0)
    lw s2, 0x14(a0)
    addiu v0, zero, 0x2
    addiu a0, sp, 0xE8
    jal func_00118E10
    sw v0, 0x78(s2)
    addiu a0, s2, 0x20
    daddu a1, zero, zero
    jal func_001179D0
    addiu a2, sp, 0xE8
    addiu a0, sp, 0xE8
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a0, s2, 0x18
    jal func_00118C60
    addiu a1, gp, -0x51B0
L001547E4:
    lw v1, 0x78(s4)
    daddu a0, s4, zero
    lw v0, 0x34(s4)
    lw v1, 0x1C(v1)
    subu v1, v0, v1
    sw v1, 0x34(s4)
    lw v0, 0x78(s4)
    lw v0, 0x20(v0)
    addu v0, v1, v0
    sw v0, 0x30(s4)
    lw v0, 0x78(s4)
    jal func_0014F640
    addiu a1, v0, 0x30
    lw v0, 0x64(s4)
    addiu v0, v0, -0x1
    beqz v0, L00154850
    sw v0, 0x64(s4)
    addiu a0, v0, -0x1
    sll v1, a0, 1
    lw v0, 0x60(s4)
    addu v1, v1, a0
    sll v1, v1, 2
    addu v1, v1, a0
    sll v1, v1, 2
    addu v0, v0, v1
    b L00154854
    sw v0, 0x78(s4)
L00154850:
    sw zero, 0x78(s4)
L00154854:
    lw a0, 0x78(s4)
    beqz a0, L00154874
    nop
    lw v1, 0x8(a0)
    lui v0, 0x800
    ori v0, v0, 0x100
    bne v1, v0, L001548E8
    nop
L00154874:
    bnez s1, L001548E8
    nop
    lw v0, 0x64(s4)
    bnel v0, zero, L00154798
    lw v1, 0x10(a0)
    b L001548E8
    nop
L00154890:
    sll a1, s0, 3
    lui v0, 0x100
    addiu s0, s0, -0x1
    ori v1, v0, 0x1
    addu a1, a0, a1
    lui v0, 0x800
    lw a0, 0x0(a1)
    lwc1 $f0, 0x4(a1)
    sw v1, 0x0(a1)
    and v0, a0, v0
    swc1 $f0, 0x208(sp)
    beqz v0, L001548E8
    sw zero, 0x4(a1)
    lw a0, 0x208(sp)
    lw v0, 0x4(a0)
    addiu v0, v0, -0x1
    bnez v0, L001548E8
    sw v0, 0x4(a0)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001548E8:
    lw v0, 0x30(s4)
L001548EC:
    slt at, s0, v0
    beql at, zero, L00154890
    lw a0, 0x18(s4)
L001548F8:
    lw s0, 0x40(s4)
    addiu a0, sp, 0x15C
    jal func_00154C20
    addiu a1, s4, 0x44
    addiu a0, s4, 0x44
    jal func_00154C20
    addiu a1, sp, 0x12C
    lw v1, 0x128(sp)
    lui v0, 0x800
    and v0, v1, v0
    beqz v0, L00154938
    sw v1, 0x40(s4)
    lw v1, 0x44(s4)
    lw v0, 0x4(v1)
    addiu v0, v0, 0x1
    sw v0, 0x4(v1)
L00154938:
    lui v0, 0x800
    and v0, s0, v0
    beql v0, zero, L00154974
    lw v1, 0x128(sp)
    lw v1, 0x15C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L00154970
    sw v0, 0x4(v1)
    lw a0, 0x15C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L00154970:
    lw v1, 0x128(sp)
L00154974:
    lui v0, 0x800
    and v0, v1, v0
    beql v0, zero, L001549B0
    lw a0, 0x218(sp)
    lw v1, 0x12C(sp)
    lw v0, 0x4(v1)
    addiu v0, v0, -0x1
    bnez v0, L001549AC
    sw v0, 0x4(v1)
    lw a0, 0x12C(sp)
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
L001549AC:
    lw a0, 0x218(sp)
L001549B0:
    daddu v0, zero, zero
    lw v1, 0x0(a0)
    addiu v1, v1, -0x1
    sw v1, 0x0(a0)
L001549C0:
    ld ra, 0xA0(sp)
    lwc1 $f20, 0x0(sp)
    lq fp, 0x90(sp)
    lq s7, 0x80(sp)
    lq s6, 0x70(sp)
    lq s5, 0x60(sp)
    lq s4, 0x50(sp)
    lq s3, 0x40(sp)
    lq s2, 0x30(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x220
}
#pragma schedule on
/* SQVM_Execute was func_00150C40 (address 0x00150C40); evidence: analysis/naming/names.csv */
