/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void BasicString_AssignCStr(void);
extern "C" void func_000DCD50(void);
extern "C" void func_000E5690(void);
extern "C" void func_000FDA10(void);
extern "C" void func_002FDC40(void);
extern "C" void func_002FF2D0(void);
extern "C" void func_0033FCD0(void);
extern "C" void func_00345590(void);
#pragma schedule off
extern "C" asm void func_0033F990(void) {
    addiu sp, sp, -0x120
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
    sw a0, 0x100(sp)
    sw a1, 0x110(sp)
    daddu s7, zero, zero
    daddu s6, zero, zero
    addiu v0, sp, 0xA0
    sw v0, 0xE4(sp)
    lw v0, 0xE4(sp)
    sw v0, 0xEC(sp)
    daddu s2, zero, zero
    b L0033F9FC
    nop
L0033F9E8:
    sll v1, s2, 2
    lw v0, 0xEC(sp)
    addu v0, v0, v1
    sw zero, 0x0(v0)
    addiu s2, s2, 0x1
L0033F9FC:
    sltiu v0, s2, 0x3
    bnez v0, L0033F9E8
    nop
    daddu s1, zero, zero
    daddu s0, zero, zero
    b L0033FC28
    nop
L0033FA18:
    addiu v0, zero, 0x3
    beq s1, v0, L0033FC44
    nop
    lw a0, 0x110(sp)
    daddu a1, s0, zero
    jal func_000FDA10
    nop
    sw v0, 0xE8(sp)
    lw v0, 0xE8(sp)
    lw v0, 0x8(v0)
    sw v0, 0xE0(sp)
    lw v0, 0xE0(sp)
    sw v0, 0xDC(sp)
    lw v0, 0xDC(sp)
    sw v0, 0xF8(sp)
    addiu a0, sp, 0xA0
    lw a1, 0xF8(sp)
    jal BasicString_AssignCStr
    nop
    lw v0, 0xA0(sp)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    xori v0, v0, 0x1
    sb v0, 0xFF(sp)
    lbu v0, 0xFF(sp)
    sltu v0, zero, v0
    xori v0, v0, 0x1
    beqz v0, L0033FAB0
    nop
    lbu v0, 0xA0(sp)
    dsll32 v0, v0, 24
    dsrl32 v0, v0, 25
    sb v0, 0xFE(sp)
    lbu v0, 0xFE(sp)
    andi s5, v0, 0xFF
    b L0033FAC0
    nop
L0033FAB0:
    addiu v0, sp, 0xA4
    sw v0, 0xD8(sp)
    lw v0, 0xD8(sp)
    lw s5, 0x0(v0)
L0033FAC0:
    sw s5, 0xD4(sp)
    lw v0, 0xD4(sp)
    addiu a2, v0, -0x4
    addiu a0, sp, 0xA0
    daddu a1, zero, zero
    lui a3, 0x7D
    addiu a3, a3, 0x57B8
    jal func_000DCD50
    nop
    lw v0, 0xA0(sp)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    xori v0, v0, 0x1
    sb v0, 0xFD(sp)
    lbu v0, 0xFD(sp)
    sltu v0, zero, v0
    xori v0, v0, 0x1
    beqz v0, L0033FB24
    nop
    addiu v0, sp, 0xA1
    sw v0, 0xD0(sp)
    lw s4, 0xD0(sp)
    b L0033FB34
    nop
L0033FB24:
    addiu v0, sp, 0xA8
    sw v0, 0xCC(sp)
    lw v0, 0xCC(sp)
    lw s4, 0x0(v0)
L0033FB34:
    sw s4, 0xC8(sp)
    lw a0, 0xC8(sp)
    lui a1, 0x7D
    addiu a1, a1, 0x57C0
    jal func_000E5690
    nop
    bnez v0, L0033FB8C
    nop
    lw a0, 0x110(sp)
    daddu a1, s0, zero
    jal func_000FDA10
    nop
    sw v0, 0xF4(sp)
    lw v0, 0xF4(sp)
    lw v0, 0x14(v0)
    sw v0, 0xC4(sp)
    lw v0, 0xC4(sp)
    sw v0, 0xC0(sp)
    lw s6, 0xC0(sp)
    ori s1, s1, 0x1
    b L0033FC24
    nop
L0033FB8C:
    lw v0, 0xA0(sp)
    andi v0, v0, 0x1
    sltu v0, zero, v0
    xori v0, v0, 0x1
    xori v0, v0, 0x1
    sb v0, 0xFC(sp)
    lbu v0, 0xFC(sp)
    sltu v0, zero, v0
    xori v0, v0, 0x1
    beqz v0, L0033FBCC
    nop
    addiu v0, sp, 0xA1
    sw v0, 0xBC(sp)
    lw s3, 0xBC(sp)
    b L0033FBD4
    nop
L0033FBCC:
    addiu fp, sp, 0xA8
    lw s3, 0x0(fp)
L0033FBD4:
    sw s3, 0xB8(sp)
    lw a0, 0xB8(sp)
    lui a1, 0x7D
    addiu a1, a1, 0x57C8
    jal func_000E5690
    nop
    bnez v0, L0033FC24
    nop
    lw a0, 0x110(sp)
    daddu a1, s0, zero
    jal func_000FDA10
    nop
    sw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    lw v0, 0x14(v0)
    sw v0, 0xB4(sp)
    lw v0, 0xB4(sp)
    sw v0, 0xB0(sp)
    lw s7, 0xB0(sp)
    ori s1, s1, 0x2
L0033FC24:
    addiu s0, s0, 0x1
L0033FC28:
    lw v0, 0x110(sp)
    lw v0, 0x1C(v0)
    sw v0, 0xAC(sp)
    lw v0, 0xAC(sp)
    slt v0, s0, v0
    bnez v0, L0033FA18
    nop
L0033FC44:
    lw a0, 0x100(sp)
    jal func_00345590
    nop
    lw v0, 0x100(sp)
    addiu a0, v0, 0x20
    daddu a1, s6, zero
    jal func_002FDC40
    nop
    lw v0, 0x100(sp)
    addiu a0, v0, 0x38
    daddu a1, s7, zero
    jal func_002FF2D0
    nop
    lw a0, 0x100(sp)
    lw a1, 0x110(sp)
    jal func_0033FCD0
    nop
    addiu a0, sp, 0xA0
    addiu a1, zero, -0x1
    jal func_000D2760
    nop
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
    addiu sp, sp, 0x120
    jr ra
    nop
}
#pragma schedule on

