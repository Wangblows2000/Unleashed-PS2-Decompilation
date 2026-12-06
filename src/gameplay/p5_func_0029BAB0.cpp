#include "common.h"
struct A { char p0[0x4A]; u8 m4A; };
struct B {
    char p0[0x444]; f32 f444;
    char p448[0x13B0 - 0x448]; f32 f13B0; char p13B4[4]; s32 m13B8; s32 m13BC;
    char p13C0[0x14B0 - 0x13C0]; f32 f14B0;
    char p14B4[0x2720 - 0x14B4]; u8 m2720;
};
extern "C" int func_0029BAB0(A* a, B* b) {
    if (b->m2720) {
        if (a->m4A >= b->m13BC) return 0;
    } else {
        if (a->m4A >= b->m13B8) return 0;
    }
    if (b->f444 < 0.0f) {
        bool r = b->f14B0 >= b->f13B0;
        return r;
    }
    return 1;
}
