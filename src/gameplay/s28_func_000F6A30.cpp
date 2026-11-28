#include "common.h"
struct Q { s32 w[16]; };
struct E { s32 a; s32 b; s32 c[2]; Q q; };
struct S {
    char pad0[0x1E8]; s32 i1E8; f32 f1EC; s32 i1F0; char pad1[0x200 - 0x1F4];
    E e[4]; s32 idx;
};
extern "C" s32 func_000F6A30(S* s, s32 a, E* src, s32 b, f32 f) {
    s->idx = (s->idx + 1) % 4;
    s->i1E8 = a;
    s->f1EC = f;
    s->i1F0 = b;
    if (src) {
        E* d = &s->e[s->idx];
        d->a = src->a;
        d->b = src->b;
        d->q = src->q;
    } else {
        s->e[s->idx].b = -1;
    }
    return s->idx;
}
