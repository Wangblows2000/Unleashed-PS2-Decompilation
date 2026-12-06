#include "common.h"
struct S { s32 w[16]; };
#define I(a) s.w[((a) - 0x10) / 4]
#define F(a) *(f32*)&s.w[((a) - 0x10) / 4]
extern "C" void func_00265B20(void* p, s32 n, s32 flags, void* self);
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* GimRingGenerator_Construct(void* p, void* s);
extern "C" void* func_0041BDC0(void* self) {
    S s;
    func_00265B20(&s, 0x40, 0x10000002, self);
    I(0x40) = 1;
    F(0x44) = 1.5f;
    I(0x48) = 1;
    F(0x4C) = 1.5f;
    I(0x3C) = 0;
    void* p = func_000D6BD0(0x1B0);
    if (p) p = GimRingGenerator_Construct(p, &s);
    return p;
}
