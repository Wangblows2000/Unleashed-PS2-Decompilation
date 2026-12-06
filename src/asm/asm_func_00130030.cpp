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
extern "C" void func_00130860(void);
extern "C" void func_00131080(void);
extern "C" void func_00136C80(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00138130(void);
extern "C" void func_00138220(void);
extern "C" void func_0013BC30(void);
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_00130030(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s2, a0, zero
    sq s1, 0x10(sp)
    addiu a0, s2, 0x10
    jal func_0013C050
    sq s0, 0x0(sp)
    sw v0, 0x0(s2)
    lw a0, 0x4(s2)
    lw v0, 0x64(a0)
    jal func_00137200
    addiu s0, v0, -0x1
    daddu s1, v0, zero
    lw v0, 0x4(s2)
    lw s5, 0x28(v0)
    addiu s4, v0, 0xAC
    lw s6, 0x34(v0)
    lw v1, 0xB0(v0)
    lw v0, 0xB4(v0)
    sltu at, v1, v0
    bnel at, zero, L001300C4
    lw v1, 0x4(s4)
    sll s3, v1, 1
    beql s3, zero, L001300A8
    addiu s3, zero, 0x4
L001300A8:
    lw a0, 0x0(s4)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s3, 2
    sw v0, 0x0(s4)
    sw s3, 0x8(s4)
    lw v1, 0x4(s4)
L001300C4:
    addiu v0, v1, 0x1
    sw v0, 0x4(s4)
    sll v1, v1, 2
    lw v0, 0x0(s4)
    addu v1, v0, v1
    beql v1, zero, L001300EC
    lw v0, 0x4(s2)
    lw v0, -0x74F4(gp)
    sw v0, 0x0(v1)
    lw v0, 0x4(s2)
L001300EC:
    lw v1, 0xBC(v0)
    addiu s4, v0, 0xB8
    lw v0, 0xC0(v0)
    sltu at, v1, v0
    bnel at, zero, L0013012C
    lw v1, 0x4(s4)
    sll s3, v1, 1
    beql s3, zero, L00130110
    addiu s3, zero, 0x4
L00130110:
    lw a0, 0x0(s4)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s3, 2
    sw v0, 0x0(s4)
    sw s3, 0x8(s4)
    lw v1, 0x4(s4)
L0013012C:
    addiu v0, v1, 0x1
    sw v0, 0x4(s4)
    sll v1, v1, 2
    lw v0, 0x0(s4)
    addu v1, v0, v1
    beql v1, zero, L00130154
    lw a0, 0x4(s2)
    lw v0, -0x74F0(gp)
    sw v0, 0x0(v1)
    lw a0, 0x4(s2)
L00130154:
    lw a1, 0x1C(s2)
    lbu a2, 0x58(s2)
    jal func_00138130
    daddu a3, zero, zero
    lw v0, 0x0(s2)
    addiu v1, zero, 0x127
    beql v0, v1, L00130588
    daddu a0, s2, zero
    addiu v1, zero, 0x125
    beql v0, v1, L00130578
    daddu a0, s2, zero
    addiu v1, zero, 0x7B
    beql v0, v1, L00130538
    lw a0, 0x4(s2)
    addiu v1, zero, 0x133
    beql v0, v1, L00130528
    daddu a0, s2, zero
    addiu v1, zero, 0x11D
    beql v0, v1, L00130518
    daddu a0, s2, zero
    addiu v1, zero, 0x123
    beql v0, v1, L00130470
    lw v0, 0x4(s2)
    addiu v1, zero, 0x113
    beql v0, v1, L001303C8
    lw v0, 0x4(s2)
    addiu v1, zero, 0x124
    beql v0, v1, L001302C0
    addiu v1, zero, 0x11E
    addiu v1, zero, 0x11E
    beq v0, v1, L001302BC
    nop
    addiu v1, zero, 0x11B
    beql v0, v1, L001302AC
    daddu a0, s2, zero
    addiu v1, zero, 0x10C
    beql v0, v1, L0013029C
    daddu a0, s2, zero
    addiu v1, zero, 0x117
    beql v0, v1, L0013028C
    daddu a0, s2, zero
    addiu v1, zero, 0x114
    beql v0, v1, L0013027C
    daddu a0, s2, zero
    addiu v1, zero, 0x115
    beql v0, v1, L0013026C
    daddu a0, s2, zero
    addiu v1, zero, 0x112
    beql v0, v1, L0013025C
    daddu a0, s2, zero
    addiu v1, zero, 0x110
    beql v0, v1, L0013024C
    daddu a0, s2, zero
    addiu v1, zero, 0x3B
    beql v0, v1, L0013023C
    daddu a0, s2, zero
    b L001305C4
    daddu a0, s2, zero
L0013023C:
    jal func_00126AE0
    nop
    b L001305D8
    lw a0, 0x4(s2)
L0013024C:
    jal func_00131080
    nop
    b L001305D4
    nop
L0013025C:
    jal func_00130860
    nop
    b L001305D4
    nop
L0013026C:
    jal func_00130030
    nop
    b L001305D4
    nop
L0013027C:
    jal func_0012F470
    nop
    b L001305D4
    nop
L0013028C:
    jal func_0012E630
    nop
    b L001305D4
    nop
L0013029C:
    jal func_0012DDA0
    nop
    b L001305D4
    nop
L001302AC:
    jal func_0012D880
    nop
    b L001305D4
    nop
L001302BC:
    addiu v1, zero, 0x11E
L001302C0:
    bnel v0, v1, L001302D0
    lw v0, 0x4(s2)
    b L001302DC
    addiu s4, zero, 0x13
L001302D0:
    addiu v1, zero, 0x1
    addiu s4, zero, 0x31
    sb v1, 0x21(v0)
L001302DC:
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_00125320
    daddu a0, s2, zero
    bnel v0, zero, L0013036C
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s2)
    addiu s3, v0, 0x1
    jal func_00128410
    daddu a0, s2, zero
    addiu v0, zero, 0x13
    bnel s4, v0, L0013033C
    lw v0, 0x4(s2)
    lw a0, 0x4(s2)
    lw a2, 0xC8(a0)
    blez a2, L00130338
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00130338:
    lw v0, 0x4(s2)
L0013033C:
    sw s3, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a1, s4, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001305D4
    nop
L0013036C:
    bnel s4, v0, L0013039C
    lw v0, 0x4(s2)
    lw a0, 0x4(s2)
    lw a2, 0xC8(a0)
    blez a2, L00130398
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L00130398:
    lw v0, 0x4(s2)
L0013039C:
    addiu v1, zero, -0x1
    daddu a1, s4, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s2)
    jal func_00126930
    daddu t1, zero, zero
    b L001305D4
    nop
L001303C8:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L001303EC
    lw v0, 0x4(s2)
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s2)
L001303EC:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L0013042C
    lw a0, 0x4(s2)
    lw v0, 0x4(s2)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s2)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L0013042C:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s2)
    sw v0, 0xBC(sp)
    addiu a1, sp, 0xBC
    lw v0, 0x4(s2)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s2, zero
    b L001305D4
    nop
L00130470:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L00130494
    lw v0, 0x4(s2)
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s2)
L00130494:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L001304D4
    lw a0, 0x4(s2)
    lw v0, 0x4(s2)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s2)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L001304D4:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s2)
    sw v0, 0xB8(sp)
    addiu a1, sp, 0xB8
    lw v0, 0x4(s2)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s2, zero
    b L001305D4
    nop
L00130518:
    jal func_0012AAD0
    nop
    b L001305D4
    nop
L00130528:
    jal func_0012A4A0
    nop
    b L001305D4
    nop
L00130538:
    jal func_00137200
    nop
    daddu s3, v0, zero
    jal func_00126AE0
    daddu a0, s2, zero
    jal SQCompiler_Statement
    daddu a0, s2, zero
    addiu a0, sp, 0xA8
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s2)
    jal func_00137210
    daddu a1, s3, zero
    b L001305D4
    nop
L00130578:
    jal func_00129260
    nop
    b L001305D4
    nop
L00130588:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s2, zero
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001305D4
    nop
L001305C4:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s2)
L001305D4:
    lw a0, 0x4(s2)
L001305D8:
    jal func_00124960
    nop
    jal func_00137200
    lw a0, 0x4(s2)
    beql s1, v0, L00130600
    lw v0, 0x0(s2)
    lw a0, 0x4(s2)
    jal func_00137210
    daddu a1, s1, zero
    lw v0, 0x0(s2)
L00130600:
    addiu a1, zero, 0x112
    beql v0, a1, L00130640
    addiu a0, sp, 0xA0
    jal func_0013BC30
    addiu a0, s2, 0x10
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4C10
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x112
    addiu a0, sp, 0xA0
L00130640:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s2, zero
    addiu a0, sp, 0xA0
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v1, 0x4(s2)
    addiu a2, zero, 0x28
    lw v0, 0x0(s2)
    lw v1, 0x64(v1)
    beq v0, a2, L00130684
    addiu s1, v1, -0x1
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
L00130684:
    jal func_00118E10
    addiu a0, sp, 0x98
    jal func_00126AE0
    daddu a0, s2, zero
    addiu a0, sp, 0x98
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    b L001306D4
    lw v1, 0x0(s2)
L001306B8:
    jal func_00137050
    lw a0, 0x4(s2)
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_00128410
    daddu a0, s2, zero
    lw v1, 0x0(s2)
L001306D4:
    addiu v0, zero, 0x2C
    beq v1, v0, L001306B8
    nop
    addiu a2, zero, 0x29
    beql v1, a2, L00130700
    addiu a0, sp, 0x88
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x88
L00130700:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s2, zero
    addiu a0, sp, 0x88
    jal func_001162C0
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    lw v0, 0x64(a0)
    jal func_00137050
    addiu s3, v0, -0x1
    lw a0, 0x4(s2)
    subu v1, s0, s3
    addiu v1, v1, -0x1
    addiu a2, zero, 0x19
    addiu a1, sp, 0xB0
    sb a2, 0xB4(sp)
    sw v1, 0xB0(sp)
    sb v0, 0xB5(sp)
    sb zero, 0xB6(sp)
    jal func_00138220
    sb zero, 0xB7(sp)
    lw s0, 0x4(s2)
    lw v1, 0x34(s0)
    lw a0, 0x28(s0)
    subu s4, v1, s6
    blez s4, L001307B8
    subu s3, a0, s5
    b L001307B0
    nop
L00130778:
    daddu a0, s0, zero
    lw v1, 0x30(s0)
    daddu a2, zero, zero
    lw v0, 0x34(s0)
    daddu t0, zero, zero
    sll a1, a1, 2
    daddu t1, zero, zero
    addu v1, v1, a1
    lw a1, -0x4(v1)
    addiu v0, v0, -0x1
    sw v0, 0x34(s0)
    jal func_00136C80
    subu a3, s1, a1
    addiu s4, s4, -0x1
L001307B0:
    bgtzl s4, L00130778
    lw a1, 0x34(s0)
L001307B8:
    blezl s3, L00130814
    lw a0, 0x4(s2)
    b L00130808
    lw s0, 0x4(s2)
L001307C8:
    daddu a0, s0, zero
    lw v1, 0x24(s0)
    daddu a2, zero, zero
    lw v0, 0x28(s0)
    daddu t0, zero, zero
    sll a1, a1, 2
    daddu t1, zero, zero
    addu v1, v1, a1
    lw a1, -0x4(v1)
    addiu v0, v0, -0x1
    sw v0, 0x28(s0)
    lw v0, 0x64(s0)
    addiu v0, v0, -0x1
    jal func_00136C80
    subu a3, v0, a1
    addiu s3, s3, -0x1
L00130808:
    bgtzl s3, L001307C8
    lw a1, 0x28(s0)
    lw a0, 0x4(s2)
L00130814:
    lw v1, 0xB0(a0)
    addiu v1, v1, -0x1
    sw v1, 0xB0(a0)
    lw a0, 0x4(s2)
    lw v1, 0xBC(a0)
    addiu v1, v1, -0x1
    sw v1, 0xBC(a0)
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

