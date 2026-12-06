#include "common.h"
struct S { f32 w[28]; };
#define F(a) s.w[((a) - 0x10) / 4]
extern "C" void func_00265B20(void* p, s32 n, s32 flags, void* self);
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* EnmBraveHeart_Construct(void* p, void* s);
extern "C" void* func_0037C140(void* self) {
    S s;
    func_00265B20(&s, 0x70, 0x20000013, self);
    F(0x40) = 1.0f;
    F(0x44) = 5.0f;
    F(0x48) = 5.0f;
    F(0x4C) = 1.0f;
    F(0x50) = 1.0f;
    F(0x5C) = 10.0f;
    F(0x64) = 20.0f;
    F(0x70) = -1.0f;
    F(0x78) = 6.0f;
    F(0x3C) = 0.0f;
    F(0x60) = 0.0f;
    F(0x58) = 0.0f;
    F(0x68) = 0.0f;
    F(0x54) = 0.0f;
    F(0x74) = 0.0f;
    F(0x7C) = 0.0f;
    void* p = func_000D6BD0(0xE30);
    if (p) p = EnmBraveHeart_Construct(p, &s);
    return p;
}
