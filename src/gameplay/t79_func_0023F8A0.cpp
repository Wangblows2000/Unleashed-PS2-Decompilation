#include "common.h"
extern "C" s32 func_00119AD0(void* o);
extern "C" void func_001191F0(void* o, s32 i, f32* out);
extern "C" void func_0023C300(void* s, f32 x, f32 y, f32 z, f32 w);
static inline f32 argF(void* o, s32 n, s32 i) {
    f32 v = 0.0f;
    if (n >= i) func_001191F0(o, i, &v);
    return v;
}
extern "C" s32 func_0023F8A0(void* s, void* obj) {
    s32 n = func_00119AD0(obj);
    if (n == 5) {
        f32 x = argF(obj, n, 2);
        f32 y = argF(obj, n, 3);
        f32 z = argF(obj, n, 4);
        f32 w = argF(obj, n, 5);
        func_0023C300(s, x, y, z, w);
        return 0;
    }
    return -1;
}
