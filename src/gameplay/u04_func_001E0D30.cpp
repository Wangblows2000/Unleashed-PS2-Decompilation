/* ASM FALLBACK: branch layout of the chained call tests not reproducible from C */
#include "common.h"
#pragma schedule off
extern "C" void func_0010D330(void);
extern "C" void func_0010DDD0(void);
extern "C" void func_00184920(void);
extern "C" void func_001E6A50(void);
extern "C" asm void func_001E0D30(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    lui a0, 0x88
    jal func_0010DDD0
    addiu a0, a0, -0x850
    bnel v0, zero, L1
    daddu a0, s0, zero
    b L2
    daddu v0, zero, zero
L1:
    jal func_001E6A50
    nop 
    bnel v0, zero, L2
    daddu v0, zero, zero
    jal func_00184920
    daddu a0, s0, zero
    bnez v0, L3
    nop 
    lui a0, 0x88
    jal func_0010D330
    addiu a0, a0, -0x850
    beql v0, zero, L2
    addiu v0, zero, 0x1
L3:
    daddu v0, zero, zero
L2:
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
