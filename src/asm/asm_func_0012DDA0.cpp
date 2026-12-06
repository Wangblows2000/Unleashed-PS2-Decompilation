/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_00124910(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00124980(void);
extern "C" void func_00124AC0(void);
extern "C" void func_00124B60(void);
extern "C" void func_00125290(void);
extern "C" void func_00125370(void);
extern "C" void func_00126490(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00128410(void);
extern "C" void func_0012B1A0(void);
extern "C" void SQCompiler_OptionalSemicolon(void);
extern "C" void func_00136C80(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_00137200(void);
extern "C" void func_00137210(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_0012DDA0(void) {
    addiu sp, sp, -0x110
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
    beq v0, a2, L0012DDF0
    sw v0, 0x0(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
L0012DDF0:
    jal func_00118E10
    addiu a0, sp, 0xE8
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xE8
    jal func_001162C0
    addiu a1, zero, -0x1
    addiu a0, sp, 0xE0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    b L0012DE40
    lw v1, 0x0(s4)
L0012DE24:
    jal func_00137050
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00128410
    daddu a0, s4, zero
    lw v1, 0x0(s4)
L0012DE40:
    addiu v0, zero, 0x2C
    beq v1, v0, L0012DE24
    nop
    addiu a2, zero, 0x29
    beql v1, a2, L0012DE6C
    addiu a0, sp, 0xD8
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xD8
L0012DE6C:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xD8
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v0, 0x0(s4)
    addiu a2, zero, 0x7B
    beql v0, a2, L0012DEAC
    addiu a0, sp, 0xD0
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xD0
L0012DEAC:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xD0
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137030
    lw a0, 0x4(s4)
    daddu s6, v0, zero
    addiu s3, zero, -0x1
    lw v0, 0x4(s4)
    daddiu s5, zero, 0x1
    lw s7, 0x28(v0)
    addiu s1, v0, 0xAC
    lw v1, 0xB0(v0)
    lw v0, 0xB4(v0)
    sltu at, v1, v0
    bnez at, L0012DF20
    daddu s2, s3, zero
    sll s0, v1, 1
    beql s0, zero, L0012DF08
    addiu s0, zero, 0x4
L0012DF08:
    lw a0, 0x0(s1)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s0, 2
    sw v0, 0x0(s1)
    sw s0, 0x8(s1)
L0012DF20:
    lw v1, 0x4(s1)
    addiu v0, v1, 0x1
    sw v0, 0x4(s1)
    sll v1, v1, 2
    lw v0, 0x0(s1)
    addu v1, v0, v1
    beql v1, zero, L0012E454
    lw v1, 0x0(s4)
    lw v0, -0x7508(gp)
    b L0012E450
    sw v0, 0x0(v1)
L0012DF4C:
    bnel s5, zero, L0012DF98
    addiu a0, s4, 0x10
    lw a0, 0x4(s4)
    addiu v0, zero, 0x18
    addiu a1, sp, 0x100
    sb v0, 0x104(sp)
    sb zero, 0x105(sp)
    sw zero, 0x100(sp)
    sb zero, 0x106(sp)
    jal func_00138220
    sb zero, 0x107(sp)
    lw a0, 0x4(s4)
    daddu a1, s3, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu s2, v0, -0x1
    jal func_00136CC0
    subu a3, s2, s3
    addiu a0, s4, 0x10
L0012DF98:
    jal func_0013C050
    nop
    sw v0, 0x0(s4)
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
    lw s3, 0x0(s4)
    addiu v0, zero, 0x3F
    beql s3, v0, L0012E1C4
    daddu a0, s4, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L0012E03C
    addiu a0, s4, 0x64
    addiu v0, zero, 0x13E
    beq s3, v0, L0012E038
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L0012E038
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L0012E038
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L0012E038
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L0012E038
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L0012E038
    nop
    b L0012E310
    addiu a0, sp, 0x108
L0012E038:
    addiu a0, s4, 0x64
L0012E03C:
    jal func_00126490
    nop
    lw s1, 0x4(v0)
    jal func_00126490
    addiu a0, s4, 0x64
    lbu s0, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s1, v0, L0012E074
    daddu a0, s4, zero
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s4, zero
L0012E074:
    jal func_00126AE0
    nop
    addiu a0, sp, 0xC8
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L0012E1A8
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s3, v0, L0012E1A4
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L0012E1A4
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L0012E1A4
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L0012E1A4
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L0012E134
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L0012E0E8
    nop
    b L0012E30C
    nop
L0012E0E8:
    beql s0, zero, L0012E104
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L0012E104:
    bnel s1, v0, L0012E120
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L0012E30C
    nop
L0012E120:
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L0012E30C
    nop
L0012E134:
    beql s0, zero, L0012E150
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L0012E150:
    bnel s1, v0, L0012E16C
    lw a0, 0x4(s4)
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L0012E30C
    nop
L0012E16C:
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
    b L0012E30C
    nop
L0012E1A4:
    addiu v0, zero, -0x2
L0012E1A8:
    daddu a1, s3, zero
    xor v0, s1, v0
    daddu a0, s4, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L0012E30C
    nop
L0012E1C4:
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
    daddu s5, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s3, v0, zero
    addiu a0, sp, 0xC0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s3, v0, L0012E24C
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s3, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L0012E24C:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0xB8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s1, v0, zero
    addiu a0, sp, 0xB0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s3, v0, L0012E2D0
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L0012E2D0:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    subu a3, v0, s1
    daddu a1, s1, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s4)
    subu v0, s0, s5
    daddu a1, s5, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s4)
L0012E30C:
    addiu a0, sp, 0x108
L0012E310:
    jal func_00124910
    daddu a1, s4, zero
    lw v0, 0x0(s4)
    addiu a2, zero, 0x3A
    beql v0, a2, L0012E33C
    addiu a0, sp, 0xA8
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xA8
L0012E33C:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xA8
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    addiu v0, zero, 0xF
    addiu a1, sp, 0xF8
    sb v0, 0xFC(sp)
    sb s0, 0xFD(sp)
    sw s0, 0xF8(sp)
    sb s6, 0xFE(sp)
    jal func_00138220
    sb zero, 0xFF(sp)
    lw a0, 0x4(s4)
    addiu v0, zero, 0x1A
    addiu a1, sp, 0xF0
    sb v0, 0xF4(sp)
    sb s0, 0xF5(sp)
    sw zero, 0xF0(sp)
    sb zero, 0xF6(sp)
    jal func_00138220
    sb zero, 0xF7(sp)
    addiu v0, zero, -0x1
    beql s2, v0, L0012E3D8
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a1, s2, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s2
    lw a0, 0x4(s4)
L0012E3D8:
    lw v0, 0x64(a0)
    jal func_00137200
    addiu s3, v0, -0x1
    b L0012E418
    daddu s0, v0, zero
L0012E3EC:
    jal func_0012B1A0
    daddu a0, s4, zero
    lw v1, 0x18(s4)
    addiu v0, zero, 0x7D
    beql v1, v0, L0012E41C
    lw v1, 0x0(s4)
    addiu v0, zero, 0x3B
    beq v1, v0, L0012E418
    nop
    jal SQCompiler_OptionalSemicolon
    daddu a0, s4, zero
L0012E418:
    lw v1, 0x0(s4)
L0012E41C:
    addiu v0, zero, 0x7D
    beql v1, v0, L0012E444
    lw a0, 0x4(s4)
    addiu v0, zero, 0x12D
    beq v1, v0, L0012E440
    nop
    addiu v0, zero, 0x12C
    bne v1, v0, L0012E3EC
    nop
L0012E440:
    lw a0, 0x4(s4)
L0012E444:
    jal func_00137210
    daddu a1, s0, zero
    daddu s5, zero, zero
L0012E450:
    lw v1, 0x0(s4)
L0012E454:
    addiu v0, zero, 0x12C
    beq v1, v0, L0012DF4C
    nop
    addiu v0, zero, -0x1
    beql s3, v0, L0012E48C
    lw v1, 0x0(s4)
    lw a0, 0x4(s4)
    daddu a1, s3, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s3
    lw v1, 0x0(s4)
L0012E48C:
    addiu v0, zero, 0x12D
    bnel v1, v0, L0012E54C
    lw v0, 0x0(s4)
    jal func_0013C050
    addiu a0, s4, 0x10
    addiu a2, zero, 0x3A
    beq v0, a2, L0012E4BC
    sw v0, 0x0(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
L0012E4BC:
    jal func_00118E10
    addiu a0, sp, 0xA0
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xA0
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137200
    lw a0, 0x4(s4)
    b L0012E514
    daddu s0, v0, zero
L0012E4E8:
    jal func_0012B1A0
    daddu a0, s4, zero
    lw v1, 0x18(s4)
    addiu v0, zero, 0x7D
    beql v1, v0, L0012E518
    lw v1, 0x0(s4)
    addiu v0, zero, 0x3B
    beq v1, v0, L0012E514
    nop
    jal SQCompiler_OptionalSemicolon
    daddu a0, s4, zero
L0012E514:
    lw v1, 0x0(s4)
L0012E518:
    addiu v0, zero, 0x7D
    beql v1, v0, L0012E540
    lw a0, 0x4(s4)
    addiu v0, zero, 0x12D
    beq v1, v0, L0012E53C
    nop
    addiu v0, zero, 0x12C
    bne v1, v0, L0012E4E8
    nop
L0012E53C:
    lw a0, 0x4(s4)
L0012E540:
    jal func_00137210
    daddu a1, s0, zero
    lw v0, 0x0(s4)
L0012E54C:
    addiu a2, zero, 0x7D
    beql v0, a2, L0012E56C
    addiu a0, sp, 0x98
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x98
L0012E56C:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x98
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137050
    lw a0, 0x4(s4)
    lw s1, 0x4(s4)
    lw v1, 0x28(s1)
    subu s0, v1, s7
    blezl s0, L0012E5F8
    lw a0, 0x4(s4)
    b L0012E5EC
    nop
L0012E5AC:
    daddu a0, s1, zero
    lw v1, 0x24(s1)
    daddu a2, zero, zero
    lw v0, 0x28(s1)
    daddu t0, zero, zero
    sll a1, a1, 2
    daddu t1, zero, zero
    addu v1, v1, a1
    lw a1, -0x4(v1)
    addiu v0, v0, -0x1
    sw v0, 0x28(s1)
    lw v0, 0x64(s1)
    addiu v0, v0, -0x1
    jal func_00136C80
    subu a3, v0, a1
    addiu s0, s0, -0x1
L0012E5EC:
    bgtzl s0, L0012E5AC
    lw a1, 0x28(s1)
    lw a0, 0x4(s4)
L0012E5F8:
    lw v1, 0xB0(a0)
    addiu v1, v1, -0x1
    sw v1, 0xB0(a0)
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
    addiu sp, sp, 0x110
}
#pragma schedule on

