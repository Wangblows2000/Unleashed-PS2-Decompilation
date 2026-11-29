#include "common.h"
struct V { f32 x, y, z; };
struct O { u8 p[0x3CC]; int f3CC; };
extern f32 D_008702A0;
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" void func_00248520(O* o, V* v, f32 s) {
    f32 ang = func_0067B4B8(-v->z, v->x);
    int d = (int)(D_008702A0 * ang) + 0x4000 - o->f3CC;
    d &= 0xFFFF;
    if (d & 0x8000) d -= 0x10000;
    int k = (int)(512.0f * s);
    o->f3CC += (k * d) / 512;
    o->f3CC = (u16)o->f3CC;
}
