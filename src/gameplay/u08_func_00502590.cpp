/* ASM FALLBACK: callback loop: uninitialised first argument kept in a0 and non-likely null checks not reproduced by C */
#include "common.h"
extern "C" s32 D_00873BE4;
extern "C" s32 D_00873BE8;
extern "C" s32 D_00873BEC;
extern "C" s32 D_00873BF0;
extern "C" void func_00502480();
#pragma schedule off
extern "C" asm void func_00502590(void) {
    addiu sp, sp, -0x10
    sd ra, 0x0(sp)
    jal func_00502480
    nop
    slti at, v0, 0x6
    beql at, zero, L_0050261C
    ld ra, 0x0(sp)
    lw v0, D_00873BE8
    beqz v0, L_005025DC
    nop
    jalr ra, v0
    daddu a0, zero, zero
    b L_005025DC
    nop
L_005025C8:
    lw v0, D_00873BE4
    beqz v0, L_005025DC
    nop
    jalr ra, v0
    daddu a1, zero, zero
L_005025DC:
    jal func_00502480
    nop
    slti v1, v0, 0x5
    bnez v1, L_005025C8
    daddu a0, v0, zero
    lw v1, D_00873BF0
    beql v1, zero, L_00502608
    lw v1, D_00873BEC
    jalr ra, v1
    daddu a0, zero, zero
    lw v1, D_00873BEC
L_00502608:
    beqz v1, L_00502618
    nop
    jalr ra, v1
    daddu a0, zero, zero
L_00502618:
    ld ra, 0x0(sp)
L_0050261C:
    jr ra
    addiu sp, sp, 0x10
}
