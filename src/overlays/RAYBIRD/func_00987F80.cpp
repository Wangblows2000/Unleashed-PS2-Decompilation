#include "common.h"
struct S { u8 p0[0x9B4]; f32 a; f32 b; u8 p1[0x9E4 - 0x9BC]; f32 l0, h0, l1, h1, l2, h2, l3, h3; u8 p2[0xC7C - 0xA04]; f32 o1, o0, o2, o3; };
extern "C" void func_00987F80(S* s) {
    if (s->a < s->b) {
        s->o0 = s->l0 + s->a * (s->h0 - s->l0) / s->b;
        s->o1 = s->l1 + s->a * (s->h1 - s->l1) / s->b;
        s->o2 = s->l2 + s->a * (s->h2 - s->l2) / s->b;
        s->o3 = s->l3 + s->a * (s->h3 - s->l3) / s->b;
    } else {
        s->o0 = s->h0; s->o1 = s->h1; s->o2 = s->h2; s->o3 = s->h3;
    }
}
