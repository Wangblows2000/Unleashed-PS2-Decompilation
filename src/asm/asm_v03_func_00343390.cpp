/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0034A540(void);
extern "C" void func_0034AE70(void);
#pragma schedule off
extern "C" asm void func_00343390(void) {
    addiu sp, sp, -0x140
    sd ra, 0x90(sp)
    sq fp, 0x80(sp)
    sq s7, 0x70(sp)
    sq s6, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    sw a0, 0x120(sp)
    sw a1, 0x130(sp)
    lw v1, 0x120(sp)
    lw a0, 0x9C(v1)
    lw v1, 0x130(sp)
    sltu v1, a0, v1
    bnez v1, L0034364C
    nop
    lw v1, 0x120(sp)
    addiu fp, v1, 0xB0
    lw v1, 0x0(fp)
    sw v1, 0xD0(sp)
    lw v1, 0xD0(sp)
    sw v1, 0xF8(sp)
    lw v1, 0xF8(sp)
    sw v1, 0x118(sp)
    b L0034347C
    nop
L00343404:
    lw s7, 0x118(sp)
    lw a0, 0x130(sp)
    lw v1, 0x8(s7)
    bne a0, v1, L00343460
    nop
    addiu v1, sp, 0x118
    addiu v0, sp, 0xE8
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x0(v0)
    lw v0, 0xE8(sp)
    sw v0, 0xCC(sp)
    lw v0, 0x120(sp)
    addiu a0, v0, 0xA8
    lw a1, 0xCC(sp)
    jal func_0034A540
    nop
    sw v0, 0xE4(sp)
    lw v1, 0xE4(sp)
    sw v1, 0x110(sp)
    lw v1, 0x110(sp)
    sw v1, 0x118(sp)
    b L0034347C
    nop
L00343460:
    lw v1, 0x118(sp)
    sw v1, 0xF4(sp)
    lw v1, 0x118(sp)
    addiu v1, v1, 0x14
    sw v1, 0x118(sp)
    lw v1, 0xF4(sp)
    sw v1, 0x10C(sp)
L0034347C:
    lw v1, 0x120(sp)
    addiu s6, v1, 0xB0
    lw v1, 0x120(sp)
    lw a0, 0xAC(v1)
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, v1, 2
    lw v1, 0x0(s6)
    addu v1, v1, a0
    sw v1, 0xC8(sp)
    lw v1, 0xC8(sp)
    sw v1, 0xE0(sp)
    lw v1, 0xE0(sp)
    sw v1, 0x108(sp)
    lw v1, 0x108(sp)
    sw v1, 0xC4(sp)
    lw v1, 0x118(sp)
    sw v1, 0xC0(sp)
    lw a0, 0xC0(sp)
    lw v1, 0xC4(sp)
    xor v1, a0, v1
    sltiu v1, v1, 0x1
    sb v1, 0x11F(sp)
    lbu v1, 0x11F(sp)
    sltu v1, zero, v1
    xori v1, v1, 0x1
    bnez v1, L00343404
    nop
    lw v1, 0x120(sp)
    addiu s5, v1, 0xBC
    lw v1, 0x0(s5)
    sw v1, 0xBC(sp)
    lw v1, 0xBC(sp)
    sw v1, 0xF0(sp)
    lw v1, 0xF0(sp)
    sw v1, 0x114(sp)
    b L0034358C
    nop
L00343514:
    lw s4, 0x114(sp)
    lw a0, 0x130(sp)
    lw v1, 0x48(s4)
    bne a0, v1, L00343570
    nop
    addiu v1, sp, 0x114
    addiu v0, sp, 0xDC
    lwc1 $f0, 0x0(v1)
    swc1 $f0, 0x0(v0)
    lw v0, 0xDC(sp)
    sw v0, 0xB8(sp)
    lw v0, 0x120(sp)
    addiu a0, v0, 0xB4
    lw a1, 0xB8(sp)
    jal func_0034AE70
    nop
    sw v0, 0xD8(sp)
    lw v1, 0xD8(sp)
    sw v1, 0x104(sp)
    lw v1, 0x104(sp)
    sw v1, 0x114(sp)
    b L0034358C
    nop
L00343570:
    lw v1, 0x114(sp)
    sw v1, 0xEC(sp)
    lw v1, 0x114(sp)
    addiu v1, v1, 0x50
    sw v1, 0x114(sp)
    lw v1, 0xEC(sp)
    sw v1, 0x100(sp)
L0034358C:
    lw v1, 0x120(sp)
    addiu s3, v1, 0xBC
    lw v1, 0x120(sp)
    lw a0, 0xB8(v1)
    sll v1, a0, 2
    addu v1, v1, a0
    sll a0, v1, 4
    lw v1, 0x0(s3)
    addu v1, v1, a0
    sw v1, 0xB4(sp)
    lw v1, 0xB4(sp)
    sw v1, 0xD4(sp)
    lw v1, 0xD4(sp)
    sw v1, 0xFC(sp)
    lw v1, 0xFC(sp)
    sw v1, 0xB0(sp)
    lw v1, 0x114(sp)
    sw v1, 0xAC(sp)
    lw a0, 0xAC(sp)
    lw v1, 0xB0(sp)
    xor v1, a0, v1
    sltiu v1, v1, 0x1
    sb v1, 0x11E(sp)
    lbu v1, 0x11E(sp)
    sltu v1, zero, v1
    xori v1, v1, 0x1
    bnez v1, L00343514
    nop
    daddu s0, zero, zero
    b L00343630
    nop
L00343608:
    lw v1, 0x120(sp)
    addiu s2, v1, 0xBC
    sll v1, s0, 2
    addu v1, v1, s0
    sll a0, v1, 4
    lw v1, 0x0(s2)
    addu s1, v1, a0
    addiu v1, zero, 0x1
    sb v1, 0x8(s1)
    addiu s0, s0, 0x1
L00343630:
    lw v1, 0x120(sp)
    lw v1, 0xB8(v1)
    sw v1, 0xA8(sp)
    lw v1, 0xA8(sp)
    sltu v1, s0, v1
    bnez v1, L00343608
    nop
L0034364C:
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
    addiu sp, sp, 0x140
    jr ra
    nop
}
#pragma schedule on

