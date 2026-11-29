/* ASM FALLBACK: 6 C attempts; argument load order not reproduced */
#include "common.h"
extern "C" void func_004F7270(void);
extern "C" void func_004F88E0(void);
extern "C" void func_004F8A90(void);
extern "C" void func_004F8B80(void);
extern "C" void func_004F8D60(void);
extern "C" void func_004F8D90(void);
extern "C" void func_004F9AF0(void);
extern "C" void func_004FA2E0(void);
extern "C" void func_004FA360(void);
#pragma schedule off
extern "C" asm void func_004F7B10(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v1, 0x8(a0)
    sltiu at, v1, 0xA
    beqz at, L004F7DA4
    daddu s0, a0, zero
    lui a1, 0x81
    sll v1, v1, 2
    addiu a1, a1, 0x5360
    addu v1, v1, a1
    lw v1, 0x0(v1)
    jr v1
    nop
    sw zero, 0x10(s0)
    addiu v0, zero, 0x1
    sw v0, 0x8(s0)
    daddu a0, s0, zero
    jal func_004F8D90
    addiu a1, s0, 0x14
    beql v0, zero, L004F7DA8
    ld ra, 0x10(sp)
    lhu a0, 0x718(s0)
    andi v1, a0, 0x40
    beql v1, zero, L004F7B84
    andi v1, a0, 0x1
    addiu v1, zero, 0x8
    b L004F7DA4
    sw v1, 0x8(s0)
L004F7B84:
    bnel v1, zero, L004F7BA0
    andi v1, a0, 0x2
    addiu a0, zero, -0x78
    addiu v1, zero, 0x9
    sw a0, 0x714(s0)
    b L004F7DA4
    sw v1, 0x8(s0)
L004F7BA0:
    beql v1, zero, L004F7BBC
    andi v1, a0, 0x4
    addiu a0, zero, -0x82
    addiu v1, zero, 0x9
    sw a0, 0x714(s0)
    b L004F7DA4
    sw v1, 0x8(s0)
L004F7BBC:
    bnel v1, zero, L004F7BD8
    andi v1, a0, 0x8
    addiu a0, zero, -0x8C
    addiu v1, zero, 0x9
    sw a0, 0x714(s0)
    b L004F7DA4
    sw v1, 0x8(s0)
L004F7BD8:
    bnel v1, zero, L004F7BF4
    andi v1, a0, 0x20
    addiu a0, zero, -0x50
    addiu v1, zero, 0x9
    sw a0, 0x714(s0)
    b L004F7DA4
    sw v1, 0x8(s0)
L004F7BF4:
    beql v1, zero, L004F7C10
    addiu v1, zero, 0x2
    addiu a0, zero, -0x3C
    addiu v1, zero, 0x9
    sw a0, 0x714(s0)
    b L004F7DA4
    sw v1, 0x8(s0)
L004F7C10:
    b L004F7DA4
    sw v1, 0x8(s0)
    addiu v0, zero, 0x2
    addiu a1, s0, 0x14
    sw v0, 0x740(s0)
    lw a0, 0x0(s0)
    jal func_004F9AF0
    daddu a2, zero, zero
    beqz v0, L004F7DA4
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F7C4C
    addiu v1, zero, 0x8
    addiu v1, zero, 0x3
L004F7C4C:
    b L004F7DA4
    sw v1, 0x8(s0)
    lui a1, 0x81
    jal func_004F8D60
    addiu a1, a1, 0x5350
    beqz v0, L004F7DA4
    nop
    addiu v1, zero, 0x4
    b L004F7DA4
    sw v1, 0x8(s0)
    lw a3, 0x4F0(s0)
    lw a2, 0x4F4(s0)
    jal func_004F8B80
    addiu a1, s0, 0x4D0
    beqz v0, L004F7DA4
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F7CA0
    addiu v1, zero, 0x8
    addiu v1, zero, 0x5
L004F7CA0:
    b L004F7DA4
    sw v1, 0x8(s0)
    lw a1, 0x10(s0)
    sll v1, a1, 2
    addu v1, v1, a1
    sll v1, v1, 3
    addu v1, s0, v1
    lw a2, 0x51C(v1)
    beqz a2, L004F7CF4
    addiu a1, v1, 0x4F8
    jal func_004F8B80
    lw a3, 0x20(a1)
    beqz v0, L004F7DA4
    nop
    jal func_004FA2E0
    lw a0, 0x0(s0)
    beql v0, zero, L004F7CEC
    addiu v1, zero, 0x8
    addiu v1, zero, 0x6
L004F7CEC:
    b L004F7DA4
    sw v1, 0x8(s0)
L004F7CF4:
    addiu v1, zero, 0x6
    b L004F7DA4
    sw v1, 0x8(s0)
    lw v1, 0x10(s0)
    addiu v1, v1, 0x1
    sw v1, 0x10(s0)
    slti v1, v1, 0xD
    bnel v1, zero, L004F7D24
    lw a0, 0x10(s0)
    addiu v1, zero, 0x7
    b L004F7DA4
    sw v1, 0x8(s0)
L004F7D24:
    sll v1, a0, 2
    addu v1, v1, a0
    sll v1, v1, 3
    addu v1, s0, v1
    lw v1, 0x51C(v1)
    beqz v1, L004F7DA4
    nop
    addiu v1, zero, 0x5
    b L004F7DA4
    sw v1, 0x8(s0)
    lui a1, 0x81
    addiu a2, s0, 0x34
    addiu a1, a1, 0x5350
    jal func_004F8A90
    addiu a3, zero, 0x3C4
    beqz v0, L004F7DA4
    nop
    addiu v1, zero, 0x8
    b L004F7DA4
    sw v1, 0x8(s0)
    jal func_004FA360
    lw a0, 0x0(s0)
    jal func_004F7270
    lw a0, 0x0(v0)
    addiu v1, zero, -0x78
    bne v0, v1, L004F7D98
    sw v0, 0x714(s0)
    addiu v0, zero, -0xA0
    sw v0, 0x714(s0)
L004F7D98:
    daddu a0, s0, zero
    jal func_004F88E0
    sw zero, 0x740(s0)
L004F7DA4:
    ld ra, 0x10(sp)
L004F7DA8:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
