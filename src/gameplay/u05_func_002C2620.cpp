/* ASM FALLBACK: MW emits beql for the null test where the original branches to a shared return-0 block */
#include "common.h"
extern "C" void func_002C03B0();
extern "C" void func_00504B80();
extern "C" void func_00504D20();
#pragma schedule off
extern "C" asm void func_002C2620(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lw a0, 0xC(a0)
    beql a0, zero, L2C2690
    daddu v0, zero, zero
    lw v0, 0x4(s0)
    beqz v0, L2C2654
    nop
    lw v0, 0x8(s0)
    bnez v0, L2C2660
    nop
L2C2654:
    daddu v0, zero, zero
    b L2C2690
    nop
L2C2660:
    jal func_00504B80
    nop
    bnel v0, zero, L2C2678
    lw a0, 0xC(s0)
    b L2C2690
    daddu v0, zero, zero
L2C2678:
    jal func_00504D20
    nop
    jal func_002C03B0
    lw a0, 0x8(s0)
    addiu v0, zero, 0x1
    sb v0, 0x0(s0)
L2C2690:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
