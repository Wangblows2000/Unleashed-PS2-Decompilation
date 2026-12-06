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
extern "C" void func_0012D7A0(void);
extern "C" void func_0012D7C0(void);
extern "C" void func_0012D850(void);
extern "C" void func_0012D870(void);
extern "C" void func_0012D880(void);
extern "C" void func_0012DDA0(void);
extern "C" void func_0012E630(void);
extern "C" void func_00130030(void);
extern "C" void func_00130860(void);
extern "C" void func_00131080(void);
extern "C" void func_00136C80(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00137520(void);
extern "C" void func_00138130(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
extern "C" void __dla__FPv_thunk(void);
#pragma schedule off
extern "C" asm void func_0012F470(void) {
    addiu sp, sp, -0x120
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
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
    sw v0, 0x0(s4)
    jal func_00137200
    lw a0, 0x4(s4)
    daddu s7, v0, zero
    addiu a2, zero, 0x28
    lw v0, 0x0(s4)
    beql v0, a2, L0012F4DC
    addiu a0, sp, 0xF0
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xF0
L0012F4DC:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xF0
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v1, 0x0(s4)
    addiu v0, zero, 0x11B
    bnel v1, v0, L0012F5EC
    addiu v0, zero, 0x3B
L0012F508:
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xE0
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0xE8
    jal func_0012D7A0
    addiu a1, sp, 0xE0
    lw v1, 0x0(s4)
    addiu v0, zero, 0x3D
    bnel v1, v0, L0012F598
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xD8
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    beql v0, s0, L0012F5C0
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    daddu a3, s0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012F5BC
    nop
L0012F598:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    addiu a1, zero, 0x14
    addiu a3, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0012F5BC:
    lw a0, 0x4(s4)
L0012F5C0:
    jal func_00137050
    nop
    lw a0, 0x4(s4)
    jal func_00137520
    addiu a1, sp, 0xE8
    lw v1, 0x0(s4)
    addiu v0, zero, 0x2C
    beq v1, v0, L0012F508
    nop
    b L0012F640
    lw v0, 0x0(s4)
L0012F5EC:
    beq v1, v0, L0012F63C
    nop
    addiu a0, sp, 0xD0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    b L0012F628
    lw v1, 0x0(s4)
L0012F60C:
    jal func_00137050
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00128410
    daddu a0, s4, zero
    lw v1, 0x0(s4)
L0012F628:
    addiu v0, zero, 0x2C
    beq v1, v0, L0012F60C
    nop
    jal func_00137050
    lw a0, 0x4(s4)
L0012F63C:
    lw v0, 0x0(s4)
L0012F640:
    addiu a2, zero, 0x3B
    beql v0, a2, L0012F660
    addiu a0, sp, 0xC8
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xC8
L0012F660:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xC8
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v1, 0x4(s4)
    addiu v0, zero, 0x3B
    addiu s3, zero, -0x1
    sb zero, 0xCC(v1)
    lw a0, 0x4(s4)
    lw v1, 0x0(s4)
    lw a0, 0x64(a0)
    beq v1, v0, L0012F718
    addiu fp, a0, -0x1
    addiu a0, sp, 0xC0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    b L0012F6D4
    lw v1, 0x0(s4)
L0012F6B8:
    jal func_00137050
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00128410
    daddu a0, s4, zero
    lw v1, 0x0(s4)
L0012F6D4:
    addiu v0, zero, 0x2C
    beq v1, v0, L0012F6B8
    nop
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    addiu v1, zero, 0x1A
    addiu a1, sp, 0x100
    sb v1, 0x104(sp)
    sb v0, 0x105(sp)
    sw zero, 0x100(sp)
    sb zero, 0x106(sp)
    jal func_00138220
    sb zero, 0x107(sp)
    lw v0, 0x4(s4)
    lw v0, 0x64(v0)
    addiu s3, v0, -0x1
L0012F718:
    lw v0, 0x0(s4)
    addiu a2, zero, 0x3B
    beql v0, a2, L0012F73C
    addiu a0, sp, 0xB8
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xB8
L0012F73C:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xB8
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v1, 0x4(s4)
    addiu v0, zero, 0x29
    sb zero, 0xCC(v1)
    lw a0, 0x4(s4)
    lw v1, 0x0(s4)
    lw a0, 0x64(a0)
    addiu a0, a0, -0x1
    beq v1, v0, L0012F7C4
    addiu s6, a0, 0x1
    addiu a0, sp, 0xB0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    b L0012F7B0
    lw v1, 0x0(s4)
L0012F794:
    jal func_00137050
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00128410
    daddu a0, s4, zero
    lw v1, 0x0(s4)
L0012F7B0:
    addiu v0, zero, 0x2C
    beq v1, v0, L0012F794
    nop
    jal func_00137050
    lw a0, 0x4(s4)
L0012F7C4:
    lw v0, 0x0(s4)
    addiu a2, zero, 0x29
    beql v0, a2, L0012F7E8
    addiu a0, sp, 0xA8
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xA8
L0012F7E8:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xA8
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v0, 0x4(s4)
    sw zero, 0x108(sp)
    sw zero, 0x10C(sp)
    sb zero, 0xCC(v0)
    lw v0, 0x4(s4)
    lw v0, 0x64(v0)
    addiu v0, v0, -0x1
    subu v0, v0, s6
    addiu s1, v0, 0x1
    blez s1, L0012F8F8
    sw zero, 0x110(sp)
    b L0012F8C4
    daddu s2, zero, zero
L0012F838:
    addu v0, s6, s2
    sll a1, v0, 3
    lw v1, 0x10C(sp)
    lw v0, 0x110(sp)
    lw a0, 0x60(a0)
    sltu at, v1, v0
    bnez at, L0012F87C
    addu s0, a0, a1
    sll s5, v1, 1
    beql s5, zero, L0012F864
    addiu s5, zero, 0x4
L0012F864:
    lw a0, 0x108(sp)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s5, 3
    sw v0, 0x108(sp)
    sw s5, 0x110(sp)
L0012F87C:
    lw v1, 0x10C(sp)
    lw v0, 0x108(sp)
    addiu a0, v1, 0x1
    sll v1, v1, 3
    addu v1, v0, v1
    beqz v1, L0012F8C0
    sw a0, 0x10C(sp)
    lw v0, 0x0(s0)
    sw v0, 0x0(v1)
    lbu v0, 0x4(s0)
    sb v0, 0x4(v1)
    lbu v0, 0x5(s0)
    sb v0, 0x5(v1)
    lbu v0, 0x6(s0)
    sb v0, 0x6(v1)
    lbu v0, 0x7(s0)
    sb v0, 0x7(v1)
L0012F8C0:
    addiu s2, s2, 0x1
L0012F8C4:
    slt v0, s2, s1
    bnel v0, zero, L0012F838
    lw a0, 0x4(s4)
    lw v1, 0x4(s4)
    b L0012F8EC
    daddu a0, zero, zero
L0012F8DC:
    lw v0, 0x64(v1)
    addiu a0, a0, 0x1
    addiu v0, v0, -0x1
    sw v0, 0x64(v1)
L0012F8EC:
    slt v0, a0, s1
    bnez v0, L0012F8DC
    nop
L0012F8F8:
    lw v0, 0x4(s4)
    lw s5, 0x28(v0)
    addiu s2, v0, 0xAC
    lw s6, 0x34(v0)
    lw v1, 0xB0(v0)
    lw v0, 0xB4(v0)
    sltu at, v1, v0
    bnel at, zero, L0012F944
    lw v1, 0x4(s2)
    sll s0, v1, 1
    beql s0, zero, L0012F928
    addiu s0, zero, 0x4
L0012F928:
    lw a0, 0x0(s2)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s0, 2
    sw v0, 0x0(s2)
    sw s0, 0x8(s2)
    lw v1, 0x4(s2)
L0012F944:
    addiu v0, v1, 0x1
    sw v0, 0x4(s2)
    sll v1, v1, 2
    lw v0, 0x0(s2)
    addu v1, v0, v1
    beql v1, zero, L0012F96C
    lw v0, 0x4(s4)
    lw v0, -0x74FC(gp)
    sw v0, 0x0(v1)
    lw v0, 0x4(s4)
L0012F96C:
    lw v1, 0xBC(v0)
    addiu s2, v0, 0xB8
    lw v0, 0xC0(v0)
    sltu at, v1, v0
    bnel at, zero, L0012F9AC
    lw v1, 0x4(s2)
    sll s0, v1, 1
    beql s0, zero, L0012F990
    addiu s0, zero, 0x4
L0012F990:
    lw a0, 0x0(s2)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s0, 2
    sw v0, 0x0(s2)
    sw s0, 0x8(s2)
    lw v1, 0x4(s2)
L0012F9AC:
    addiu v0, v1, 0x1
    sw v0, 0x4(s2)
    sll v1, v1, 2
    lw v0, 0x0(s2)
    addu v1, v0, v1
    beql v1, zero, L0012F9D4
    lw a0, 0x4(s4)
    lw v0, -0x74F8(gp)
    sw v0, 0x0(v1)
    lw a0, 0x4(s4)
L0012F9D4:
    lw a1, 0x1C(s4)
    lbu a2, 0x58(s4)
    jal func_00138130
    daddu a3, zero, zero
    lw v0, 0x0(s4)
    addiu v1, zero, 0x127
    beql v0, v1, L0012FE08
    daddu a0, s4, zero
    addiu v1, zero, 0x125
    beql v0, v1, L0012FDF8
    daddu a0, s4, zero
    addiu v1, zero, 0x7B
    beql v0, v1, L0012FDB8
    lw a0, 0x4(s4)
    addiu v1, zero, 0x133
    beql v0, v1, L0012FDA8
    daddu a0, s4, zero
    addiu v1, zero, 0x11D
    beql v0, v1, L0012FD98
    daddu a0, s4, zero
    addiu v1, zero, 0x123
    beql v0, v1, L0012FCF0
    lw v0, 0x4(s4)
    addiu v1, zero, 0x113
    beql v0, v1, L0012FC48
    lw v0, 0x4(s4)
    addiu v1, zero, 0x124
    beql v0, v1, L0012FB40
    addiu v1, zero, 0x11E
    addiu v1, zero, 0x11E
    beq v0, v1, L0012FB3C
    nop
    addiu v1, zero, 0x11B
    beql v0, v1, L0012FB2C
    daddu a0, s4, zero
    addiu v1, zero, 0x10C
    beql v0, v1, L0012FB1C
    daddu a0, s4, zero
    addiu v1, zero, 0x117
    beql v0, v1, L0012FB0C
    daddu a0, s4, zero
    addiu v1, zero, 0x114
    beql v0, v1, L0012FAFC
    daddu a0, s4, zero
    addiu v1, zero, 0x115
    beql v0, v1, L0012FAEC
    daddu a0, s4, zero
    addiu v1, zero, 0x112
    beql v0, v1, L0012FADC
    daddu a0, s4, zero
    addiu v1, zero, 0x110
    beql v0, v1, L0012FACC
    daddu a0, s4, zero
    addiu v1, zero, 0x3B
    beql v0, v1, L0012FABC
    daddu a0, s4, zero
    b L0012FE44
    daddu a0, s4, zero
L0012FABC:
    jal func_00126AE0
    nop
    b L0012FE58
    lw a0, 0x4(s4)
L0012FACC:
    jal func_00131080
    nop
    b L0012FE54
    nop
L0012FADC:
    jal func_00130860
    nop
    b L0012FE54
    nop
L0012FAEC:
    jal func_00130030
    nop
    b L0012FE54
    nop
L0012FAFC:
    jal func_0012F470
    nop
    b L0012FE54
    nop
L0012FB0C:
    jal func_0012E630
    nop
    b L0012FE54
    nop
L0012FB1C:
    jal func_0012DDA0
    nop
    b L0012FE54
    nop
L0012FB2C:
    jal func_0012D880
    nop
    b L0012FE54
    nop
L0012FB3C:
    addiu v1, zero, 0x11E
L0012FB40:
    bnel v0, v1, L0012FB50
    lw v0, 0x4(s4)
    b L0012FB5C
    addiu s2, zero, 0x13
L0012FB50:
    addiu v1, zero, 0x1
    addiu s2, zero, 0x31
    sb v1, 0x21(v0)
L0012FB5C:
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00125320
    daddu a0, s4, zero
    bnel v0, zero, L0012FBEC
    addiu v0, zero, 0x13
    jal func_00124970
    lw a0, 0x4(s4)
    addiu s0, v0, 0x1
    jal func_00128410
    daddu a0, s4, zero
    addiu v0, zero, 0x13
    bnel s2, v0, L0012FBBC
    lw v0, 0x4(s4)
    lw a0, 0x4(s4)
    lw a2, 0xC8(a0)
    blez a2, L0012FBB8
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0012FBB8:
    lw v0, 0x4(s4)
L0012FBBC:
    sw s0, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a1, s2, zero
    daddu a3, v0, zero
    addiu a2, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012FE54
    nop
L0012FBEC:
    bnel s2, v0, L0012FC1C
    lw v0, 0x4(s4)
    lw a0, 0x4(s4)
    lw a2, 0xC8(a0)
    blez a2, L0012FC18
    nop
    addiu a1, zero, 0x39
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0012FC18:
    lw v0, 0x4(s4)
L0012FC1C:
    addiu v1, zero, -0x1
    daddu a1, s2, zero
    addiu a2, zero, 0xFF
    daddu a3, zero, zero
    daddu t0, zero, zero
    sw v1, 0x0(v0)
    lw a0, 0x4(s4)
    jal func_00126930
    daddu t1, zero, zero
    b L0012FE54
    nop
L0012FC48:
    jal func_0012D870
    addiu a0, v0, 0xAC
    bnel v0, zero, L0012FC6C
    lw v0, 0x4(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw v0, 0x4(s4)
L0012FC6C:
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v0, 0x0(v0)
    blezl v0, L0012FCAC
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
L0012FCAC:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    sw v0, 0x11C(sp)
    addiu a1, sp, 0x11C
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0x24
    jal func_00126AE0
    daddu a0, s4, zero
    b L0012FE54
    nop
L0012FCF0:
    jal func_0012D870
    addiu a0, v0, 0xB8
    bnel v0, zero, L0012FD14
    lw v0, 0x4(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw v0, 0x4(s4)
L0012FD14:
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v0, 0x0(v0)
    blezl v0, L0012FD54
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
L0012FD54:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    addiu a3, zero, -0x4D2
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    sw v0, 0x118(sp)
    addiu a1, sp, 0x118
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0x30
    jal func_00126AE0
    daddu a0, s4, zero
    b L0012FE54
    nop
L0012FD98:
    jal func_0012AAD0
    nop
    b L0012FE54
    nop
L0012FDA8:
    jal func_0012A4A0
    nop
    b L0012FE54
    nop
L0012FDB8:
    jal func_00137200
    nop
    daddu s0, v0, zero
    jal func_00126AE0
    daddu a0, s4, zero
    jal SQCompiler_Statement
    daddu a0, s4, zero
    addiu a0, sp, 0xA0
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    lw a0, 0x4(s4)
    jal func_00137210
    daddu a1, s0, zero
    b L0012FE54
    nop
L0012FDF8:
    jal func_00129260
    nop
    b L0012FE54
    nop
L0012FE08:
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
    b L0012FE54
    nop
L0012FE44:
    jal func_00128410
    nop
    jal func_00137050
    lw a0, 0x4(s4)
L0012FE54:
    lw a0, 0x4(s4)
L0012FE58:
    jal func_00124960
    nop
    lw v0, 0x4(s4)
    lw v0, 0x64(v0)
    blez s1, L0012FE98
    addiu s0, v0, -0x1
    b L0012FE8C
    daddu s2, zero, zero
L0012FE78:
    sll v1, s2, 3
    lw a0, 0x4(s4)
    jal func_00138220
    addu a1, v0, v1
    addiu s2, s2, 0x1
L0012FE8C:
    slt v0, s2, s1
    bnel v0, zero, L0012FE78
    lw v0, 0x108(sp)
L0012FE98:
    lw a0, 0x4(s4)
    addiu v0, zero, 0x18
    addiu a1, sp, 0xF8
    lw v1, 0x64(a0)
    sb v0, 0xFC(sp)
    addiu v0, v1, -0x1
    sb zero, 0xFD(sp)
    subu v0, fp, v0
    sb zero, 0xFE(sp)
    addiu v0, v0, -0x1
    sb zero, 0xFF(sp)
    jal func_00138220
    sw v0, 0xF8(sp)
    blezl s3, L0012FEF4
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a1, s3, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s3
    lw a0, 0x4(s4)
L0012FEF4:
    jal func_00137200
    nop
    beql s7, v0, L0012FF14
    lw s1, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00137210
    daddu a1, s7, zero
    lw s1, 0x4(s4)
L0012FF14:
    lw v1, 0x34(s1)
    lw a0, 0x28(s1)
    subu s3, v1, s6
    blez s3, L0012FF70
    subu s2, a0, s5
    b L0012FF68
    nop
L0012FF30:
    daddu a0, s1, zero
    lw v1, 0x30(s1)
    daddu a2, zero, zero
    lw v0, 0x34(s1)
    daddu t0, zero, zero
    sll a1, a1, 2
    daddu t1, zero, zero
    addu v1, v1, a1
    lw a1, -0x4(v1)
    addiu v0, v0, -0x1
    sw v0, 0x34(s1)
    jal func_00136C80
    subu a3, s0, a1
    addiu s3, s3, -0x1
L0012FF68:
    bgtzl s3, L0012FF30
    lw a1, 0x34(s1)
L0012FF70:
    blezl s2, L0012FFCC
    lw a1, 0x4(s4)
    b L0012FFC0
    lw s0, 0x4(s4)
L0012FF80:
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
L0012FFC0:
    bgtzl s2, L0012FF80
    lw a1, 0x28(s0)
    lw a1, 0x4(s4)
L0012FFCC:
    lw v1, 0x110(sp)
    lw a0, 0xB0(a1)
    addiu a0, a0, -0x1
    sw a0, 0xB0(a1)
    lw a1, 0x4(s4)
    lw a0, 0xBC(a1)
    addiu a0, a0, -0x1
    beqz v1, L0012FFFC
    sw a0, 0xBC(a1)
    lw a0, 0x108(sp)
    jal __dla__FPv_thunk
    sll a1, v1, 3
L0012FFFC:
    ld ra, 0x90(sp)
    lq fp, 0x80(sp)
    lq s7, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x120
}
#pragma schedule on

