#include "common.h"
extern "C" const f32 D_007C78C0[];
extern "C" const f32 D_007C78C4[];
extern "C" const f32 D_007C78C8[];
struct O { char pad[0x22]; u8 b22; char pad2[0x16C - 0x23]; f32 x, y, z, w; };
extern "C" void func_00243820(O* o, const f32* v, u8 c, f32 w) {
    o->b22 = c;
    if (v) {
        o->x = v[0];
        o->y = v[1];
        o->z = v[2];
    } else {
        o->x = D_007C78C0[0];
        o->y = D_007C78C4[0];
        o->z = D_007C78C8[0];
    }
    o->w = w;
}
