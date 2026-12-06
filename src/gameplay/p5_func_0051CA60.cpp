#include "common.h"
extern "C" const f32 D_008728D8 __attribute__((section(".sdata")));
struct Key2_0051CA60 { f32 t; s32 v; };
extern "C" int func_0051CA60(Key2_0051CA60* e, u32 n, s32* out, f32 t) {
    u32 lo = 0;
    while (n - lo > 1) { u32 mid = (lo + n) >> 1; if (!(t < e[mid].t)) lo = mid; else n = mid; }
    Key2_0051CA60* p = (Key2_0051CA60*)((char*)e + lo * sizeof(Key2_0051CA60));
    if (!(t <= p->t + D_008728D8)) {
        *out = 0;
        return 0;
    }
    *out = p->v;
    return 1;
}
