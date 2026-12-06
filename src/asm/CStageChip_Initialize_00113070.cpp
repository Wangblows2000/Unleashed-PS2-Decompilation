/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void Heap_Alloc(void);
extern "C" void func_000D6BD0(void);
extern "C" void NNMotionObject_Construct(void);
extern "C" void func_000DB830(void);
extern "C" void func_000DB920(void);
extern "C" void func_000DBA30(void);
extern "C" void NNObject_Construct(void);
extern "C" void func_000F01E0(void);
extern "C" void func_001103F0(void);
extern "C" void func_00113AD0(void);
extern "C" void func_00113D60(void);
extern "C" void func_00113F10(void);
extern "C" void func_001ECDF0(void);
extern "C" void func_0020EE60(void);
extern "C" void func_002F61D0(void);
extern "C" void func_00518040(void);
extern "C" void func_0051CF00(void);
extern "C" void func_00520C30(void);
#pragma schedule off
extern "C" asm void CStageChip_Initialize(void) {
    addiu sp, sp, -0x50
    addiu v0, zero, 0x2
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw v1, -0x7514(gp)
    daddu s0, a3, zero
    sw v1, 0x0(a0)
    sw zero, 0x20(a0)
    sw zero, 0x38(a0)
    sw zero, 0x3C(a0)
    sb zero, 0x28(a0)
    sb zero, 0x29(a0)
    sb zero, 0x2C(a0)
    sb zero, 0x2D(a0)
    sb zero, 0x2E(a0)
    sb zero, 0x2F(a0)
    sb zero, 0x30(a0)
    sw zero, 0x68(a0)
    sw zero, 0x6C(a0)
    sw zero, 0x70(a0)
    sw zero, 0x24(a0)
    sw zero, 0x44(a0)
    sw zero, 0x54(a0)
    sw zero, 0x58(a0)
    sw zero, 0x5C(a0)
    sw zero, 0x60(a0)
    sw zero, 0x64(a0)
    sw zero, 0x48(a0)
    sw t1, 0x4C(a0)
    sw v0, 0x50(a0)
    sb zero, 0x2A(a0)
    sb zero, 0x2B(a0)
    sw zero, 0x190(a0)
    jal func_00520C30
    addiu a0, s3, 0x120
    lw v0, 0x18(s1)
    slti at, v0, 0x11
    bnel at, zero, L00113154
    addiu a0, zero, 0x1C
    lw v0, 0x24(s3)
    addiu a0, zero, 0x140
    ori v0, v0, 0x2
    jal func_000D6BD0
    sw v0, 0x24(s3)
    beql v0, zero, L0011314C
    sw v0, 0x70(s3)
    jal NNMotionObject_Construct
    daddu a0, v0, zero
    sw v0, 0x70(s3)
L0011314C:
    b L00113174
    sw v0, 0x68(s3)
L00113154:
    jal func_000D6BD0
    nop
    beql v0, zero, L00113170
    sw v0, 0x6C(s3)
    jal NNObject_Construct
    daddu a0, v0, zero
    sw v0, 0x6C(s3)
L00113170:
    sw v0, 0x68(s3)
L00113174:
    lw a0, 0x68(s3)
    lw t9, 0x0(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    lw a1, 0x14(s2)
    lw v0, 0x18(s0)
    slti at, v0, 0x11
    bnel at, zero, L001131B8
    lw v0, 0x24(s3)
    lw v0, 0x24(s3)
    ori v0, v0, 0x1
    sw v0, 0x24(s3)
    lw a2, 0x14(s0)
    lw a1, 0x68(s3)
    jal func_0020EE60
    addiu a0, s3, 0x110
    lw v0, 0x24(s3)
L001131B8:
    andi v0, v0, 0x2
    beql v0, zero, L001131FC
    lw a1, 0x8(s2)
    lw a0, 0x70(s3)
    jal func_000DB830
    addiu a1, zero, 0x1
    lw a2, 0x14(s1)
    lw a0, 0x70(s3)
    jal func_000DB920
    daddu a1, zero, zero
    lw a0, 0x70(s3)
    lwc1 $f12, -0x7EC4(gp)
    daddu a1, zero, zero
    addiu a2, zero, 0x1
    jal func_000DBA30
    daddu a3, zero, zero
    lw a1, 0x8(s2)
L001131FC:
    jal func_002F61D0
    addiu a0, s3, 0x170
    daddu a0, s3, zero
    jal func_00113AD0
    addiu a1, s3, 0x170
    sb v0, 0x29(s3)
    jal func_00113D60
    daddu a0, s3, zero
    jal func_00113F10
    daddu a0, s3, zero
    bgtzl v0, L0011324C
    lw v1, 0x24(s3)
    lw v1, 0x60(s3)
    bgtz v1, L00113248
    nop
    lbu a0, 0x30(s3)
    addiu v1, zero, 0x1
    bnel a0, v1, L00113298
    lbu v1, 0x29(s3)
L00113248:
    lw v1, 0x24(s3)
L0011324C:
    andi v1, v1, 0x2
    bnez v1, L00113294
    nop
    lw v0, 0x68(s3)
    daddu a1, zero, zero
    daddu a2, zero, zero
    daddu a3, zero, zero
    lw v0, 0x4(v0)
    lw v1, 0x28(v0)
    sll v0, v1, 1
    addu v0, v0, v1
    jal Heap_Alloc
    sll a0, v0, 4
    sw v0, 0x5C(s3)
    daddu a0, v0, zero
    lw v0, 0x68(s3)
    jal func_0051CF00
    lw a1, 0x4(v0)
L00113294:
    lbu v1, 0x29(s3)
L00113298:
    beql v1, zero, L0011330C
    lw v1, 0x68(s3)
    lw a1, 0x4C(s3)
    jal func_000F01E0
    lw a0, -0x5288(gp)
    daddu t0, zero, zero
    sll v1, t0, 2
L001132B4:
    daddu a3, zero, zero
    addu a2, v0, v1
    addu a1, s3, v1
L001132C0:
    sll a0, a3, 4
    addu v1, a2, a0
    addiu a3, a3, 0x1
    lwc1 $f0, 0x0(v1)
    addu a0, a1, a0
    slti v1, a3, 0x4
    bnez v1, L001132C0
    swc1 $f0, 0x120(a0)
    addiu t0, t0, 0x1
    slti v1, t0, 0x3
    bnel v1, zero, L001132B4
    sll v1, t0, 2
    lw v0, 0x68(s3)
    addiu a0, s3, 0x160
    lw a2, 0x4(v0)
    jal func_00518040
    addiu a1, s3, 0x120
    b L0011332C
    lbu a0, 0x29(s3)
L0011330C:
    lw v1, 0x4(v1)
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x160(s3)
    lwc1 $f0, 0x4(v1)
    swc1 $f0, 0x164(s3)
    lwc1 $f0, 0x8(v1)
    swc1 $f0, 0x168(s3)
    lbu a0, 0x29(s3)
L0011332C:
    addiu v1, zero, 0x1
    bnel a0, v1, L00113368
    lw a0, 0x40(s3)
    lw a0, 0x4C(s3)
    addiu v1, zero, 0x8
    beq a0, v1, L00113364
    nop
    lw v0, 0x68(s3)
    lwc1 $f0, 0x164(s3)
    lw a0, -0x5028(gp)
    lw v0, 0x4(v0)
    lwc1 $f1, 0xC(v0)
    jal func_001ECDF0
    sub.s $f12, $f0, $f1
L00113364:
    lw a0, 0x40(s3)
L00113368:
    addiu v1, zero, 0x1
    slt a0, a0, zero
    xori a0, a0, 0x1
    bnel a0, v1, L00113398
    ld ra, 0x40(sp)
    lw a1, 0x4C(s3)
    lw a2, 0x3C(s3)
    lw a3, 0x40(s3)
    jal func_001103F0
    lw a0, -0x51DC(gp)
    sw v0, 0x48(s3)
    ld ra, 0x40(sp)
L00113398:
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on
/* CStageChip_Initialize was func_00113070 (address 0x00113070); evidence: analysis/naming/names.csv */
