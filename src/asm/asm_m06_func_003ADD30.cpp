/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_000FD260(void);
extern "C" void func_000FD460(void);
extern "C" void func_000FD610(void);
extern "C" void func_000FD720(void);
extern "C" void func_0047D8A0(void);
extern "C" void func_0047DAA0(void);
#pragma schedule off
extern "C" asm void func_003ADD30(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    jal func_000FD610
    addiu a0, s0, 0x5B8
    beql v0, zero, L003ADD6C
    daddu v1, zero, zero
    jal func_000FD720
    addiu a0, s0, 0x5B8
    beqz v0, L003ADD68
    nop
    b L003ADD6C
    daddiu v1, zero, 0x1
L003ADD68:
    daddu v1, zero, zero
L003ADD6C:
    bnel v1, zero, L003ADEC8
    ld ra, 0x10(sp)
    lbu v1, -0x4AFC(gp)
    beql v1, zero, L003ADE30
    lbu v1, -0x4B00(gp)
    jal func_0047D8A0
    nop
    jal func_0047DAA0
    daddu a0, v0, zero
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    sltiu at, v1, 0x7
    beqz at, L003ADEC4
    nop
    lui a0, 0x7F
    sll v1, v1, 2
    addiu a0, a0, 0xC20
    addu v1, v1, a0
    lw v1, 0x0(v1)
    jr v1
    nop
    lui a1, 0x7F
    addiu a0, s0, 0x5B8
    addiu a1, a1, 0xBC0
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD260
    daddu t0, zero, zero
    b L003ADE24
    nop
    lui a1, 0x7F
    addiu a0, s0, 0x5B8
    addiu a1, a1, 0xBE0
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD260
    daddu t0, zero, zero
    b L003ADE24
    nop
    lui a1, 0x7F
    addiu a0, s0, 0x5B8
    addiu a1, a1, 0xC00
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD260
    daddu t0, zero, zero
L003ADE24:
    b L003ADEC4
    nop
    lbu v1, -0x4B00(gp)
L003ADE30:
    beql v1, zero, L003ADE44
    addiu a0, zero, 0x1
    b L003ADE44
    addiu a0, zero, 0x2
    addiu a0, zero, 0x1
L003ADE44:
    addiu v1, zero, 0x2
    beql a0, v1, L003ADEB0
    addiu a0, s0, 0x5B8
    addiu v1, zero, 0x1
    beql a0, v1, L003ADE90
    addiu a0, s0, 0x5B8
    beql a0, zero, L003ADE70
    addiu a0, s0, 0x5B8
    b L003ADEC4
    nop
    addiu a0, s0, 0x5B8
L003ADE70:
    addiu a1, zero, 0x129D
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    b L003ADEC4
    nop
    addiu a0, s0, 0x5B8
L003ADE90:
    addiu a1, zero, 0x129E
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
    b L003ADEC4
    nop
    addiu a0, s0, 0x5B8
L003ADEB0:
    addiu a1, zero, 0x129C
    addiu a2, zero, 0xB
    daddu a3, zero, zero
    jal func_000FD460
    daddu t0, zero, zero
L003ADEC4:
    ld ra, 0x10(sp)
L003ADEC8:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
#pragma schedule on

