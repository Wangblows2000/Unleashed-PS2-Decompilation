#include "common.h"
struct S { s32 w[15]; };
#define I(a) s.w[((a) - 0x10) / 4]
#define F(a) *(f32*)&s.w[((a) - 0x10) / 4]
extern "C" void func_00265B20(void* p, s32 n, s32 flags, void* self);
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* GimRingGenerator4_Construct(void* p, void* s);
extern "C" void* func_004CD1F0(void* self) {
    S s;
    func_00265B20(&s, 0x3C, 0x10000006, self);
    I(0x3C) = 10;
    F(0x40) = 1.0f;
    F(0x44) = 50.0f;
    I(0x48) = 0;
    void* p = func_000D6BD0(0x3B0);
    if (p) p = GimRingGenerator4_Construct(p, &s);
    return p;
}
