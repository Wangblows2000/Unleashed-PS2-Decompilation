/* ASM FALLBACK: C dtor matches except argument load order around the call */
#include "common.h"
extern "C" void func_000D6BF0(void);
extern "C" void __dla__FPv_thunk_Forward(void);
#pragma schedule off
extern "C" asm void SQBlob_Destruct(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    beqz s1, L_0015836C
    daddu s0, a1, zero
    lui v0, 0x85
    addiu v0, v0, -0x4D90
    sw v0, 0x0(s1)
    lw a0, 0x10(s1)
    jal __dla__FPv_thunk_Forward
    lw a1, 0x8(s1)
    dsll32 v0, s0, 16
    dsra32 v0, v0, 16
    blezl v0, L_00158370
    daddu v0, s1, zero
    jal func_000D6BF0
    daddu a0, s1, zero
L_0015836C:
    daddu v0, s1, zero
L_00158370:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
/* SQBlob_Destruct was func_00158320 (address 0x00158320); evidence: analysis/naming/names.csv */
