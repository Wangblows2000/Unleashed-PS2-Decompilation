#include "common.h"
extern "C" f32 D_00872070, D_0087206C, D_00872078, D_00872074, D_00872080, D_00872088, D_00872084;
extern "C" void* func_00170A40();
extern "C" int func_001856C0(void* s, int a);
extern "C" int func_0018FD90(void* s);
extern "C" f32 func_0018BE50(void* s);
extern "C" f32 func_0042EFF0(f32 x) {
    void* s = func_00170A40();
    if (func_001856C0(s, 0x14)) {
        x = D_00872080;
    } else if (x <= D_00872070) {
        x = D_0087206C;
    } else if (x < D_00872078) {
        f32 r = (D_00872074 - D_0087206C) / (D_00872078 - D_00872070);
        x = D_0087206C + (r * x - D_00872070 * r);
    } else {
        x = D_00872074;
    }
    if (func_0018FD90(s)) {
        if (func_001856C0(s, 0x14)) {
            { f32 g = func_0018BE50(s); return x + g * (D_00872088 - x); }
        } else {
            { f32 g = func_0018BE50(s); return x + g * (D_00872084 - x); }
        }
    }
    return x;
}
