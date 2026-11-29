/* ASM FALLBACK: two-condition copy loop layout (bnel on slt result) not reproducible in C (4 attempts) */
#include "common.h"
#pragma schedule off
extern "C" asm s32 func_000DFF60(void* s, s32* out, s32 max) {
    lw v1, 0x54(a0)
    lw a3, 0x50(a0)
    b @test
    daddu v0, zero, zero
@check:
    bnel a0, zero, @body
    dsll32 v1, v1, 0
    b @out
    nop
@body:
    addiu a3, a3, -0x1
    dsra32 v1, v1, 0
    addiu v0, v0, 0x1
    lw a0, 0x0(v1)
    sw a0, 0x0(a1)
    addiu v1, v1, 0x4
    addiu a1, a1, 0x4
@test:
    bgtzl a3, @check
    slt a0, v0, a2
@out:
    jr ra
    nop
}
