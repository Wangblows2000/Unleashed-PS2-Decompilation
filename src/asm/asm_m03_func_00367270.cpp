/* ASM FALLBACK: C attempts did not reproduce the original */
#include "common.h"
extern "C" void func_0036C2E0(void);
extern "C" void func_00420340(void);
#pragma schedule off
extern "C" asm void func_00367270(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a1, zero
    jal func_0036C2E0
    sq s0, 0x0(sp)
    daddu s0, v0, zero
    sltiu at, s0, 0x7
    beql at, zero, L0036733C
    daddu v0, zero, zero
    lui v1, 0x7F
    sll v0, s0, 2
    addiu v1, v1, -0x47C0
    addu v0, v0, v1
    lw v0, 0x0(v0)
    jr v0
    nop
    bltzl s0, L00367330
    daddu v0, zero, zero
    slti at, s0, 0x7
    bnel at, zero, L003672D4
    lui v0, 0x76
    daddu v0, zero, zero
    b L00367330
    nop
L003672D4:
    lw v0, 0x554(v0)
    slt v0, s1, v0
    bnel v0, zero, L00367330
    daddu v0, zero, zero
    lui v0, 0x76
    lw v0, 0x558(v0)
    slt at, v0, s1
    beqz at, L00367304
    nop
    daddu v0, zero, zero
    b L00367330
    nop
L00367304:
    jal func_00420340
    nop
    sll a0, s0, 2
    sll v1, s1, 2
    addu a0, a0, s0
    sll a0, a0, 1
    addu a0, a0, s0
    sll a0, a0, 2
    addu v0, v0, a0
    addu v0, v0, v1
    lw v0, 0x3EA8(v0)
L00367330:
    b L00367340
    ld ra, 0x20(sp)
    daddu v0, zero, zero
L0036733C:
    ld ra, 0x20(sp)
L00367340:
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
#pragma schedule on

