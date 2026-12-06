/* ASM FALLBACK: MW copies $a1 to $s0 before the flag test and uses bnel; original schedules it in the bnez delay slot */
#include "common.h"
extern "C" void func_00149EA0();
extern "C" void func_00149E70();
#pragma schedule off
extern "C" asm void SQUserData_vfunc02(void) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    lw a2, 0x4(a0)
    lui a0, 0x8000
    and v1, a2, a0
    bnez v1, done
    daddu s0, a1, zero
    or v0, a2, a0
    sw v0, 0x4(s1)
    lw a0, 0x18(s1)
    beql a0, zero, skip
    lw v0, 0x14(s1)
    lw t9, 0x0(a0)
    lw t9, 0x10(t9)
    jalr ra, t9
    nop
    lw v0, 0x14(s1)
skip:
    daddu a1, s1, zero
    jal func_00149EA0
    addiu a0, v0, 0x3C
    daddu a0, s0, zero
    jal func_00149E70
    daddu a1, s1, zero
done:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
/* SQUserData_vfunc02 was func_001447D0 (address 0x001447D0); evidence: analysis/naming/names.csv */
