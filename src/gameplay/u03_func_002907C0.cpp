/* ASM FALLBACK: ldl/ldr scheduling before prologue and byte-struct argument not reproduced in C */
#include "common.h"
extern "C" void func_00119B70(void);
extern "C" void sq_pushobject(void);
extern "C" void sq_getinteger_Wrapper4(void);
#pragma schedule off
extern "C" asm void func_002907C0(void) {
    addiu sp, sp, -0x30
    daddu v0, a0, zero
    ldr a1, 0x4(v0)
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    ldl a1, 0xB(v0)
    jal sq_pushobject
    lw a0, -0x5000(gp)
    daddu v0, zero, zero
    lw a1, -0x5000(gp)
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal sq_getinteger_Wrapper4
    dsra32 a0, a0, 24
    lw a0, -0x5000(gp)
    jal func_00119B70
    daddu s0, v0, zero
    daddu v0, s0, zero
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
