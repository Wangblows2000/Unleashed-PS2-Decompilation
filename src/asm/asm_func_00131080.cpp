/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00125320(void);
extern "C" void func_00125370(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00128410(void);
extern "C" void func_00129260(void);
extern "C" void SQCompiler_Statement(void);
extern "C" void func_0012A4A0(void);
extern "C" void func_0012AAD0(void);
extern "C" void func_0012D7C0(void);
extern "C" void func_0012D850(void);
extern "C" void func_0012D870(void);
extern "C" void func_0012D880(void);
extern "C" void func_0012DDA0(void);
extern "C" void func_0012E630(void);
extern "C" void func_0012F470(void);
extern "C" void func_00130030(void);
extern "C" void func_00130860(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00138130(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_00131080(void) {
    addiu sp, sp, -0xE0
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    addiu a0, s5, 0x10
    sq s2, 0x20(sp)
    daddu s4, zero, zero
    sq s1, 0x10(sp)
    jal func_0013C050
    sq s0, 0x0(sp)
    addiu a2, zero, 0x28
    beq v0, a2, L001310D4
    sw v0, 0x0(s5)
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
L001310D4:
    jal func_00118E10
    addiu a0, sp, 0xB8
    jal func_00126AE0
    daddu a0, s5, zero
    addiu a0, sp, 0xB8
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB0
    daddu a1, s5, zero
    jal func_00125370
    daddu a2, zero, zero
    b L00131124
    lw v1, 0x0(s5)
L00131108:
    jal func_00137050
    lw a0, 0x4(s5)
    jal func_00126AE0
    daddu a0, s5, zero
    jal func_00128410
    daddu a0, s5, zero
    lw v1, 0x0(s5)
L00131124:
    addiu v0, zero, 0x2C
    beq v1, v0, L00131108
    nop
    addiu a2, zero, 0x29
    beql v1, a2, L00131150
    addiu a0, sp, 0xA8
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xA8
L00131150:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s5, zero
    addiu a0, sp, 0xA8
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137050
    lw a0, 0x4(s5)
    lw a0, 0x4(s5)
    addiu v1, zero, 0x1A
    addiu a1, sp, 0xC8
    sb v1, 0xCC(sp)
    sb v0, 0xCD(sp)
    sw zero, 0xC8(sp)
    sb zero, 0xCE(sp)
    jal func_00138220
    sb zero, 0xCF(sp)
    lw a0, 0x4(s5)
    lw v0, 0x64(a0)
    jal func_00137200
    addiu s2, v0, -0x1
    lw a0, 0x4(s5)
    daddu s3, v0, zero
    lw a1, 0x1C(s5)
    lbu a2, 0x58(s5)
    jal func_00138130
    daddu a3, zero, zero
    lw v1, 0x0(s5)
    addiu v0, zero, 0x127
    beql v1, v0, L001315E4
    daddu a0, s5, zero
    addiu v0, zero, 0x125
    beql v1, v0, L001315D4
    daddu a0, s5, zero
    addiu v0, zero, 0x7B
    beql v1, v0, L00131594
    lw a0, 0x4(s5)
    addiu v0, zero, 0x133
    beql v1, v0, L00131584
    daddu a0, s5, zero
    addiu v0, zero, 0x11D
    beql v1, v0, L00131574
    daddu a0, s5, zero
    addiu v0, zero, 0x123
    beql v1, v0, L001314CC
    lw v0, 0x4(s5)
    addiu v0, zero, 0x113
    beql v1, v0, L00131424
    lw v0, 0x4(s5)
    addiu v0, zero, 0x124
    beql v1, v0, L0013131C
    addiu v0, zero, 0x11E
    addiu v0, zero, 0x11E
    beq v1, v0, L00131318
    nop
    addiu v0, zero, 0x11B
    beql v1, v0, L00131308
    daddu a0, s5, zero
    addiu v0, zero, 0x10C
    beql v1, v0, L001312F8
    daddu a0, s5, zero
    addiu v0, zero, 0x117
    beql v1, v0, L001312E8
    daddu a0, s5, zero
    addiu v0, zero, 0x114
    beql v1, v0, L001312D8
    daddu a0, s5, zero
    addiu v0, zero, 0x115
    beql v1, v0, L001312C8
    daddu a0, s5, zero
    addiu v0, zero, 0x112
    beql v1, v0, L001312B8
    daddu a0, s5, zero
    addiu v0, zero, 0x110
    beql v1, v0, L001312A8
    daddu a0, s5, zero
    addiu v0, zero, 0x3B
    beql v1, v0, L00131298
    daddu a0, s5, zero
    b L00131620
    daddu a0, s5, zero
L00131298:
    jal func_00126AE0
    nop
    b L00131634
    lw a0, 0x4(s5)
L001312A8:
    jal func_00131080
    nop
    b L00131630
    nop
L001312B8:
    jal func_00130860
    nop
    b L00131630
    nop
L001312C8:
    jal func_00130030
    nop
    b L00131630
    nop
L001312D8:
    jal func_0012F470
    nop
    b L00131630
    nop
L001312E8:
    jal func_0012E630
    nop
    b L00131630
    nop
L001312F8:
    jal func_0012DDA0
    nop
    b L00131630
    nop
L00131308:
    jal func_0012D880
    nop
    b L00131630
    nop
L00131318:
    addiu v0, zero, 0x11E
L0013131C:
    bnel v1, v0, L0013132C
    lw v0, 0x4(s5)
    b L00131338
    addiu s1, zero, 0x13
L0013132C:
    addiu v1, zero, 0x1
    addiu s1, zero, 0x31
    sb v1, 0x21(v0)
L00131338:
    jal func_00126AE0
    daddu a0, s5, zero
    jal func_00125320
    daddu a0, s5, zero
    bnel v0, zero, L001313C8
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s5)
    addiu s0, v0, 0x1
    jal func_00128410
    daddu a0, s5, zero
    addiu v0, zero, 0x13
    bnel s1, v0, L00131398
    lw v0, 0x4(s5)
    lw a0, 0x4(s5)
    lw a2, 0xC8(a0)
    blez a2, L00131394
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00131394:
    lw v0, 0x4(s5)
L00131398:
    sw s0, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s5)
    lw a0, 0x4(s5)
    daddu a1, s1, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00131630
    nop
L001313C8:
    bnel s1, v0, L001313F8
    lw v0, 0x4(s5)
    lw a0, 0x4(s5)
    lw a2, 0xC8(a0)
    blez a2, L001313F4
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L001313F4:
    lw v0, 0x4(s5)
L001313F8:
    addiu v1, zero, -0x1
    daddu a1, s1, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s5)
    jal func_00126930
    daddu t1, zero, zero
    b L00131630
    nop
L00131424:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L00131448
    lw v0, 0x4(s5)
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s5)
L00131448:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L00131488
    lw a0, 0x4(s5)
    lw v0, 0x4(s5)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s5)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s5)
L00131488:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s5)
    sw v0, 0xDC(sp)
    addiu a1, sp, 0xDC
    lw v0, 0x4(s5)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s5, zero
    b L00131630
    nop
L001314CC:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L001314F0
    lw v0, 0x4(s5)
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s5)
L001314F0:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L00131530
    lw a0, 0x4(s5)
    lw v0, 0x4(s5)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s5)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s5)
L00131530:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s5)
    sw v0, 0xD8(sp)
    addiu a1, sp, 0xD8
    lw v0, 0x4(s5)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s5, zero
    b L00131630
    nop
L00131574:
    jal func_0012AAD0
    nop
    b L00131630
    nop
L00131584:
    jal func_0012A4A0
    nop
    b L00131630
    nop
L00131594:
    jal func_00137200
    nop
    daddu s0, v0, zero
    jal func_00126AE0
    daddu a0, s5, zero
    jal SQCompiler_Statement
    daddu a0, s5, zero
    addiu a0, sp, 0xA0
    daddu a1, s5, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s5)
    jal func_00137210
    daddu a1, s0, zero
    b L00131630
    nop
L001315D4:
    jal func_00129260
    nop
    b L00131630
    nop
L001315E4:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s5, zero
    jal func_00137050
    lw a0, 0x4(s5)
    lw a0, 0x4(s5)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00131630
    nop
L00131620:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s5)
L00131630:
    lw a0, 0x4(s5)
L00131634:
    jal func_00124960
    nop
    lw v1, 0x0(s5)
    addiu v0, zero, 0x7D
    beql v1, v0, L001316C8
    lw a0, 0x4(s5)
    addiu v0, zero, 0x111
    beq v1, v0, L001316C4
    nop
    addiu v0, zero, 0x3B
    bnel v1, v0, L00131674
    lw v0, 0x18(s5)
    jal func_0013C050
    addiu a0, s5, 0x10
    b L001316C4
    sw v0, 0x0(s5)
L00131674:
    xori v0, v0, 0xA
    sltiu v0, v0, 0x1
    bnez v0, L0013168C
    nop
    xor v0, v1, zero
    sltiu v0, v0, 0x1
L0013168C:
    bnez v0, L0013169C
    nop
    xori v0, v1, 0x7D
    sltiu v0, v0, 0x1
L0013169C:
    bnez v0, L001316AC
    nop
    xori v0, v1, 0x3B
    sltiu v0, v0, 0x1
L001316AC:
    bnez v0, L001316C4
    nop
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00126960
    addiu a1, a1, -0x4BD0
L001316C4:
    lw a0, 0x4(s5)
L001316C8:
    jal func_00137200
    nop
    beql s3, v0, L001316E8
    lw a0, 0x4(s5)
    lw a0, 0x4(s5)
    jal func_00137210
    daddu a1, s3, zero
    lw a0, 0x4(s5)
L001316E8:
    addiu v0, zero, 0x111
    lw v1, 0x0(s5)
    lw a1, 0x64(a0)
    bne v1, v0, L00131C80
    addiu s7, a1, -0x1
    jal func_00137200
    daddiu s4, zero, 0x1
    lw a0, 0x4(s5)
    daddu s0, v0, zero
    addiu v0, zero, 0x18
    addiu a1, sp, 0xC0
    sb v0, 0xC4(sp)
    sb zero, 0xC5(sp)
    sw zero, 0xC0(sp)
    sb zero, 0xC6(sp)
    jal func_00138220
    sb zero, 0xC7(sp)
    lw v0, 0x4(s5)
    addiu a0, s5, 0x10
    lw v0, 0x64(v0)
    jal func_0013C050
    addiu s1, v0, -0x1
    sw v0, 0x0(s5)
    lw a0, 0x4(s5)
    lw a1, 0x1C(s5)
    lbu a2, 0x58(s5)
    jal func_00138130
    daddu a3, zero, zero
    lw v0, 0x0(s5)
    addiu v1, zero, 0x127
    beql v0, v1, L00131B7C
    daddu a0, s5, zero
    addiu v1, zero, 0x125
    beql v0, v1, L00131B6C
    daddu a0, s5, zero
    addiu v1, zero, 0x7B
    beql v0, v1, L00131B2C
    lw a0, 0x4(s5)
    addiu v1, zero, 0x133
    beql v0, v1, L00131B1C
    daddu a0, s5, zero
    addiu v1, zero, 0x11D
    beql v0, v1, L00131B0C
    daddu a0, s5, zero
    addiu v1, zero, 0x123
    beql v0, v1, L00131A64
    lw v0, 0x4(s5)
    addiu v1, zero, 0x113
    beql v0, v1, L001319BC
    lw v0, 0x4(s5)
    addiu v1, zero, 0x124
    beql v0, v1, L001318B4
    addiu v1, zero, 0x11E
    addiu v1, zero, 0x11E
    beq v0, v1, L001318B0
    nop
    addiu v1, zero, 0x11B
    beql v0, v1, L001318A0
    daddu a0, s5, zero
    addiu v1, zero, 0x10C
    beql v0, v1, L00131890
    daddu a0, s5, zero
    addiu v1, zero, 0x117
    beql v0, v1, L00131880
    daddu a0, s5, zero
    addiu v1, zero, 0x114
    beql v0, v1, L00131870
    daddu a0, s5, zero
    addiu v1, zero, 0x115
    beql v0, v1, L00131860
    daddu a0, s5, zero
    addiu v1, zero, 0x112
    beql v0, v1, L00131850
    daddu a0, s5, zero
    addiu v1, zero, 0x110
    beql v0, v1, L00131840
    daddu a0, s5, zero
    addiu v1, zero, 0x3B
    beql v0, v1, L00131830
    daddu a0, s5, zero
    b L00131BB8
    daddu a0, s5, zero
L00131830:
    jal func_00126AE0
    nop
    b L00131BCC
    lw a0, 0x4(s5)
L00131840:
    jal func_00131080
    nop
    b L00131BC8
    nop
L00131850:
    jal func_00130860
    nop
    b L00131BC8
    nop
L00131860:
    jal func_00130030
    nop
    b L00131BC8
    nop
L00131870:
    jal func_0012F470
    nop
    b L00131BC8
    nop
L00131880:
    jal func_0012E630
    nop
    b L00131BC8
    nop
L00131890:
    jal func_0012DDA0
    nop
    b L00131BC8
    nop
L001318A0:
    jal func_0012D880
    nop
    b L00131BC8
    nop
L001318B0:
    addiu v1, zero, 0x11E
L001318B4:
    bnel v0, v1, L001318C4
    lw v0, 0x4(s5)
    b L001318D0
    addiu s3, zero, 0x13
L001318C4:
    addiu v1, zero, 0x1
    addiu s3, zero, 0x31
    sb v1, 0x21(v0)
L001318D0:
    jal func_00126AE0
    daddu a0, s5, zero
    jal func_00125320
    daddu a0, s5, zero
    bnel v0, zero, L00131960
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s5)
    addiu s6, v0, 0x1
    jal func_00128410
    daddu a0, s5, zero
    addiu v0, zero, 0x13
    bnel s3, v0, L00131930
    lw v0, 0x4(s5)
    lw a0, 0x4(s5)
    lw a2, 0xC8(a0)
    blez a2, L0013192C
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0013192C:
    lw v0, 0x4(s5)
L00131930:
    sw s6, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s5)
    lw a0, 0x4(s5)
    daddu a1, s3, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00131BC8
    nop
L00131960:
    bnel s3, v0, L00131990
    lw v0, 0x4(s5)
    lw a0, 0x4(s5)
    lw a2, 0xC8(a0)
    blez a2, L0013198C
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0013198C:
    lw v0, 0x4(s5)
L00131990:
    addiu v1, zero, -0x1
    daddu a1, s3, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s5)
    jal func_00126930
    daddu t1, zero, zero
    b L00131BC8
    nop
L001319BC:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L001319E0
    lw v0, 0x4(s5)
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s5)
L001319E0:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L00131A20
    lw a0, 0x4(s5)
    lw v0, 0x4(s5)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s5)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s5)
L00131A20:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s5)
    sw v0, 0xD4(sp)
    addiu a1, sp, 0xD4
    lw v0, 0x4(s5)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s5, zero
    b L00131BC8
    nop
L00131A64:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L00131A88
    lw v0, 0x4(s5)
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s5)
L00131A88:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L00131AC8
    lw a0, 0x4(s5)
    lw v0, 0x4(s5)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s5)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s5)
L00131AC8:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s5)
    sw v0, 0xD0(sp)
    addiu a1, sp, 0xD0
    lw v0, 0x4(s5)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s5, zero
    b L00131BC8
    nop
L00131B0C:
    jal func_0012AAD0
    nop
    b L00131BC8
    nop
L00131B1C:
    jal func_0012A4A0
    nop
    b L00131BC8
    nop
L00131B2C:
    jal func_00137200
    nop
    daddu s3, v0, zero
    jal func_00126AE0
    daddu a0, s5, zero
    jal SQCompiler_Statement
    daddu a0, s5, zero
    addiu a0, sp, 0x98
    daddu a1, s5, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s5)
    jal func_00137210
    daddu a1, s3, zero
    b L00131BC8
    nop
L00131B6C:
    jal func_00129260
    nop
    b L00131BC8
    nop
L00131B7C:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s5, zero
    jal func_00137050
    lw a0, 0x4(s5)
    lw a0, 0x4(s5)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00131BC8
    nop
L00131BB8:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s5)
L00131BC8:
    lw a0, 0x4(s5)
L00131BCC:
    jal func_00124960
    nop
    lw v1, 0x0(s5)
    addiu v0, zero, 0x3B
    bnel v1, v0, L00131BF4
    lw v0, 0x18(s5)
    jal func_0013C050
    addiu a0, s5, 0x10
    b L00131C44
    sw v0, 0x0(s5)
L00131BF4:
    xori v0, v0, 0xA
    sltiu v0, v0, 0x1
    bnez v0, L00131C0C
    nop
    xor v0, v1, zero
    sltiu v0, v0, 0x1
L00131C0C:
    bnez v0, L00131C1C
    nop
    xori v0, v1, 0x7D
    sltiu v0, v0, 0x1
L00131C1C:
    bnez v0, L00131C2C
    nop
    xori v0, v1, 0x3B
    sltiu v0, v0, 0x1
L00131C2C:
    bnel v0, zero, L00131C48
    lw a0, 0x4(s5)
    lui a1, 0x7B
    daddu a0, s5, zero
    jal func_00126960
    addiu a1, a1, -0x4BD0
L00131C44:
    lw a0, 0x4(s5)
L00131C48:
    jal func_00137200
    nop
    beql s0, v0, L00131C68
    lw a0, 0x4(s5)
    lw a0, 0x4(s5)
    jal func_00137210
    daddu a1, s0, zero
    lw a0, 0x4(s5)
L00131C68:
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s1
L00131C80:
    lw a0, 0x4(s5)
    subu v1, s7, s2
    andi v0, s4, 0xFF
    daddu a1, s2, zero
    addu a3, v1, v0
    jal func_00136CC0
    addiu a2, zero, 0x1
    ld ra, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xE0
}
#pragma schedule on

