/* ASM FALLBACK: C attempts did not reproduce the original (dead delay-slot duplicates after branch-likely filling) */
#include "common.h"
extern "C" void func_0098AA40(void);
#pragma schedule off
extern "C" asm void func_00986960(void) {
    lw v1, 0xC6C(a0)
    addiu v0, zero, 0x4
    bne v1, v0, L00986974
    addiu a1, zero, -0x1
    lw v1, 0xC70(a0)
L00986974:
    addiu v0, zero, 0x1
    beql v1, v0, L009869EC
    addiu a1, zero, 0x4
    addiu v0, zero, 0x2
    beql v1, v0, L009869A0
    lw v1, 0x994(a0)
    beqz v1, L0098699C
    nop
    b L009869EC
    nop
L0098699C:
    lw v1, 0x994(a0)
L009869A0:
    addiu a1, zero, 0x1
    bnel v1, a1, L009869D8
    addiu v0, zero, 0x2
    lwc1 $f1, 0xC8(a0)
    lwc1 $f0, 0xA40(a0)
    c.eq.s $f1, $f0
    bc1fl L009869EC
    addiu a1, zero, 0x2
    b L009869EC
    addiu a1, zero, 0x3
    addiu a1, zero, 0x2
    b L009869EC
    nop
    addiu v0, zero, 0x2
L009869D8:
    bne v1, v0, L009869EC
    nop
    b L009869EC
    addiu a1, zero, 0x3
    addiu a1, zero, 0x4
L009869EC:
    j func_0098AA40
    nop
}
#pragma schedule on

