/* ASM FALLBACK: argument/global register swap (a0/a1) in the slot search not reproducible in C (4 attempts) */
#include "common.h"
extern "C" void* D_008732D0;
extern "C" void func_002F8E10(void*);
#pragma schedule off
extern "C" asm void func_002F8AA0(s32 id) {
    daddu a1, a0, zero
    lw a0, D_008732D0
    b @test
    daddu a2, zero, zero
@body:
    addu v1, a0, v0
    lw v0, 0x137C(v1)
    bnel v0, a1, @test
    addiu a2, a2, 0x1
    sw zero, 0x137C(v1)
    lw v1, D_008732D0
    lw v0, 0x138C(v1)
    addiu v0, v0, -0x1
    b @done
    sw v0, 0x138C(v1)
@test:
    slti v0, a2, 0x4
    bnel v0, zero, @body
    sll v0, a2, 2
@done:
    j func_002F8E10
    lw a0, D_008732D0
}
