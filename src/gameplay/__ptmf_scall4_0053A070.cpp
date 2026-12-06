/* ASM FALLBACK: MW runtime __ptmf_scall4: uses at and unscheduled nops */
#include "common.h"
#pragma schedule off
extern "C" asm void __ptmf_scall4(void) {
    lw at, 0x0(t9)
    lw t8, 0x4(t9)
    lw t9, 0x8(t9)
    bltz t8, L0053A09C
    addu a1, a1, at
    addu t9, a1, t9
    lw t9, 0x0(t9)
    nop
    addu t9, t9, t8
    lw t9, 0x0(t9)
    nop
L0053A09C:
    jr t9
    nop
}
/* __ptmf_scall4 was func_0053A070 (address 0x0053A070); name from config/symbols.txt (MW runtime). */
