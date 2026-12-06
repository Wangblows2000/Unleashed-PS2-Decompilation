/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_001162C0(void);
extern "C" void func_00118E10(void);
extern "C" void func_00124910(void);
extern "C" void func_00124960(void);
extern "C" void func_00124970(void);
extern "C" void func_00124AC0(void);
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
extern "C" void SQCompiler_Statement(void);
extern "C" void func_0012CA00(void);
extern "C" void func_0012D420(void);
extern "C" void func_0012D490(void);
extern "C" void func_0012D4A0(void);
extern "C" void func_0012D4D0(void);
extern "C" void func_0012D580(void);
extern "C" void func_0012D590(void);
extern "C" void func_0012D5B0(void);
extern "C" void func_0012D5C0(void);
extern "C" void func_0012D640(void);
extern "C" void func_0012D6C0(void);
extern "C" void SQCompiler_OptionalSemicolon(void);
extern "C" void func_0012D7A0(void);
extern "C" void func_0012D7C0(void);
extern "C" void func_0012D850(void);
extern "C" void func_0012D870(void);
extern "C" void func_0012D880(void);
extern "C" void func_00132DE0(void);
extern "C" void func_00136AA0(void);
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
extern "C" void func_0013C050(void);
extern "C" void func_0013EAE0(void);
#pragma schedule off
extern "C" asm void func_0012B1A0(void) {
    addiu sp, sp, -0x270
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    daddu s4, a0, zero
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw a0, 0x4(a0)
    lw a1, 0x1C(s4)
    lbu a2, 0x58(s4)
    jal func_00138130
    daddu a3, zero, zero
    lw v1, 0x0(s4)
    addiu v0, zero, 0x127
    beql v1, v0, L0012C904
    addiu a0, s4, 0x10
    addiu v0, zero, 0x125
    beql v1, v0, L0012C6E0
    daddu a0, s4, zero
    addiu v0, zero, 0x7B
    beql v1, v0, L0012C620
    lw a0, 0x4(s4)
    addiu v0, zero, 0x133
    beql v1, v0, L0012C564
    addiu a0, sp, 0xF0
    addiu v0, zero, 0x11D
    beql v1, v0, L0012C3D8
    daddu a0, s4, zero
    addiu v0, zero, 0x123
    beql v1, v0, L0012C2D4
    lw v0, 0x4(s4)
    addiu v0, zero, 0x113
    beql v1, v0, L0012C1D0
    lw v0, 0x4(s4)
    addiu v0, zero, 0x124
    beql v1, v0, L0012C020
    addiu v0, zero, 0x11E
    addiu v0, zero, 0x11E
    beq v1, v0, L0012C01C
    nop
    addiu v0, zero, 0x11B
    beql v1, v0, L0012BF38
    daddu a0, s4, zero
    addiu v0, zero, 0x10C
    beql v1, v0, L0012BCCC
    daddu a0, s4, zero
    addiu v0, zero, 0x117
    beql v1, v0, L0012B9E0
    daddu a0, s4, zero
    addiu v0, zero, 0x114
    beql v1, v0, L0012B70C
    daddu a0, s4, zero
    addiu v0, zero, 0x115
    beql v1, v0, L0012B5B0
    daddu a0, s4, zero
    addiu v0, zero, 0x112
    beql v1, v0, L0012B428
    lw a0, 0x4(s4)
    addiu v0, zero, 0x110
    beql v1, v0, L0012B2CC
    daddu a0, s4, zero
    addiu v0, zero, 0x3B
    beql v1, v0, L0012B2BC
    addiu a0, s4, 0x10
    b L0012C984
    addiu a0, sp, 0xA8
L0012B2BC:
    jal func_0013C050
    nop
    b L0012C9C8
    sw v0, 0x0(s4)
L0012B2CC:
    jal func_00126AE0
    daddu s2, zero, zero
    addiu a0, sp, 0x220
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x28
    jal func_00128410
    daddu a0, s4, zero
    addiu a0, sp, 0x218
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x29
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
    jal func_00137200
    daddu s1, v0, zero
    daddu s0, v0, zero
    jal func_0012B1A0
    daddu a0, s4, zero
    lw v1, 0x0(s4)
    addiu v0, zero, 0x7D
    beql v1, v0, L0012B368
    daddu a1, s0, zero
    addiu v0, zero, 0x111
    beq v1, v0, L0012B364
    nop
    jal SQCompiler_OptionalSemicolon
    daddu a0, s4, zero
L0012B364:
    daddu a1, s0, zero
L0012B368:
    jal func_0012D6C0
    daddu a0, s4, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw v1, 0x0(s4)
    daddu s0, v0, zero
    addiu v0, zero, 0x111
    bnel v1, v0, L0012B408
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00137200
    daddiu s2, zero, 0x1
    lw a0, 0x4(s4)
    daddu s3, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s5, v0, zero
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_0012B1A0
    daddu a0, s4, zero
    jal SQCompiler_OptionalSemicolon
    daddu a0, s4, zero
    daddu a1, s3, zero
    jal func_0012D6C0
    daddu a0, s4, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s5
    daddu a1, s5, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s4)
L0012B408:
    subu v1, s0, s1
    andi v0, s2, 0xFF
    daddu a1, s1, zero
    addu a3, v1, v0
    jal func_00136CC0
    addiu a2, zero, 0x1
    b L0012C9CC
    lw v1, 0x4(s4)
L0012B428:
    jal func_00137200
    nop
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s2, v0, zero
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x210
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x28
    jal func_00128410
    daddu a0, s4, zero
    addiu a0, sp, 0x208
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x29
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x24
    daddu s1, v0, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x30
    daddu s0, v0, zero
    addiu a1, gp, -0x74EC
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0xAC
    lw v0, 0x4(s4)
    addiu a1, gp, -0x74E8
    jal func_0012D7C0
    addiu a0, v0, 0xB8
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
    jal func_00137200
    daddu s3, v0, zero
    daddu s5, v0, zero
    jal func_0012B1A0
    daddu a0, s4, zero
    daddu a1, s5, zero
    jal func_0012D6C0
    daddu a0, s4, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu v0, s2, v0
    addiu a3, v0, -0x1
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s3
    daddu a1, s3, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x24
    subu s1, v0, s1
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x30
    subu a2, v0, s0
    blez a2, L0012B578
    nop
    lw a1, 0x4(s4)
    daddu a3, s2, zero
    jal func_0012D640
    daddu a0, s4, zero
L0012B578:
    blezl s1, L0012B594
    lw v0, 0x4(s4)
    lw a1, 0x4(s4)
    daddu a2, s1, zero
    jal func_0012D5C0
    daddu a0, s4, zero
    lw v0, 0x4(s4)
L0012B594:
    jal func_0012D5B0
    addiu a0, v0, 0xAC
    lw v0, 0x4(s4)
    jal func_0012D5B0
    addiu a0, v0, 0xB8
    b L0012C9C8
    nop
L0012B5B0:
    jal func_00126AE0
    nop
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00137200
    daddu s3, v0, zero
    daddu s0, v0, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x24
    daddu s2, v0, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x30
    daddu s1, v0, zero
    addiu a1, gp, -0x74F4
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0xAC
    lw v0, 0x4(s4)
    addiu a1, gp, -0x74F0
    jal func_0012D7C0
    addiu a0, v0, 0xB8
    jal func_0012B1A0
    daddu a0, s4, zero
    daddu a1, s0, zero
    jal func_0012D6C0
    daddu a0, s4, zero
    addiu a0, sp, 0x200
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x112
    jal func_00124970
    lw a0, 0x4(s4)
    daddu s5, v0, zero
    addiu a0, sp, 0x1F8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x28
    jal func_00128410
    daddu a0, s4, zero
    addiu a0, sp, 0x1F0
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x29
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00124970
    daddu s0, v0, zero
    lw a0, 0x4(s4)
    subu v0, s3, v0
    daddu a2, s0, zero
    addiu a3, v0, -0x1
    addiu a1, zero, 0x19
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x24
    subu s0, v0, s2
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x30
    subu a2, v0, s1
    blez a2, L0012B6D4
    nop
    lw a1, 0x4(s4)
    daddu a3, s5, zero
    jal func_0012D640
    daddu a0, s4, zero
L0012B6D4:
    blezl s0, L0012B6F0
    lw v0, 0x4(s4)
    lw a1, 0x4(s4)
    daddu a2, s0, zero
    jal func_0012D5C0
    daddu a0, s4, zero
    lw v0, 0x4(s4)
L0012B6F0:
    jal func_0012D5B0
    addiu a0, v0, 0xAC
    lw v0, 0x4(s4)
    jal func_0012D5B0
    addiu a0, v0, 0xB8
    b L0012C9C8
    nop
L0012B70C:
    jal func_00126AE0
    nop
    jal func_00137200
    lw a0, 0x4(s4)
    daddu s7, v0, zero
    addiu a0, sp, 0x1D8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x28
    lw v1, 0x0(s4)
    addiu v0, zero, 0x11B
    bnel v1, v0, L0012B750
    addiu v0, zero, 0x3B
    jal func_0012D880
    daddu a0, s4, zero
    b L0012B76C
    addiu a0, sp, 0x1D0
L0012B750:
    beq v1, v0, L0012B768
    nop
    jal func_00128410
    daddu a0, s4, zero
    jal func_00137050
    lw a0, 0x4(s4)
L0012B768:
    addiu a0, sp, 0x1D0
L0012B76C:
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3B
    jal func_00124960
    lw a0, 0x4(s4)
    jal func_00124970
    lw a0, 0x4(s4)
    lw v1, 0x0(s4)
    daddu fp, v0, zero
    addiu v0, zero, 0x3B
    beq v1, v0, L0012B7D4
    addiu s1, zero, -0x1
    jal func_00128410
    daddu a0, s4, zero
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
    daddu s1, v0, zero
L0012B7D4:
    addiu a0, sp, 0x1C8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3B
    jal func_00124960
    lw a0, 0x4(s4)
    jal func_00124970
    lw a0, 0x4(s4)
    lw v1, 0x0(s4)
    addiu s2, v0, 0x1
    addiu v0, zero, 0x29
    beql v1, v0, L0012B81C
    addiu a0, sp, 0x1C0
    jal func_00128410
    daddu a0, s4, zero
    jal func_00137050
    lw a0, 0x4(s4)
    addiu a0, sp, 0x1C0
L0012B81C:
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x29
    jal func_00124960
    lw a0, 0x4(s4)
    jal func_00124970
    lw a0, 0x4(s4)
    subu v0, v0, s2
    addiu a0, sp, 0x1E0
    jal func_0012D590
    addiu s0, v0, 0x1
    blezl s0, L0012B88C
    lw v0, 0x4(s4)
    b L0012B870
    daddu s3, zero, zero
L0012B858:
    jal func_0012D580
    addu a1, s2, s3
    daddu a1, v0, zero
    jal func_0012D4D0
    addiu a0, sp, 0x1E0
    addiu s3, s3, 0x1
L0012B870:
    slt v0, s3, s0
    bnel v0, zero, L0012B858
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_0012D4A0
    daddu a1, s0, zero
    lw v0, 0x4(s4)
L0012B88C:
    jal func_0012D870
    addiu a0, v0, 0x24
    daddu s2, v0, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x30
    daddu s6, v0, zero
    addiu a1, gp, -0x74FC
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0xAC
    lw v0, 0x4(s4)
    addiu a1, gp, -0x74F8
    jal func_0012D7C0
    addiu a0, v0, 0xB8
    jal func_0012B1A0
    daddu a0, s4, zero
    jal func_00124970
    lw a0, 0x4(s4)
    blez s0, L0012B90C
    daddu s5, v0, zero
    b L0012B900
    daddu s3, zero, zero
L0012B8E8:
    jal func_0012D490
    daddu a1, s3, zero
    lw a0, 0x4(s4)
    jal func_00138220
    daddu a1, v0, zero
    addiu s3, s3, 0x1
L0012B900:
    slt v0, s3, s0
    bnel v0, zero, L0012B8E8
    addiu a0, sp, 0x1E0
L0012B90C:
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu v0, fp, v0
    addiu a3, v0, -0x1
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    blezl s1, L0012B95C
    daddu a1, s7, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s1
    daddu a1, s1, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    daddu a1, s7, zero
L0012B95C:
    jal func_0012D6C0
    daddu a0, s4, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x24
    subu s0, v0, s2
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x30
    subu a2, v0, s6
    blez a2, L0012B99C
    nop
    lw a1, 0x4(s4)
    daddu a3, s5, zero
    jal func_0012D640
    daddu a0, s4, zero
L0012B99C:
    blezl s0, L0012B9B8
    lw v0, 0x4(s4)
    lw a1, 0x4(s4)
    daddu a2, s0, zero
    jal func_0012D5C0
    daddu a0, s4, zero
    lw v0, 0x4(s4)
L0012B9B8:
    jal func_0012D5B0
    addiu a0, v0, 0xAC
    lw v0, 0x4(s4)
    jal func_0012D5B0
    addiu a0, v0, 0xB8
    addiu a0, sp, 0x1E0
    jal func_0012D420
    addiu a1, zero, -0x1
    b L0012C9C8
    nop
L0012B9E0:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x1A8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x28
    addiu a0, sp, 0x1A0
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x1B0
    jal func_0012D7A0
    addiu a1, sp, 0x1A0
    lw v1, 0x0(s4)
    addiu v0, zero, 0x2C
    bnel v1, v0, L0012BA5C
    lw a1, 0x4(s4)
    addiu a0, sp, 0x1B8
    jal func_0012D7A0
    addiu a1, sp, 0x1B0
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x198
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x1B0
    jal func_0012D7A0
    addiu a1, sp, 0x198
    b L0012BA80
    addiu a0, sp, 0x188
L0012BA5C:
    lui a2, 0x7B
    addiu a0, sp, 0x190
    addiu a2, a2, -0x49B0
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0x1B8
    jal func_0012D7A0
    addiu a1, sp, 0x190
    addiu a0, sp, 0x188
L0012BA80:
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x118
    jal func_00137200
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    addiu a0, sp, 0x180
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu a0, sp, 0x178
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x29
    jal func_00137030
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s2, v0, zero
    jal func_00137520
    addiu a1, sp, 0x1B8
    lw a0, 0x4(s4)
    daddu s1, v0, zero
    addiu a1, zero, 0x14
    daddu a2, s1, zero
    addiu a3, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
    jal func_00137520
    addiu a1, sp, 0x1B0
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    addiu a1, zero, 0x14
    addiu a3, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a1, 0x4(s4)
    lui a2, 0x7B
    addiu a0, sp, 0x170
    addiu a2, a2, -0x49C0
    jal func_001386C0
    addiu a3, zero, -0x1
    lw a0, 0x4(s4)
    jal func_00137520
    addiu a1, sp, 0x170
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    addiu a1, zero, 0x14
    addiu a3, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s5, v0, zero
    addiu a1, zero, 0x33
    daddu a2, s2, zero
    daddu a3, zero, zero
    daddu t0, s1, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s3, v0, zero
    daddu a2, s2, zero
    daddu t0, s1, zero
    addiu a1, zero, 0x34
    daddu a3, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x24
    daddu s2, v0, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x30
    daddu s1, v0, zero
    addiu a1, gp, -0x7504
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0xAC
    lw v0, 0x4(s4)
    addiu a1, gp, -0x7500
    jal func_0012D7C0
    addiu a0, v0, 0xB8
    jal func_0012B1A0
    daddu a0, s4, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu v0, s5, v0
    addiu a3, v0, -0x1
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s3
    daddu a1, s3, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s3
    addiu a1, s3, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    daddu a1, s0, zero
    jal func_0012D6C0
    daddu a0, s4, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x24
    subu s0, v0, s2
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x30
    subu a2, v0, s1
    blez a2, L0012BC94
    nop
    lw a1, 0x4(s4)
    addiu a3, s3, -0x1
    jal func_0012D640
    daddu a0, s4, zero
L0012BC94:
    blezl s0, L0012BCB0
    lw v0, 0x4(s4)
    lw a1, 0x4(s4)
    daddu a2, s0, zero
    jal func_0012D5C0
    daddu a0, s4, zero
    lw v0, 0x4(s4)
L0012BCB0:
    jal func_0012D5B0
    addiu a0, v0, 0xAC
    lw v0, 0x4(s4)
    jal func_0012D5B0
    addiu a0, v0, 0xB8
    b L0012C9C8
    nop
L0012BCCC:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x168
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x28
    jal func_00128410
    daddu a0, s4, zero
    addiu a0, sp, 0x160
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x29
    addiu a0, sp, 0x158
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x7B
    jal func_00137030
    lw a0, 0x4(s4)
    daddu s3, v0, zero
    addiu s1, zero, -0x1
    lw v0, 0x4(s4)
    daddiu s2, zero, 0x1
    daddu s0, s1, zero
    jal func_0012D870
    addiu a0, v0, 0x24
    daddu s5, v0, zero
    addiu a1, gp, -0x7508
    lw v0, 0x4(s4)
    jal func_0012D7C0
    addiu a0, v0, 0xAC
    b L0012BE68
    lw v1, 0x0(s4)
L0012BD4C:
    bnel s2, zero, L0012BD9C
    daddu a0, s4, zero
    lw a0, 0x4(s4)
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00124970
    daddu s0, v0, zero
    lw a0, 0x4(s4)
    subu a3, v0, s1
    daddu a1, s1, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    daddu a0, s4, zero
L0012BD9C:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x150
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu a0, sp, 0x148
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s1, v0, zero
    addiu a1, zero, 0xF
    daddu a2, s1, zero
    daddu a3, s1, zero
    daddu t0, s3, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s4)
    daddu a2, s1, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu v0, zero, -0x1
    beql s0, v0, L0012BE34
    lw a0, 0x4(s4)
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s0
    daddu a1, s0, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s4)
L0012BE34:
    jal func_00124970
    nop
    lw a0, 0x4(s4)
    jal func_00137200
    daddu s1, v0, zero
    daddu s2, v0, zero
    jal SQCompiler_Statement
    daddu a0, s4, zero
    lw a0, 0x4(s4)
    jal func_00137210
    daddu a1, s2, zero
    daddu s2, zero, zero
    lw v1, 0x0(s4)
L0012BE68:
    addiu v0, zero, 0x12C
    beq v1, v0, L0012BD4C
    nop
    addiu v0, zero, -0x1
    beql s1, v0, L0012BEA0
    lw v1, 0x0(s4)
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s1
    daddu a1, s1, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw v1, 0x0(s4)
L0012BEA0:
    addiu v0, zero, 0x12D
    bnel v1, v0, L0012BEE8
    addiu a0, sp, 0x138
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x140
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00137200
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal SQCompiler_Statement
    daddu a0, s4, zero
    lw a0, 0x4(s4)
    jal func_00137210
    daddu a1, s0, zero
    addiu a0, sp, 0x138
L0012BEE8:
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x7D
    jal func_00137050
    lw a0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0x24
    subu a2, v0, s5
    blezl a2, L0012BF24
    lw v0, 0x4(s4)
    lw a1, 0x4(s4)
    jal func_0012D5C0
    daddu a0, s4, zero
    lw v0, 0x4(s4)
L0012BF24:
    jal func_0012D5B0
    addiu a0, v0, 0xAC
    b L0012C9C8
    nop
L0012BF34:
    daddu a0, s4, zero
L0012BF38:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x128
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x130
    jal func_0012D7A0
    addiu a1, sp, 0x128
    lw v1, 0x0(s4)
    addiu v0, zero, 0x3D
    bnel v1, v0, L0012BFC8
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x120
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    beql v0, s0, L0012BFF0
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    daddu a3, s0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012BFEC
    nop
L0012BFC8:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    daddu a2, v0, zero
    addiu a1, zero, 0x14
    addiu a3, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
L0012BFEC:
    lw a0, 0x4(s4)
L0012BFF0:
    jal func_00137050
    nop
    lw a0, 0x4(s4)
    jal func_00137520
    addiu a1, sp, 0x130
    lw a0, 0x0(s4)
    addiu v1, zero, 0x2C
    beq a0, v1, L0012BF34
    nop
    b L0012C9C8
    nop
L0012C01C:
    addiu v0, zero, 0x11E
L0012C020:
    bnel v1, v0, L0012C030
    lw v0, 0x4(s4)
    b L0012C03C
    addiu s1, zero, 0x13
L0012C030:
    addiu v1, zero, 0x1
    addiu s1, zero, 0x31
    sb v1, 0x21(v0)
L0012C03C:
    jal func_0013C050
    addiu a0, s4, 0x10
    sw v0, 0x0(s4)
    lw v0, 0x18(s4)
    xori v0, v0, 0xA
    sltiu v0, v0, 0x1
    bnez v0, L0012C068
    nop
    lw v0, 0x0(s4)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
L0012C068:
    bnez v0, L0012C07C
    nop
    lw v0, 0x0(s4)
    xori v0, v0, 0x7D
    sltiu v0, v0, 0x1
L0012C07C:
    bnez v0, L0012C090
    nop
    lw v0, 0x0(s4)
    xori v0, v0, 0x3B
    sltiu v0, v0, 0x1
L0012C090:
    bnel v0, zero, L0012C160
    addiu v0, zero, 0x13
    lw v0, 0x4(s4)
    addiu a0, sp, 0x118
    daddu a1, s4, zero
    daddu a2, zero, zero
    lw v0, 0x64(v0)
    addiu v0, v0, -0x1
    jal func_00125370
    addiu s0, v0, 0x1
    b L0012C0DC
    lw v1, 0x0(s4)
L0012C0C0:
    jal func_00137050
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00128410
    daddu a0, s4, zero
    lw v1, 0x0(s4)
L0012C0DC:
    addiu v0, zero, 0x2C
    beq v1, v0, L0012C0C0
    nop
    addiu v0, zero, 0x13
    bnel s1, v0, L0012C128
    lw v0, 0x4(s4)
    lw a0, 0x4(s4)
    lw v0, 0xC8(a0)
    blez v0, L0012C124
    nop
    sb v0, 0x26D(sp)
    addiu a1, sp, 0x268
    addiu v0, zero, 0x39
    sw zero, 0x268(sp)
    sb v0, 0x26C(sp)
    sb zero, 0x26E(sp)
    jal func_00138220
    sb zero, 0x26F(sp)
L0012C124:
    lw v0, 0x4(s4)
L0012C128:
    sw s0, 0x0(v0)
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    addiu v1, zero, 0x1
    addiu a1, sp, 0x260
    sb v1, 0x265(sp)
    sw v0, 0x260(sp)
    sb s1, 0x264(sp)
    sb zero, 0x266(sp)
    jal func_00138220
    sb zero, 0x267(sp)
    b L0012C9C8
    nop
L0012C160:
    bnel s1, v0, L0012C19C
    lw v1, 0x4(s4)
    lw a0, 0x4(s4)
    lw v0, 0xC8(a0)
    blez v0, L0012C198
    nop
    sb v0, 0x25D(sp)
    addiu a1, sp, 0x258
    addiu v0, zero, 0x39
    sw zero, 0x258(sp)
    sb v0, 0x25C(sp)
    sb zero, 0x25E(sp)
    jal func_00138220
    sb zero, 0x25F(sp)
L0012C198:
    lw v1, 0x4(s4)
L0012C19C:
    addiu a0, zero, -0x1
    addiu v0, zero, 0xFF
    addiu a1, sp, 0x250
    sw a0, 0x0(v1)
    lw a0, 0x4(s4)
    sb v0, 0x255(sp)
    sb s1, 0x254(sp)
    sw zero, 0x250(sp)
    sb zero, 0x256(sp)
    jal func_00138220
    sb zero, 0x257(sp)
    b L0012C9C8
    nop
L0012C1D0:
    lw v0, 0xB0(v0)
    bnel v0, zero, L0012C1F0
    lw a0, 0x4(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B60
    lw a0, 0x4(s4)
L0012C1F0:
    lw v1, 0xB0(a0)
    lw v0, 0xAC(a0)
    addiu v1, v1, -0x1
    sll v1, v1, 2
    addu v0, v0, v1
    lw v0, 0x0(v0)
    blezl v0, L0012C234
    lw a0, 0x4(s4)
    sb v0, 0x24D(sp)
    addiu a1, sp, 0x248
    addiu v0, zero, 0x39
    sw zero, 0x248(sp)
    sb v0, 0x24C(sp)
    sb zero, 0x24E(sp)
    jal func_00138220
    sb zero, 0x24F(sp)
    lw a0, 0x4(s4)
L0012C234:
    addiu v1, zero, 0x18
    addiu v0, zero, -0x4D2
    addiu a1, sp, 0x240
    sb v1, 0x244(sp)
    sw v0, 0x240(sp)
    sb zero, 0x245(sp)
    sb zero, 0x246(sp)
    jal func_00138220
    sb zero, 0x247(sp)
    lw v0, 0x4(s4)
    lw a0, 0x64(v0)
    addiu s0, v0, 0x24
    lw v1, 0x28(v0)
    lw v0, 0x2C(v0)
    sltu at, v1, v0
    bnez at, L0012C29C
    addiu s1, a0, -0x1
    sll s2, v1, 1
    beql s2, zero, L0012C284
    addiu s2, zero, 0x4
L0012C284:
    lw a0, 0x0(s0)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s2, 2
    sw v0, 0x0(s0)
    sw s2, 0x8(s0)
L0012C29C:
    lw v1, 0x4(s0)
    addiu v0, v1, 0x1
    sw v0, 0x4(s0)
    sll v1, v1, 2
    lw v0, 0x0(s0)
    addu v0, v0, v1
    beql v0, zero, L0012C2C4
    addiu a0, s4, 0x10
    sw s1, 0x0(v0)
    addiu a0, s4, 0x10
L0012C2C4:
    jal func_0013C050
    nop
    b L0012C9C8
    sw v0, 0x0(s4)
L0012C2D4:
    lw v0, 0xBC(v0)
    bnel v0, zero, L0012C2F4
    lw a0, 0x4(s4)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4B90
    lw a0, 0x4(s4)
L0012C2F4:
    lw v1, 0xBC(a0)
    lw v0, 0xB8(a0)
    addiu v1, v1, -0x1
    sll v1, v1, 2
    addu v0, v0, v1
    lw v0, 0x0(v0)
    blezl v0, L0012C338
    lw a0, 0x4(s4)
    sb v0, 0x23D(sp)
    addiu a1, sp, 0x238
    addiu v0, zero, 0x39
    sw zero, 0x238(sp)
    sb v0, 0x23C(sp)
    sb zero, 0x23E(sp)
    jal func_00138220
    sb zero, 0x23F(sp)
    lw a0, 0x4(s4)
L0012C338:
    addiu v1, zero, 0x18
    addiu v0, zero, -0x4D2
    addiu a1, sp, 0x230
    sb v1, 0x234(sp)
    sw v0, 0x230(sp)
    sb zero, 0x235(sp)
    sb zero, 0x236(sp)
    jal func_00138220
    sb zero, 0x237(sp)
    lw v0, 0x4(s4)
    lw a0, 0x64(v0)
    addiu s0, v0, 0x30
    lw v1, 0x34(v0)
    lw v0, 0x38(v0)
    sltu at, v1, v0
    bnez at, L0012C3A0
    addiu s1, a0, -0x1
    sll s2, v1, 1
    beql s2, zero, L0012C388
    addiu s2, zero, 0x4
L0012C388:
    lw a0, 0x0(s0)
    sll a1, v0, 2
    jal func_0013EAE0
    sll a2, s2, 2
    sw v0, 0x0(s0)
    sw s2, 0x8(s0)
L0012C3A0:
    lw v1, 0x4(s0)
    addiu v0, v1, 0x1
    sw v0, 0x4(s0)
    sll v1, v1, 2
    lw v0, 0x0(s0)
    addu v0, v0, v1
    beql v0, zero, L0012C3C8
    addiu a0, s4, 0x10
    sw s1, 0x0(v0)
    addiu a0, s4, 0x10
L0012C3C8:
    jal func_0013C050
    nop
    b L0012C9C8
    sw v0, 0x0(s4)
L0012C3D8:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x108
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x110
    jal func_0012D7A0
    addiu a1, sp, 0x108
    lw a0, 0x4(s4)
    jal func_00136F20
    daddu a1, zero, zero
    lw a0, 0x4(s4)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136AA0
    addiu a1, sp, 0x110
    lw a0, 0x4(s4)
    daddu a2, s0, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw v1, 0x0(s4)
    addiu v0, zero, 0x12B
    bnel v1, v0, L0012C4E8
    lw v1, 0x0(s4)
    daddu a0, s4, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
    b L0012C4E4
    nop
L0012C468:
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0x100
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0x110
    jal func_0012D7A0
    addiu a1, sp, 0x100
    lw a0, 0x4(s4)
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    daddu s0, v0, zero
    jal func_00136AA0
    addiu a1, sp, 0x110
    lw a0, 0x4(s4)
    daddu a2, s0, zero
    daddu a3, v0, zero
    addiu a1, zero, 0x1
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw v1, 0x0(s4)
    addiu v0, zero, 0x12B
    bne v1, v0, L0012C4E4
    nop
    daddu a0, s4, zero
    addiu a1, zero, 0xE
    jal func_001264B0
    daddu a2, zero, zero
L0012C4E4:
    lw v1, 0x0(s4)
L0012C4E8:
    addiu v0, zero, 0x12B
    beq v1, v0, L0012C468
    nop
    addiu a0, sp, 0xF8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x28
    daddu a0, s4, zero
    jal func_00128840
    addiu a1, sp, 0x110
    lw a0, 0x4(s4)
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s0, v0, zero
    lw v0, 0x4(s4)
    jal func_00128830
    addiu a0, v0, 0x3C
    lw a0, 0x4(s4)
    addiu a3, v0, -0x1
    daddu a2, s0, zero
    addiu a1, zero, 0x30
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    jal func_00137050
    lw a0, 0x4(s4)
    b L0012C9C8
    nop
L0012C564:
    jal func_001283F0
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00125290
    daddu a0, s4, zero
    addiu a0, s4, 0x64
    jal func_00126490
    addiu s0, zero, 0x1
    sb s0, 0x0(v0)
    jal func_00126490
    addiu a0, s4, 0x64
    sb zero, 0x1(v0)
    jal func_00132DE0
    daddu a0, s4, zero
    addiu a0, sp, 0xE8
    jal func_00124910
    daddu a1, s4, zero
    addiu a0, sp, 0xF0
    jal func_001283C0
    addiu a1, sp, 0xE8
    lw v1, 0xF4(sp)
    addiu v0, zero, -0x1
    bnel v1, v0, L0012C5DC
    lw v1, 0xF4(sp)
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4960
    lw v1, 0xF4(sp)
L0012C5DC:
    addiu v0, zero, -0x2
    bnel v1, v0, L0012C60C
    lui a1, 0x7B
    jal func_0012CA00
    daddu a0, s4, zero
    daddu a0, s4, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    jal func_00137050
    lw a0, 0x4(s4)
    b L0012C9C8
    nop
L0012C60C:
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x49A0
    b L0012C9C8
    nop
L0012C620:
    jal func_00137200
    nop
    daddu s0, v0, zero
    jal func_0013C050
    addiu a0, s4, 0x10
    b L0012C668
    sw v0, 0x0(s4)
L0012C63C:
    jal func_0012B1A0
    daddu a0, s4, zero
    lw v1, 0x18(s4)
    addiu v0, zero, 0x7D
    beql v1, v0, L0012C66C
    lw v1, 0x0(s4)
    addiu v0, zero, 0x3B
    beq v1, v0, L0012C668
    nop
    jal SQCompiler_OptionalSemicolon
    daddu a0, s4, zero
L0012C668:
    lw v1, 0x0(s4)
L0012C66C:
    addiu v0, zero, 0x7D
    beql v1, v0, L0012C694
    addiu a2, zero, 0x7D
    addiu v0, zero, 0x12D
    beq v1, v0, L0012C690
    nop
    addiu v0, zero, 0x12C
    bne v1, v0, L0012C63C
    nop
L0012C690:
    addiu a2, zero, 0x7D
L0012C694:
    beql v1, a2, L0012C6B0
    addiu a0, sp, 0xE0
    lui a1, 0x7B
    daddu a0, s4, zero
    jal func_00126960
    addiu a1, a1, -0x4C20
    addiu a0, sp, 0xE0
L0012C6B0:
    jal func_00118E10
    nop
    jal func_00126AE0
    daddu a0, s4, zero
    addiu a0, sp, 0xE0
    jal func_001162C0
    addiu a1, zero, -0x1
    lw a0, 0x4(s4)
    jal func_00137210
    daddu a1, s0, zero
    b L0012C9C8
    nop
L0012C6E0:
    jal func_00126AE0
    nop
    lw a0, 0x4(s4)
    addiu a1, zero, 0x38
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw v1, 0x4(s4)
    lw v0, 0xC8(v1)
    addiu v0, v0, 0x1
    sw v0, 0xC8(v1)
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0xAC
    beql v0, zero, L0012C744
    lw v0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v1, 0x0(v0)
    addiu v1, v1, 0x1
    sw v1, 0x0(v0)
    lw v0, 0x4(s4)
L0012C744:
    jal func_0012D870
    addiu a0, v0, 0xB8
    beql v0, zero, L0012C770
    lw a0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v1, 0x0(v0)
    addiu v1, v1, 0x1
    sw v1, 0x0(v0)
    lw a0, 0x4(s4)
L0012C770:
    jal func_00124970
    nop
    daddu s0, v0, zero
    jal func_0012B1A0
    daddu a0, s4, zero
    lw v1, 0x4(s4)
    addiu a1, zero, 0x39
    addiu a2, zero, 0x1
    daddu a3, zero, zero
    daddu t0, zero, zero
    lw v0, 0xC8(v1)
    addiu v0, v0, -0x1
    sw v0, 0xC8(v1)
    lw a0, 0x4(s4)
    jal func_00126930
    daddu t1, zero, zero
    lw v0, 0x4(s4)
    jal func_0012D870
    addiu a0, v0, 0xAC
    beql v0, zero, L0012C7E0
    lw v0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D850
    addiu a0, v0, 0xAC
    lw v1, 0x0(v0)
    addiu v1, v1, -0x1
    sw v1, 0x0(v0)
    lw v0, 0x4(s4)
L0012C7E0:
    jal func_0012D870
    addiu a0, v0, 0xB8
    beql v0, zero, L0012C80C
    lw a0, 0x4(s4)
    lw v0, 0x4(s4)
    jal func_0012D850
    addiu a0, v0, 0xB8
    lw v1, 0x0(v0)
    addiu v1, v1, -0x1
    sw v1, 0x0(v0)
    lw a0, 0x4(s4)
L0012C80C:
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    jal func_00124970
    daddu s2, v0, zero
    lw a0, 0x4(s4)
    subu a3, v0, s0
    daddu a1, s0, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    addiu a0, sp, 0xD0
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x126
    addiu a0, sp, 0xC8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x28
    addiu a0, sp, 0xC0
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x102
    addiu a0, sp, 0xD8
    jal func_0012D7A0
    addiu a1, sp, 0xC0
    addiu a0, sp, 0xB8
    daddu a1, s4, zero
    jal func_00126540
    addiu a2, zero, 0x29
    jal func_00137200
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    daddu s1, v0, zero
    jal func_00137520
    addiu a1, sp, 0xD8
    lw a0, 0x4(s4)
    daddu a1, s0, zero
    daddu a3, v0, zero
    jal func_00136CC0
    daddu a2, zero, zero
    jal func_0012B1A0
    daddu a0, s4, zero
    jal func_00124970
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    subu a3, v0, s2
    daddu a1, s2, zero
    daddu a2, zero, zero
    daddu t0, zero, zero
    jal func_00136C80
    daddu t1, zero, zero
    daddu a1, s1, zero
    jal func_0012D6C0
    daddu a0, s4, zero
    b L0012C9C8
    nop
L0012C904:
    jal func_0013C050
    nop
    sw v0, 0x0(s4)
    addiu a0, sp, 0xB0
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    b L0012C944
    lw v1, 0x0(s4)
L0012C928:
    jal func_00137050
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00128410
    daddu a0, s4, zero
    lw v1, 0x0(s4)
L0012C944:
    addiu v0, zero, 0x2C
    beq v1, v0, L0012C928
    nop
    jal func_00137050
    lw a0, 0x4(s4)
    lw a0, 0x4(s4)
    addiu v1, zero, 0x3A
    addiu a1, sp, 0x228
    sb v1, 0x22C(sp)
    sb v0, 0x22D(sp)
    sw zero, 0x228(sp)
    sb zero, 0x22E(sp)
    jal func_00138220
    sb zero, 0x22F(sp)
    b L0012C9C8
    nop
L0012C984:
    daddu a1, s4, zero
    jal func_00125370
    daddu a2, zero, zero
    b L0012C9B4
    lw v1, 0x0(s4)
L0012C998:
    jal func_00137050
    lw a0, 0x4(s4)
    jal func_00126AE0
    daddu a0, s4, zero
    jal func_00128410
    daddu a0, s4, zero
    lw v1, 0x0(s4)
L0012C9B4:
    addiu v0, zero, 0x2C
    beq v1, v0, L0012C998
    nop
    jal func_00137050
    lw a0, 0x4(s4)
L0012C9C8:
    lw v1, 0x4(s4)
L0012C9CC:
    sb zero, 0xCC(v1)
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
    addiu sp, sp, 0x270
}
#pragma schedule on

