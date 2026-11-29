/* ASM FALLBACK: void function with non-tail call and 0x10 frame; C forms tail-call */
#include "common.h"
extern "C" void func_00697F40(void);
#pragma schedule off
extern "C" asm void func_002C69A0(void) {
    addiu sp, sp, -0x10
    daddu a2, a1, zero
    sd ra, 0x0(sp)
    jal func_00697F40
    lui a1, 0xA600
    ld ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}
