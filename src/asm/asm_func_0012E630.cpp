/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_0011A890(void);
extern "C" void func_00124910(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00124980(void);
extern "C" void func_00124AC0(void);
extern "C" void func_00124B60(void);
extern "C" void func_00125290(void);
extern "C" void func_00125320(void);
extern "C" void func_00125370(void);
extern "C" void func_00126490(void);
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
extern "C" void func_0012F470(void);
extern "C" void func_00130030(void);
extern "C" void func_00130860(void);
extern "C" void func_00131080(void);
extern "C" void func_00136C80(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00137520(void);
extern "C" void func_00138130(void);
extern "C" void func_00138220(void);
extern "C" void func_001386C0(void);
extern "C" void func_0013BC30(void);
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_0012E630(void) {
    addiu sp, sp, -0x160
    sd ra, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    addiu a0, s4, 0x10
    sq s1, 0x10(sp)
    jal func_0013C050
    sq s0, 0x0(sp)
    addiu a2, zero, 0x28
    beq v0, a2, L0012E680
    sw v0, 0x0(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
L0012E680:
    jal func_00118E10
    addiu a0, sp, 0xE8
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xE8
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v1, 0x0(s4)
    addiu v0, zero, 0x102
    beql v1, v0, L0012E6E8
    addiu a0, sp, 0xE0
    addiu v0, zero, 0x136
    beq v1, v0, L0012E6E4
    nop
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L0012E6E4:
    addiu a0, sp, 0xE0
L0012E6E8:
    jal func_00118E10
    nop
    lw a1, 0x4(s4)
    addiu a0, sp, 0xD8
    lw a2, 0x28(s4)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xE0
    jal func_0011A890
    addiu a1, sp, 0xD8
    jal func_00126AE0
    daddu a0, s4, zero
    lw v1, 0xE0(sp)
    addiu a0, sp, 0xE0
    lw v0, 0xE4(sp)
    addiu a1, zero, -0x1
    sw v1, 0x140(sp)
    jal func_001162C0
    sw v0, 0x144(sp)
    lw a1, 0x144(sp)
    addiu v0, zero, 0x2C
    lw a0, 0x140(sp)
    sw a1, 0x14C(sp)
    sw a0, 0x148(sp)
    lw v1, 0x0(s4)
    bnel v1, v0, L0012E80C
    lw a1, 0x4(s4)
    sw a0, 0x150(sp)
    addiu a0, s4, 0x10
    jal func_0013C050
    sw a1, 0x154(sp)
    addiu v1, zero, 0x102
    beq v0, v1, L0012E7A8
    sw v0, 0x0(s4)
    addiu v1, zero, 0x136
    beql v0, v1, L0012E7AC
    addiu a0, sp, 0xD0
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L0012E7A8:
    addiu a0, sp, 0xD0
L0012E7AC:
    jal func_00118E10
    nop
    lw a1, 0x4(s4)
    addiu a0, sp, 0xC8
    lw a2, 0x28(s4)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xD0
    jal func_0011A890
    addiu a1, sp, 0xC8
    jal func_00126AE0
    daddu a0, s4, zero
    lw v1, 0xD0(sp)
    addiu a0, sp, 0xD0
    lw v0, 0xD4(sp)
    addiu a1, zero, -0x1
    sw v1, 0x138(sp)
    jal func_001162C0
    sw v0, 0x13C(sp)
    lw v1, 0x138(sp)
    lw v0, 0x13C(sp)
    sw v1, 0x148(sp)
    b L0012E830
    sw v0, 0x14C(sp)
L0012E80C:
    lui a2, 0x7B
    addiu a0, sp, 0x130
    addiu a2, a2, -0x49B0
    jal func_001386C0
    addiu a3, zero, -0x1
    lw v1, 0x130(sp)
    lw v0, 0x134(sp)
    sw v1, 0x150(sp)
    sw v0, 0x154(sp)
L0012E830:
    lw v0, 0x0(s4)
    addiu a1, zero, 0x118
    beql v0, a1, L0012E874
    addiu a0, sp, 0xC0
    jal func_0013BC30
    addiu a0, s4, 0x10
    lui a1, 0x7B
    daddu a2, v0, zero
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C10
    lui a1, 0x7B
    daddu a0, s4, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x118
    addiu a0, sp, 0xC0
L0012E874:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xC0
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137200
    lw a0, 0x4(s4)
    daddu s3, v0, zero
    jal func_00125290
    daddu a0, s4, zero
    jal func_00126490
    addiu a0, s4, 0x64
    sb zero, 0x0(v0)
    jal func_00126490
    addiu a0, s4, 0x64
    sb zero, 0x1(v0)
    jal func_00124B60
    daddu a0, s4, zero
    lw s2, 0x0(s4)
    addiu v0, zero, 0x3F
    beql s2, v0, L0012EABC
    daddu a0, s4, zero
    addiu v0, zero, 0x13F
    beql s2, v0, L0012E934
    addiu a0, s4, 0x64
    addiu v0, zero, 0x13E
    beq s2, v0, L0012E930
    nop
    addiu v0, zero, 0x13D
    beq s2, v0, L0012E930
    nop
    addiu v0, zero, 0x121
    beq s2, v0, L0012E930
    nop
    addiu v0, zero, 0x122
    beq s2, v0, L0012E930
    nop
    addiu v0, zero, 0x119
    beq s2, v0, L0012E930
    nop
    addiu v0, zero, 0x3D
    beq s2, v0, L0012E930
    nop
    b L0012EC08
    addiu a0, sp, 0x128
L0012E930:
    addiu a0, s4, 0x64
L0012E934:
    jal func_00126490
    nop
    lw s1, 0x4(v0)
    jal func_00126490
    addiu a0, s4, 0x64
    lbu s0, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s1, v0, L0012E96C
    daddu a0, s4, zero
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s4, zero
L0012E96C:
    jal func_00126AE0
    nop
    addiu a0, sp, 0xB8
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s2, v0, L0012EAA0
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s2, v0, L0012EA9C
    nop
    addiu v0, zero, 0x13D
    beq s2, v0, L0012EA9C
    nop
    addiu v0, zero, 0x121
    beq s2, v0, L0012EA9C
    nop
    addiu v0, zero, 0x122
    beq s2, v0, L0012EA9C
    nop
    addiu v0, zero, 0x3D
    beq s2, v0, L0012EA2C
    nop
    addiu v0, zero, 0x119
    beq s2, v0, L0012E9E0
    nop
    b L0012EC04
    nop
L0012E9E0:
    beql s0, zero, L0012E9FC
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L0012E9FC:
    bnel s1, v0, L0012EA18
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L0012EC04
    nop
L0012EA18:
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L0012EC04
    nop
L0012EA2C:
    beql s0, zero, L0012EA48
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L0012EA48:
    bnel s1, v0, L0012EA64
    lw a0, 0x4(s4)
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L0012EC04
    nop
L0012EA64:
    jal func_00137050
    nop
    lw a0, 0x4(s4)
    jal func_00137030
    daddu s0, v0, zero
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    daddu a3, s0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012EC04
    nop
L0012EA9C:
    addiu v0, zero, -0x2
L0012EAA0:
    daddu a1, s2, zero
    xor v0, s1, v0
    daddu a0, s4, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L0012EC04
    nop
L0012EABC:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s2, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s1, v0, zero
    addiu a0, sp, 0xB0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s1, v0, L0012EB44
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s1, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L0012EB44:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    daddu s5, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0xA8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    addiu a0, sp, 0xA0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s1, v0, L0012EBC8
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L0012EBC8:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    subu a3, v0, s0
    daddu a1, s0, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s4)
    subu v0, s5, s2
    daddu a1, s2, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s4)
L0012EC04:
    addiu a0, sp, 0x128
L0012EC08:
    jal func_00124910
    daddu a1, s4, zero
    lw v0, 0x0(s4)
    addiu a2, zero, 0x29
    beql v0, a2, L0012EC34
    addiu a0, sp, 0x98
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x98
L0012EC34:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x98
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137030
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s2, v0, zero
    jal func_00137520
    addiu a1, sp, 0x150
    lw a0, 0x4(s4)
    daddu s1, v0, zero
    addiu v1, zero, 0x14
    addiu v0, zero, 0x1
    addiu a1, sp, 0x118
    sb v1, 0x11C(sp)
    sw v0, 0x118(sp)
    sb s1, 0x11D(sp)
    sb zero, 0x11E(sp)
    jal func_00138220
    sb zero, 0x11F(sp)
    lw a0, 0x4(s4)
    jal func_00137520
    addiu a1, sp, 0x148
    lw a0, 0x4(s4)
    addiu a2, zero, 0x14
    addiu v1, zero, 0x1
    addiu a1, sp, 0x110
    sb a2, 0x114(sp)
    sb v0, 0x115(sp)
    sw v1, 0x110(sp)
    sb zero, 0x116(sp)
    jal func_00138220
    sb zero, 0x117(sp)
    lw a1, 0x4(s4)
    lui a2, 0x7B
    addiu a0, sp, 0x120
    addiu a2, a2, -0x49C0
    jal func_001386C0
    addiu a3, zero, -0x1
    lw a0, 0x4(s4)
    jal func_00137520
    addiu a1, sp, 0x120
    lw a0, 0x4(s4)
    addiu a2, zero, 0x14
    addiu v1, zero, 0x1
    addiu a1, sp, 0x108
    sb a2, 0x10C(sp)
    sb v0, 0x10D(sp)
    sw v1, 0x108(sp)
    sb zero, 0x10E(sp)
    jal func_00138220
    sb zero, 0x10F(sp)
    lw a0, 0x4(s4)
    addiu v0, zero, 0x33
    addiu a1, sp, 0x100
    lw v1, 0x64(a0)
    sb v0, 0x104(sp)
    addiu s7, v1, -0x1
    sb s2, 0x105(sp)
    sw zero, 0x100(sp)
    sb s1, 0x106(sp)
    jal func_00138220
    sb zero, 0x107(sp)
    lw a0, 0x4(s4)
    addiu v0, zero, 0x34
    addiu a1, sp, 0xF8
    lw v1, 0x64(a0)
    sb v0, 0xFC(sp)
    addiu s0, v1, -0x1
    sb s2, 0xFD(sp)
    sb s1, 0xFE(sp)
    sw zero, 0xF8(sp)
    jal func_00138220
    sb zero, 0xFF(sp)
    lw v0, 0x4(s4)
    lw s5, 0x28(v0)
    addiu s2, v0, 0xAC
    lw s6, 0x34(v0)
    lw v1, 0xB0(v0)
    lw v0, 0xB4(v0)
    sltu at, v1, v0
    bnel at, zero, L0012EDB8
    lw v1, 0x4(s2)
    sll s1, v1, 1
    beql s1, zero, L0012ED9C
    addiu s1, zero, 0x4
L0012ED9C:
    lw a0, 0x0(s2)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s1, 2
    sw v0, 0x0(s2)
    sw s1, 0x8(s2)
    lw v1, 0x4(s2)
L0012EDB8:
    addiu v0, v1, 0x1
    sw v0, 0x4(s2)
    sll v1, v1, 2
    lw v0, 0x0(s2)
    addu v1, v0, v1
    beql v1, zero, L0012EDE0
    lw v0, 0x4(s4)
    lw v0, -0x7504(gp)
    sw v0, 0x0(v1)
    lw v0, 0x4(s4)
L0012EDE0:
    lw v1, 0xBC(v0)
    addiu s2, v0, 0xB8
    lw v0, 0xC0(v0)
    sltu at, v1, v0
    bnel at, zero, L0012EE20
    lw v1, 0x4(s2)
    sll s1, v1, 1
    beql s1, zero, L0012EE04
    addiu s1, zero, 0x4
L0012EE04:
    lw a0, 0x0(s2)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s1, 2
    sw v0, 0x0(s2)
    sw s1, 0x8(s2)
    lw v1, 0x4(s2)
L0012EE20:
    addiu v0, v1, 0x1
    sw v0, 0x4(s2)
    sll v1, v1, 2
    lw v0, 0x0(s2)
    addu v1, v0, v1
    beql v1, zero, L0012EE48
    lw a0, 0x4(s4)
    lw v0, -0x7500(gp)
    sw v0, 0x0(v1)
    lw a0, 0x4(s4)
L0012EE48:
    lw a1, 0x1C(s4)
    lbu a2, 0x58(s4)
    jal func_00138130
    daddu a3, zero, zero
    lw v0, 0x0(s4)
    addiu v1, zero, 0x127
    beql v0, v1, L0012F27C
    daddu a0, s4, zero
    addiu v1, zero, 0x125
    beql v0, v1, L0012F26C
    daddu a0, s4, zero
    addiu v1, zero, 0x7B
    beql v0, v1, L0012F22C
    lw a0, 0x4(s4)
    addiu v1, zero, 0x133
    beql v0, v1, L0012F21C
    daddu a0, s4, zero
    addiu v1, zero, 0x11D
    beql v0, v1, L0012F20C
    daddu a0, s4, zero
    addiu v1, zero, 0x123
    beql v0, v1, L0012F164
    lw v0, 0x4(s4)
    addiu v1, zero, 0x113
    beql v0, v1, L0012F0BC
    lw v0, 0x4(s4)
    addiu v1, zero, 0x124
    beql v0, v1, L0012EFB4
    addiu v1, zero, 0x11E
    addiu v1, zero, 0x11E
    beq v0, v1, L0012EFB0
    nop
    addiu v1, zero, 0x11B
    beql v0, v1, L0012EFA0
    daddu a0, s4, zero
    addiu v1, zero, 0x10C
    beql v0, v1, L0012EF90
    daddu a0, s4, zero
    addiu v1, zero, 0x117
    beql v0, v1, L0012EF80
    daddu a0, s4, zero
    addiu v1, zero, 0x114
    beql v0, v1, L0012EF70
    daddu a0, s4, zero
    addiu v1, zero, 0x115
    beql v0, v1, L0012EF60
    daddu a0, s4, zero
    addiu v1, zero, 0x112
    beql v0, v1, L0012EF50
    daddu a0, s4, zero
    addiu v1, zero, 0x110
    beql v0, v1, L0012EF40
    daddu a0, s4, zero
    addiu v1, zero, 0x3B
    beql v0, v1, L0012EF30
    daddu a0, s4, zero
    b L0012F2B8
    daddu a0, s4, zero
L0012EF30:
    jal func_00126AE0
    nop
    b L0012F2CC
    lw a0, 0x4(s4)
L0012EF40:
    jal func_00131080
    nop
    b L0012F2C8
    nop
L0012EF50:
    jal func_00130860
    nop
    b L0012F2C8
    nop
L0012EF60:
    jal func_00130030
    nop
    b L0012F2C8
    nop
L0012EF70:
    jal func_0012F470
    nop
    b L0012F2C8
    nop
L0012EF80:
    jal func_0012E630
    nop
    b L0012F2C8
    nop
L0012EF90:
    jal func_0012DDA0
    nop
    b L0012F2C8
    nop
L0012EFA0:
    jal func_0012D880
    nop
    b L0012F2C8
    nop
L0012EFB0:
    addiu v1, zero, 0x11E
L0012EFB4:
    bnel v0, v1, L0012EFC4
    lw v0, 0x4(s4)
    b L0012EFD0
    addiu s2, zero, 0x13
L0012EFC4:
    addiu v1, zero, 0x1
    addiu s2, zero, 0x31
    sb v1, 0x21(v0)
L0012EFD0:
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00125320
    daddu a0, s4, zero
    bnel v0, zero, L0012F060
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s4)
    addiu s1, v0, 0x1
    jal func_00128410
    daddu a0, s4, zero
    addiu v0, zero, 0x13
    bnel s2, v0, L0012F030
    lw v0, 0x4(s4)
    lw a0, 0x4(s4)
    lw a2, 0xC8(a0)
    blez a2, L0012F02C
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0012F02C:
    lw v0, 0x4(s4)
L0012F030:
    sw s1, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a1, s2, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012F2C8
    nop
L0012F060:
    bnel s2, v0, L0012F090
    lw v0, 0x4(s4)
    lw a0, 0x4(s4)
    lw a2, 0xC8(a0)
    blez a2, L0012F08C
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0012F08C:
    lw v0, 0x4(s4)
L0012F090:
    addiu v1, zero, -0x1
    daddu a1, s2, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s4)
    jal func_00126930
    daddu t1, zero, zero
    b L0012F2C8
    nop
L0012F0BC:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L0012F0E0
    lw v0, 0x4(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s4)
L0012F0E0:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L0012F120
    lw a0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s4)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L0012F120:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    sw v0, 0x15C(sp)
    addiu a1, sp, 0x15C
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s4, zero
    b L0012F2C8
    nop
L0012F164:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L0012F188
    lw v0, 0x4(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s4)
L0012F188:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L0012F1C8
    lw a0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw a2, 0x0(v0)
    addiu a1, zero, 0x39
    lw a0, 0x4(s4)
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L0012F1C8:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    sw v0, 0x158(sp)
    addiu a1, sp, 0x158
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s4, zero
    b L0012F2C8
    nop
L0012F20C:
    jal func_0012AAD0
    nop
    b L0012F2C8
    nop
L0012F21C:
    jal func_0012A4A0
    nop
    b L0012F2C8
    nop
L0012F22C:
    jal func_00137200
    nop
    daddu s1, v0, zero
    jal func_00126AE0
    daddu a0, s4, zero
    jal SQCompiler_Statement
    daddu a0, s4, zero
    addiu a0, sp, 0x90
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s4)
    jal func_00137210
    daddu a1, s1, zero
    b L0012F2C8
    nop
L0012F26C:
    jal func_00129260
    nop
    b L0012F2C8
    nop
L0012F27C:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s4, zero
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    addiu a1, zero, 0x3A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012F2C8
    nop
L0012F2B8:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s4)
L0012F2C8:
    lw a0, 0x4(s4)
L0012F2CC:
    jal func_00124960
    nop
    lw a0, 0x4(s4)
    addiu v0, zero, 0x18
    addiu a1, sp, 0xF0
    lw v1, 0x64(a0)
    sb v0, 0xF4(sp)
    addiu v0, v1, -0x1
    sb zero, 0xF5(sp)
    subu v0, s7, v0
    sb zero, 0xF6(sp)
    addiu v0, v0, -0x1
    sb zero, 0xF7(sp)
    jal func_00138220
    sw v0, 0xF0(sp)
    lw a0, 0x4(s4)
    daddu a1, s0, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s0
    lw a0, 0x4(s4)
    addiu a1, s0, 0x1
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s0
    jal func_00137200
    lw a0, 0x4(s4)
    beql s3, v0, L0012F360
    lw s1, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00137210
    daddu a1, s3, zero
    lw s1, 0x4(s4)
L0012F360:
    lw v1, 0x34(s1)
    lw a0, 0x28(s1)
    subu s3, v1, s6
    blez s3, L0012F3C0
    subu s2, a0, s5
    b L0012F3B8
    nop
L0012F37C:
    addiu v0, s0, -0x1
    lw a1, 0x30(s1)
    daddu a0, s1, zero
    lw v1, 0x34(s1)
    daddu a2, zero, zero
    sll a3, a3, 2
    daddu t0, zero, zero
    addu a1, a1, a3
    daddu t1, zero, zero
    lw a1, -0x4(a1)
    addiu v1, v1, -0x1
    sw v1, 0x34(s1)
    jal func_00136C80
    subu a3, v0, a1
    addiu s3, s3, -0x1
L0012F3B8:
    bgtzl s3, L0012F37C
    lw a3, 0x34(s1)
L0012F3C0:
    blezl s2, L0012F41C
    lw a0, 0x4(s4)
    b L0012F410
    lw s0, 0x4(s4)
L0012F3D0:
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
    addiu s2, s2, -0x1
L0012F410:
    bgtzl s2, L0012F3D0
    lw a1, 0x28(s0)
    lw a0, 0x4(s4)
L0012F41C:
    lw v1, 0xB0(a0)
    addiu v1, v1, -0x1
    sw v1, 0xB0(a0)
    lw a0, 0x4(s4)
    lw v1, 0xBC(a0)
    addiu v1, v1, -0x1
    sw v1, 0xBC(a0)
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
    addiu sp, sp, 0x160
}
#pragma schedule on

