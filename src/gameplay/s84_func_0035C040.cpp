#include "common.h"
struct T {
    char p0[4];
    f32 a, b, c, d;
    char p1[4];
    f32 out;
    u32 f;
};
extern "C" s32 func_0035C040(T* t, f32 x) {
    s32 r = 0;
    t->f &= ~4u;
    t->f &= ~8u;
    t->f &= ~0x10u;
    if (x < t->a) {
        t->out = x / t->a;
        t->f |= 4u;
        t->f |= 0x10u;
    } else if (x < t->b) {
        t->out = 1.0f;
    } else if (x < t->c) {
        t->out = 1.0f - (x - t->b) / t->a;
        t->f |= 8u;
        t->f |= 0x10u;
    } else if (x < t->d) {
        t->out = 0.0f;
    } else {
        t->out = 0.0f;
        r = 1;
    }
    return r;
}
