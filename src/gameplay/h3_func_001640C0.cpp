/*
 * func_001640C0 -- SLUS_218.46, 0x001640C0, 92 bytes. Names are placeholders.
 * v = func_00164740(a1). If v == 0 zeroes out[0..1]. Else out[0] = v->8->8, out[1] = v->8->0xC and increments the 64-bit count at out[1] when nonzero.
 * TENTATIVE: parameter types; meaning of the structures and the count.
 */
#include "common.h"
extern "C" void* func_00164740(void* a);
extern "C" void func_001640C0(s32* out, void* a1) {
    u8* v = (u8*)func_00164740(a1);
    if (v == 0) {
        out[0] = 0;
        out[1] = 0;
        return;
    }
    u8* p = *(u8**)(v + 8);
    out[0] = *(s32*)(p + 8);
    u8* q = *(u8**)(p + 0xC);
    out[1] = (s32)q;
    if (q != 0) {
        *(u64*)q = *(u64*)q + 1;
    }
}
