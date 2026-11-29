#include "common.h"
struct E { u32 a; s32 b, c, d, e; };
extern "C" E D_00765780[];
extern "C" f32 func_0045A620() {
    u32 i;
    f32 mx = 0.0f;
    for (i = 0; i < 18; i++) {
        E e = D_00765780[i];
        if ((f32)e.a > mx) mx = (f32)e.a;
    }
    return mx;
}
