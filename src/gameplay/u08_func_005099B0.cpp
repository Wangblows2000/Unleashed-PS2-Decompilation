/* ASM FALLBACK: allocation size constant emitted as daddiu; C variants give addiu */
#include "common.h"
extern "C" void func_000D6550();
extern "C" void func_000D6BE0();
extern "C" void func_00509B70();
extern "C" void func_00509F70();
extern "C" void func_00528290();
extern "C" void func_00528370();
#pragma schedule off
extern "C" asm void func_005099B0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal func_00509B70
    daddu s0, a1, zero
    beql s0, zero, L_00509A2C
    ld ra, 0x20(sp)
    daddu a1, s0, zero
    jal func_00509F70
    daddu a0, s1, zero
    sw zero, 0xC(s1)
    addiu v0, zero, 0x1
    sw v0, 0x1C(s1)
    jal func_000D6BE0
    daddiu a0, zero, 0x4
    sw v0, 0x20(s1)
    jal func_00528370
    lw a0, 0x14(s1)
    daddu a0, v0, zero
    daddu a1, zero, zero
    daddu a2, zero, zero
    jal func_000D6550
    daddu a3, zero, zero
    lw v1, 0x20(s1)
    sw v0, 0x0(v1)
    jal func_00528290
    lw a0, 0x14(s1)
    sw v0, 0x18(s1)
    ld ra, 0x20(sp)
L_00509A2C:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
