/* ASM FALLBACK: bool-chain andi/bnel layout and early a1 copy not reproduced from C */
#include "common.h"
extern "C" void func_002676B0();
#pragma schedule off
extern "C" asm void func_002728B0(void) {
    addiu sp, sp, -0x10
    daddu a2, a1, zero
    sd ra, 0x0(sp)
    mtc1 zero, f0
    lwc1 f1, 0x64(a0)
    c.le.s f1, f0
    bc1f L2728D4
    addiu v0, zero, 0x1
    daddu v0, zero, zero
L2728D4:
    bnel v0, zero, L2728EC
    andi v0, v0, 0xFF
    lbu v0, 0x47(a0)
    xori v0, v0, 0x1
    sltiu v0, v0, 0x1
    andi v0, v0, 0xFF
L2728EC:
    beql v0, zero, L2728FC
    lw v0, 0x2C(a0)
    b L272924
    daddu v0, zero, zero
L2728FC:
    beql v0, zero, L272924
    daddu v0, zero, zero
    lbu v0, 0x37C(a2)
    beqz v0, L272920
    nop
    jal func_002676B0
    addiu a1, zero, 0x1
    b L272924
    addiu v0, zero, 0x1
L272920:
    daddu v0, zero, zero
L272924:
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
