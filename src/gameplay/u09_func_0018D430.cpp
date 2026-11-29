/* ASM FALLBACK: bool return mixes an andi-truncated path and daddiu helper constants; no C form found (4+ C attempts) */
#include "common.h"
extern "C" f32 func_0016EC60(void*);
extern "C" f32 func_0016E3B0(void*);
/* C equivalent (behaviour):
extern "C" bool func_0018D430(char* self) {
    f32 t = *(f32*)(self + 0x50C);
    if (func_0016EC60(self) - t < 1.0f) return !*(bool*)(self + 0x510);
    f32 v = func_0016E3B0(self);
    if (v < 20.0f) return false;
    if (v < 60.0f) return true;
    return false;
}
*/
#pragma schedule off
extern "C" asm bool func_0018D430(char* self) {
    addiu sp, sp, -0x30
    sd ra, 0x20(sp)
    sq s0, 0x10(sp)
    swc1 f20, 0x0(sp)
    lwc1 f20, 0x50C(a0)
    jal func_0016EC60
    daddu s0, a0, zero
    sub.s f1, f0, f20
    lui v0, 0x3F80
    mtc1 v0, f0
    nop
    c.lt.s f1, f0
    bc1fl @far
    daddu a0, s0, zero
    lbu v0, 0x510(s0)
    sltu v0, zero, v0
    xori v0, v0, 0x1
    b @out
    andi v0, v0, 0xFF
@far:
    jal func_0016E3B0
    nop
    lui v0, 0x41A0
    mtc1 v0, f1
    nop
    c.lt.s f0, f1
    bc1fl @hi
    lui v0, 0x4270
    b @out
    daddu v0, zero, zero
@hi:
    mtc1 v0, f1
    nop
    c.lt.s f0, f1
    bc1fl @out
    daddu v0, zero, zero
    daddiu v0, zero, 0x1
@out:
    ld ra, 0x20(sp)
    lwc1 f20, 0x0(sp)
    lq s0, 0x10(sp)
    jr ra
    addiu sp, sp, 0x30
}
