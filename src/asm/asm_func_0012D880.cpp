/* ASM FALLBACK: C attempts by stopped session-12 workers (count not recorded) did not match; asm at user request for the fastest path */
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
extern "C" void func_00125370(void);
extern "C" void func_00126490(void);
extern "C" void func_00126540(void);
extern "C" void func_00126930(void);
extern "C" void func_00126960(void);
extern "C" void func_00126AE0(void);
extern "C" void func_00136CC0(void);
extern "C" void func_00136F20(void);
extern "C" void func_00137030(void);
extern "C" void func_00137050(void);
extern "C" void func_00137520(void);
extern "C" void func_00138220(void);
extern "C" void func_001386C0(void);
extern "C" void func_0013C050(void);
#pragma schedule off
extern "C" asm void func_0012D880(void) {
    addiu sp, sp, -0xC0
    sd ra, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
L0012D8A0:
    jal func_0013C050
    addiu a0, s3, 0x10
    addiu v1, zero, 0x102
    beq v0, v1, L0012D8EC
    sw v0, 0x0(s3)
    addiu v1, zero, 0x136
    beql v0, v1, L0012D8F0
    addiu a0, sp, 0x90
    lui a1, 0x7B
    lui a2, 0x7B
    daddu a0, s3, zero
    addiu a1, a1, -0x4C10
    jal func_00126960
    addiu a2, a2, -0x4BE0
    lui a1, 0x7B
    daddu a0, s3, zero
    addiu a1, a1, -0x4C20
    jal func_00126960
    addiu a2, zero, 0x102
L0012D8EC:
    addiu a0, sp, 0x90
L0012D8F0:
    jal func_00118E10
    nop
    lw a1, 0x4(s3)
    addiu a0, sp, 0x88
    lw a2, 0x28(s3)
    jal func_001386C0
    addiu a3, zero, -0x1
    addiu a0, sp, 0x90
    jal func_0011A890
    addiu a1, sp, 0x88
    jal func_00126AE0
    daddu a0, s3, zero
    lw v1, 0x90(sp)
    addiu a0, sp, 0x90
    lw v0, 0x94(sp)
    addiu a1, zero, -0x1
    sw v1, 0xB0(sp)
    jal func_001162C0
    sw v0, 0xB4(sp)
    lw a0, 0xB0(sp)
    addiu v0, zero, 0x3D
    lw v1, 0xB4(sp)
    sw a0, 0xB8(sp)
    sw v1, 0xBC(sp)
    lw v1, 0x0(s3)
    bnel v1, v0, L0012DD28
    lw a0, 0x4(s3)
    jal func_0013C050
    addiu a0, s3, 0x10
    sw v0, 0x0(s3)
    jal func_00125290
    daddu a0, s3, zero
    jal func_00126490
    addiu a0, s3, 0x64
    sb zero, 0x0(v0)
    jal func_00126490
    addiu a0, s3, 0x64
    sb zero, 0x1(v0)
    jal func_00124B60
    daddu a0, s3, zero
    lw s2, 0x0(s3)
    addiu v0, zero, 0x3F
    beql s2, v0, L0012DB88
    daddu a0, s3, zero
    addiu v0, zero, 0x13F
    beql s2, v0, L0012DA00
    addiu a0, s3, 0x64
    addiu v0, zero, 0x13E
    beq s2, v0, L0012D9FC
    nop
    addiu v0, zero, 0x13D
    beq s2, v0, L0012D9FC
    nop
    addiu v0, zero, 0x121
    beq s2, v0, L0012D9FC
    nop
    addiu v0, zero, 0x122
    beq s2, v0, L0012D9FC
    nop
    addiu v0, zero, 0x119
    beq s2, v0, L0012D9FC
    nop
    addiu v0, zero, 0x3D
    beq s2, v0, L0012D9FC
    nop
    b L0012DCD4
    addiu a0, sp, 0xA8
L0012D9FC:
    addiu a0, s3, 0x64
L0012DA00:
    jal func_00126490
    nop
    lw s1, 0x4(v0)
    jal func_00126490
    addiu a0, s3, 0x64
    lbu s0, 0x2(v0)
    addiu v0, zero, -0x1
    bnel s1, v0, L0012DA38
    daddu a0, s3, zero
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00126960
    addiu a1, a1, -0x4AB0
    daddu a0, s3, zero
L0012DA38:
    jal func_00126AE0
    nop
    addiu a0, sp, 0x80
    daddu a1, s3, zero
    jal func_00125370
    daddu a2, zero, zero
    addiu v0, zero, 0x13F
    beql s2, v0, L0012DB6C
    addiu v0, zero, -0x2
    addiu v0, zero, 0x13E
    beq s2, v0, L0012DB68
    nop
    addiu v0, zero, 0x13D
    beq s2, v0, L0012DB68
    nop
    addiu v0, zero, 0x121
    beq s2, v0, L0012DB68
    nop
    addiu v0, zero, 0x122
    beq s2, v0, L0012DB68
    nop
    addiu v0, zero, 0x3D
    beq s2, v0, L0012DAF8
    nop
    addiu v0, zero, 0x119
    beq s2, v0, L0012DAAC
    nop
    b L0012DCD0
    nop
L0012DAAC:
    beql s0, zero, L0012DAC8
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00126960
    addiu a1, a1, -0x4AE0
    addiu v0, zero, -0x2
L0012DAC8:
    bnel s1, v0, L0012DAE4
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00124AC0
    addiu a1, zero, 0xB
    b L0012DCD0
    nop
L0012DAE4:
    daddu a0, s3, zero
    jal func_00126960
    addiu a1, a1, -0x4B00
    b L0012DCD0
    nop
L0012DAF8:
    beql s0, zero, L0012DB14
    addiu v0, zero, -0x2
    lui a1, 0x7B
    daddu a0, s3, zero
    jal func_00126960
    addiu a1, a1, -0x4B30
    addiu v0, zero, -0x2
L0012DB14:
    bnel s1, v0, L0012DB30
    lw a0, 0x4(s3)
    daddu a0, s3, zero
    jal func_00124AC0
    addiu a1, zero, 0xD
    b L0012DCD0
    nop
L0012DB30:
    jal func_00137050
    nop
    lw a0, 0x4(s3)
    jal func_00137030
    daddu s0, v0, zero
    lw a0, 0x4(s3)
    daddu a2, v0, zero
    daddu a3, s0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    b L0012DCD0
    nop
L0012DB68:
    addiu v0, zero, -0x2
L0012DB6C:
    daddu a1, s2, zero
    xor v0, s1, v0
    daddu a0, s3, zero
    jal func_00124980
    sltiu a2, v0, 0x1
    b L0012DCD0
    nop
L0012DB88:
    jal func_00126AE0
    nop
    jal func_00137050
    lw a0, 0x4(s3)
    lw a0, 0x4(s3)
    daddu a2, v0, zero
    addiu a1, zero, 0x1A
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    jal func_00124970
    lw a0, 0x4(s3)
    lw a0, 0x4(s3)
    daddu s4, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    daddu s2, v0, zero
    addiu a0, sp, 0x78
    daddu a1, s3, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s3)
    beql s2, v0, L0012DC10
    lw a0, 0x4(s3)
    lw a0, 0x4(s3)
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu a2, s2, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s3)
L0012DC10:
    jal func_00124970
    nop
    lw a0, 0x4(s3)
    daddu s0, v0, zero
    addiu a1, zero, 0x18
    daddu a2, zero, zero
    daddu a3, zero, zero
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    addiu a0, sp, 0x70
    daddu a1, s3, zero
    jal func_00126540
    addiu a2, zero, 0x3A
    jal func_00124970
    lw a0, 0x4(s3)
    daddu s1, v0, zero
    addiu a0, sp, 0x68
    daddu a1, s3, zero
    jal func_00125370
    daddu a2, zero, zero
    jal func_00137050
    lw a0, 0x4(s3)
    beql s2, v0, L0012DC94
    lw a0, 0x4(s3)
    lw a0, 0x4(s3)
    daddu a2, s2, zero
    daddu a3, v0, zero
    addiu a1, zero, 0xA
    daddu t0, zero, zero
    jal func_00126930
    daddu t1, zero, zero
    lw a0, 0x4(s3)
L0012DC94:
    jal func_00124970
    nop
    lw a0, 0x4(s3)
    subu a3, v0, s1
    daddu a1, s1, zero
    jal func_00136CC0
    addiu a2, zero, 0x1
    lw a0, 0x4(s3)
    subu v0, s0, s4
    daddu a1, s4, zero
    addiu a3, v0, 0x1
    jal func_00136CC0
    addiu a2, zero, 0x1
    jal func_00124960
    lw a0, 0x4(s3)
L0012DCD0:
    addiu a0, sp, 0xA8
L0012DCD4:
    jal func_00124910
    daddu a1, s3, zero
    jal func_00137050
    lw a0, 0x4(s3)
    lw a0, 0x4(s3)
    daddu s0, v0, zero
    jal func_00136F20
    addiu a1, zero, -0x1
    beql v0, s0, L0012DD5C
    lw a0, 0x4(s3)
    lw a0, 0x4(s3)
    addiu v1, zero, 0xA
    addiu a1, sp, 0xA0
    sb v1, 0xA4(sp)
    sb v0, 0xA5(sp)
    sw s0, 0xA0(sp)
    sb zero, 0xA6(sp)
    jal func_00138220
    sb zero, 0xA7(sp)
    b L0012DD58
    nop
L0012DD28:
    jal func_00136F20
    addiu a1, zero, -0x1
    lw a0, 0x4(s3)
    addiu a2, zero, 0x14
    addiu v1, zero, 0x1
    addiu a1, sp, 0x98
    sb a2, 0x9C(sp)
    sb v0, 0x9D(sp)
    sw v1, 0x98(sp)
    sb zero, 0x9E(sp)
    jal func_00138220
    sb zero, 0x9F(sp)
L0012DD58:
    lw a0, 0x4(s3)
L0012DD5C:
    jal func_00137050
    nop
    lw a0, 0x4(s3)
    jal func_00137520
    addiu a1, sp, 0xB8
    lw a0, 0x0(s3)
    addiu v1, zero, 0x2C
    beq a0, v1, L0012D8A0
    nop
    ld ra, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xC0
}
#pragma schedule on

