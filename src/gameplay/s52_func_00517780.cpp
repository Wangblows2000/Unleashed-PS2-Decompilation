#include "common.h"
struct Q { f32 x, y, z, w; };
struct L { f32 u0, u1; f32 x, y, z, pad; f32 c; f32 d; };
extern "C" s32 func_00517F30(void* o, void* a);
extern "C" void func_005189D0(s32 n, f32* d, f32* c);
extern "C" void func_00517780(Q* o, s32 n, f32 x, f32 y, f32 z) {
    L l;
    l.x = x;
    l.y = y;
    l.z = z;
    func_00517F30(&l.x, &l.x);
    func_005189D0(n >> 1, &l.d, &l.c);
    o->x = l.x * l.d;
    o->y = l.y * l.d;
    o->z = l.z * l.d;
    o->w = l.c;
}
