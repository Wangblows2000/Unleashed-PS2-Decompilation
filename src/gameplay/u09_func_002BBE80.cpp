/* ASM FALLBACK: MW keeps the constant 2 in $v1, original in $a1; C below matches otherwise (4+ C attempts) */
#include "common.h"
extern "C" s32 func_00119AD0(void*);
extern "C" s32 sq_getinstanceup_Wrapper9(void*);
extern "C" s32 sq_getinstanceup_Wrapper10(void*, s32);
/* C equivalent (differs only in that register):
struct T { char p0[0xC]; s32 xC; };
struct Self { char p0[0x4C]; T* x4C; };
struct Z {};
static inline bool get(void* o, s32* out, Z) {
    if (sq_getinstanceup_Wrapper9(o)) { *out = sq_getinstanceup_Wrapper10(o, 2); return true; }
    return false;
}
extern "C" s32 func_002BBE80(Self* self, void* o) {
    s32 r = func_00119AD0(o);
    if (r == 1) { self->x4C->xC = 0; return 0; }
    if (r == 2) { s32 v; if (get(o, &v, Z())) { self->x4C->xC = v; return 0; } }
    return -1;
}
*/
#pragma schedule off
extern "C" asm s32 func_002BBE80(void* self, void* o) {
    addiu sp, sp, -0x50
    sd ra, 0x30(sp)
    sq s2, 0x20(sp)
    sq s1, 0x10(sp)
    daddu s2, a0, zero
    daddu s1, a1, zero
    sq s0, 0x0(sp)
    jal func_00119AD0
    daddu a0, s1, zero
    addiu v1, zero, 0x1
    bnel v0, v1, @L40
    addiu a1, zero, 0x2
    lw v1, 0x4C(s2)
    daddu v0, zero, zero
    b @out
    sw zero, 0xC(v1)
@L40:
    bnel v0, a1, @out
    addiu v0, zero, -0x1
    jal sq_getinstanceup_Wrapper9
    daddu a0, s1, zero
    beql v0, zero, @L6C
    daddu v0, zero, zero
    daddu a0, s1, zero
    jal sq_getinstanceup_Wrapper10
    addiu a1, zero, 0x2
    daddu s0, v0, zero
    daddiu v0, zero, 0x1
@L6C:
    beqz v0, @L84
    nop
    lw v1, 0x4C(s2)
    daddu v0, zero, zero
    b @out
    sw s0, 0xC(v1)
@L84:
    addiu v0, zero, -0x1
@out:
    ld ra, 0x30(sp)
    lq s2, 0x20(sp)
    lq s1, 0x10(sp)
    lq s0, 0x0(sp)
    jr ra
    addiu sp, sp, 0x50
}
