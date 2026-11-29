/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118C60(void);
extern "C" void func_00118DB0(void);
extern "C" void func_00118E10(void);
extern "C" void func_0011A890(void);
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
extern "C" void func_00128830(void);
extern "C" void func_00128840(void);
extern "C" void func_0012B0E0(void);
extern "C" void func_0012B1A0(void);
extern "C" void func_0012D7A0(void);
extern "C" void func_00136AA0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_00137210(void);
extern "C" void func_001377F0(void);
extern "C" void func_00138000(void);
extern "C" void func_00138130(void);
extern "C" void func_00138220(void);
extern "C" void func_001386C0(void);
extern "C" void func_001387D0(void);
extern "C" void func_00139110(void);
extern "C" void func_001391D0(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_00131CD0(void) {
    addiu sp, sp, -0x220
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    daddu s1, a1, zero
    lw v0, 0x4(a0)
    daddu s0, zero, zero
    sw a2, 0xB4(sp)
    lw v0, 0x64(v0)
    addiu v0, v0, -0x1
    b L00132D68
    sw v0, 0xA0(sp)
L00131D20:
    daddu s6, zero, zero
    bne s1, v0, L00132000
    daddu fp, zero, zero
    addiu v0, zero, 0x140
    bnel v1, v0, L00131FE4
    lw v1, 0x0(s2)
    lw a0, 0x4(s2)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu v1, zero, 0x1E
    addiu a1, sp, 0x1E8
    sb v1, 0x1EC(sp)
    sb v0, 0x1ED(sp)
    sw zero, 0x1E8(sp)
    sb zero, 0x1EE(sp)
    jal func_00138220
    sb zero, 0x1EF(sp)
    jal func_0013C050
    addiu a0, s2, 0x10
    sw v0, 0x0(s2)
    jal func_00124970
    lw a0, 0x4(s2)
    lw v1, 0x0(s2)
    daddu s5, v0, zero
    addiu v0, zero, 0x141
    beq v1, v0, L00131FC0
    daddu s4, zero, zero
    b L00131FB4
    lw s3, 0x0(s2)
L00131D98:
    beql s3, v0, L00131EAC
    daddu a0, s2, zero
    addiu v0, zero, 0x136
    beql s3, v0, L00131DC4
    daddu a0, s2, zero
    addiu v0, zero, 0x11D
    beq s3, v0, L00131DC0
    nop
    b L00131EF4
    lw a0, 0x4(s2)
L00131DC0:
    daddu a0, s2, zero
L00131DC4:
    jal func_00126AE0
    nop
    addiu v0, zero, 0x11D
    bnel s3, v0, L00131DF0
    lw a1, 0x4(s2)
    addiu a0, sp, 0x1B8
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x102
    b L00131E08
    addiu v0, sp, 0x1B8
L00131DF0:
    lui a2, 0x7B
    addiu a0, sp, 0x1B0
    addiu a2, a2, -0x49D0
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu v0, sp, 0x1B0
L00131E08:
    lwc1 $f1, 0x0(v0)
    addiu a0, sp, 0x1A8
    lwc1 $f0, 0x4(v0)
    daddu a1, s2, zero
    addiu a2, zero, 0x28
    swc1 $f1, 0x1C0(sp)
    jal func_00126540
    swc1 $f0, 0x1C4(sp)
    lw a0, 0x4(s2)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    jal func_00136AA0
    addiu a1, sp, 0x1C0
    lw a0, 0x4(s2)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s2, zero
    jal func_00128840
    addiu a1, sp, 0x1C0
    lw a0, 0x4(s2)
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s3, v0, zero
    lw v0, 0x4(s2)
    jal func_00128830
    addiu a0, v0, 0x3C
    lw a0, 0x4(s2)
    addiu a3, v0, -0x1
    daddu a2, s3, zero
    addiu a1, zero, 0x30
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00131F5C
    lw v1, 0x0(s2)
L00131EAC:
    jal func_00126AE0
    nop
    jal func_00128410
    daddu a0, s2, zero
    addiu a0, sp, 0x1A0
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x5D
    addiu a0, sp, 0x198
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x3D
    addiu a0, sp, 0x190
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    b L00131F58
    nop
L00131EF4:
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s3, v0, zero
    addiu a0, sp, 0x188
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x102
    lw a0, 0x4(s2)
    jal func_00136AA0
    addiu a1, sp, 0x188
    lw a0, 0x4(s2)
    daddu a2, s3, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x180
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x3D
    addiu a0, sp, 0x178
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
L00131F58:
    lw v1, 0x0(s2)
L00131F5C:
    addiu v0, zero, 0x2C
    bnel v1, v0, L00131F74
    lw a0, 0x4(s2)
    jal func_00126AE0
    daddu a0, s2, zero
    lw a0, 0x4(s2)
L00131F74:
    jal func_00137050
    addiu s4, s4, 0x1
    lw a0, 0x4(s2)
    jal func_00137050
    daddu s3, v0, zero
    lw a0, 0x4(s2)
    jal func_00137030
    daddu s6, v0, zero
    lw a0, 0x4(s2)
    daddu a3, v0, zero
    daddu t0, s6, zero
    daddu t1, s3, zero
    addiu a1, zero, 0x3C
    jal func_00126930
    daddu a2, zero, zero
    lw s3, 0x0(s2)
L00131FB4:
    addiu v0, zero, 0x141
    bnel s3, v0, L00131D98
    addiu v0, zero, 0x5B
L00131FC0:
    lw a0, 0x4(s2)
    daddu a1, s5, zero
    daddu a3, s4, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00126AE0
    daddu a0, s2, zero
    daddiu s6, zero, 0x1
    lw v1, 0x0(s2)
L00131FE4:
    addiu v0, zero, 0x142
    bnel v1, v0, L00132004
    lw s3, 0x0(s2)
    addiu a0, s2, 0x10
    jal func_0013C050
    daddiu fp, zero, 0x1
    sw v0, 0x0(s2)
L00132000:
    lw s3, 0x0(s2)
L00132004:
    addiu v0, zero, 0x5B
    beql s3, v0, L00132424
    addiu a0, s2, 0x10
    addiu v1, zero, 0x136
    beql s3, v1, L00132034
    addiu a0, s2, 0x10
    addiu v0, zero, 0x11D
    beq s3, v0, L00132030
    nop
    b L00132868
    addiu v0, zero, 0x102
L00132030:
    addiu a0, s2, 0x10
L00132034:
    jal func_0013C050
    nop
    sw v0, 0x0(s2)
    addiu v0, zero, 0x11D
    bnel s3, v0, L001320EC
    lw a1, 0x4(s2)
    lw v1, 0x0(s2)
    addiu v0, zero, 0x102
    beql v1, v0, L00132098
    addiu a0, sp, 0x170
    addiu v0, zero, 0x136
    beq v1, v0, L00132094
    nop
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L00132094:
    addiu a0, sp, 0x170
L00132098:
    jal func_00118E10
    nop
    lw a1, 0x4(s2)
    addiu a0, sp, 0x168
    lw a2, 0x28(s2)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0x170
    jal func_0011A890
    addiu a1, sp, 0x168
    jal func_00126AE0
    daddu a0, s2, zero
    lw v1, 0x170(sp)
    addiu a0, sp, 0x170
    lw v0, 0x174(sp)
    addiu a1, zero, -0x1
    sw v1, 0x210(sp)
    jal func_001162C0
    sw v0, 0x214(sp)
    b L00132104
    addiu v0, sp, 0x210
L001320EC:
    lui a2, 0x7B
    addiu a0, sp, 0x208
    addiu a2, a2, -0x49D0
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu v0, sp, 0x208
L00132104:
    lwc1 $f1, 0x0(v0)
    addiu a2, zero, 0x28
    lwc1 $f0, 0x4(v0)
    swc1 $f1, 0x218(sp)
    swc1 $f0, 0x21C(sp)
    lw v0, 0x0(s2)
    beql v0, a2, L00132138
    addiu a0, sp, 0x160
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x160
L00132138:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s2, zero
    addiu a0, sp, 0x160
    jal func_001162C0
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    jal func_00136AA0
    addiu a1, sp, 0x218
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu v1, zero, 0x1
    addiu a1, sp, 0x1E0
    sb v1, 0x1E4(sp)
    sb v0, 0x1E5(sp)
    sw s3, 0x1E0(sp)
    sb zero, 0x1E6(sp)
    jal func_00138220
    sb zero, 0x1E7(sp)
    lw v0, 0x150(s2)
    lw a1, 0x80(v0)
    jal func_00139110
    lw a0, 0x4(s2)
    daddu s4, v0, zero
    addiu a1, sp, 0x218
    jal func_0011A890
    addiu a0, s4, 0x88
    lw a1, 0x4(s2)
    lui a2, 0x7B
    addiu a0, sp, 0x150
    addiu a2, a2, -0x48B8
    jal func_001386C0
    addiu a3, zero, -0x1
    daddu a0, s4, zero
    jal func_00138000
    addiu a1, sp, 0x150
    addiu a0, s4, 0x90
    jal func_00118C60
    addiu a1, s2, 0x8
    b L0013228C
    lw v1, 0x0(s2)
L001321EC:
    bnel v1, v0, L0013222C
    addiu a0, sp, 0x148
    addiu v0, zero, 0x1
    daddu a0, s2, zero
    jal func_00126AE0
    sb v0, 0x20(s4)
    lw v1, 0x0(s2)
    addiu v0, zero, 0x29
    beql v1, v0, L0013229C
    addiu a0, sp, 0x140
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x48C8
    b L00132298
    nop
L0013222C:
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x158
    jal func_0012D7A0
    addiu a1, sp, 0x148
    daddu a0, s4, zero
    jal func_00138000
    addiu a1, sp, 0x158
    lw v1, 0x0(s2)
    addiu v0, zero, 0x2C
    bnel v1, v0, L00132270
    addiu v0, zero, 0x29
    jal func_00126AE0
    daddu a0, s2, zero
    b L00132288
    nop
L00132270:
    beq v1, v0, L00132288
    nop
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x48E0
L00132288:
    lw v1, 0x0(s2)
L0013228C:
    addiu v0, zero, 0x29
    bnel v1, v0, L001321EC
    addiu v0, zero, 0x138
L00132298:
    addiu a0, sp, 0x140
L0013229C:
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x29
    lw v1, 0x0(s2)
    addiu v0, zero, 0x3A
    bnel v1, v0, L00132350
    lw s3, 0x4(s2)
    jal func_00126AE0
    daddu a0, s2, zero
    addiu a0, sp, 0x138
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x28
    b L00132338
    lw v1, 0x0(s2)
L001322D8:
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x158
    jal func_0012D7A0
    addiu a1, sp, 0x130
    daddu a0, s4, zero
    jal func_001377F0
    addiu a1, sp, 0x158
    lw v1, 0x0(s2)
    addiu v0, zero, 0x2C
    bnel v1, v0, L0013231C
    addiu v0, zero, 0x29
    jal func_00126AE0
    daddu a0, s2, zero
    b L00132334
    nop
L0013231C:
    beq v1, v0, L00132334
    nop
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4900
L00132334:
    lw v1, 0x0(s2)
L00132338:
    addiu v0, zero, 0x29
    bnel v1, v0, L001322D8
    addiu a0, sp, 0x130
    jal func_00126AE0
    daddu a0, s2, zero
    lw s3, 0x4(s2)
L00132350:
    daddu a0, s2, zero
    jal func_0012B1A0
    sw s4, 0x4(s2)
    lw v1, 0x18(s2)
    addiu v0, zero, 0xA
    bnel v1, v0, L00132370
    lw a1, 0x1C(s2)
    lw a1, 0x20(s2)
L00132370:
    lbu a2, 0x58(s2)
    daddu a0, s4, zero
    jal func_00138130
    addiu a3, zero, 0x1
    daddu a0, s4, zero
    addiu a1, zero, 0x13
    addiu a2, zero, -0x1
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s4, zero
    jal func_00137210
    daddu a1, zero, zero
    jal func_001387D0
    daddu a0, s4, zero
    daddu a1, v0, zero
    addiu a0, sp, 0x128
    jal func_00118DB0
    sw s3, 0x4(s2)
    lw v0, 0x4(s2)
    addiu a1, sp, 0x128
    jal func_0012B0E0
    addiu a0, v0, 0x3C
    addiu a0, sp, 0x128
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_001391D0
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    lw s3, 0x40(a0)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu v1, s3, -0x1
    addiu a2, zero, 0x30
    addiu a1, sp, 0x1D8
    sb a2, 0x1DC(sp)
    sb v0, 0x1DD(sp)
    sw v1, 0x1D8(sp)
    sb zero, 0x1DE(sp)
    jal func_00138220
    sb zero, 0x1DF(sp)
    b L00132CEC
    lw v0, 0x0(s2)
L00132424:
    jal func_0013C050
    nop
    sw v0, 0x0(s2)
    addiu a0, sp, 0x120
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    b L00132464
    lw v1, 0x0(s2)
L00132448:
    jal func_00137050
    lw a0, 0x4(s2)
    jal func_00126AE0
    daddu a0, s2, zero
    jal func_00128410
    daddu a0, s2, zero
    lw v1, 0x0(s2)
L00132464:
    addiu v0, zero, 0x2C
    beq v1, v0, L00132448
    nop
    addiu a2, zero, 0x5D
    beql v1, a2, L00132490
    addiu a0, sp, 0x118
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x118
L00132490:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s2, zero
    addiu a0, sp, 0x118
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v0, 0x0(s2)
    addiu a2, zero, 0x3D
    beql v0, a2, L001324D0
    addiu a0, sp, 0x110
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0x110
L001324D0:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s2, zero
    addiu a0, sp, 0x110
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00125290
    daddu a0, s2, zero
    jal func_00126490
    addiu a0, s2, 0x64
    sb zero, 0x0(v0)
    jal func_00126490
    addiu a0, s2, 0x64
    sb zero, 0x1(v0)
    jal func_00124B60
    daddu a0, s2, zero
    lw s5, 0x0(s2)
    addiu v0, zero, 0x3F
    beql s5, v0, L0013270C
    daddu a0, s2, zero
    addiu v0, zero, 0x13F
    beql s5, v0, L00132584
    addiu a0, s2, 0x64
    addiu v0, zero, 0x13E
    beq s5, v0, L00132580
    nop
    addiu v0, zero, 0x13D
    beq s5, v0, L00132580
    nop
    addiu v0, zero, 0x121
    beq s5, v0, L00132580
    nop
    addiu v0, zero, 0x122
    beq s5, v0, L00132580
    nop
    addiu v0, zero, 0x119
    beq s5, v0, L00132580
    nop
    addiu v0, zero, 0x3D
    beq s5, v0, L00132580
    nop
    b L00132858
    addiu a0, sp, 0x200
L00132580:
    addiu a0, s2, 0x64
L00132584:
    jal func_00126490
    nop
    lw s4, 0x4(v0)
    jal func_00126490
    addiu a0, s2, 0x64
    lbu s3, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s4, v0, L001325BC
    daddu a0, s2, zero
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s2, zero
L001325BC:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x108
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s5, v0, L001326F0
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s5, v0, L001326EC
    nop
    addiu v0, zero, 0x13D
    beq s5, v0, L001326EC
    nop
    addiu v0, zero, 0x121
    beq s5, v0, L001326EC
    nop
    addiu v0, zero, 0x122
    beq s5, v0, L001326EC
    nop
    addiu v0, zero, 0x3D
    beq s5, v0, L0013267C
    nop
    addiu v0, zero, 0x119
    beq s5, v0, L00132630
    nop
    b L00132854
    nop
L00132630:
    beql s3, zero, L0013264C
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L0013264C:
    bnel s4, v0, L00132668
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L00132854
    nop
L00132668:
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L00132854
    nop
L0013267C:
    beql s3, zero, L00132698
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L00132698:
    bnel s4, v0, L001326B4
    lw a0, 0x4(s2)
    daddu a0, s2, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L00132854
    nop
L001326B4:
    jal func_00137050
    nop
    lw a0, 0x4(s2)
    jal func_00137030
    daddu s3, v0, zero
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    daddu a3, s3, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00132854
    nop
L001326EC:
    addiu v0, zero, -0x2
L001326F0:
    daddu a1, s5, zero
    xor v0, s4, v0
    daddu a0, s2, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L00132854
    nop
L0013270C:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu s5, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s4, v0, zero
    addiu a0, sp, 0x100
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s2)
    beql s4, v0, L00132794
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s4, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L00132794:
    jal func_00124970
    nop
    lw a0, 0x4(s2)
    daddu s7, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0xF8
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    addiu a0, sp, 0xF0
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s2)
    beql s4, v0, L00132818
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a2, s4, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L00132818:
    jal func_00124970
    nop
    lw a0, 0x4(s2)
    subu a3, v0, s3
    daddu a1, s3, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s2)
    subu v0, s7, s5
    daddu a1, s5, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s2)
L00132854:
    addiu a0, sp, 0x200
L00132858:
    jal func_00124910
    daddu a1, s2, zero
    b L00132CE8
    nop
L00132868:
    beql s3, v0, L001328A8
    addiu a0, sp, 0xE8
    beq s3, v1, L001328A4
    nop
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s2, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L001328A4:
    addiu a0, sp, 0xE8
L001328A8:
    jal func_00118E10
    nop
    lw a1, 0x4(s2)
    addiu a0, sp, 0xE0
    lw a2, 0x28(s2)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0xE8
    jal func_0011A890
    addiu a1, sp, 0xE0
    jal func_00126AE0
    daddu a0, s2, zero
    lw v1, 0xE8(sp)
    addiu a0, sp, 0xE8
    lw v0, 0xEC(sp)
    addiu a1, zero, -0x1
    sw v1, 0x1F8(sp)
    jal func_001162C0
    sw v0, 0x1FC(sp)
    lw a0, 0x4(s2)
    jal func_00136AA0
    addiu a1, sp, 0x1F8
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s2)
    addiu v1, zero, 0x1
    addiu a1, sp, 0x1D0
    sb v1, 0x1D4(sp)
    sb v0, 0x1D5(sp)
    sw s3, 0x1D0(sp)
    sb zero, 0x1D6(sp)
    jal func_00138220
    sb zero, 0x1D7(sp)
    lw v0, 0x0(s2)
    addiu a2, zero, 0x3D
    beql v0, a2, L00132958
    addiu a0, sp, 0xD8
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xD8
L00132958:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s2, zero
    addiu a0, sp, 0xD8
    jal func_001162C0
    addiu a1, zero, -0x1
    jal func_00125290
    daddu a0, s2, zero
    jal func_00126490
    addiu a0, s2, 0x64
    sb zero, 0x0(v0)
    jal func_00126490
    addiu a0, s2, 0x64
    sb zero, 0x1(v0)
    jal func_00124B60
    daddu a0, s2, zero
    lw s5, 0x0(s2)
    addiu v0, zero, 0x3F
    beql s5, v0, L00132B94
    daddu a0, s2, zero
    addiu v0, zero, 0x13F
    beql s5, v0, L00132A0C
    addiu a0, s2, 0x64
    addiu v0, zero, 0x13E
    beq s5, v0, L00132A08
    nop
    addiu v0, zero, 0x13D
    beq s5, v0, L00132A08
    nop
    addiu v0, zero, 0x121
    beq s5, v0, L00132A08
    nop
    addiu v0, zero, 0x122
    beq s5, v0, L00132A08
    nop
    addiu v0, zero, 0x119
    beq s5, v0, L00132A08
    nop
    addiu v0, zero, 0x3D
    beq s5, v0, L00132A08
    nop
    b L00132CE0
    addiu a0, sp, 0x1F0
L00132A08:
    addiu a0, s2, 0x64
L00132A0C:
    jal func_00126490
    nop
    lw s4, 0x4(v0)
    jal func_00126490
    addiu a0, s2, 0x64
    lbu s3, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s4, v0, L00132A44
    daddu a0, s2, zero
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s2, zero
L00132A44:
    jal func_00126AE0
    nop
    addiu a0, sp, 0xD0
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s5, v0, L00132B78
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s5, v0, L00132B74
    nop
    addiu v0, zero, 0x13D
    beq s5, v0, L00132B74
    nop
    addiu v0, zero, 0x121
    beq s5, v0, L00132B74
    nop
    addiu v0, zero, 0x122
    beq s5, v0, L00132B74
    nop
    addiu v0, zero, 0x3D
    beq s5, v0, L00132B04
    nop
    addiu v0, zero, 0x119
    beq s5, v0, L00132AB8
    nop
    b L00132CDC
    nop
L00132AB8:
    beql s3, zero, L00132AD4
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L00132AD4:
    bnel s4, v0, L00132AF0
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L00132CDC
    nop
L00132AF0:
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L00132CDC
    nop
L00132B04:
    beql s3, zero, L00132B20
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s2, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L00132B20:
    bnel s4, v0, L00132B3C
    lw a0, 0x4(s2)
    daddu a0, s2, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L00132CDC
    nop
L00132B3C:
    jal func_00137050
    nop
    lw a0, 0x4(s2)
    jal func_00137030
    daddu s3, v0, zero
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    daddu a3, s3, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L00132CDC
    nop
L00132B74:
    addiu v0, zero, -0x2
L00132B78:
    daddu a1, s5, zero
    xor v0, s4, v0
    daddu a0, s2, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L00132CDC
    nop
L00132B94:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu s5, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s4, v0, zero
    addiu a0, sp, 0xC8
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s2)
    beql s4, v0, L00132C1C
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s4, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L00132C1C:
    jal func_00124970
    nop
    lw a0, 0x4(s2)
    daddu s7, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0xC0
    daddu a1, s2, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s2)
    daddu s3, v0, zero
    addiu a0, sp, 0xB8
    daddu a1, s2, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s2)
    beql s4, v0, L00132CA0
    lw a0, 0x4(s2)
    lw a0, 0x4(s2)
    daddu a2, s4, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s2)
L00132CA0:
    jal func_00124970
    nop
    lw a0, 0x4(s2)
    subu a3, v0, s3
    daddu a1, s3, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s2)
    subu v0, s7, s5
    daddu a1, s5, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s2)
L00132CDC:
    addiu a0, sp, 0x1F0
L00132CE0:
    jal func_00124910
    daddu a1, s2, zero
L00132CE8:
    lw v0, 0x0(s2)
L00132CEC:
    bnel v0, s1, L00132D04
    lw a0, 0x4(s2)
    jal func_0013C050
    addiu a0, s2, 0x10
    sw v0, 0x0(s2)
    lw a0, 0x4(s2)
L00132D04:
    jal func_00137050
    addiu s0, s0, 0x1
    lw a0, 0x4(s2)
    jal func_00137050
    daddu s4, v0, zero
    beqz s6, L00132D28
    daddu s7, v0, zero
    jal func_00137050
    lw a0, 0x4(s2)
L00132D28:
    beql fp, zero, L00132D34
    daddu s3, zero, zero
    addiu s3, zero, 0x2
L00132D34:
    lw a0, 0x4(s2)
    jal func_00137030
    andi s5, s6, 0xFF
    lw a0, 0x4(s2)
    or v1, s5, s3
    addiu a2, zero, 0x3C
    addiu a1, sp, 0x1C8
    sb a2, 0x1CC(sp)
    sb v1, 0x1CD(sp)
    sw v0, 0x1C8(sp)
    sb s7, 0x1CE(sp)
    jal func_00138220
    sb s4, 0x1CF(sp)
L00132D68:
    lw v1, 0x0(s2)
    lw v0, 0xB4(sp)
    bnel v1, v0, L00131D20
    addiu v0, zero, 0x3B
    addiu v0, zero, 0x2C
    bnel s1, v0, L00132D9C
    addiu a0, s2, 0x10
    lw a1, 0xA0(sp)
    daddu a3, s0, zero
    lw a0, 0x4(s2)
    jal func_00136CC0
    addiu a2, zero, 0x1
    addiu a0, s2, 0x10
L00132D9C:
    jal func_0013C050
    nop
    sw v0, 0x0(s2)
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
    addiu sp, sp, 0x220
}
#pragma schedule on

