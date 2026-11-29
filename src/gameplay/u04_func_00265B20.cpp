/* ASM FALLBACK: saved-register assignment of the arguments not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_00517760(void);
extern "C" void func_00517E30(void);
extern "C" void func_0067ECC8(void);
extern "C" asm void func_00265B20(void) {
    addiu sp, sp, -0x50
    sd ra, 0x40(sp)
    sq s3, 0x30(sp)
    sq s2, 0x20(sp)
    daddu s3, a1, zero
    sq s1, 0x10(sp)
    daddu s2, a2, zero
    sq s0, 0x0(sp)
    daddu s1, a3, zero
    daddu s0, a0, zero
    daddu a1, zero, zero
    jal func_0067ECC8
    daddu a2, s3, zero
    sw s3, 0x0(s0)
    daddu a1, s1, zero
    addiu a0, s0, 0x8
    jal func_00517E30
    sw s2, 0x4(s0)
    jal func_00517760
    addiu a0, s0, 0x14
    ld ra, 0x40(sp)
    lq s3, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
