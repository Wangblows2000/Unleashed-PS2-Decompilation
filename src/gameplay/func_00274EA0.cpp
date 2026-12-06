/*
 * func_00274EA0 -- SLUS_218.46, 0x00274EA0, 120 bytes. Names are placeholders; original source file unknown.
 * out->unk0 = 60 * |func_000ED2F0(a, b)| / time; out->unk4 = 0. func_000ED2F0 returns a CVector (vector
 * class with a virtual destructor, vptr at +0xC) by value; the temporary is destroyed inline (vptr reset).
 * Register-proven: out=$a0, int args $a1/$a2 passed swapped to func_000ED2F0, time=$f12.
 * TENTATIVE: relative order of the float parameter vs the int parameters (EABI), names, meaning.
 */
#include "common.h"
struct CVector {
    f32 x, y, z;
    virtual ~CVector() {}
};
struct Unk274EA0Out { f32 unk0; s32 unk4; };
extern "C" {
CVector func_000ED2F0(void* a, void* b);
f32 func_001F93A0(CVector* v);
}
extern "C" void func_00274EA0(Unk274EA0Out* out, void* b, void* a, f32 time) {
    CVector d = func_000ED2F0(a, b);
    out->unk0 = 60.0f * (func_001F93A0(&d) / time);
    out->unk4 = 0;
}
