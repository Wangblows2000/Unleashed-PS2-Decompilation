#include "common.h"
extern "C" f32 D_00873914;
extern "C" char* func_00170A40();
extern "C" s32 func_00167510(void* p, s32* a, f32* b, s32 n);
extern "C" f32 func_00167660(s32 a);
extern "C" f32 func_0016E450(void* o);
extern "C" f32 func_0016E420(void* o);
extern "C" void func_001F94E0(void* d, void* s);
extern "C" void func_004C7FB0(char* self) {
    char* o = func_00170A40();
    s32 a;
    f32 b;
    f32 v;
    if (func_00167510(*(void**)(o + 0x14D8), &a, &b, 0x157)) v = b * func_00167660(a);
    else v = D_00873914;
    f32 d = (func_0016E450(o) - 1.0f) * func_0016E420(o);
    *(s32*)(self + 0x60) = 0;
    *(s32*)(self + 0x64) = 0;
    f32 t = v / d / 2.0f;
    t *= 60.0f;
    *(f32*)(self + 0x68) = -1.0f * t;
    func_001F94E0(self + 0x60, o + 0x12E0);
}
