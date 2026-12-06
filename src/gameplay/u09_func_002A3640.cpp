/* ASM FALLBACK: unaligned 8-byte by-value struct load (ldl/ldr) */
#include "common.h"
extern "C" void* D_00872F70;
extern "C" s32 func_001F5230(void*, void*);
extern "C" void func_001F5340(void*, void*, void*);
extern "C" void sq_pushobject(void*, ...);
extern "C" void func_001F4520(s32, void*, s32);
extern "C" f32 func_00119B70(void*);
extern "C" void SquirrelObject_Destruct(void*, s32);
#pragma schedule off
extern "C" asm f32 func_002A3640(f32 x, void* a, void* b) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s1, 0x20(sp)
    sq s0, 0x10(sp)
    daddu s1, a1, zero
    swc1 f20, 0x0(sp)
    daddu s0, a2, zero
    mov.s f20, f12
    daddu a0, s1, zero
    jal func_001F5230
    daddu a1, s0, zero
    beql v0, zero, @out
    mov.s f0, f20
    daddu a1, s1, zero
    daddu a2, s0, zero
    jal func_001F5340
    addiu a0, sp, 0x40
    ldr a1, 0x44(sp)
    ldl a1, 0x4B(sp)
    jal sq_pushobject
    lw a0, D_00872F70
    daddu v0, zero, zero
    lw a1, D_00872F70
    dsll32 a0, v0, 24
    addiu a2, zero, -0x1
    jal func_001F4520
    dsra32 a0, a0, 24
    lw a0, D_00872F70
    jal func_00119B70
    mov.s f20, f0
    addiu a0, sp, 0x40
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    mov.s f0, f20
@out:
    ld ra, 0x30(sp)
    lwc1 f20, 0x0(sp)
    lq s1, 0x20(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x50
}
