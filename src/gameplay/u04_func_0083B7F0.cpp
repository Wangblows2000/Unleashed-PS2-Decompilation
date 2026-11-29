/* ASM FALLBACK: static-init register/address scheduling not reproducible from C */
#include "common.h"
#pragma schedule off
extern char D_00880E30[];
extern "C" void func_000DCC90(void);
extern "C" void func_00237260(void);
extern "C" void func_00539F80(void);
extern "C" asm void func_0083B7F0(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    la s0, D_00880E30
    jal func_00237260
    daddu a0, s0, zero
    lui a0, 0x88
    lui a1, 0x7C
    addiu a0, a0, 0xE3C
    jal func_000DCC90
    addiu a1, a1, 0x7200
    lui a1, 0x23
    lui a2, 0x88
    daddu a0, s0, zero
    addiu a1, a1, 0x7180
    addiu a2, a2, 0xE20
    sb zero, 0x18(s0)
    sb zero, 0x19(s0)
    sw zero, 0x1C(s0)
    jal func_00539F80
    sb zero, 0x20(s0)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
