/* ASM FALLBACK: duplicated float-compare branches with mixed bc1tl/bc1t layout not reproduced by C variants */
#include "common.h"
extern "C" u8 D_00871A78;
extern "C" void func_0010D300();
extern "C" void func_0010D340();
#pragma schedule off
extern "C" asm void func_003338A0(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lui a0, 0x88
    jal func_0010D300
    addiu a0, a0, -0x850
    bnel v0, zero, L_00333924
    daddu v0, zero, zero
    lui a0, 0x88
    jal func_0010D340
    addiu a0, a0, -0x850
    beql v0, zero, L_003338E4
    lbu v0, D_00871A78
    daddu v0, zero, zero
    b L_00333924
    nop
L_003338E4:
    beql v0, zero, L_00333908
    lwc1 f1, 0x13C(s0)
    lwc1 f1, 0x13C(s0)
    lwc1 f0, 0x140(s0)
    c.lt.s f1, f0
    bc1tl L_00333924
    daddu v0, zero, zero
    b L_00333924
    addiu v0, zero, 0x1
L_00333908:
    lwc1 f0, 0x140(s0)
    c.lt.s f1, f0
    bc1t L_00333920
    nop
    b L_00333924
    addiu v0, zero, 0x1
L_00333920:
    daddu v0, zero, zero
L_00333924:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
