#include "common.h"
extern "C" f32 func_002181F0(void* a, void* b);
extern "C" f32 func_00218290(void* a, void* b);
extern "C" void func_003448A0(void* a, void* b, f32 v);
extern "C" void func_005145D0(void* a0, void* a1, void* a2, void* a3, f32 t) {
    f32 x = func_002181F0(a0, a3);
    f32 d = x / func_00218290(a0, a3) - t;
    if (d < 0.0f) d = 0.0f;
    f32 v = d * (1.0f / (1.0f - t));
    if (v > 1.0f) v = 1.0f;
    if (v < 0.0f) v = 0.0f;
    func_003448A0(a1, a2, v);
}
