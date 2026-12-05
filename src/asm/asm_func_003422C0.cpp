/* ASM FALLBACK: no C attempt: >1500 B, skipped by user policy (session 12) */
#include "common.h"
#pragma schedule off
extern "C" asm void func_003422C0(void) {
    addiu sp, sp, -0x1B0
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
    sw a0, 0x180(sp)
    sw a1, 0x190(sp)
    sw a2, 0x1A0(sp)
    addiu fp, sp, 0xA8
    sw fp, 0x148(sp)
    lw v0, 0x148(sp)
    sw zero, 0x0(v0)
    lw v0, 0x148(sp)
    sw zero, 0x4(v0)
    addiu v0, sp, 0xA0
    sw v0, 0x144(sp)
    lw v0, 0x144(sp)
    sw zero, 0x0(v0)
    lw v0, 0x144(sp)
    sw zero, 0x4(v0)
    addiu v0, zero, 0x1
    sb v0, 0x17F(sp)
    lw v0, 0x180(sp)
    lbu s7, 0x25(v0)
    bnez s7, L0034238C
    nop
    sb zero, 0x17E(sp)
    lw v0, 0x180(sp)
    lbu v0, 0x24(v0)
    beqz v0, L0034237C
    nop
    lw v0, 0x180(sp)
    addiu a0, v0, 0x20
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    beqz v0, L0034237C
    nop
    addiu v0, zero, 0x1
    sb v0, 0x17E(sp)
L0034237C:
    lbu v0, 0x17E(sp)
    bnez v0, L0034238C
    nop
    sb zero, 0x17F(sp)
L0034238C:
    lbu v0, 0x17F(sp)
    sb v0, 0x17D(sp)
    lbu v0, 0x17D(sp)
    andi v0, v0, 0xFF
    bnez v0, L00342498
    nop
    addiu s6, zero, -0x1
    sw s6, 0x16C(sp)
    lw v0, 0xA4(sp)
    beqz v0, L0034241C
    nop
    lw v0, 0xA4(sp)
    sw v0, 0x124(sp)
    lw v0, 0x124(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x124(sp)
    sd v1, 0x0(v0)
    bnez v1, L0034241C
    nop
    lw a0, 0x124(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x124(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L0034241C
    nop
    lw a0, 0x124(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L0034241C:
    lw v0, 0xAC(sp)
    beqz v0, L0034248C
    nop
    lw v0, 0xAC(sp)
    sw v0, 0x120(sp)
    lw v1, 0x120(sp)
    ld v0, 0x0(v1)
    daddiu v1, v0, -0x1
    lw v0, 0x120(sp)
    sd v1, 0x0(v0)
    bnez v1, L0034248C
    nop
    lw a0, 0x120(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x120(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L0034248C
    nop
    lw a0, 0x120(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L0034248C:
    lw v0, 0x16C(sp)
    b L00342F0C
    nop
L00342498:
    addiu v0, zero, 0x1
    sb v0, 0x17C(sp)
    lw s3, 0x180(sp)
    lbu v0, 0x3D(s3)
    bnez v0, L003424FC
    nop
    sb zero, 0x17B(sp)
    lw v0, 0x180(sp)
    lbu v0, 0x3C(v0)
    beqz v0, L003424EC
    nop
    lw v0, 0x180(sp)
    addiu a0, v0, 0x38
    lw t9, 0x0(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    beqz v0, L003424EC
    nop
    addiu v0, zero, 0x1
    sb v0, 0x17B(sp)
L003424EC:
    lbu v0, 0x17B(sp)
    bnez v0, L003424FC
    nop
    sb zero, 0x17C(sp)
L003424FC:
    lbu v0, 0x17C(sp)
    sb v0, 0x17A(sp)
    lbu v0, 0x17A(sp)
    andi v0, v0, 0xFF
    bnez v0, L00342608
    nop
    addiu v0, zero, -0x1
    sw v0, 0x168(sp)
    lw v0, 0xA4(sp)
    beqz v0, L0034258C
    nop
    lw v1, 0xA4(sp)
    sw v1, 0x11C(sp)
    lw v0, 0x11C(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x11C(sp)
    sd v1, 0x0(v0)
    bnez v1, L0034258C
    nop
    lw a0, 0x11C(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x11C(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L0034258C
    nop
    lw a0, 0x11C(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L0034258C:
    lw v1, 0xAC(sp)
    beqz v1, L003425FC
    nop
    lw v0, 0xAC(sp)
    sw v0, 0x118(sp)
    lw v0, 0x118(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x118(sp)
    sd v1, 0x0(v0)
    bnez v1, L003425FC
    nop
    lw a0, 0x118(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw s2, 0x118(sp)
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s2)
    bnez v0, L003425FC
    nop
    lw a0, 0x118(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L003425FC:
    lw v0, 0x168(sp)
    b L00342F0C
    nop
L00342608:
    lw v0, 0x180(sp)
    lw v0, 0x30(v0)
    sw v0, 0xF0(sp)
    lw v0, 0xF0(sp)
    sw v0, 0x174(sp)
    lw v0, 0x190(sp)
    bgez v0, L0034271C
    nop
    addiu v0, zero, -0x1
    sw v0, 0x164(sp)
    lw v0, 0xA4(sp)
    beqz v0, L003426A0
    nop
    lw v0, 0xA4(sp)
    sw v0, 0x114(sp)
    lw v0, 0x114(sp)
    ld v0, 0x0(v0)
    daddiu v0, v0, -0x1
    lw s1, 0x114(sp)
    sd v0, 0x0(s1)
    bnez v0, L003426A0
    nop
    lw a0, 0x114(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v0, 0x114(sp)
    ld v1, 0x8(v0)
    daddiu v1, v1, -0x1
    sd v1, 0x8(v0)
    bnez v1, L003426A0
    nop
    lw a0, 0x114(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L003426A0:
    lw s0, 0xAC(sp)
    beqz s0, L00342710
    nop
    lw v0, 0xAC(sp)
    sw v0, 0x110(sp)
    lw v0, 0x110(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x110(sp)
    sd v1, 0x0(v0)
    bnez v1, L00342710
    nop
    lw a0, 0x110(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x110(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L00342710
    nop
    lw a0, 0x110(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342710:
    lw v0, 0x164(sp)
    b L00342F0C
    nop
L0034271C:
    lw v0, 0x174(sp)
    bnez v0, L0034281C
    nop
    addiu v0, zero, -0x1
    sw v0, 0x160(sp)
    lw v0, 0xA4(sp)
    beqz v0, L003427A0
    nop
    lw v0, 0xA4(sp)
    sw v0, 0x10C(sp)
    lw v0, 0x10C(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x10C(sp)
    sd v1, 0x0(v0)
    bnez v1, L003427A0
    nop
    lw a0, 0x10C(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x10C(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L003427A0
    nop
    lw a0, 0x10C(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L003427A0:
    lw v0, 0xAC(sp)
    beqz v0, L00342810
    nop
    lw v0, 0xAC(sp)
    sw v0, 0x108(sp)
    lw v0, 0x108(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x108(sp)
    sd v1, 0x0(v0)
    bnez v1, L00342810
    nop
    lw a0, 0x108(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x108(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L00342810
    nop
    lw a0, 0x108(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342810:
    lw v0, 0x160(sp)
    b L00342F0C
    nop
L0034281C:
    lw v1, 0x190(sp)
    lw v0, 0x174(sp)
    sltu v0, v1, v0
    bnez v0, L00342924
    nop
    addiu v0, zero, -0x1
    sw v0, 0x15C(sp)
    lw v0, 0xA4(sp)
    beqz v0, L003428A8
    nop
    lw v0, 0xA4(sp)
    sw v0, 0x104(sp)
    lw v0, 0x104(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x104(sp)
    sd v1, 0x0(v0)
    bnez v1, L003428A8
    nop
    lw a0, 0x104(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x104(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L003428A8
    nop
    lw a0, 0x104(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L003428A8:
    lw v0, 0xAC(sp)
    beqz v0, L00342918
    nop
    lw v0, 0xAC(sp)
    sw v0, 0x100(sp)
    lw v0, 0x100(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0x100(sp)
    sd v1, 0x0(v0)
    bnez v1, L00342918
    nop
    lw a0, 0x100(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0x100(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L00342918
    nop
    lw a0, 0x100(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342918:
    lw v0, 0x15C(sp)
    b L00342F0C
    nop
L00342924:
    lw v0, 0x180(sp)
    addiu v0, v0, 0x34
    sw v0, 0xEC(sp)
    lw a0, 0xEC(sp)
    lw v0, 0x190(sp)
    sll v1, v0, 3
    lw v0, 0x0(a0)
    addu v0, v0, v1
    sw v0, 0xE8(sp)
    lw v0, 0xE8(sp)
    sw v0, 0x140(sp)
    lw v0, 0x140(sp)
    lw v0, 0x0(v0)
    sw v0, 0xA8(sp)
    lw v0, 0x140(sp)
    lw v0, 0x4(v0)
    sw v0, 0x130(sp)
    lw v1, 0x130(sp)
    lw v0, 0xAC(sp)
    beq v1, v0, L00342A18
    nop
    lw v0, 0x130(sp)
    beqz v0, L003429A0
    nop
    lw v0, 0x130(sp)
    sw v0, 0xFC(sp)
    lw v0, 0xFC(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, 0x1
    lw v0, 0xFC(sp)
    sd v1, 0x0(v0)
L003429A0:
    lw v0, 0xAC(sp)
    beqz v0, L00342A10
    nop
    lw v0, 0xAC(sp)
    sw v0, 0xF8(sp)
    lw v0, 0xF8(sp)
    ld v0, 0x0(v0)
    daddiu v1, v0, -0x1
    lw v0, 0xF8(sp)
    sd v1, 0x0(v0)
    bnez v1, L00342A10
    nop
    lw a0, 0xF8(sp)
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    lw v1, 0xF8(sp)
    ld v0, 0x8(v1)
    daddiu v0, v0, -0x1
    sd v0, 0x8(v1)
    bnez v0, L00342A10
    nop
    lw a0, 0xF8(sp)
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342A10:
    lw v0, 0x130(sp)
    sw v0, 0xAC(sp)
L00342A18:
    lw v0, 0xA8(sp)
    sw v0, 0xE4(sp)
    lw v0, 0xE4(sp)
    sw v0, 0xE0(sp)
    lw v0, 0xE0(sp)
    addiu v0, v0, 0x4
    sw v0, 0x13C(sp)
    lw v0, 0x13C(sp)
    lw v0, 0x4(v0)
    sw v0, 0xDC(sp)
    lw v0, 0xDC(sp)
    sw v0, 0xD8(sp)
    lw v0, 0xD8(sp)
    sw v0, 0x170(sp)
    lw v0, 0x1A0(sp)
    bgez v0, L00342B30
    nop
    addiu v0, zero, -0x1
    sw v0, 0x158(sp)
    lw v0, 0xA4(sp)
    beqz v0, L00342AC4
    nop
    lw fp, 0xA4(sp)
    ld v0, 0x0(fp)
    daddiu v0, v0, -0x1
    sd v0, 0x0(fp)
    bnez v0, L00342AC4
    nop
    daddu a0, fp, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(fp)
    daddiu v0, v0, -0x1
    sd v0, 0x8(fp)
    bnez v0, L00342AC4
    nop
    daddu a0, fp, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342AC4:
    lw v0, 0xAC(sp)
    beqz v0, L00342B24
    nop
    lw s7, 0xAC(sp)
    ld v0, 0x0(s7)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s7)
    bnez v0, L00342B24
    nop
    daddu a0, s7, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld a0, 0x8(s7)
    daddiu v0, a0, -0x1
    sd v0, 0x8(s7)
    bnez v0, L00342B24
    nop
    daddu a0, s7, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342B24:
    lw v0, 0x158(sp)
    b L00342F0C
    nop
L00342B30:
    lw v0, 0x170(sp)
    bnez v0, L00342C14
    nop
    addiu v0, zero, -0x1
    sw v0, 0x154(sp)
    lw v0, 0xA4(sp)
    beqz v0, L00342BA4
    nop
    lw s6, 0xA4(sp)
    ld v0, 0x0(s6)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s6)
    bnez v0, L00342BA4
    nop
    daddu a0, s6, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s6)
    daddiu v1, v0, -0x1
    sd v1, 0x8(s6)
    bnez v1, L00342BA4
    nop
    daddu a0, s6, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342BA4:
    lw a0, 0xAC(sp)
    beqz a0, L00342C08
    nop
    lw v0, 0xAC(sp)
    daddu s5, v0, zero
    ld v1, 0x0(s5)
    daddiu v0, v1, -0x1
    sd v0, 0x0(s5)
    bnez v0, L00342C08
    nop
    daddu a0, s5, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld a0, 0x8(s5)
    daddiu v0, a0, -0x1
    sd v0, 0x8(s5)
    bnez v0, L00342C08
    nop
    daddu a0, s5, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342C08:
    lw v0, 0x154(sp)
    b L00342F0C
    nop
L00342C14:
    lw v1, 0x1A0(sp)
    lw v0, 0x170(sp)
    sltu v1, v1, v0
    bnez v1, L00342D00
    nop
    addiu v0, zero, -0x1
    sw v0, 0x150(sp)
    lw a0, 0xA4(sp)
    beqz a0, L00342C94
    nop
    lw v0, 0xA4(sp)
    daddu s4, v0, zero
    ld v1, 0x0(s4)
    daddiu v0, v1, -0x1
    sd v0, 0x0(s4)
    bnez v0, L00342C94
    nop
    daddu a0, s4, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld a0, 0x8(s4)
    daddiu v0, a0, -0x1
    sd v0, 0x8(s4)
    bnez v0, L00342C94
    nop
    daddu a0, s4, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342C94:
    lw v0, 0xAC(sp)
    beqz v0, L00342CF4
    nop
    lw s3, 0xAC(sp)
    ld v0, 0x0(s3)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s3)
    bnez v0, L00342CF4
    nop
    daddu a0, s3, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v0, 0x8(s3)
    daddiu a0, v0, -0x1
    sd a0, 0x8(s3)
    bnez a0, L00342CF4
    nop
    daddu a0, s3, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342CF4:
    lw v0, 0x150(sp)
    b L00342F0C
    nop
L00342D00:
    lw v0, 0xA8(sp)
    sw v0, 0xD4(sp)
    lw v0, 0xD4(sp)
    sw v0, 0xD0(sp)
    lw v0, 0xD0(sp)
    addiu v0, v0, 0x4
    sw v0, 0x12C(sp)
    lw v0, 0x12C(sp)
    addiu v0, v0, 0x8
    sw v0, 0xCC(sp)
    lw v1, 0xCC(sp)
    lw v0, 0x1A0(sp)
    sll v0, v0, 3
    lw v1, 0x0(v1)
    addu v0, v1, v0
    sw v0, 0xC8(sp)
    lw a0, 0xC8(sp)
    sw a0, 0xC4(sp)
    lw v0, 0xC4(sp)
    sw v0, 0x138(sp)
    lw v1, 0x138(sp)
    lw v0, 0x0(v1)
    sw v0, 0xA0(sp)
    lw v0, 0x138(sp)
    lw a0, 0x4(v0)
    sw a0, 0x128(sp)
    lw v0, 0x128(sp)
    lw v1, 0xA4(sp)
    beq v0, v1, L00342E0C
    nop
    lw v0, 0x128(sp)
    beqz v0, L00342DA0
    nop
    lw v0, 0x128(sp)
    sw v0, 0xF4(sp)
    lw v0, 0xF4(sp)
    ld v1, 0x0(v0)
    daddiu v0, v1, 0x1
    lw a0, 0xF4(sp)
    sd v0, 0x0(a0)
L00342DA0:
    lw v0, 0xA4(sp)
    beqz v0, L00342E04
    nop
    lw s2, 0xA4(sp)
    ld v0, 0x0(s2)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s2)
    bnez v0, L00342E04
    nop
    daddu a0, s2, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    daddu a0, v0, zero
    ld v0, 0x8(s2)
    daddiu v0, v0, -0x1
    sd v0, 0x8(s2)
    bnez v0, L00342E04
    nop
    daddu a0, s2, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
L00342E04:
    lw v0, 0x128(sp)
    sw v0, 0xA4(sp)
L00342E0C:
    lw v0, 0xA0(sp)
    sw v0, 0xC0(sp)
    lw v0, 0xC0(sp)
    sw v0, 0xBC(sp)
    lw v0, 0xBC(sp)
    sw v0, 0x134(sp)
    lw v0, 0x134(sp)
    lw v0, 0x4(v0)
    sw v0, 0xB8(sp)
    lw v0, 0xB8(sp)
    sw v0, 0xB4(sp)
    lw v0, 0xB4(sp)
    sw v0, 0x14C(sp)
    lw v0, 0xA4(sp)
    beqz v0, L00342EA4
    nop
    lw s1, 0xA4(sp)
    ld a0, 0x0(s1)
    daddiu v0, a0, -0x1
    sd v0, 0x0(s1)
    bnez v0, L00342EA4
    nop
    daddu a0, s1, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v1, 0x8(s1)
    daddiu v1, v1, -0x1
    sd v1, 0x8(s1)
    bnez v1, L00342EA4
    nop
    daddu a0, s1, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
    daddu a0, v0, zero
L00342EA4:
    lw v0, 0xAC(sp)
    beqz v0, L00342F08
    nop
    lw s0, 0xAC(sp)
    ld v0, 0x0(s0)
    daddiu v0, v0, -0x1
    sd v0, 0x0(s0)
    bnez v0, L00342F08
    nop
    daddu a0, s0, zero
    lw t9, 0x10(a0)
    lw t9, 0xC(t9)
    jalr ra, t9
    nop
    ld v1, 0x8(s0)
    daddiu v0, v1, -0x1
    sd v0, 0x8(s0)
    bnez v0, L00342F08
    nop
    daddu a0, s0, zero
    lw t9, 0x10(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
    daddu a0, v0, zero
L00342F08:
    lw v0, 0x14C(sp)
L00342F0C:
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
    addiu sp, sp, 0x1B0
    jr ra
    nop
}
#pragma schedule on

