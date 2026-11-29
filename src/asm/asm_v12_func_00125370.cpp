/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_00124910(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00124980(void);
extern "C" void func_00124AC0(void);
extern "C" void func_00124B60(void);
extern "C" void func_00124EC0(void);
extern "C" void func_00125290(void);
extern "C" void func_00126490(void);
extern "C" void func_001264B0(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_00138220(void);
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_00125370(void) {
    addiu sp, sp, -0x170
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    daddu s5, a0, zero
    sq s3, 0x30(sp)
    daddu s4, a1, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x68(a1)
    lw v0, 0x6C(a1)
    sltu at, v1, v0
    bnez at, L001253DC
    daddu s0, a2, zero
    sll s1, v1, 1
    beql s1, zero, L001253C4
    addiu s1, zero, 0x4
L001253C4:
    lw a0, 0x64(s4)
    sll a1, v0, 3
    jal func_0013EAE0
    sll a2, s1, 3
    sw v0, 0x64(s4)
    sw s1, 0x6C(s4)
L001253DC:
    lw v1, 0x68(s4)
    addiu v0, v1, 0x1
    sw v0, 0x68(s4)
    sll v1, v1, 3
    lw v0, 0x64(s4)
    addu v1, v0, v1
    beql v1, zero, L00125414
    lw v1, 0x68(s4)
    sb zero, 0x0(v1)
    addiu v0, zero, -0x1
    sb zero, 0x1(v1)
    sb zero, 0x2(v1)
    sw v0, 0x4(v1)
    lw v1, 0x68(s4)
L00125414:
    daddu a0, s4, zero
    lw v0, 0x64(s4)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    sb zero, 0x0(v0)
    lw v1, 0x68(s4)
    lw v0, 0x64(s4)
    addiu v1, v1, -0x1
    sll v1, v1, 3
    addu v0, v0, v1
    jal func_00124EC0
    sb s0, 0x1(v0)
    lw a0, 0x0(s4)
    addiu v1, zero, 0x10F
    bnel a0, v1, L0012552C
    lw s1, 0x0(s4)
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s2, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    daddu s1, v0, zero
    addiu a1, zero, 0x2C
    daddu a2, s1, zero
    daddu a3, zero, zero
    daddu t0, s2, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    beq s1, s2, L001254BC
    daddu s0, v0, zero
    lw a0, 0x4(s4)
    daddu a3, s2, zero
    addiu a1, zero, 0xA
    daddu a2, s1, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L001254BC:
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00124B60
    daddu a0, s4, zero
    jal func_00124960
    lw a0, 0x4(s4)
    jal func_00137050
    lw a0, 0x4(s4)
    beql s1, v0, L00125504
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L00125504:
    jal func_00124960
    nop
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s0
    daddu a1, s0, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw s1, 0x0(s4)
L0012552C:
    addiu v1, zero, 0x3F
    beql s1, v1, L00125BB0
    addiu a0, s4, 0x10
    addiu v1, zero, 0x13F
    beql s1, v1, L00125598
    lw a0, 0x68(s4)
    addiu v1, zero, 0x13E
    beq s1, v1, L00125594
    nop
    addiu v1, zero, 0x13D
    beq s1, v1, L00125594
    nop
    addiu v1, zero, 0x121
    beq s1, v1, L00125594
    nop
    addiu v1, zero, 0x122
    beq s1, v1, L00125594
    nop
    addiu v1, zero, 0x119
    beq s1, v1, L00125594
    nop
    addiu v1, zero, 0x3D
    beq s1, v1, L00125594
    nop
    b L00126410
    lw a1, 0x68(s4)
L00125594:
    lw a0, 0x68(s4)
L00125598:
    addiu v0, zero, -0x1
    lw v1, 0x64(s4)
    addiu a0, a0, -0x1
    sll a0, a0, 3
    addu v1, v1, a0
    lw s0, 0x4(v1)
    bne s0, v0, L001255C8
    lbu s7, 0x2(v1)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
L001255C8:
    jal func_0013C050
    addiu a0, s4, 0x10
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
    beql s3, v0, L001257F4
    daddu a0, s4, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L0012566C
    addiu a0, s4, 0x64
    addiu v0, zero, 0x13E
    beq s3, v0, L00125668
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L00125668
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L00125668
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L00125668
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00125668
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L00125668
    nop
    b L00125940
    addiu a0, sp, 0x168
L00125668:
    addiu a0, s4, 0x64
L0012566C:
    jal func_00126490
    nop
    lw s2, 0x4(v0)
    jal func_00126490
    addiu a0, s4, 0x64
    lbu s6, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s2, v0, L001256A4
    daddu a0, s4, zero
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s4, zero
L001256A4:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x118
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L001257D8
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s3, v0, L001257D4
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L001257D4
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L001257D4
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L001257D4
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L00125764
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00125718
    nop
    b L0012593C
    nop
L00125718:
    beql s6, zero, L00125734
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L00125734:
    bnel s2, v0, L00125750
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L0012593C
    nop
L00125750:
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L0012593C
    nop
L00125764:
    beql s6, zero, L00125780
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L00125780:
    bnel s2, v0, L0012579C
    lw a0, 0x4(s4)
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L0012593C
    nop
L0012579C:
    jal func_00137050
    nop
    lw a0, 0x4(s4)
    jal func_00137030
    daddu s2, v0, zero
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    daddu a3, s2, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012593C
    nop
L001257D4:
    addiu v0, zero, -0x2
L001257D8:
    daddu a1, s3, zero
    xor v0, s2, v0
    daddu a0, s4, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L0012593C
    nop
L001257F4:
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
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s2, v0, zero
    addiu a0, sp, 0x110
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s2, v0, L0012587C
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s2, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L0012587C:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    daddu fp, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x108
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s6, v0, zero
    addiu a0, sp, 0x100
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s2, v0, L00125900
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, s2, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L00125900:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    subu a3, v0, s6
    daddu a1, s6, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s4)
    subu v0, fp, s3
    daddu a1, s3, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s4)
L0012593C:
    addiu a0, sp, 0x168
L00125940:
    jal func_00124910
    daddu a1, s4, zero
    addiu v1, zero, 0x13F
    beql s1, v1, L00125AFC
    addiu v0, zero, 0x13F
    addiu v1, zero, 0x13E
    beq s1, v1, L00125AF8
    nop
    addiu v1, zero, 0x13D
    beq s1, v1, L00125AF8
    nop
    addiu v1, zero, 0x121
    beq s1, v1, L00125AF8
    nop
    addiu v1, zero, 0x122
    beq s1, v1, L00125AF8
    nop
    addiu v1, zero, 0x3D
    beq s1, v1, L00125A38
    nop
    addiu v1, zero, 0x119
    beq s1, v1, L001259A4
    nop
    b L0012640C
    nop
L001259A4:
    beql s7, zero, L001259C0
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L001259C0:
    bnel s0, v0, L00125A24
    lui a1, 0x7B
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00137050
    daddu s2, v0, zero
    lw a0, 0x4(s4)
    jal func_00137050
    daddu s1, v0, zero
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    addiu v1, zero, 0xB
    addiu a1, sp, 0x128
    sb v1, 0x12C(sp)
    sb v0, 0x12D(sp)
    sw s0, 0x128(sp)
    sb s1, 0x12E(sp)
    jal func_00138220
    sb s2, 0x12F(sp)
    b L0012640C
    nop
L00125A24:
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L0012640C
    nop
L00125A38:
    beql s7, zero, L00125A54
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L00125A54:
    bnel s0, v0, L00125AB8
    lw a0, 0x4(s4)
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00137050
    daddu s2, v0, zero
    lw a0, 0x4(s4)
    jal func_00137050
    daddu s1, v0, zero
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    addiu v1, zero, 0xD
    addiu a1, sp, 0x120
    sb v1, 0x124(sp)
    sb v0, 0x125(sp)
    sw s0, 0x120(sp)
    sb s1, 0x126(sp)
    jal func_00138220
    sb s2, 0x127(sp)
    b L0012640C
    nop
L00125AB8:
    jal func_00137050
    nop
    lw a0, 0x4(s4)
    jal func_00137030
    daddu s0, v0, zero
    lw a0, 0x4(s4)
    addiu v1, zero, 0xA
    addiu a1, sp, 0x150
    sb v1, 0x154(sp)
    sb v0, 0x155(sp)
    sw s0, 0x150(sp)
    sb zero, 0x156(sp)
    jal func_00138220
    sb zero, 0x157(sp)
    b L0012640C
    nop
L00125AF8:
    addiu v0, zero, 0x13F
L00125AFC:
    beql s1, v0, L00125B38
    addiu s2, zero, 0x25
    addiu v0, zero, 0x13E
    beql s1, v0, L00125B38
    addiu s2, zero, 0x2F
    addiu v0, zero, 0x13D
    beql s1, v0, L00125B38
    addiu s2, zero, 0x2A
    addiu v0, zero, 0x121
    beql s1, v0, L00125B38
    addiu s2, zero, 0x2B
    addiu v0, zero, 0x122
    beql s1, v0, L00125B38
    addiu s2, zero, 0x2D
    daddu s2, zero, zero
L00125B38:
    addiu v0, zero, -0x2
    bnel s0, v0, L00125B9C
    daddu a2, s2, zero
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00137050
    daddu s0, v0, zero
    lw a0, 0x4(s4)
    jal func_00137050
    daddu s1, v0, zero
    lw a0, 0x4(s4)
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    sll v1, s3, 16
    daddu t0, s1, zero
    or a3, v1, s0
    daddu t1, s2, zero
    addiu a1, zero, 0x22
    jal func_00126930
    daddu a2, v0, zero
    b L0012640C
    nop
L00125B9C:
    daddu a0, s4, zero
    jal func_001264B0
    addiu a1, zero, 0x23
    b L0012640C
    nop
L00125BB0:
    jal func_0013C050
    nop
    sw v0, 0x0(s4)
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    addiu v1, zero, 0x1A
    addiu a1, sp, 0x148
    sb v1, 0x14C(sp)
    sb v0, 0x14D(sp)
    sw zero, 0x148(sp)
    sb zero, 0x14E(sp)
    jal func_00138220
    sb zero, 0x14F(sp)
    lw a0, 0x4(s4)
    addiu a1, zero, -0x1
    lw v0, 0x64(a0)
    jal func_00136F20
    addiu s7, v0, -0x1
    daddu s2, v0, zero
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
    beql s3, v0, L00125E20
    daddu a0, s4, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L00125C98
    addiu a0, s4, 0x64
    addiu v0, zero, 0x13E
    beq s3, v0, L00125C94
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L00125C94
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L00125C94
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L00125C94
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00125C94
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L00125C94
    nop
    b L00125F6C
    addiu a0, sp, 0x160
L00125C94:
    addiu a0, s4, 0x64
L00125C98:
    jal func_00126490
    nop
    lw s1, 0x4(v0)
    jal func_00126490
    addiu a0, s4, 0x64
    lbu s0, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s1, v0, L00125CD0
    daddu a0, s4, zero
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s4, zero
L00125CD0:
    jal func_00126AE0
    nop
    addiu a0, sp, 0xF8
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L00125E04
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s3, v0, L00125E00
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L00125E00
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L00125E00
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L00125E00
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L00125D90
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00125D44
    nop
    b L00125F68
    nop
L00125D44:
    beql s0, zero, L00125D60
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L00125D60:
    bnel s1, v0, L00125D7C
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L00125F68
    nop
L00125D7C:
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L00125F68
    nop
L00125D90:
    beql s0, zero, L00125DAC
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L00125DAC:
    bnel s1, v0, L00125DC8
    lw a0, 0x4(s4)
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L00125F68
    nop
L00125DC8:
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
    b L00125F68
    nop
L00125E00:
    addiu v0, zero, -0x2
L00125E04:
    daddu a1, s3, zero
    xor v0, s1, v0
    daddu a0, s4, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L00125F68
    nop
L00125E20:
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
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s1, v0, zero
    addiu a0, sp, 0xF0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s1, v0, L00125EA8
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s1, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L00125EA8:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    daddu s6, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0xE8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    addiu a0, sp, 0xE0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s1, v0, L00125F2C
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L00125F2C:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    subu a3, v0, s0
    daddu a1, s0, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s4)
    subu v0, s6, s3
    daddu a1, s3, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s4)
L00125F68:
    addiu a0, sp, 0x160
L00125F6C:
    jal func_00124910
    daddu a1, s4, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s2, v0, L00125FAC
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    addiu v1, zero, 0xA
    addiu a1, sp, 0x140
    sb v1, 0x144(sp)
    sw v0, 0x140(sp)
    sb s2, 0x145(sp)
    sb zero, 0x146(sp)
    jal func_00138220
    sb zero, 0x147(sp)
    lw a0, 0x4(s4)
L00125FAC:
    addiu v0, zero, 0x18
    addiu a1, sp, 0x138
    lw v1, 0x64(a0)
    sb v0, 0x13C(sp)
    addiu v0, v1, -0x1
    sb zero, 0x13D(sp)
    sq v0, 0xA0(sp)
    sw zero, 0x138(sp)
    sb zero, 0x13E(sp)
    jal func_00138220
    sb zero, 0x13F(sp)
    lw v0, 0x0(s4)
    addiu a2, zero, 0x3A
    beql v0, a2, L00125FFC
    addiu a0, sp, 0xD8
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xD8
L00125FFC:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xD8
    jal func_001162C0
    addiu a1, zero, -0x1
    lw v0, 0x4(s4)
    daddu a0, s4, zero
    lw v0, 0x64(v0)
    jal func_00125290
    addiu s6, v0, -0x1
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
    beql s3, v0, L00126244
    daddu a0, s4, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L001260BC
    addiu a0, s4, 0x64
    addiu v0, zero, 0x13E
    beq s3, v0, L001260B8
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L001260B8
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L001260B8
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L001260B8
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L001260B8
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L001260B8
    nop
    b L00126390
    addiu a0, sp, 0x158
L001260B8:
    addiu a0, s4, 0x64
L001260BC:
    jal func_00126490
    nop
    lw s1, 0x4(v0)
    jal func_00126490
    addiu a0, s4, 0x64
    lbu s0, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s1, v0, L001260F4
    daddu a0, s4, zero
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s4, zero
L001260F4:
    jal func_00126AE0
    nop
    addiu a0, sp, 0xD0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s3, v0, L00126228
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s3, v0, L00126224
    nop
    addiu v0, zero, 0x13D
    beq s3, v0, L00126224
    nop
    addiu v0, zero, 0x121
    beq s3, v0, L00126224
    nop
    addiu v0, zero, 0x122
    beq s3, v0, L00126224
    nop
    addiu v0, zero, 0x3D
    beq s3, v0, L001261B4
    nop
    addiu v0, zero, 0x119
    beq s3, v0, L00126168
    nop
    b L0012638C
    nop
L00126168:
    beql s0, zero, L00126184
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L00126184:
    bnel s1, v0, L001261A0
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L0012638C
    nop
L001261A0:
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L0012638C
    nop
L001261B4:
    beql s0, zero, L001261D0
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L001261D0:
    bnel s1, v0, L001261EC
    lw a0, 0x4(s4)
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L0012638C
    nop
L001261EC:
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
    b L0012638C
    nop
L00126224:
    addiu v0, zero, -0x2
L00126228:
    daddu a1, s3, zero
    xor v0, s1, v0
    daddu a0, s4, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L0012638C
    nop
L00126244:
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
    daddu s3, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s1, v0, zero
    addiu a0, sp, 0xC8
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s1, v0, L001262CC
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s1, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L001262CC:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    daddu fp, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0xC0
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    addiu a0, sp, 0xB8
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s1, v0, L00126350
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, s1, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
L00126350:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    subu a3, v0, s0
    daddu a1, s0, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s4)
    subu v0, fp, s3
    daddu a1, s3, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s4)
L0012638C:
    addiu a0, sp, 0x158
L00126390:
    jal func_00124910
    daddu a1, s4, zero
    jal func_00137050
    lw a0, 0x4(s4)
    beql s2, v0, L001263D0
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    addiu v1, zero, 0xA
    addiu a1, sp, 0x130
    sb v1, 0x134(sp)
    sw v0, 0x130(sp)
    sb s2, 0x135(sp)
    sb zero, 0x136(sp)
    jal func_00138220
    sb zero, 0x137(sp)
    lw a0, 0x4(s4)
L001263D0:
    daddu a1, s6, zero
    addiu a2, zero, 0x1
    lw v0, 0x64(a0)
    addiu v0, v0, -0x1
    jal func_00136CC0
    subu a3, v0, s6
    lq v0, 0xA0(sp)
    daddu a1, s7, zero
    lw a0, 0x4(s4)
    addiu a2, zero, 0x1
    subu v0, v0, s7
    jal func_00136CC0
    addiu a3, v0, 0x1
    lw v1, 0x4(s4)
    sb zero, 0xCC(v1)
L0012640C:
    lw a1, 0x68(s4)
L00126410:
    lw v1, 0x68(s4)
    lw a0, 0x64(s4)
    addiu a1, a1, -0x1
    sll a1, a1, 3
    addiu v1, v1, -0x1
    addu a0, a0, a1
    lbu a3, 0x0(a0)
    lbu a2, 0x1(a0)
    lbu a1, 0x2(a0)
    lw a0, 0x4(a0)
    sw v1, 0x68(s4)
    sb a3, 0x0(s5)
    sb a2, 0x1(s5)
    sb a1, 0x2(s5)
    sw a0, 0x4(s5)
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
    addiu sp, sp, 0x170
}
#pragma schedule on

