#include "common.h"
struct Key5 { f32 t; f32 v[4]; };
extern "C" void func_0051C470(Key5* e, u32 n, f32* out, f32 t) {
    u32 lo = 0;
    while (n - lo > 1) { u32 mid = (lo + n) >> 1; if (!(t < e[mid].t)) lo = mid; else n = mid; }
    Key5* p = (Key5*)((char*)e + lo * sizeof(Key5));
    out[0] = p->v[0]; out[1] = p->v[1]; out[2] = p->v[2]; out[3] = p->v[3];
}
