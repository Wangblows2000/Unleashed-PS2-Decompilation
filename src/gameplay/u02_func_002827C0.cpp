/* ASM FALLBACK: inventory range covers func_002827C0 (tail-jumps) plus the following func_002827D0; one C symbol cannot span both */
#include "common.h"
extern "C" f32 func_0028BF40(s32, s32);
extern "C" void func_00281850(s32, f32);
extern "C" void func_002827D0(char* s, s32 a, s32 b, f32 t);
#pragma schedule off
extern "C" asm void func_002827C0(char* s, s32 a) {
    mtc1 zero, f12
    nop
    j func_002827D0
    daddu a2, a1, zero
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    daddu s0, a0, zero
    daddu a0, a1, zero
    jal func_0028BF40
    daddu a1, a2, zero
    lw a0, 0x34(s0)
    jal func_00281850
    mov.s f12, f0
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
