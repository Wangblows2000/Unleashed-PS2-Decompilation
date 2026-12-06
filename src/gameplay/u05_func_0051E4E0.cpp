/* ASM FALLBACK: 128-bit lq/sq matrix row copy and sq zero; MW C cannot emit these */
#include "common.h"
extern "C" void Matrix4_Multiply();
extern "C" void func_00536A60();
extern "C" s32 D_00873C90;
#pragma schedule off
extern "C" asm void func_0051E4E0(void) {
    addiu sp, sp, -0xA0
    daddu a2, a0, zero
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    lw v0, D_00873C90
    daddu s0, a1, zero
    addiu a1, sp, 0x20
    lq t0, 0x0(v0)
    lq t1, 0x10(v0)
    lq t2, 0x20(v0)
    sq zero, 0x30(a1)
    sq t0, 0x0(a1)
    sq t1, 0x10(a1)
    sq t2, 0x20(a1)
    jal Matrix4_Multiply
    addiu a0, sp, 0x60
    lw v0, D_00873C90
    daddu a0, s0, zero
    addiu a1, sp, 0x60
    lwc1 f0, 0x30(v0)
    swc1 f0, 0x90(sp)
    lwc1 f0, 0x34(v0)
    swc1 f0, 0x94(sp)
    lwc1 f0, 0x38(v0)
    swc1 f0, 0x98(sp)
    lwc1 f0, 0x3C(v0)
    jal func_00536A60
    swc1 f0, 0x9C(sp)
    ld ra, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0xA0
}
