/* ASM FALLBACK: 3-float copy register rotation (x->f2,y->f1,z->f0) and split global base not reproduced by C */
#include "common.h"
extern "C" void func_00364F90();
extern "C" void func_00372800();
extern "C" void func_004E9E70();
#pragma schedule off
extern "C" asm void func_004EB770(void) {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    sq s0, 0x0(sp)
    jal func_004E9E70
    daddu s0, a0, zero
    dsll32 v1, v0, 24
    dsra32 v1, v1, 24
    slti v1, v1, 0x2
    bnel v1, zero, L_004EB7F0
    ld ra, 0x10(sp)
    jal func_00364F90
    nop
    addiu a1, zero, 0x1
    daddu a0, v0, zero
    jal func_00372800
    daddu a2, a1, zero
    lwc1 f2, 0x7C4(s0)
    lui a0, 0x8A
    lwc1 f1, 0x7C8(s0)
    addiu a0, a0, 0x4618
    lwc1 f0, 0x7CC(s0)
    lui v1, 0x8A
    swc1 f2, 0x7B8(s0)
    swc1 f1, 0x7BC(s0)
    swc1 f0, 0x7C0(s0)
    lwc1 f2, 0x4618(v1)
    lwc1 f1, 0x4(a0)
    lwc1 f0, 0x8(a0)
    swc1 f2, 0x7C4(s0)
    swc1 f1, 0x7C8(s0)
    swc1 f0, 0x7CC(s0)
    ld ra, 0x10(sp)
L_004EB7F0:
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
