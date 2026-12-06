/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_0011A890(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00125320(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00128410(void);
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
extern "C" void func_00131080(void);
extern "C" void func_00136C80(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00137520(void);
extern "C" void func_00138130(void);
extern "C" void func_00138220(void);
extern "C" void func_001386C0(void);
extern "C" void func_0013BC30(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_00129260(void) {
    addiu sp, sp, -0xD0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_0013C050
    addiu a0, s0, 0x10
    sw v0, 0x0(s0)
    addiu a1, sp, 0xA8
    lw a0, 0x4(s0)
    addiu v0, zero, 0x38
    sb v0, 0xAC(sp)
    sb zero, 0xAD(sp)
    sw zero, 0xA8(sp)
    sb zero, 0xAE(sp)
    jal func_00138220
    sb zero, 0xAF(sp)
    lw v1, 0x4(s0)
    lw v0, 0xC8(v1)
    addiu v0, v0, 0x1
    sw v0, 0xC8(v1)
    lw a0, 0x4(s0)
    lw v0, 0xB0(a0)
    beql v0, zero, L001292F0
    lw a0, 0x4(s0)
    addiu v1, v0, -0x1
    lw v0, 0xAC(a0)
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    addiu v0, v0, 0x1
    sw v0, 0x0(v1)
    lw a0, 0x4(s0)
L001292F0:
    lw v0, 0xBC(a0)
    beql v0, zero, L0012931C
    lw a0, 0x4(s0)
    addiu v1, v0, -0x1
    lw v0, 0xB8(a0)
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    addiu v0, v0, 0x1
    sw v0, 0x0(v1)
    lw a0, 0x4(s0)
L0012931C:
    daddu a3, zero, zero
    lw a1, 0x1C(s0)
    lbu a2, 0x58(s0)
    lw v0, 0x64(a0)
    jal func_00138130
    addiu s1, v0, -0x1
    lw v1, 0x0(s0)
    addiu v0, zero, 0x127
    beql v1, v0, L00129758
    daddu a0, s0, zero
    addiu v0, zero, 0x125
    beql v1, v0, L00129748
    daddu a0, s0, zero
    addiu v0, zero, 0x7B
    beql v1, v0, L00129708
    lw a0, 0x4(s0)
    addiu v0, zero, 0x133
    beql v1, v0, L001296F8
    daddu a0, s0, zero
    addiu v0, zero, 0x11D
    beql v1, v0, L001296E8
    daddu a0, s0, zero
    addiu v0, zero, 0x123
    beql v1, v0, L00129640
    lw v0, 0x4(s0)
    addiu v0, zero, 0x113
    beql v1, v0, L00129598
    lw v0, 0x4(s0)
    addiu v0, zero, 0x124
    beql v1, v0, L00129490
    addiu v0, zero, 0x11E
    addiu v0, zero, 0x11E
    beq v1, v0, L0012948C
    nop
    addiu v0, zero, 0x11B
    beql v1, v0, L0012947C
    daddu a0, s0, zero
    addiu v0, zero, 0x10C
    beql v1, v0, L0012946C
    daddu a0, s0, zero
    addiu v0, zero, 0x117
    beql v1, v0, L0012945C
    daddu a0, s0, zero
    addiu v0, zero, 0x114
    beql v1, v0, L0012944C
    daddu a0, s0, zero
    addiu v0, zero, 0x115
    beql v1, v0, L0012943C
    daddu a0, s0, zero
    addiu v0, zero, 0x112
    beql v1, v0, L0012942C
    daddu a0, s0, zero
    addiu v0, zero, 0x110
    beql v1, v0, L0012941C
    daddu a0, s0, zero
    addiu v0, zero, 0x3B
    beql v1, v0, L0012940C
    daddu a0, s0, zero
    b L00129794
    daddu a0, s0, zero
L0012940C:
    jal func_00126AE0
    nop
    b L001297A8
    lw a0, 0x4(s0)
L0012941C:
    jal func_00131080
    nop
    b L001297A4
    nop
L0012942C:
    jal func_00130860
    nop
    b L001297A4
    nop
L0012943C:
    jal func_00130030
    nop
    b L001297A4
    nop
L0012944C:
    jal func_0012F470
    nop
    b L001297A4
    nop
L0012945C:
    jal func_0012E630
    nop
    b L001297A4
    nop
L0012946C:
    jal func_0012DDA0
    nop
    b L001297A4
    nop
L0012947C:
    jal func_0012D880
    nop
    b L001297A4
    nop
L0012948C:
    addiu v0, zero, 0x11E
L00129490:
    bnel v1, v0, L001294A0
    lw v0, 0x4(s0)
    b L001294AC
    addiu s2, zero, 0x13
L001294A0:
    addiu v1, zero, 0x1
    addiu s2, zero, 0x31
    sb v1, 0x21(v0)
L001294AC:
    jal func_00126AE0
    daddu a0, s0, zero
    jal func_00125320
    daddu a0, s0, zero
    bnel v0, zero, L0012953C
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s0)
    addiu s3, v0, 0x1
    jal func_00128410
    daddu a0, s0, zero
    addiu v0, zero, 0x13
    bnel s2, v0, L0012950C
    lw v0, 0x4(s0)
    lw a0, 0x4(s0)
    lw a2, 0xC8(a0)
    blez a2, L00129508
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00129508:
    lw v0, 0x4(s0)
L0012950C:
    sw s3, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a1, s2, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001297A4
    nop
L0012953C:
    bnel s2, v0, L0012956C
    lw v0, 0x4(s0)
    lw a0, 0x4(s0)
    lw a2, 0xC8(a0)
    blez a2, L00129568
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00129568:
    lw v0, 0x4(s0)
L0012956C:
    addiu v1, zero, -0x1
    daddu a1, s2, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s0)
    jal func_00126930
    daddu t1, zero, zero
    b L001297A4
    nop
L00129598:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L001295BC
    lw v0, 0x4(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s0)
L001295BC:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L001295FC
    lw a0, 0x4(s0)
    lw v0, 0x4(s0)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s0)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L001295FC:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    sw v0, 0xCC(sp)
    addiu a1, sp, 0xCC
    lw v0, 0x4(s0)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s0, zero
    b L001297A4
    nop
L00129640:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L00129664
    lw v0, 0x4(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s0)
L00129664:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L001296A4
    lw a0, 0x4(s0)
    lw v0, 0x4(s0)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s0)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L001296A4:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    sw v0, 0xC8(sp)
    addiu a1, sp, 0xC8
    lw v0, 0x4(s0)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s0, zero
    b L001297A4
    nop
L001296E8:
    jal func_0012AAD0
    nop
    b L001297A4
    nop
L001296F8:
    jal func_0012A4A0
    nop
    b L001297A4
    nop
L00129708:
    jal func_00137200
    nop
    daddu s2, v0, zero
    jal func_00126AE0
    daddu a0, s0, zero
    jal SQCompiler_Statement
    daddu a0, s0, zero
    addiu a0, sp, 0x90
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s0)
    jal func_00137210
    daddu a1, s2, zero
    b L001297A4
    nop
L00129748:
    jal func_00129260
    nop
    b L001297A4
    nop
L00129758:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001297A4
    nop
L00129794:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s0)
L001297A4:
    lw a0, 0x4(s0)
L001297A8:
    jal func_00124960
    nop
    lw a2, 0x4(s0)
    addiu v1, zero, 0x39
    addiu v0, zero, 0x1
    addiu a1, sp, 0xA0
    lw a0, 0xC8(a2)
    addiu a0, a0, -0x1
    sw a0, 0xC8(a2)
    lw a0, 0x4(s0)
    sb v1, 0xA4(sp)
    sb v0, 0xA5(sp)
    sw zero, 0xA0(sp)
    sb zero, 0xA6(sp)
    jal func_00138220
    sb zero, 0xA7(sp)
    lw a0, 0x4(s0)
    lw v0, 0xB0(a0)
    beql v0, zero, L00129818
    lw a0, 0x4(s0)
    addiu v1, v0, -0x1
    lw v0, 0xAC(a0)
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    addiu v0, v0, -0x1
    sw v0, 0x0(v1)
    lw a0, 0x4(s0)
L00129818:
    lw v0, 0xBC(a0)
    beql v0, zero, L00129844
    lw a0, 0x4(s0)
    addiu v1, v0, -0x1
    lw v0, 0xB8(a0)
    sll v1, v1, 2
    addu v1, v0, v1
    lw v0, 0x0(v1)
    addiu v0, v0, -0x1
    sw v0, 0x0(v1)
    lw a0, 0x4(s0)
L00129844:
    addiu v0, zero, 0x18
    addiu a1, sp, 0x98
    sb v0, 0x9C(sp)
    sb zero, 0x9D(sp)
    sw zero, 0x98(sp)
    sb zero, 0x9E(sp)
    jal func_00138220
    sb zero, 0x9F(sp)
    lw a0, 0x4(s0)
    daddu a1, s1, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu s2, v0, -0x1
    jal func_00136CC0
    subu a3, s2, s1
    lw v0, 0x0(s0)
    addiu a1, zero, 0x126
    beql v0, a1, L001298C4
    addiu a0, sp, 0x88
    jal func_0013BC30
    addiu a0, s0, 0x10
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C10
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x126
    addiu a0, sp, 0x88
L001298C4:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0x88
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v0, 0x0(s0)
    addiu a2, zero, 0x28
    beql v0, a2, L00129904
    addiu a0, sp, 0x80
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x80
L00129904:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0x80
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v1, 0x0(s0)
    addiu v0, zero, 0x102
    beql v1, v0, L0012996C
    addiu a0, sp, 0x78
    addiu v0, zero, 0x136
    beq v1, v0, L00129968
    nop
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L00129968:
    addiu a0, sp, 0x78
L0012996C:
    jal func_00118E10
    nop
    lw a1, 0x4(s0)
    addiu a0, sp, 0x70
    lw a2, 0x28(s0)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0x78
    jal func_0011A890
    addiu a1, sp, 0x70
    jal func_00126AE0
    daddu a0, s0, zero
    lw v1, 0x78(sp)
    addiu a0, sp, 0x78
    lw v0, 0x7C(sp)
    addiu a1, zero, -0x1
    sw v1, 0xB0(sp)
    jal func_001162C0
    sw v0, 0xB4(sp)
    lw v1, 0xB4(sp)
    addiu a2, zero, 0x29
    lw v0, 0xB0(sp)
    sw v1, 0xBC(sp)
    sw v0, 0xB8(sp)
    lw v0, 0x0(s0)
    beql v0, a2, L001299EC
    addiu a0, sp, 0x68
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x68
L001299EC:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0x68
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137200
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s4, v0, zero
    jal func_00137520
    addiu a1, sp, 0xB8
    lw a0, 0x4(s0)
    daddu a1, s1, zero
    daddu a3, v0, zero
    jal func_00136CC0
    daddu a2, zero, zero
    lw a0, 0x4(s0)
    lw a1, 0x1C(s0)
    lbu a2, 0x58(s0)
    jal func_00138130
    daddu a3, zero, zero
    lw v1, 0x0(s0)
    addiu v0, zero, 0x127
    beql v1, v0, L00129E6C
    daddu a0, s0, zero
    addiu v0, zero, 0x125
    beql v1, v0, L00129E5C
    daddu a0, s0, zero
    addiu v0, zero, 0x7B
    beql v1, v0, L00129E1C
    lw a0, 0x4(s0)
    addiu v0, zero, 0x133
    beql v1, v0, L00129E0C
    daddu a0, s0, zero
    addiu v0, zero, 0x11D
    beql v1, v0, L00129DFC
    daddu a0, s0, zero
    addiu v0, zero, 0x123
    beql v1, v0, L00129D54
    lw v0, 0x4(s0)
    addiu v0, zero, 0x113
    beql v1, v0, L00129CAC
    lw v0, 0x4(s0)
    addiu v0, zero, 0x124
    beql v1, v0, L00129BA4
    addiu v0, zero, 0x11E
    addiu v0, zero, 0x11E
    beq v1, v0, L00129BA0
    nop
    addiu v0, zero, 0x11B
    beql v1, v0, L00129B90
    daddu a0, s0, zero
    addiu v0, zero, 0x10C
    beql v1, v0, L00129B80
    daddu a0, s0, zero
    addiu v0, zero, 0x117
    beql v1, v0, L00129B70
    daddu a0, s0, zero
    addiu v0, zero, 0x114
    beql v1, v0, L00129B60
    daddu a0, s0, zero
    addiu v0, zero, 0x115
    beql v1, v0, L00129B50
    daddu a0, s0, zero
    addiu v0, zero, 0x112
    beql v1, v0, L00129B40
    daddu a0, s0, zero
    addiu v0, zero, 0x110
    beql v1, v0, L00129B30
    daddu a0, s0, zero
    addiu v0, zero, 0x3B
    beql v1, v0, L00129B20
    daddu a0, s0, zero
    b L00129EA8
    daddu a0, s0, zero
L00129B20:
    jal func_00126AE0
    nop
    b L00129EBC
    lw a0, 0x4(s0)
L00129B30:
    jal func_00131080
    nop
    b L00129EB8
    nop
L00129B40:
    jal func_00130860
    nop
    b L00129EB8
    nop
L00129B50:
    jal func_00130030
    nop
    b L00129EB8
    nop
L00129B60:
    jal func_0012F470
    nop
    b L00129EB8
    nop
L00129B70:
    jal func_0012E630
    nop
    b L00129EB8
    nop
L00129B80:
    jal func_0012DDA0
    nop
    b L00129EB8
    nop
L00129B90:
    jal func_0012D880
    nop
    b L00129EB8
    nop
L00129BA0:
    addiu v0, zero, 0x11E
L00129BA4:
    bnel v1, v0, L00129BB4
    lw v0, 0x4(s0)
    b L00129BC0
    addiu s3, zero, 0x13
L00129BB4:
    addiu v1, zero, 0x1
    addiu s3, zero, 0x31
    sb v1, 0x21(v0)
L00129BC0:
    jal func_00126AE0
    daddu a0, s0, zero
    jal func_00125320
    daddu a0, s0, zero
    bnel v0, zero, L00129C50
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s0)
    addiu s1, v0, 0x1
    jal func_00128410
    daddu a0, s0, zero
    addiu v0, zero, 0x13
    bnel s3, v0, L00129C20
    lw v0, 0x4(s0)
    lw a0, 0x4(s0)
    lw a2, 0xC8(a0)
    blez a2, L00129C1C
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00129C1C:
    lw v0, 0x4(s0)
L00129C20:
    sw s1, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a1, s3, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00129EB8
    nop
L00129C50:
    bnel s3, v0, L00129C80
    lw v0, 0x4(s0)
    lw a0, 0x4(s0)
    lw a2, 0xC8(a0)
    blez a2, L00129C7C
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00129C7C:
    lw v0, 0x4(s0)
L00129C80:
    addiu v1, zero, -0x1
    daddu a1, s3, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s0)
    jal func_00126930
    daddu t1, zero, zero
    b L00129EB8
    nop
L00129CAC:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L00129CD0
    lw v0, 0x4(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s0)
L00129CD0:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L00129D10
    lw a0, 0x4(s0)
    lw v0, 0x4(s0)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s0)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L00129D10:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    sw v0, 0xC4(sp)
    addiu a1, sp, 0xC4
    lw v0, 0x4(s0)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s0, zero
    b L00129EB8
    nop
L00129D54:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L00129D78
    lw v0, 0x4(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s0)
L00129D78:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L00129DB8
    lw a0, 0x4(s0)
    lw v0, 0x4(s0)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s0)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L00129DB8:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    sw v0, 0xC0(sp)
    addiu a1, sp, 0xC0
    lw v0, 0x4(s0)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s0, zero
    b L00129EB8
    nop
L00129DFC:
    jal func_0012AAD0
    nop
    b L00129EB8
    nop
L00129E0C:
    jal func_0012A4A0
    nop
    b L00129EB8
    nop
L00129E1C:
    jal func_00137200
    nop
    daddu s1, v0, zero
    jal func_00126AE0
    daddu a0, s0, zero
    jal SQCompiler_Statement
    daddu a0, s0, zero
    addiu a0, sp, 0x60
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s0)
    jal func_00137210
    daddu a1, s1, zero
    b L00129EB8
    nop
L00129E5C:
    jal func_00129260
    nop
    b L00129EB8
    nop
L00129E6C:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00129EB8
    nop
L00129EA8:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s0)
L00129EB8:
    lw a0, 0x4(s0)
L00129EBC:
    jal func_00124960
    nop
    lw a0, 0x4(s0)
    daddu a1, s2, zero
    daddu a2, zero, zero
    daddu t0, zero, zero
    daddu t1, zero, zero
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136C80
    subu a3, v0, s2
    jal func_00137200
    lw a0, 0x4(s0)
    beql s4, v0, L00129F08
    ld ra, 0x50(sp)
    lw a0, 0x4(s0)
    jal func_00137210
    daddu a1, s4, zero
    ld ra, 0x50(sp)
L00129F08:
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xD0
}
#pragma schedule on

