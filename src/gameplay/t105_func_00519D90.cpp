#include "common.h"
extern "C" void func_005189D0(s32 a, f32* s, f32* c);
static inline void rot(f32* a, f32* b, s32 ang, f32* ps, f32* pc) {
    func_005189D0(ang, ps, pc);
    f32 s = *ps;
    f32 c = *pc;
    f32 ns = -s;
    f32 x, y;
    x = a[0]; y = b[0]; a[0] = x * c + y * s; b[0] = x * ns + y * c;
    x = a[1]; y = b[1]; a[1] = x * c + y * s; b[1] = x * ns + y * c;
    x = a[2]; y = b[2]; a[2] = x * c + y * s; b[2] = x * ns + y * c;
}
extern "C" void func_00519D90(f32 (*m)[4], s32 x, s32 y, s32 z) {
    f32 s, c;
    if (y) rot(m[2], m[0], y, &s, &c);
    if (x) rot(m[1], m[2], x, &s, &c);
    if (z) rot(m[0], m[1], z, &s, &c);
}
