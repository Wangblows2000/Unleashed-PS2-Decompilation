#include "common.h"
extern "C" f32 func_002181F0(void*, void*);
extern "C" f32 func_00218290(void*, void*);
extern "C" void func_003448A0(void*, void*, f32);
extern "C" void func_005146C0(void* a, void* b, void* c, void* d, f32 t) {
    f32 x = func_002181F0(a, d);
    f32 y = func_00218290(a, d);
    f32 r = x / y;
    f32 v = 1.0f - r * (1.0f + t);
    if (v > 1.0f) v = 1.0f;
    if (v < 0.0f) v = 0.0f;
    func_003448A0(b, c, v);
}
