/* ASM FALLBACK: MW puts r=0 into a beql delay slot; original keeps beq+nop and a separate r=0 block */
#include "common.h"
extern "C" void func_00278A50(void);
#pragma schedule off
extern "C" asm void func_009413C0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal func_00278A50
    daddu s0, a1, zero
    beql v0, zero, L00941414
    daddu v0, zero, zero
    lw v1, 0xC30(s1)
    addiu v0, zero, 0x1
    beq v1, v0, L00941410
    nop
    lw v1, 0xC34(s1)
    beql v1, zero, L00941408
    addiu v1, zero, 0x3
    b L00941414
    sw v0, 0x10(s0)
L00941408:
    b L00941414
    sw v1, 0x10(s0)
L00941410:
    daddu v0, zero, zero
L00941414:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
