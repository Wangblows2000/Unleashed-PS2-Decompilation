#include "common.h"
struct S { s32 w[16]; };
#define I(a) s.w[((a) - 0x10) / 4]
#define F(a) *(f32*)&s.w[((a) - 0x10) / 4]
extern "C" void func_00265B20(void* p, s32 n, s32 flags, void* self);
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* GimCommonFieldWall_Construct(void* p, void* s);
extern "C" void* func_004C2620(void* self) {
    S s;
    func_00265B20(&s, 0x40, 0x1001000E, self);
    I(0x3C) = 0;
    I(0x40) = 1;
    F(0x44) = 25.0f;
    I(0x48) = 0;
    I(0x4C) = 0;
    void* p = func_000D6BD0(0x2A0);
    if (p) p = GimCommonFieldWall_Construct(p, &s);
    return p;
}
