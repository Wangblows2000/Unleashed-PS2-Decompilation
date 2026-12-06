/* ASM FALLBACK: unaligned 8-byte by-value struct load (ldl/ldr) */
#include "common.h"
extern "C" void* D_00872F70;
extern "C" s32 func_001F5230(void*, void*);
extern "C" void func_001F5340(void*, void*, void*);
extern "C" void sq_pushobject(void*, ...);
extern "C" u8 func_001F4400(s32, void*, s32);
extern "C" void func_00119B70(void*);
extern "C" void SquirrelObject_Destruct(void*, s32);
#pragma schedule off
extern "C" asm u8 func_002A4170(void* t, void* a, void* b, u8 d) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a1, zero
    sq s0, 0x0(sp)
    daddu s1, a2, zero
    daddu s0, a3, zero
    daddu a0, s2, zero
    jal func_001F5230
    daddu a1, s1, zero
    beql v0, zero, @out
    daddu v0, s0, zero
    daddu a1, s2, zero
    daddu a2, s1, zero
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
    jal func_001F4400
    dsra32 a0, a0, 24
    lw a0, D_00872F70
    jal func_00119B70
    andi s0, v0, 0xFF
    addiu a0, sp, 0x40
    jal SquirrelObject_Destruct
    addiu a1, zero, -0x1
    andi v0, s0, 0xFF
@out:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
