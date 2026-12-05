/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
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
extern "C" void func_001264B0(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_001283C0(void);
extern "C" void func_001283F0(void);
extern "C" void func_00128410(void);
extern "C" void func_00128830(void);
extern "C" void func_00128840(void);
extern "C" void func_00131CD0(void);
extern "C" void func_00132DE0(void);
extern "C" void func_00136A20(void);
extern "C" void func_00136AA0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_00137740(void);
extern "C" void func_001377A0(void);
extern "C" void func_00138220(void);
extern "C" void func_001386C0(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_00126B10(void) {
    addiu sp, sp, -0x230
    addiu v0, zero, 0x28
    sd ra, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s1, 0x0(a0)
    beq s1, v0, L001282F8
    daddu s0, a0, zero
    addiu v0, zero, 0x106
    beq s1, v0, L00128288
    nop
    addiu v0, zero, 0x107
    beql s1, v0, L001281D8
    addiu a0, sp, 0xA8
    addiu v0, zero, 0x12F
    beql s1, v0, L00128104
    addiu a0, sp, 0xB8
    addiu v0, zero, 0x130
    beq s1, v0, L00128100
    nop
    addiu v0, zero, 0x11C
    beq s1, v0, L001280B4
    nop
    addiu v0, zero, 0x12A
    beq s1, v0, L00128068
    nop
    addiu v0, zero, 0x11F
    beq s1, v0, L0012801C
    nop
    addiu v0, zero, 0x7E
    beq s1, v0, L00127FD0
    nop
    addiu v0, zero, 0x21
    beq s1, v0, L00127F84
    nop
    addiu v0, zero, 0x2D
    beq s1, v0, L00127F38
    nop
    addiu v0, zero, 0x133
    beql s1, v0, L00127E24
    addiu a0, s0, 0x10
    addiu v0, zero, 0x11D
    beq s1, v0, L00127DB8
    nop
    addiu v0, zero, 0x7B
    beql s1, v0, L00127B10
    lw a0, 0x4(s0)
    addiu v0, zero, 0x5B
    beql s1, v0, L001276C0
    lw a0, 0x4(s0)
    addiu v0, zero, 0x13C
    beql s1, v0, L0012767C
    lw a0, 0x4(s0)
    addiu v0, zero, 0x13B
    beq s1, v0, L00127678
    nop
    addiu v0, zero, 0x105
    beql s1, v0, L00127638
    lw a0, 0x4(s0)
    addiu v0, zero, 0x104
    beql s1, v0, L001275A0
    lw s1, 0x2C(s0)
    addiu v0, zero, 0x116
    beql s1, v0, L00127560
    lw a0, 0x4(s0)
    addiu v0, zero, 0x12B
    beql s1, v0, L00127508
    lw a0, 0x4(s0)
    addiu v0, zero, 0x131
    beql s1, v0, L001274C4
    addiu a0, s0, 0x10
    addiu v0, zero, 0x12E
    beql s1, v0, L00127174
    lw a0, 0x68(s0)
    addiu v0, zero, 0x136
    beq s1, v0, L00127170
    nop
    addiu v0, zero, 0x102
    beq s1, v0, L00127170
    nop
    addiu v0, zero, 0x13A
    beql s1, v0, L00126D38
    addiu a0, s0, 0x10
    addiu v0, zero, 0x139
    beql s1, v0, L00126CF4
    addiu a0, s0, 0x10
    addiu v0, zero, 0x103
    beql s1, v0, L00126C90
    lw v0, 0x48(s0)
    b L00128388
    lui a1, 0x7B
L00126C90:
    addiu a0, sp, 0x220
    lw a1, 0x4(s0)
    lw a2, 0x28(s0)
    jal func_001386C0
    addiu a3, v0, -0x1
    lw a0, 0x4(s0)
    jal func_00136AA0
    addiu a1, sp, 0x220
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1
    addiu a1, sp, 0x1F0
    sb v1, 0x1F4(sp)
    sb v0, 0x1F5(sp)
    sw s1, 0x1F0(sp)
    sb zero, 0x1F6(sp)
    jal func_00138220
    sb zero, 0x1F7(sp)
    jal func_0013C050
    addiu a0, s0, 0x10
    b L00128390
    sw v0, 0x0(s0)
L00126CF4:
    jal func_0013C050
    nop
    sw v0, 0x0(s0)
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1C
    addiu a1, sp, 0x1E8
    sb v1, 0x1EC(sp)
    sb v0, 0x1ED(sp)
    sw zero, 0x1E8(sp)
    sb zero, 0x1EE(sp)
    jal func_00138220
    sb zero, 0x1EF(sp)
    b L00128394
    addiu v0, zero, -0x1
L00126D38:
    jal func_0013C050
    nop
    addiu a2, zero, 0x5B
    beq v0, a2, L00126D5C
    sw v0, 0x0(s0)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
L00126D5C:
    jal func_00118E10
    addiu a0, sp, 0x170
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0x170
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00125290
    daddu a0, s0, zero
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x0(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x1(v0)
    jal func_00124B60
    daddu a0, s0, zero
    lw s3, 0x0(s0)
    addiu v0, zero, 0x3F
    beql s3, v0, L00126F98
    daddu a0, s0, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L00126E10
    addiu a0, s0, 0x64
    addiu v0, zero, 0x13E
    beq s3, v0, L00126E0C
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L00126E0C
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L00126E0C
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L00126E0C
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00126E0C
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L00126E0C
    nop
    b L001270E4
    addiu a0, sp, 0x218
L00126E0C:
    addiu a0, s0, 0x64
L00126E10:
    jal func_00126490
    nop
    lw s2, 0x4(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    lbu s1, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s2, v0, L00126E48
    daddu a0, s0, zero
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s0, zero
L00126E48:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x168
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L00126F7C
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s3, v0, L00126F78
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L00126F78
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L00126F78
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L00126F78
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L00126F08
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00126EBC
    nop
    b L001270E0
    nop
L00126EBC:
    beql s1, zero, L00126ED8
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L00126ED8:
    bnel s2, v0, L00126EF4
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L001270E0
    nop
L00126EF4:
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L001270E0
    nop
L00126F08:
    beql s1, zero, L00126F24
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L00126F24:
    bnel s2, v0, L00126F40
    lw a0, 0x4(s0)
    daddu a0, s0, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L001270E0
    nop
L00126F40:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    jal func_00137030
    daddu s1, v0, zero
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L001270E0
    nop
L00126F78:
    addiu v0, zero, -0x2
L00126F7C:
    daddu a1, s3, zero
    xor v0, s2, v0
    daddu a0, s0, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L001270E0
    nop
L00126F98:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s4, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s3, v0, zero
    addiu a0, sp, 0x160
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s0)
    beql s3, v0, L00127020
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s3, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L00127020:
    jal func_00124970
    nop
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x158
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s0)
    daddu s2, v0, zero
    addiu a0, sp, 0x150
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s0)
    beql s3, v0, L001270A4
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L001270A4:
    jal func_00124970
    nop
    lw a0, 0x4(s0)
    subu a3, v0, s2
    daddu a1, s2, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s0)
    subu v0, s1, s4
    daddu a1, s4, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s0)
L001270E0:
    addiu a0, sp, 0x218
L001270E4:
    jal func_00124910
    daddu a1, s0, zero
    lw v0, 0x0(s0)
    addiu a2, zero, 0x5D
    beql v0, a2, L00127110
    addiu a0, sp, 0x148
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x148
L00127110:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0x148
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1D
    addiu a1, sp, 0x1E0
    sb v1, 0x1E4(sp)
    sb v0, 0x1E5(sp)
    sw s1, 0x1E0(sp)
    sb zero, 0x1E6(sp)
    jal func_00138220
    sb zero, 0x1E7(sp)
    b L00128390
    nop
L00127170:
    lw a0, 0x68(s0)
L00127174:
    addiu v0, zero, 0x136
    lw v1, 0x64(s0)
    addiu a0, a0, -0x1
    sll a0, a0, 3
    addu v1, v1, a0
    sb zero, 0x2(v1)
    lw v1, 0x0(s0)
    beql v1, v0, L00127204
    lw a1, 0x4(s0)
    addiu v0, zero, 0x12E
    beql v1, v0, L001271DC
    lw a1, 0x4(s0)
    addiu v0, zero, 0x102
    beql v1, v0, L001271B8
    lw a1, 0x4(s0)
    b L0012722C
    addiu a0, s0, 0x10
L001271B8:
    addiu a0, sp, 0x210
    lw a2, 0x28(s0)
    jal func_001386C0
    addiu a3, zero, -0x1
    lw v1, 0x210(sp)
    lw v0, 0x214(sp)
    sw v1, 0x228(sp)
    b L00127228
    sw v0, 0x22C(sp)
L001271DC:
    lui a2, 0x7B
    addiu a0, sp, 0x208
    addiu a2, a2, -0x49F8
    jal func_001386C0
    addiu a3, zero, -0x1
    lw v1, 0x208(sp)
    lw v0, 0x20C(sp)
    sw v1, 0x228(sp)
    b L00127228
    sw v0, 0x22C(sp)
L00127204:
    lui a2, 0x7B
    addiu a0, sp, 0x200
    addiu a2, a2, -0x4A08
    jal func_001386C0
    addiu a3, zero, -0x1
    lw v1, 0x200(sp)
    lw v0, 0x204(sp)
    sw v1, 0x228(sp)
    sw v0, 0x22C(sp)
L00127228:
    addiu a0, s0, 0x10
L0012722C:
    jal func_0013C050
    nop
    sw v0, 0x0(s0)
    lw a0, 0x4(s0)
    jal func_00137740
    addiu a1, sp, 0x228
    addiu v1, zero, -0x1
    bne v0, v1, L00127484
    daddu s1, v0, zero
    lw a0, 0x4(s0)
    jal func_001377A0
    addiu a1, sp, 0x228
    daddu s1, v0, zero
    addiu a1, zero, -0x1
    beql s1, a1, L001272E8
    lw a0, 0x4(s0)
    lw v1, 0x68(s0)
    lw v0, 0x64(s0)
    lw a0, 0x4(s0)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    jal func_00136F20
    addu s2, v0, v1
    sw v0, 0x4(s2)
    addiu a1, sp, 0x1D8
    lw a2, 0x68(s0)
    addiu v0, zero, 0x1B
    lw v1, 0x64(s0)
    lw a0, 0x4(s0)
    addiu a2, a2, -0x1
    sll a2, a2, 3
    addu v1, v1, a2
    lw v1, 0x4(v1)
    sb v0, 0x1DC(sp)
    sb v1, 0x1DD(sp)
    sw s1, 0x1D8(sp)
    sb zero, 0x1DE(sp)
    jal func_00138220
    sb zero, 0x1DF(sp)
    lw v1, 0x68(s0)
    addiu a0, zero, 0x1
    lw v0, 0x64(s0)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    b L001274A8
    sb a0, 0x2(v0)
L001272E8:
    jal func_00136F20
    daddu a1, zero, zero
    lw a0, 0x4(s0)
    jal func_00136AA0
    addiu a1, sp, 0x228
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1
    addiu a1, sp, 0x1D0
    sb v1, 0x1D4(sp)
    sb v0, 0x1D5(sp)
    sw s1, 0x1D0(sp)
    sb zero, 0x1D6(sp)
    jal func_00138220
    sb zero, 0x1D7(sp)
    lw a0, 0x0(s0)
    addiu v0, zero, 0x13F
    beql a0, v0, L00127414
    daddu v0, zero, zero
    addiu v0, zero, 0x13E
    beq a0, v0, L001273B4
    nop
    addiu v0, zero, 0x13D
    beq a0, v0, L001273B4
    nop
    addiu v0, zero, 0x122
    beq a0, v0, L001273B4
    nop
    addiu v0, zero, 0x121
    beq a0, v0, L001273B4
    nop
    addiu v0, zero, 0x130
    beq a0, v0, L001273B4
    nop
    addiu v0, zero, 0x12F
    beq a0, v0, L001273B4
    nop
    addiu v0, zero, 0x119
    beq a0, v0, L001273B4
    nop
    addiu v0, zero, 0x28
    beq a0, v0, L001273B4
    nop
    addiu v0, zero, 0x3D
    beq a0, v0, L001273B4
    nop
    b L001273C0
    lw v1, 0x68(s0)
L001273B4:
    daddu v0, zero, zero
    b L00127414
    nop
L001273C0:
    lw v0, 0x64(s0)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    lbu v0, 0x0(v0)
    sltu v1, zero, v0
    xori v0, v1, 0x1
    bnez v0, L00127410
    daddiu a1, zero, 0x1
    beqz v1, L00127404
    nop
    xori v0, a0, 0x2E
    sltiu v1, v0, 0x1
    bnez v1, L00127404
    nop
    xori v0, a0, 0x5B
    sltiu v1, v0, 0x1
L00127404:
    bnel v1, zero, L00127414
    andi v0, a1, 0xFF
    daddu a1, zero, zero
L00127410:
    andi v0, a1, 0xFF
L00127414:
    beql v0, zero, L00127468
    lw v1, 0x68(s0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s2, v0, zero
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0xE
    addiu a1, sp, 0x178
    sb v1, 0x17C(sp)
    sb v0, 0x17D(sp)
    sw s1, 0x178(sp)
    sb s2, 0x17E(sp)
    jal func_00138220
    sb zero, 0x17F(sp)
    lw v1, 0x68(s0)
L00127468:
    addiu a0, zero, -0x2
    lw v0, 0x64(s0)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    b L001274A8
    sw a0, 0x4(v0)
L00127484:
    lw a0, 0x4(s0)
    jal func_00136F20
    daddu a1, s1, zero
    lw v1, 0x68(s0)
    lw v0, 0x64(s0)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    sw s1, 0x4(v0)
L001274A8:
    lw v1, 0x68(s0)
    lw v0, 0x64(s0)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    b L00128394
    lw v0, 0x4(v0)
L001274C4:
    jal func_0013C050
    nop
    sw v0, 0x0(s0)
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x21
    addiu a1, sp, 0x1C8
    sb v1, 0x1CC(sp)
    sb v0, 0x1CD(sp)
    sw zero, 0x1C8(sp)
    sb zero, 0x1CE(sp)
    jal func_00138220
    sb zero, 0x1CF(sp)
    b L00128390
    nop
L00127508:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x15
    addiu a1, sp, 0x1C0
    sb v1, 0x1C4(sp)
    sb v0, 0x1C5(sp)
    sw zero, 0x1C0(sp)
    sb zero, 0x1C6(sp)
    jal func_00138220
    sb zero, 0x1C7(sp)
    lw a1, 0x68(s0)
    addiu a2, zero, -0x2
    lw a0, 0x64(s0)
    addiu v1, zero, 0x2E
    addiu v0, zero, -0x1
    addiu a1, a1, -0x1
    sll a1, a1, 3
    addu a0, a0, a1
    sw a2, 0x4(a0)
    b L00128394
    sw v1, 0x0(s0)
L00127560:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu a2, zero, 0x14
    addiu v1, zero, 0x1
    addiu a1, sp, 0x1B8
    sb a2, 0x1BC(sp)
    sb v0, 0x1BD(sp)
    sw v1, 0x1B8(sp)
    sb zero, 0x1BE(sp)
    jal func_00138220
    sb zero, 0x1BF(sp)
    jal func_0013C050
    addiu a0, s0, 0x10
    b L00128390
    sw v0, 0x0(s0)
L001275A0:
    lui v0, 0x8000
    and v0, s1, v0
    bnel v0, zero, L001275E8
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x2
    addiu a1, sp, 0x1B0
    sb v1, 0x1B4(sp)
    sb v0, 0x1B5(sp)
    sw s1, 0x1B0(sp)
    sb zero, 0x1B6(sp)
    jal func_00138220
    sb zero, 0x1B7(sp)
    b L00127628
    addiu a0, s0, 0x10
L001275E8:
    jal func_00136A20
    daddu a1, s1, zero
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1
    addiu a1, sp, 0x1A8
    sb v1, 0x1AC(sp)
    sb v0, 0x1AD(sp)
    sw s1, 0x1A8(sp)
    sb zero, 0x1AE(sp)
    jal func_00138220
    sb zero, 0x1AF(sp)
    addiu a0, s0, 0x10
L00127628:
    jal func_0013C050
    nop
    b L00128390
    sw v0, 0x0(s0)
L00127638:
    lw s1, 0x30(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x3
    addiu a1, sp, 0x1A0
    sb v1, 0x1A4(sp)
    sb v0, 0x1A5(sp)
    sw s1, 0x1A0(sp)
    sb zero, 0x1A6(sp)
    jal func_00138220
    sb zero, 0x1A7(sp)
    jal func_0013C050
    addiu a0, s0, 0x10
    b L00128390
    sw v0, 0x0(s0)
L00127678:
    lw a0, 0x4(s0)
L0012767C:
    xori v0, s1, 0x13B
    sltiu s1, v0, 0x1
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x16
    addiu a1, sp, 0x198
    sb v1, 0x19C(sp)
    sb v0, 0x19D(sp)
    sw s1, 0x198(sp)
    sb zero, 0x19E(sp)
    jal func_00138220
    sb zero, 0x19F(sp)
    jal func_0013C050
    addiu a0, s0, 0x10
    b L00128390
    sw v0, 0x0(s0)
L001276C0:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1F
    addiu a1, sp, 0x190
    sb v1, 0x194(sp)
    sb v0, 0x195(sp)
    sw zero, 0x190(sp)
    sb zero, 0x196(sp)
    jal func_00138220
    sb zero, 0x197(sp)
    lw v0, 0x4(s0)
    addiu a0, s0, 0x10
    daddu s5, zero, zero
    lw v0, 0x64(v0)
    jal func_0013C050
    addiu s1, v0, -0x1
    b L00127ADC
    sw v0, 0x0(s0)
L0012770C:
    jal func_00125290
    daddu a0, s0, zero
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x0(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x1(v0)
    jal func_00124B60
    daddu a0, s0, zero
    lw s4, 0x0(s0)
    addiu v0, zero, 0x3F
    beql s4, v0, L0012792C
    daddu a0, s0, zero
    addiu v0, zero, 0x13F
    beql s4, v0, L001277A4
    addiu a0, s0, 0x64
    addiu v0, zero, 0x13E
    beq s4, v0, L001277A0
    nop
    addiu v0, zero, 0x13D
    beq s4, v0, L001277A0
    nop
    addiu v0, zero, 0x121
    beq s4, v0, L001277A0
    nop
    addiu v0, zero, 0x122
    beq s4, v0, L001277A0
    nop
    addiu v0, zero, 0x119
    beq s4, v0, L001277A0
    nop
    addiu v0, zero, 0x3D
    beq s4, v0, L001277A0
    nop
    b L00127A78
    addiu a0, sp, 0x1F8
L001277A0:
    addiu a0, s0, 0x64
L001277A4:
    jal func_00126490
    nop
    lw s3, 0x4(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    lbu s2, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s3, v0, L001277DC
    daddu a0, s0, zero
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s0, zero
L001277DC:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x140
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s4, v0, L00127910
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s4, v0, L0012790C
    nop
    addiu v0, zero, 0x13D
    beq s4, v0, L0012790C
    nop
    addiu v0, zero, 0x121
    beq s4, v0, L0012790C
    nop
    addiu v0, zero, 0x122
    beq s4, v0, L0012790C
    nop
    addiu v0, zero, 0x3D
    beq s4, v0, L0012789C
    nop
    addiu v0, zero, 0x119
    beq s4, v0, L00127850
    nop
    b L00127A74
    nop
L00127850:
    beql s2, zero, L0012786C
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L0012786C:
    bnel s3, v0, L00127888
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L00127A74
    nop
L00127888:
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L00127A74
    nop
L0012789C:
    beql s2, zero, L001278B8
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L001278B8:
    bnel s3, v0, L001278D4
    lw a0, 0x4(s0)
    daddu a0, s0, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L00127A74
    nop
L001278D4:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    jal func_00137030
    daddu s2, v0, zero
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s2, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00127A74
    nop
L0012790C:
    addiu v0, zero, -0x2
L00127910:
    daddu a1, s4, zero
    xor v0, s3, v0
    daddu a0, s0, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L00127A74
    nop
L0012792C:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s4, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s3, v0, zero
    addiu a0, sp, 0x138
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s0)
    beql s3, v0, L001279B4
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s3, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L001279B4:
    jal func_00124970
    nop
    lw a0, 0x4(s0)
    daddu s6, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x130
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s0)
    daddu s2, v0, zero
    addiu a0, sp, 0x128
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s0)
    beql s3, v0, L00127A38
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s0)
L00127A38:
    jal func_00124970
    nop
    lw a0, 0x4(s0)
    subu a3, v0, s2
    daddu a1, s2, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s0)
    subu v0, s6, s4
    daddu a1, s4, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s0)
L00127A74:
    addiu a0, sp, 0x1F8
L00127A78:
    jal func_00124910
    daddu a1, s0, zero
    lw v1, 0x0(s0)
    addiu v0, zero, 0x2C
    bnel v1, v0, L00127AA0
    lw a0, 0x4(s0)
    jal func_0013C050
    addiu a0, s0, 0x10
    sw v0, 0x0(s0)
    lw a0, 0x4(s0)
L00127AA0:
    jal func_00137050
    nop
    lw a0, 0x4(s0)
    jal func_00137030
    daddu s2, v0, zero
    lw a0, 0x4(s0)
    addiu v1, zero, 0x20
    addiu a1, sp, 0x188
    sb v1, 0x18C(sp)
    sb v0, 0x18D(sp)
    sw s2, 0x188(sp)
    sb zero, 0x18E(sp)
    jal func_00138220
    sb zero, 0x18F(sp)
    addiu s5, s5, 0x1
L00127ADC:
    lw v1, 0x0(s0)
    addiu v0, zero, 0x5D
    bne v1, v0, L0012770C
    nop
    lw a0, 0x4(s0)
    daddu a1, s1, zero
    daddu a3, s5, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_0013C050
    addiu a0, s0, 0x10
    b L00128390
    sw v0, 0x0(s0)
L00127B10:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    addiu v1, zero, 0x1E
    addiu a1, sp, 0x180
    sb v1, 0x184(sp)
    sb v0, 0x185(sp)
    sw zero, 0x180(sp)
    sb zero, 0x186(sp)
    jal func_00138220
    sb zero, 0x187(sp)
    jal func_0013C050
    addiu a0, s0, 0x10
    sw v0, 0x0(s0)
    jal func_00124970
    lw a0, 0x4(s0)
    lw v1, 0x0(s0)
    daddu s2, v0, zero
    addiu v0, zero, 0x7D
    beq v1, v0, L00127D94
    daddu s1, zero, zero
    b L00127D88
    lw s3, 0x0(s0)
L00127B6C:
    beql s3, v0, L00127C80
    daddu a0, s0, zero
    addiu v0, zero, 0x136
    beql s3, v0, L00127B98
    daddu a0, s0, zero
    addiu v0, zero, 0x11D
    beq s3, v0, L00127B94
    nop
    b L00127CC8
    lw a0, 0x4(s0)
L00127B94:
    daddu a0, s0, zero
L00127B98:
    jal func_00126AE0
    nop
    addiu v0, zero, 0x11D
    bnel s3, v0, L00127BC4
    lw a1, 0x4(s0)
    addiu a0, sp, 0x118
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x102
    b L00127BDC
    addiu v0, sp, 0x118
L00127BC4:
    lui a2, 0x7B
    addiu a0, sp, 0x110
    addiu a2, a2, -0x49D0
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu v0, sp, 0x110
L00127BDC:
    lwc1 $f1, 0x0(v0)
    addiu a0, sp, 0x108
    lwc1 $f0, 0x4(v0)
    daddu a1, s0, zero
    addiu a2, zero, 0x28
    swc1 $f1, 0x120(sp)
    jal func_00126540
    swc1 $f0, 0x124(sp)
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu s3, v0, zero
    jal func_00136AA0
    addiu a1, sp, 0x120
    lw a0, 0x4(s0)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s0, zero
    jal func_00128840
    addiu a1, sp, 0x120
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s3, v0, zero
    lw v0, 0x4(s0)
    jal func_00128830
    addiu a0, v0, 0x3C
    lw a0, 0x4(s0)
    addiu a3, v0, -0x1
    daddu a2, s3, zero
    addiu a1, zero, 0x30
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00127D30
    lw v1, 0x0(s0)
L00127C80:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s0, zero
    addiu a0, sp, 0x100
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x5D
    addiu a0, sp, 0xF8
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3D
    addiu a0, sp, 0xF0
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    b L00127D2C
    nop
L00127CC8:
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s3, v0, zero
    addiu a0, sp, 0xE8
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x102
    lw a0, 0x4(s0)
    jal func_00136AA0
    addiu a1, sp, 0xE8
    lw a0, 0x4(s0)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0xE0
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3D
    addiu a0, sp, 0xD8
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
L00127D2C:
    lw v1, 0x0(s0)
L00127D30:
    addiu v0, zero, 0x2C
    bnel v1, v0, L00127D48
    lw a0, 0x4(s0)
    jal func_00126AE0
    daddu a0, s0, zero
    lw a0, 0x4(s0)
L00127D48:
    jal func_00137050
    addiu s1, s1, 0x1
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s4, v0, zero
    lw a0, 0x4(s0)
    jal func_00137030
    daddu s3, v0, zero
    lw a0, 0x4(s0)
    daddu a3, v0, zero
    daddu t0, s3, zero
    daddu t1, s4, zero
    addiu a1, zero, 0x3C
    jal func_00126930
    daddu a2, zero, zero
    lw s3, 0x0(s0)
L00127D88:
    addiu v0, zero, 0x7D
    bnel s3, v0, L00127B6C
    addiu v0, zero, 0x5B
L00127D94:
    lw a0, 0x4(s0)
    daddu a1, s2, zero
    daddu a3, s1, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00126AE0
    daddu a0, s0, zero
    b L00128390
    nop
L00127DB8:
    jal func_00126AE0
    nop
    addiu a0, sp, 0xD0
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x28
    daddu a0, s0, zero
    jal func_00128840
    addiu a1, gp, -0x51B0
    lw a0, 0x4(s0)
    xori v0, s1, 0x11D
    sltu s2, zero, v0
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s1, v0, zero
    lw v0, 0x4(s0)
    jal func_00128830
    addiu a0, v0, 0x3C
    lw a0, 0x4(s0)
    addiu a3, v0, -0x1
    daddu a2, s1, zero
    daddu t0, s2, zero
    addiu a1, zero, 0x30
    jal func_00126930
    daddu t1, zero, zero
    b L00128390
    nop
L00127E24:
    jal func_0013C050
    nop
    addiu s2, zero, -0x1
    addiu v1, zero, 0x134
    sw v0, 0x0(s0)
    bne v0, v1, L00127E64
    daddu s1, s2, zero
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0xC8
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137030
    lw a0, 0x4(s0)
    daddu s2, v0, zero
L00127E64:
    lw v1, 0x0(s0)
    addiu v0, zero, 0x140
    bnel v1, v0, L00127EC4
    addiu a0, sp, 0xC0
    jal func_00126AE0
    daddu a0, s0, zero
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    addiu a1, zero, 0x1E
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x2C
    jal func_00131CD0
    addiu a2, zero, 0x141
    jal func_00137030
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    addiu a0, sp, 0xC0
L00127EC4:
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x7B
    addiu v0, zero, -0x1
    beql s1, v0, L00127EE8
    addiu v0, zero, -0x1
    jal func_00137050
    lw a0, 0x4(s0)
    addiu v0, zero, -0x1
L00127EE8:
    beql s2, v0, L00127EFC
    lw a0, 0x4(s0)
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
L00127EFC:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s2, zero
    daddu t0, s1, zero
    addiu a1, zero, 0x3B
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s0, zero
    addiu a1, zero, 0x3B
    jal func_00131CD0
    addiu a2, zero, 0x7D
    b L00128390
    nop
L00127F38:
    jal func_00126AE0
    nop
    jal func_00132DE0
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x2D
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00128390
    nop
L00127F84:
    jal func_00126AE0
    nop
    jal func_00132DE0
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x2E
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00128390
    nop
L00127FD0:
    jal func_00126AE0
    nop
    jal func_00132DE0
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x2F
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00128390
    nop
L0012801C:
    jal func_00126AE0
    nop
    jal func_00132DE0
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x37
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00128390
    nop
L00128068:
    jal func_00126AE0
    nop
    jal func_00132DE0
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x32
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00128390
    nop
L001280B4:
    jal func_00126AE0
    nop
    jal func_00132DE0
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s1, zero
    addiu a1, zero, 0x36
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00128390
    nop
L00128100:
    addiu a0, sp, 0xB8
L00128104:
    jal func_001283F0
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    jal func_00125290
    daddu a0, s0, zero
    addiu a0, s0, 0x64
    jal func_00126490
    addiu s2, zero, 0x1
    sb s2, 0x0(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x1(v0)
    jal func_00132DE0
    daddu a0, s0, zero
    addiu a0, sp, 0xB0
    jal func_00124910
    daddu a1, s0, zero
    addiu a0, sp, 0xB8
    jal func_001283C0
    addiu a1, sp, 0xB0
    lw v1, 0xBC(sp)
    addiu v0, zero, -0x2
    bnel v1, v0, L0012818C
    lw a0, 0x4(s0)
    addiu v0, zero, 0x130
    bnel s1, v0, L00128178
    daddu a2, s2, zero
    addiu a2, zero, -0x1
L00128178:
    daddu a0, s0, zero
    jal func_001264B0
    addiu a1, zero, 0x24
    b L00128390
    nop
L0012818C:
    jal func_00137050
    nop
    daddu s2, v0, zero
    addiu v0, zero, 0x130
    bnel s1, v0, L001281A8
    addiu s1, zero, 0x1
    addiu s1, zero, -0x1
L001281A8:
    lw a0, 0x4(s0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s2, zero
    daddu t1, s1, zero
    addiu a1, zero, 0x25
    jal func_00126930
    daddu t0, zero, zero
    b L00128390
    nop
L001281D8:
    jal func_001283F0
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    jal func_00125290
    daddu a0, s0, zero
    addiu a0, s0, 0x64
    jal func_00126490
    addiu s1, zero, 0x1
    sb s1, 0x0(v0)
    jal func_00126490
    addiu a0, s0, 0x64
    sb zero, 0x1(v0)
    jal func_00132DE0
    daddu a0, s0, zero
    addiu a0, sp, 0xA0
    jal func_00124910
    daddu a1, s0, zero
    addiu a0, sp, 0xA8
    jal func_001283C0
    addiu a1, sp, 0xA0
    lw v1, 0xAC(sp)
    addiu v0, zero, -0x1
    bnel v1, v0, L00128250
    lw v1, 0xAC(sp)
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4920
    lw v1, 0xAC(sp)
L00128250:
    addiu v0, zero, -0x2
    bnel v1, v0, L00128274
    lui a1, 0x7B
    daddu a0, s0, zero
    addiu a1, zero, 0xC
    jal func_001264B0
    daddu a2, zero, zero
    b L00128390
    nop
L00128274:
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4940
    b L00128390
    nop
L00128288:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s0, zero
    addiu a0, sp, 0x98
    daddu a1, s0, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00128410
    daddu a0, s0, zero
    jal func_00137050
    lw a0, 0x4(s0)
    lw a0, 0x4(s0)
    jal func_00137050
    daddu s2, v0, zero
    lw a0, 0x4(s0)
    daddu s1, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s0)
    daddu a2, v0, zero
    daddu a3, s2, zero
    daddu t0, s1, zero
    addiu a1, zero, 0x35
    jal func_00126930
    daddu t1, zero, zero
    b L00128390
    nop
L001282F8:
    jal func_0013C050
    addiu a0, s0, 0x10
    sw v0, 0x0(s0)
    addiu a0, sp, 0x90
    daddu a1, s0, zero
    jal func_00125370
    daddu a2, zero, zero
    b L00128338
    lw v1, 0x0(s0)
L0012831C:
    jal func_00137050
    lw a0, 0x4(s0)
    jal func_00126AE0
    daddu a0, s0, zero
    jal func_00128410
    daddu a0, s0, zero
    lw v1, 0x0(s0)
L00128338:
    addiu v0, zero, 0x2C
    beq v1, v0, L0012831C
    nop
    addiu a2, zero, 0x29
    beql v1, a2, L00128364
    addiu a0, sp, 0x88
    lui a1, 0x7B
    daddu a0, s0, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x88
L00128364:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s0, zero
    addiu a0, sp, 0x88
    jal func_001162C0
    addiu a1, zero, -0x1
    b L00128390
    nop
L00128388:
    jal func_00126960
    addiu a1, a1, -0x4A20
L00128390:
    addiu v0, zero, -0x1
L00128394:
    ld ra, 0x70(sp)
    lq s6, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x230
}
#pragma schedule on

