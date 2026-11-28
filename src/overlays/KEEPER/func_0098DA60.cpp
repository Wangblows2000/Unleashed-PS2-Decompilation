#include "common.h"
struct Row { s32 w[17]; };
struct E { s32 w0; s32 w4; s32 w8; s32 wC; u8 u10; u8 p[3]; u8 u14; u8 q[3]; f32 f18; f32 f1C; };
struct S { u8 p0[0xAF4]; Row row[1]; u8 p1[0x1048 - 0xAF4 - 0x44]; s32 w1048; u8 p2[0x11F0 - 0x104C]; s32 w11F0; };
struct A { u8 p[0x10]; E* e; };
extern s32 D_0099DD20[];
extern "C" s32 func_002F37E0(void*);
extern "C" void func_002F3760(E*, void*);
extern "C" s32 func_0098DA60(S* s, A* a) {
    s32 i = D_0099DD20[s->w1048];
    if (i < 0) return 0;
    a->e->w0 = s->row[i].w[7];
    a->e->w4 = s->row[i].w[6];
    if (a->e->w4 == 0) {
        a->e->u14 = 1;
        a->e->f18 = 25.0f;
        a->e->f1C = 25.0f;
    } else {
        a->e->u14 = 0;
        a->e->f18 = 0.0f;
        a->e->f1C = 0.0f;
    }
    a->e->w8 = s->row[i].w[s->w11F0];
    a->e->wC = func_002F37E0((u8*)s + i * 4 + 0xDA0);
    a->e->u10 = 0;
    func_002F3760(a->e, (u8*)s + 0x1060);
    return 1;
}
