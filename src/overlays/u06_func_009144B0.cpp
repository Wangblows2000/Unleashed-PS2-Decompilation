/* ASM FALLBACK: C forms tried give beql/bnel block layout differing from the original */
#include "common.h"
extern "C" void func_00278A50(void);
#pragma schedule off
extern "C" asm void func_009144B0(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw v0, 0x117C(a0)
    beqz v0, L009144F8
    daddu s0, a1, zero
    jal func_00278A50
    nop
    beql v0, zero, L0091450C
    daddu v0, zero, zero
    lw v0, 0x1140(s1)
    beqz v0, L009144F8
    nop
    lw v0, 0x1144(s1)
    bnel v0, zero, L00914504
    addiu v1, zero, 0x3
L009144F8:
    daddu v0, zero, zero
    b L0091450C
    nop
L00914504:
    addiu v0, zero, 0x1
    sw v1, 0x10(s0)
L0091450C:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
