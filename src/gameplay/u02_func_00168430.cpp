/* ASM FALLBACK: load/store order of the copied handle not reproducible in C (4 attempts) */
#include "common.h"
extern "C" void func_000F98C0();
#pragma schedule off
extern "C" asm void func_00168430(char* t, void* b, void* h) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s1, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s1, a0, zero
    jal func_000F98C0
    daddu s0, a2, zero
    lw v1, 0x0(s0)
    lw a0, 0x4(s0)
    sw v1, 0xC(s1)
    beqz a0, @out
    sw a0, 0x10(s1)
    ld v1, 0x0(a0)
    daddiu v1, v1, 0x1
    sd v1, 0x0(a0)
@out:
    ld ra, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x30
}
