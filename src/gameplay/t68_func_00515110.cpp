#include "common.h"
extern "C" f32 func_002181F0(void* p, void* k);
extern "C" f32 func_00218290(void* p, void* k);
extern "C" void func_00515110(char* self, f32* out, void* key, f32 t) {
    f32 a = func_002181F0(self + 0x6B0, key);
    f32 v = a / func_00218290(self + 0x6B0, key) - t;
    if (v < 0.0f) v = 0.0f;
    v *= 1.0f / (1.0f - t);
    if (v > 1.0f) v = 1.0f;
    if (v < 0.0f) v = 0.0f;
    *out = v;
}
