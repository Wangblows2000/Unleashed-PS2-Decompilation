#include "common.h"
struct R { f32 x, y, z, w; };
struct Tt { char pad[0x5FC]; R r[3]; };
extern "C" s32 D_008730C4;
extern "C" Tt* func_002F31C0();
extern "C" void func_0024F110(s32* p, s8 n) {
    if (D_008730C4 == 0) return;
    Tt* t = func_002F31C0();
    if (n > 2) n = 2;
    if (t == 0) return;
    p[1] = (s32)((f32)p[1] * t->r[n].y);
    p[0] = (s32)((f32)p[0] * t->r[n].x);
    p[2] = (s32)((f32)p[1] * t->r[n].z);
}
