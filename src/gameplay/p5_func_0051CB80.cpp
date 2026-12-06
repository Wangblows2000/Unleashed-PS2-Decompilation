#include "common.h"
struct Key3 { f32 t; f32 a; f32 b; };
extern "C" void func_0051CB80(Key3* e, u32 n, f32* out, f32 t) {
    u32 lo = 0;
    while (n - lo > 1) { u32 mid = (lo + n) >> 1; if (!(t < e[mid].t)) lo = mid; else n = mid; }
    Key3* p = (Key3*)((char*)e + lo * sizeof(Key3));
    out[0] = p->a; out[1] = p->b;
}
