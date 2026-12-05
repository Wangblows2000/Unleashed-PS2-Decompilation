/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_004F7270(void);
extern "C" void func_004F88E0(void);
extern "C" void func_004F8A90(void);
extern "C" void func_004F8D90(void);
extern "C" void func_004F9040(void);
extern "C" void func_004F9A00(void);
extern "C" void func_004F9AF0(void);
extern "C" void func_004FA2E0(void);
extern "C" void func_004FA360(void);
#pragma schedule off
extern "C" asm void func_004F8020(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x8(a0)
    sltiu at, v1, 0xE
    beqz at, L004F83C0
    daddu s0, a0, zero
    lui a1, 0x81
    sll v1, v1, 2
    addiu a1, a1, 0x53B0
    addu v1, v1, a1
    lw v1, 0x0(v1)
    jr v1
    nop
    sw zero, 0x10(s0)
    addiu v1, zero, 0x1
    b L004F83C0
    sw v1, 0x8(s0)
    jal func_004F9040
    nop
    beql v0, zero, L004F8084
    addiu a0, zero, -0x14
    addiu v1, zero, 0x2
    b L004F83C0
    sw v1, 0x8(s0)
L004F8084:
    addiu v1, zero, 0xD
    sw a0, 0x714(s0)
    b L004F83C0
    sw v1, 0x8(s0)
    jal func_004F8D90
    addiu a1, s0, 0x14
    beql v0, zero, L004F83C4
    ld ra, 0x10(sp)
    lhu a0, 0x718(s0)
    andi v1, a0, 0x40
    beql v1, zero, L004F80C0
    andi v1, a0, 0x1
    addiu v1, zero, 0xC
    b L004F83C0
    sw v1, 0x8(s0)
L004F80C0:
    bnel v1, zero, L004F80DC
    andi v1, a0, 0x2
    addiu a0, zero, -0x78
    addiu v1, zero, 0xD
    sw a0, 0x714(s0)
    b L004F83C0
    sw v1, 0x8(s0)
L004F80DC:
    beql v1, zero, L004F80F8
    andi v1, a0, 0x4
    addiu a0, zero, -0x82
    addiu v1, zero, 0xD
    sw a0, 0x714(s0)
    b L004F83C0
    sw v1, 0x8(s0)
L004F80F8:
    bnel v1, zero, L004F8114
    andi v1, a0, 0x8
    addiu a0, zero, -0x8C
    addiu v1, zero, 0xD
    sw a0, 0x714(s0)
    b L004F83C0
    sw v1, 0x8(s0)
L004F8114:
    beql v1, zero, L004F8130
    andi v1, a0, 0x10
    addiu a0, zero, -0x46
    addiu v1, zero, 0xD
    sw a0, 0x714(s0)
    b L004F83C0
    sw v1, 0x8(s0)
L004F8130:
    bnel v1, zero, L004F814C
    addiu v1, zero, 0x3
    addiu a0, zero, -0x5A
    addiu v1, zero, 0xD
    sw a0, 0x714(s0)
    b L004F83C0
    sw v1, 0x8(s0)
L004F814C:
    b L004F83C0
    sw v1, 0x8(s0)
    addiu v0, zero, 0x3
    addiu a1, s0, 0x14
    sw v0, 0x740(s0)
    lw a0, 0x0(s0)
    jal func_004F9A00
    daddu a2, zero, zero
    beqz v0, L004F83C0
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F8188
    addiu v1, zero, 0xC
    addiu v1, zero, 0x4
L004F8188:
    b L004F83C0
    sw v1, 0x8(s0)
    lw a0, 0x0(s0)
    addiu a1, s0, 0x14
    jal func_004F9AF0
    daddu a2, zero, zero
    beqz v0, L004F83C0
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F81BC
    addiu v1, zero, 0xC
    addiu v1, zero, 0x5
L004F81BC:
    b L004F83C0
    sw v1, 0x8(s0)
    lw a3, 0x4F0(s0)
    lw a2, 0x4F4(s0)
    jal func_004F8A90
    addiu a1, s0, 0x4D0
    beqz v0, L004F83C0
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F81F0
    addiu v1, zero, 0xC
    addiu v1, zero, 0x6
L004F81F0:
    b L004F83C0
    sw v1, 0x8(s0)
    lw a1, 0x10(s0)
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 3
    addu v1, s0, v1
    lw a2, 0x51C(v1)
    beqz a2, L004F8244
    addiu a1, v1, 0x4F8
    jal func_004F8A90
    lw a3, 0x20(a1)
    beqz v0, L004F83C0
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F823C
    addiu v1, zero, 0xC
    addiu v1, zero, 0x7
L004F823C:
    b L004F83C0
    sw v1, 0x8(s0)
L004F8244:
    addiu v1, zero, 0x7
    b L004F83C0
    sw v1, 0x8(s0)
    lw v1, 0x10(s0)
    addiu v1, v1, 0x1
    sw v1, 0x10(s0)
    slti v1, v1, 0xD
    bnel v1, zero, L004F8274
    lw a0, 0x10(s0)
    addiu v1, zero, 0x8
    b L004F83C0
    sw v1, 0x8(s0)
L004F8274:
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 3
    addu v1, s0, v1
    lw v1, 0x51C(v1)
    beqz v1, L004F83C0
    nop
    addiu v1, zero, 0x6
    b L004F83C0
    sw v1, 0x8(s0)
    lw a2, 0x43C(s0)
    bnez a2, L004F82B4
    addiu a1, s0, 0x3F8
    addiu v1, zero, 0x9
    b L004F83C0
    sw v1, 0x8(s0)
L004F82B4:
    jal func_004F8A90
    lw a3, 0x40(a1)
    beqz v0, L004F83C0
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F82D8
    addiu v1, zero, 0xC
    addiu v1, zero, 0x9
L004F82D8:
    b L004F83C0
    sw v1, 0x8(s0)
    lw a2, 0x484(s0)
    bnez a2, L004F82F8
    addiu a1, s0, 0x440
    addiu v1, zero, 0xA
    b L004F83C0
    sw v1, 0x8(s0)
L004F82F8:
    jal func_004F8A90
    lw a3, 0x40(a1)
    beqz v0, L004F83C0
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F831C
    addiu v1, zero, 0xC
    addiu v1, zero, 0xA
L004F831C:
    b L004F83C0
    sw v1, 0x8(s0)
    lw a2, 0x4CC(s0)
    bnez a2, L004F833C
    addiu a1, s0, 0x488
    addiu v1, zero, 0xB
    b L004F83C0
    sw v1, 0x8(s0)
L004F833C:
    jal func_004F8A90
    lw a3, 0x40(a1)
    beqz v0, L004F83C0
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F8360
    addiu v1, zero, 0xC
    addiu v1, zero, 0xB
L004F8360:
    b L004F83C0
    sw v1, 0x8(s0)
    lui a1, 0x81
    addiu a2, s0, 0x34
    addiu a1, a1, 0x5350
    jal func_004F8A90
    addiu a3, zero, 0x3C4
    beqz v0, L004F83C0
    nop
    addiu v1, zero, 0xC
    b L004F83C0
    sw v1, 0x8(s0)
    jal func_004FA360
    lw a0, 0x0(s0)
    jal func_004F7270
    lw a0, 0x0(v0)
    addiu v1, zero, -0x78
    bne v0, v1, L004F83B4
    sw v0, 0x714(s0)
    addiu v0, zero, -0xA0
    sw v0, 0x714(s0)
L004F83B4:
    daddu a0, s0, zero
    jal func_004F88E0
    sw zero, 0x740(s0)
L004F83C0:
    ld ra, 0x10(sp)
L004F83C4:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

