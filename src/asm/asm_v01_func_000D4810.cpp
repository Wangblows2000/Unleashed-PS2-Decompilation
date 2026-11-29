/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000D6480(void);
extern "C" void func_000D64A0(void);
extern "C" void func_000D6550(void);
extern "C" void func_000D6690(void);
extern "C" void func_000E3FA0(void);
extern "C" void func_000E3FD0(void);
extern "C" void func_000E4060(void);
extern "C" void func_000E40F0(void);
extern "C" void func_000E4140(void);
extern "C" void func_00670B98(void);
extern "C" void func_006A16B8(void);
extern "C" void func_006A29F8(void);
extern "C" void func_006A2C98(void);
extern "C" void func_006A2D00(void);
#pragma schedule off
extern "C" asm void func_000D4810(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    lw s0, 0x20(a0)
    beqz s0, L000D4AC4
    daddu s1, a0, zero
    lw v1, 0x0(s0)
    sltiu at, v1, 0x8
    beql at, zero, L000D4AC8
    ld ra, 0x30(sp)
    lui a0, 0x7A
    sll v1, v1, 2
    addiu a0, a0, 0x64D0
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    lw a0, 0x8(s0)
    andi v1, a0, 0x1
    beql v1, zero, L000D4878
    lw v1, 0x8(s0)
    ori v1, a0, 0x20
    sw v1, 0x8(s0)
    lw v1, 0x8(s0)
L000D4878:
    ori v1, v1, 0x11
    sw v1, 0x8(s0)
    lw a0, 0x18(s0)
    bltzl a0, L000D489C
    addiu a0, s0, 0x1C
    jal func_000E3FA0
    lw a1, 0x8(s0)
    b L000D48B0
    sw v0, 0xA4(s0)
L000D489C:
    beql a0, zero, L000D48B4
    lw v1, 0xA4(s0)
    jal func_000E3FD0
    lw a1, 0x8(s0)
    sw v0, 0xA4(s0)
L000D48B0:
    lw v1, 0xA4(s0)
L000D48B4:
    bnel v1, zero, L000D48D0
    addiu v1, zero, 0x2
    addiu a0, zero, 0x5
    addiu v1, zero, -0x1
    sw a0, 0x0(s0)
    b L000D4AC4
    sw v1, 0x4(s0)
L000D48D0:
    b L000D4AC4
    sw v1, 0x0(s0)
    lw v0, 0xA4(s0)
    jal func_006A16B8
    lw a0, 0x50(v0)
    beql v0, zero, L000D49A0
    lw v1, -0x52F8(gp)
    jal func_000E4140
    lw a0, 0xA4(s0)
    sw v0, 0xC(s0)
    addiu v1, zero, -0x1
    lw a0, 0x9C(s0)
    beql a0, v1, L000D4998
    addiu v1, zero, 0x3
    lw v1, 0x10(s0)
    bnez v1, L000D4994
    nop
    jal func_000D6480
    lw a0, 0xA0(s0)
    lw v0, 0x9C(s0)
    addiu a1, zero, 0x1
    beql v0, a1, L000D4950
    lw a0, 0xC(s0)
    beql v0, zero, L000D493C
    lw a0, 0xC(s0)
    b L000D4960
    nop
L000D493C:
    daddu a2, zero, zero
    jal func_000D6690
    daddu a3, zero, zero
    b L000D4960
    sw v0, 0x10(s0)
L000D4950:
    daddu a2, zero, zero
    jal func_000D6550
    daddu a3, zero, zero
    sw v0, 0x10(s0)
L000D4960:
    jal func_000D64A0
    nop
    lw v1, 0x10(s0)
    bnez v1, L000D4994
    nop
    addiu v1, zero, 0x6
    addiu v0, zero, -0x2
    sw v1, 0x0(s0)
    sw v0, 0x4(s0)
    jal func_000E4060
    lw a0, 0xA4(s0)
    b L000D4AC4
    nop
L000D4994:
    addiu v1, zero, 0x3
L000D4998:
    b L000D4AC4
    sw v1, 0x0(s0)
L000D49A0:
    addiu v1, v1, 0x1
    slti at, v1, 0x97
    bnez at, L000D4AC4
    sw v1, -0x52F8(gp)
    jal func_000E4060
    lw a0, 0xA4(s0)
    addiu v1, zero, 0x1
    sw zero, -0x52F8(gp)
    b L000D4AC4
    sw v1, 0x0(s0)
    sw zero, -0x5300(gp)
    lui a3, 0xD
    sb zero, -0x52FC(gp)
    lw a2, 0xC(s0)
    lw a0, 0x10(s0)
    lw a1, 0xA4(s0)
    jal func_000E40F0
    addiu a3, a3, 0x4640
    addiu v1, zero, 0x4
    b L000D4AC4
    sw v1, 0x0(s0)
    lw v0, 0xA4(s0)
    lw s2, 0x50(v0)
    jal func_006A2D00
    daddu a0, s2, zero
    addiu v1, zero, 0x3
    bnel v0, v1, L000D4A2C
    daddu a0, s2, zero
    jal func_006A29F8
    daddu a0, s2, zero
    sll a0, v0, 11
    addiu v1, zero, 0x1
    sw a0, -0x5300(gp)
    b L000D4A34
    sb v1, -0x52FC(gp)
L000D4A2C:
    jal func_006A2C98
    nop
L000D4A34:
    lbu v1, -0x52FC(gp)
    beqz v1, L000D4AC4
    nop
    lw v0, -0x5300(gp)
    bgezl v0, L000D4A68
    addiu v0, zero, 0x7
    addiu v0, zero, 0x5
    sw v0, 0x0(s0)
    sw zero, 0x4(s0)
    jal func_000E4060
    lw a0, 0xA4(s0)
    b L000D4AC4
    nop
L000D4A68:
    sw v0, 0x0(s0)
    sw zero, 0x4(s0)
    jal func_000E4060
    lw a0, 0xA4(s0)
    beqz s0, L000D4AC4
    nop
    lw v1, 0xA8(s0)
    beql v1, zero, L000D4A94
    sw zero, 0x20(s1)
    b L000D4A98
    sw v1, 0x20(s1)
L000D4A94:
    sw zero, 0x24(s1)
L000D4A98:
    lw v1, 0x30(s1)
    addiu v1, v1, -0x1
    b L000D4AC4
    sw v1, 0x30(s1)
    jal func_00670B98
    daddu a0, zero, zero
    addiu v1, zero, 0x2
    bne v0, v1, L000D4AC4
    nop
    addiu v1, zero, 0x1
    sw v1, 0x0(s0)
L000D4AC4:
    ld ra, 0x30(sp)
L000D4AC8:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

