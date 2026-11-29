/* ASM FALLBACK: duplicated count>0 test (blez + bgtzl) before the list loop not reproducible in C (4 attempts) */
#include "common.h"
#pragma schedule off
extern "C" asm u32 func_000D5310(void* s) {
    lw v1, 0x8(a0)
    blez v1, @none
    daddu v0, zero, zero
    bgtzl v1, @test
    lw a0, 0x14(a0)
@none:
    b @out
    daddu v0, zero, zero
@body:
    dsll32 v1, v1, 0
    dsrl32 v1, v1, 1
    sltu at, v0, v1
    beql at, zero, @test
    lw a0, 0xC(a0)
    daddu v0, v1, zero
    lw a0, 0xC(a0)
@test:
    bnel a0, zero, @body
    lw v1, 0x10(a0)
@out:
    jr ra
    nop
}
