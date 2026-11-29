/* ASM FALLBACK: duplicated float-compare branches with mixed bc1tl/bc1t layout not reproduced by C variants */
#include "common.h"
extern "C" u8 D_00871A74;
extern "C" void func_0010D300();
extern "C" void func_0010D340();
#pragma schedule off
extern "C" asm void func_00333800(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L_00333884
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L_00333844
    lbu v0, D_00871A74
    daddu v0, zero, zero
    b L_00333884
    nop
L_00333844:
    beql v0, zero, L_00333868
    lwc1 f1, 0x148(s0)
    lwc1 f1, 0x148(s0)
    lwc1 f0, 0x14C(s0)
    c.lt.s f1, f0
    bc1tl L_00333884
    daddu v0, zero, zero
    b L_00333884
    addiu v0, zero, 0x1
L_00333868:
    lwc1 f0, 0x14C(s0)
    c.lt.s f1, f0
    bc1t L_00333880
    nop
    b L_00333884
    addiu v0, zero, 0x1
L_00333880:
    daddu v0, zero, zero
L_00333884:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
