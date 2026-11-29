/* ASM FALLBACK: C attempts did not reproduce the original (result-variable register placement in final bool combine) */
#include "common.h"
extern "C" void func_000DBBD0(void);
extern "C" void func_00100740(void);
extern "C" void func_0039CC10(void);
#pragma schedule off
extern "C" asm void func_004D6850(void) {
    addiu sp, sp, -0x40
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    sq s0, 0x0(sp)
    lw v1, 0x450(a0)
    bnez v1, L004D687C
    daddu s1, a1, zero
    b L004D6904
    daddu v0, zero, zero
L004D687C:
    addiu v0, zero, 0x2
    bnel v1, v0, L004D689C
    addiu a0, s2, 0xB0
    jal func_0039CC10
    addiu a0, s2, 0x1F0
    b L004D68A8
    sltu v0, zero, v0
    addiu a0, s2, 0xB0
L004D689C:
    jal func_000DBBD0
    nop
    sltu v0, zero, v0
L004D68A8:
    bnez s1, L004D68D4
    andi s0, v0, 0xFF
    lw v0, 0x55C(s2)
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    xori v0, v0, 0x1
    bnel v0, zero, L004D6908
    ld ra, 0x30(sp)
    sltu v0, zero, s0
    b L004D6904
    nop
L004D68D4:
    daddu a1, s1, zero
    addiu a0, s2, 0x550
    jal func_00100740
    daddu s1, zero, zero
    xor v0, v0, zero
    sltiu v0, v0, 0x1
    beql v0, zero, L004D6904
    daddu v0, s1, zero
    beqz s0, L004D6900
    nop
    daddiu s1, zero, 0x1
L004D6900:
    daddu v0, s1, zero
L004D6904:
    ld ra, 0x30(sp)
L004D6908:
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x40
}
#pragma schedule on

