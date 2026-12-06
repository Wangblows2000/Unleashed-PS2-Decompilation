#include "common.h"
struct KeyI { f32 t; s32 v; };
extern "C" void func_0051CAF0(KeyI* e, u32 n, s32* out, f32 t) {
    s16 it = (s16)t;
    u32 lo = 0;
    while (n - lo > 1) { u32 mid = (lo + n) >> 1; if (!(it < e[mid].t)) lo = mid; else n = mid; }
    KeyI* p = (KeyI*)((char*)e + lo * sizeof(KeyI));
    out[0] = p->v;
}
