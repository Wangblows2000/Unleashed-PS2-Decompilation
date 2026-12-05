/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_0010DB10(void);
extern "C" void func_002C1850(void);
extern "C" void func_002C2510(void);
extern "C" void func_003432D0(void);
extern "C" void func_00343A90(void);
extern "C" void func_0040E580(void);
extern "C" void func_0040E5D0(void);
extern "C" void func_0040E5E0(void);
extern "C" void func_0040E5F0(void);
extern "C" void func_0040E600(void);
extern "C" void func_0040E660(void);
extern "C" void func_004AF220(void);
extern "C" void func_004B4700(void);
extern "C" void func_004B4E10(void);
extern "C" void func_004BDA40(void);
extern "C" void func_00539F80(void);
#pragma schedule off
extern "C" asm void func_004B9DC0(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    jal func_0040E580
    sq s0, 0x0(sp)
    jal func_0040E600
    daddu a0, v0, zero
    andi s2, v0, 0xFFFF
    beqz s2, L004BA114
    sh v0, 0x68A(s3)
    jal func_0040E580
    nop
    jal func_0040E660
    daddu a0, v0, zero
    jal func_0040E580
    daddu s0, v0, zero
    jal func_0040E5E0
    daddu a0, v0, zero
    andi a1, v0, 0xFFFF
    addiu v0, zero, 0x3
    beql s0, v0, L004B9E8C
    addiu v0, zero, 0x3
    addiu v0, zero, 0x4
    beq s0, v0, L004B9E88
    nop
    andi v0, a1, 0xFFFF
    andi a0, s2, 0xFFFF
    sll v1, v0, 1
    lui v0, 0x80
    addiu v0, v0, 0x2C70
    addu v0, v0, v1
    lhu v0, 0x0(v0)
    beql a0, v0, L004B9E64
    sh zero, 0x68A(s3)
    addiu v0, zero, 0x1
    bne s0, v0, L004B9E88
    nop
    sh zero, 0x68A(s3)
L004B9E64:
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E5F0
    daddu a1, zero, zero
    sb zero, 0x61A(s3)
    daddu v0, zero, zero
    b L004BA118
    sb zero, 0x60E(s3)
L004B9E88:
    addiu v0, zero, 0x3
L004B9E8C:
    bne s0, v0, L004B9EB8
    daddu s1, zero, zero
    jal func_004B4E10
    daddu a0, s3, zero
    jal func_0040E580
    sh zero, 0x68A(s3)
    daddu a0, v0, zero
    jal func_0040E5F0
    daddu a1, zero, zero
    b L004B9EF8
    addiu v0, zero, 0x1
L004B9EB8:
    addiu v0, zero, 0x4
    bnel s0, v0, L004B9EE8
    daddu a2, s2, zero
    jal func_004B4700
    daddu a0, s3, zero
    jal func_0040E580
    sh zero, 0x68A(s3)
    daddu a0, v0, zero
    jal func_0040E5F0
    daddu a1, zero, zero
    b L004B9EF4
    nop
L004B9EE8:
    jal func_004AF220
    daddu a0, s3, zero
    andi s1, v0, 0xFFFF
L004B9EF4:
    addiu v0, zero, 0x1
L004B9EF8:
    beqz s1, L004B9F48
    sb v0, 0x61A(s3)
    andi v1, s1, 0xFFFF
    addiu v0, zero, 0xFF
    beql v1, v0, L004B9F4C
    addiu v0, s0, -0x3
    jal func_0040E580
    nop
    daddu a0, v0, zero
    lhu v0, 0x68A(s3)
    addiu v0, v0, 0x1
    sh v0, 0x68A(s3)
    jal func_0040E5F0
    andi a1, v0, 0xFFFF
    lui a0, 0x88
    andi a1, s1, 0xFFFF
    jal func_0010DB10
    addiu a0, a0, -0x850
    b L004BA118
    addiu v0, zero, 0x1
L004B9F48:
    addiu v0, s0, -0x3
L004B9F4C:
    sltiu at, v0, 0x2
    beql at, zero, L004BA0F8
    sh zero, 0x68A(s3)
    jal func_004BDA40
    nop
    dsll32 v0, v0, 16
    lui v1, 0x80
    dsra32 v0, v0, 16
    addiu v1, v1, 0x2C20
    sll a0, v0, 1
    addu v1, v1, a0
    addiu v0, zero, -0x1
    lh v1, 0x0(v1)
    bne v1, v0, L004BA080
    nop
    lbu v0, 0x61B(s3)
    bnel v0, zero, L004BA118
    daddu v0, zero, zero
    addiu v0, zero, 0x1
    sb v0, 0x61B(s3)
    sb v0, 0x61C(s3)
    sh v0, 0x680(s3)
    jal func_0040E580
    sh zero, 0x68A(s3)
    daddu a0, v0, zero
    jal func_0040E5F0
    daddu a1, zero, zero
    jal func_0040E580
    nop
    jal func_004BDA40
    daddu s0, v0, zero
    andi a1, v0, 0xFFFF
    jal func_0040E5D0
    daddu a0, s0, zero
    jal func_0040E580
    sb zero, 0x61A(s3)
    daddu a0, v0, zero
    lhu v0, 0x68A(s3)
    addiu v0, v0, 0x1
    sh v0, 0x68A(s3)
    jal func_0040E5F0
    andi a1, v0, 0xFFFF
    lw v0, -0x4D0C(gp)
    bnel v0, zero, L004BA04C
    lw v0, -0x4D0C(gp)
    lb v0, -0x5344(gp)
    bnez v0, L004BA03C
    nop
    lui a0, 0x87
    jal func_002C2510
    addiu a0, a0, 0x4A00
    lui a0, 0x87
    lui a1, 0x2C
    lui a2, 0x8A
    addiu a0, a0, 0x4A00
    addiu a1, a1, 0x2570
    jal func_00539F80
    addiu a2, a2, -0x7BF0
    addiu v0, zero, 0x1
    sb v0, -0x5344(gp)
L004BA03C:
    lui v0, 0x87
    addiu v0, v0, 0x4A00
    sw v0, -0x4D0C(gp)
    lw v0, -0x4D0C(gp)
L004BA04C:
    jal func_002C1850
    lw a0, 0x8(v0)
    lw a0, 0x284(s3)
    beql a0, zero, L004BA078
    addiu v0, zero, 0xE
    jal func_00343A90
    daddu a1, zero, zero
    sb zero, 0x615(s3)
    jal func_003432D0
    lw a0, 0x284(s3)
    addiu v0, zero, 0xE
L004BA078:
    b L004BA114
    sh v0, 0x664(s3)
L004BA080:
    jal func_0040E580
    nop
    jal func_004BDA40
    daddu s0, v0, zero
    andi a1, v0, 0xFFFF
    jal func_0040E5D0
    daddu a0, s0, zero
    addiu v0, zero, 0x1
    jal func_0040E580
    sb v0, 0x61A(s3)
    daddu a0, v0, zero
    lhu v0, 0x68A(s3)
    addiu v0, v0, 0x1
    sh v0, 0x68A(s3)
    jal func_0040E5F0
    andi a1, v0, 0xFFFF
    jal func_004BDA40
    nop
    dsll32 v1, v0, 16
    lui a0, 0x88
    dsra32 v1, v1, 16
    lui v0, 0x80
    addiu v0, v0, 0x2C20
    sll v1, v1, 1
    addu v0, v0, v1
    lh a1, 0x0(v0)
    jal func_0010DB10
    addiu a0, a0, -0x850
    b L004BA118
    addiu v0, zero, 0x1
L004BA0F8:
    jal func_0040E580
    nop
    daddu a0, v0, zero
    jal func_0040E5F0
    daddu a1, zero, zero
    sb zero, 0x61A(s3)
    sb zero, 0x60E(s3)
L004BA114:
    daddu v0, zero, zero
L004BA118:
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
#pragma schedule on

