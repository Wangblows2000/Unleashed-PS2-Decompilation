#include "common.h"
extern "C" f32 func_002181F0(void* a, void* b);
extern "C" f32 func_00218290(void* a, void* b);
extern "C" void func_005151F0(u8* self, f32* out, void* p, f32 s) {
    f32 a = func_002181F0(self + 0x6B0, p);
    f32 b = func_00218290(self + 0x6B0, p);
    f32 q = a / b;
    f32 v = 1.0f - q * (1.0f + s);
    if (v > 1.0f) v = 1.0f;
    if (v < 0.0f) v = 0.0f;
    *out = v;
}
