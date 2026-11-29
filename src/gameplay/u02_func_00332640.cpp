/* ASM FALLBACK: prologue load scheduling differs from every C variant tried (6 attempts) */
#include "common.h"
extern "C" void* D_00872F48;
extern "C" f32 D_00871A58;
extern "C" f32 D_00871A54;
extern "C" f32 D_00871A68;
extern "C" f32 func_001EE390(void*);
#pragma schedule off
extern "C" asm f32 func_00332640() {
    addiu sp, sp, -0x20
    sd ra, 0x10(sp)
    lwc1 f1, D_00871A58
    swc1 f20, 0x0(sp)
    lwc1 f0, D_00871A54
    lw a0, D_00872F48
    jal func_001EE390
    mul.s f20, f1, f0
    c.le.s f20, f0
    bc1f @out
    nop
    lwc1 f0, D_00871A68
    sub.s f0, f20, f0
@out:
    ld ra, 0x10(sp)
    lwc1 f20, 0x0(sp)
    jr ra
    addiu sp, sp, 0x20
}
