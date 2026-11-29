#include "common.h"
struct P { u8 p0[0x10]; f32 u10; u8 p1[0xC]; f32 u20, u24, u28, u2C, u30, u34, u38, u3C; };
struct S { u8 p0[0xD14]; f32 uD14; f32 uD18; u8 p1[0xFF0 - 0xD1C]; s32 uFF0; s32 uFF4; P* uFF8; u8 p2[4]; s32 u1000; };
extern "C" void func_0023B100(S*, s32, s32, s32);
extern "C" void func_00987610(S* s, s32 a, s32 i) {
    func_0023B100(s, a, s->uFF0, 0);
    s->u1000 = a;
    f32 t[2] = { 1.5f, 0.0f };
    t[1] = s->uD14;
    s->uFF8->u10 = t[i];
    f32 z;
    if (i != 0) {
        z = s->uD18;
    } else {
        z = 0.0f;
    }
    P* p = s->uFF8;
    p->u20 = 0.0f;
    p->u24 = 1.0f;
    p->u28 = z;
    p->u2C = 0.0f;
    p->u2C = p->u10;
    p = s->uFF8;
    p->u30 = 0.0f;
    p->u34 = 42.0f;
    p->u38 = z;
    p->u3C = 0.0f;
    p->u3C = p->u10;
}
