#include "common.h"
extern "C" s64 D_0086FF88;
struct O { char p[0x80]; s32 i; f32 f; };
extern "C" s32 func_00688688(f32);
extern "C" s32 func_00539560(s64, s32);
extern "C" s32 func_00216890(void*, f32);
extern "C" void func_002167F0(O* o, f32 k) {
    s64 g = D_0086FF88;
    s32 v = func_00688688(k);
    if (func_00539560(g, v) != 0) {
        if (func_00216890(o, 24.5f) != 0) {
            o->i = (s32)(o->f * k);
        }
    } else {
        o->i = (s32)(o->f * k);
    }
}
