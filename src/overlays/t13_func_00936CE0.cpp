#include "common.h"
struct S {
    char pad0[0x1A4];
    f32 rate;
    char pad1[0x235 - 0x1A8];
    u8 cnt;
    char pad2[2];
    f32 v;
};
extern "C" void func_00936CE0(S* p, f32 dt) {
    f32 v = p->v - p->rate * dt;
    p->v = v;
    if (v < 0.0f) {
        p->v = 0.0f;
        p->cnt++;
    }
}
