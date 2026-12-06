// near miss: 13/62, inner clamp join jumps directly; original keeps unthreaded b-to-b
#include "common.h"
struct S_00412620 {
    char pad0[0x1B4];
    s32 m1B4;
    char pad1[0x21C - 0x1B8];
    f32 m21C;
    f32 m220;
    f32 m224;
    char pad2[0x22C - 0x228];
    f32 m22C;
    s32 m230;
    s32 m234;
};
static inline void clampIt(S_00412620* o) {
    if (o->m224 >= o->m22C) {
        o->m224 = o->m22C;
        return;
    }
    if (o->m224 <= 0.0f) {
        o->m224 = 0.0f;
    }
}
extern "C" void func_00412620(S_00412620* o, f32 v) {
    if (o->m1B4 == 0) {
        clampIt(o);
    } else if (o->m224 >= o->m22C && v > 0.0f) {
        o->m21C += 1.0f;
        o->m224 = v;
        o->m220 = v;
        o->m230 = 0;
    } else if (o->m224 <= 0.0f && v < 0.0f) {
        f32 t = 1.0f + v;
        o->m21C -= 1.0f;
        o->m224 = o->m22C + v;
        o->m220 = t;
        o->m230 = o->m234 - 1;
    }
}
