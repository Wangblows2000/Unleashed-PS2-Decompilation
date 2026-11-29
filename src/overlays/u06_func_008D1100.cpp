/* ASM FALLBACK: MW schedules the p copy and p+0x520 differently from every C form tried */
#include "common.h"
extern "C" void func_001F9500(void);
#pragma schedule off
extern "C" asm void func_008D1100(void) {
    addiu sp, sp, -0x10
    daddu v1, a0, zero
    sd ra, 0x0(sp)
    lw v0, 0x1050(a0)
    beqz v0, L008D1120
    addiu a0, v1, 0x520
    b L008D1144
    daddu v0, zero, zero
L008D1120:
    jal func_001F9500
    addiu a1, v1, 0x1060
    lui v0, 0x42C8
    mtc1 v0, f1
    nop
    c.le.s f0, f1
    bc1tl L008D1144
    daddu v0, zero, zero
    addiu v0, zero, 0x1
L008D1144:
    ld ra, 0x0(sp)
    sltu v0, zero, v0
    jr ra
    addiu sp, sp, 0x10
}
