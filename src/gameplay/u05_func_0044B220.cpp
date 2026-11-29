/* ASM FALLBACK: loop call argument scheduling (a1 in bnez delay slot) not reproduced from C */
#include "common.h"
extern "C" void func_000D9530();
extern "C" void func_000D9CF0();
extern "C" void func_001090D0();
extern "C" void func_00214DA0();
#pragma schedule off
extern "C" asm void func_0044B220(void) {
    addiu sp, sp, -0x70
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s1, a0, zero
    sq s0, 0x0(sp)
    jal func_000D9530
    addiu a0, s1, 0x17C
    b L44B278
    daddu s0, zero, zero
L44B244:
    jal func_001090D0
    daddu a0, s1, zero
    daddu a0, v0, zero
    jal func_00214DA0
    addiu a1, sp, 0x30
    lw v0, 0x178(s1)
    sll v1, s0, 5
    addiu a0, sp, 0x30
    addiu a2, zero, 0x105
    daddu a3, zero, zero
    jal func_000D9CF0
    addu a1, v0, v1
    addiu s0, s0, 0x1
L44B278:
    lw v1, 0x170(s1)
    sltu v1, s0, v1
    bnez v1, L44B244
    daddu a1, s0, zero
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x70
}
