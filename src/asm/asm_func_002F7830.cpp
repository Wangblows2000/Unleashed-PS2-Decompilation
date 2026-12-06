/* ASM FALLBACK: C attempts by session 11 workers did not reproduce the original */
#include "common.h"
extern "C" void func_000D2760(void);
extern "C" void func_000F98C0(void);
extern "C" void func_000FEAD0(void);
extern "C" void func_00109B10(void);
extern "C" void func_00109CA0(void);
extern "C" void func_0010BB70(void);
extern "C" void InvokeTargetByIdWithFileLine(void);
extern "C" void func_001FA490(void);
extern "C" void func_001FC9E0(void);
extern "C" void func_001FD0F0(void);
extern "C" void func_001FE260(void);
extern "C" void func_001FE730(void);
extern "C" void func_001FF2B0(void);
extern "C" void func_00201C00(void);
extern "C" void func_00201C10(void);
#pragma schedule off
extern "C" asm void func_002F7830(void) {
    addiu sp, sp, -0xF0
    sd ra, 0x60(sp)
    sq s5, 0x50(sp)
    sq s4, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a0, zero
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    lw v0, 0x2C(a0)
    beqz v0, L002F7B30
    daddu s0, zero, zero
    jal func_001FA490
    addiu a0, s3, 0x40
    lw a0, 0x2C(s3)
    jal func_001FE260
    daddu a1, s2, zero
    jal func_00109CA0
    addiu a0, sp, 0xC8
    lw a0, 0x2C(s3)
    addiu a1, sp, 0xC8
    jal func_001FD0F0
    daddu a2, zero, zero
    lw v0, 0xC8(sp)
    beql v0, zero, L002F7B10
    lw v0, 0xD0(sp)
    addiu a0, sp, 0xB8
    jal func_000F98C0
    addiu a1, s3, 0x30
    addiu v1, sp, 0xA8
    daddu a0, zero, zero
L002F78B4:
    sll v0, a0, 2
    addu v0, v1, v0
    addiu a0, a0, 0x1
    sw zero, 0x0(v0)
    sltiu v0, a0, 0x3
    bnez v0, L002F78B4
    nop
    lw s4, 0xD0(sp)
    b L002F7968
    addiu s2, sp, 0xCC
L002F78DC:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    beql v0, zero, L002F7960
    dsll32 v0, s4, 0
    lw s5, 0x20(s3)
    jal func_0010BB70
    daddu a0, v0, zero
    beq s5, v0, L002F795C
    nop
    lw v0, 0x24(s3)
    beql v0, zero, L002F795C
    addiu s0, zero, 0x1
    addiu a0, sp, 0x70
    jal func_001FE730
    addiu a1, zero, 0x8
    daddu s0, v0, zero
    dsll32 v0, s4, 0
    dsra32 v0, v0, 0
    lw a0, 0x8(v0)
    lw t9, 0x0(a0)
    lw t9, 0x18(t9)
    jalr ra, t9
    nop
    daddu a0, s0, zero
    jal func_001FF2B0
    daddu a1, v0, zero
    beqz v0, L002F7958
    nop
    b L002F7980
    daddu s0, zero, zero
L002F7958:
    addiu s0, zero, 0x1
L002F795C:
    dsll32 v0, s4, 0
L002F7960:
    dsra32 v0, v0, 0
    lw s4, 0x4(v0)
L002F7968:
    dsll32 v1, s4, 0
    dsll32 v0, s2, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L002F78DC
    dsll32 v0, s4, 0
L002F7980:
    beql s0, zero, L002F7AF8
    addiu a0, sp, 0xA8
    lw s3, 0xD0(sp)
    dsll32 v0, s2, 0
    dsra32 v0, v0, 0
    beq s3, v0, L002F7AF4
    nop
    b L002F7ADC
    addiu s0, zero, 0x1
L002F79A4:
    dsra32 v0, v0, 0
    jal func_00201C00
    lw a0, 0x8(v0)
    daddu s4, v0, zero
    dsll32 v0, s3, 0
    dsra32 v0, v0, 0
    lw a1, 0x8(v0)
    jal func_00201C10
    addiu a0, sp, 0x98
    addiu a0, sp, 0xA8
    jal func_000FEAD0
    addiu a1, sp, 0x98
    addiu a0, sp, 0x98
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0x90
    addiu a1, sp, 0xB8
    jal func_001FC9E0
    addiu a2, sp, 0xA8
    lw v1, 0x90(sp)
    lw v0, 0x94(sp)
    sw v1, 0x88(sp)
    beqz v0, L002F7A14
    sw v0, 0x8C(sp)
    lw v1, 0x8C(sp)
    ld v0, 0x0(v1)
    daddiu v0, v0, 0x1
    sd v0, 0x0(v1)
L002F7A14:
    jal func_0010BB70
    addiu a0, s1, 0x20
    lui a1, 0x7D
    daddu a0, s4, zero
    daddu a3, v0, zero
    addiu a1, a1, 0x19E0
    addiu a2, zero, 0x199
    jal InvokeTargetByIdWithFileLine
    addiu t0, sp, 0x88
    lw s4, 0x8C(sp)
    beql s4, zero, L002F7A88
    lw s4, 0x94(sp)
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002F7A84
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002F7A84
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002F7A84:
    lw s4, 0x94(sp)
L002F7A88:
    beql s4, zero, L002F7AD4
    dsll32 v0, s3, 0
    ld v0, 0x0(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002F7AD0
    sd v0, 0x0(s4)
    lw t9, 0x10(s4)
    lw t9, 0xC(t9)
    jalr ra, t9
    daddu a0, s4, zero
    ld v0, 0x8(s4)
    daddiu v0, v0, -0x1
    bnez v0, L002F7AD0
    sd v0, 0x8(s4)
    lw t9, 0x10(s4)
    lw t9, 0x10(t9)
    jalr ra, t9
    daddu a0, s4, zero
L002F7AD0:
    dsll32 v0, s3, 0
L002F7AD4:
    dsra32 v0, v0, 0
    lw s3, 0x4(v0)
L002F7ADC:
    dsll32 v1, s3, 0
    dsll32 v0, s2, 0
    dsra32 v1, v1, 0
    dsra32 v0, v0, 0
    bnel v1, v0, L002F79A4
    dsll32 v0, s3, 0
L002F7AF4:
    addiu a0, sp, 0xA8
L002F7AF8:
    jal func_000D2760
    addiu a1, zero, -0x1
    addiu a0, sp, 0xB8
    jal func_000D2760
    addiu a1, zero, -0x1
    lw v0, 0xD0(sp)
L002F7B10:
    addiu v1, sp, 0xCC
    sw v1, 0xD8(sp)
    addiu a0, sp, 0xE0
    addiu a1, sp, 0xC8
    addiu a2, sp, 0xDC
    sw v0, 0xDC(sp)
    jal func_00109B10
    addiu a3, sp, 0xD8
L002F7B30:
    daddu v0, s0, zero
    ld ra, 0x60(sp)
    lq s5, 0x50(sp)
    lq s4, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xF0
}
#pragma schedule on

