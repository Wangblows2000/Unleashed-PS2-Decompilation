#include "common.h"
struct E {
    u8 b0;
    char p1[0x13];
    f32 f14;
    f32 f18;
    f32 f1C;
    char p20[4];
    u32 f24;
    E* f28;
    s32 f2C;
};
struct S {
    s32 f0;
    s32 f4;
    char p8[8];
    u32 f10;
    E* f14;
    char p18[8];
    f32 f20;
    char p24[0x14];
    f32 f38;
};
extern "C" f32 func_0034D140(E* e);
extern "C" f32 func_0034D150(E* e, void* p, f32 x, f32 y, f32 sc, s32 f);
static inline f32 total(S* s) {
    f32 w = 0.0f;
    for (u32 i = 0; i < s->f10; i++) {
        if (i == s->f10 - 1) w += s->f14[i].f14;
        else w += s->f14[i].f14 + s->f14[i].f1C;
    }
    return w;
}
extern "C" void func_0034CDA0(S* s, void* p, f32 x, f32 y) {
    switch (s->f0) {
    case 0:
        break;
    case 1:
        x += (s->f20 - total(s)) / 2.0f;
        break;
    case 2:
        x += s->f20 - total(s);
        break;
    case 3:
        break;
    }
    for (u32 i = 0; i < s->f10; i++) {
        E* e = &s->f14[i];
        if (e->b0 == 1 && e->f2C > 0) {
            f32 off = 0.0f;
            switch (s->f4) {
            case 0:
                off = -s->f38;
                break;
            case 1:
                off = -s->f38 - e->f18 * func_0034D140(e) / 2.0f;
                break;
            case 2:
                off = -s->f38 - e->f18 * func_0034D140(e);
                break;
            }
            f32 cx;
            f32 cy = y + off;
            cx = x;
            for (u32 j = 0; j < s->f14[i].f24; j++) {
                cx += func_0034D150(&s->f14[i].f28[j], p, cx, cy, 1.0f, 1);
            }
        }
        x += func_0034D150(&s->f14[i], p, x, y, 1.0f, 0);
    }
}
