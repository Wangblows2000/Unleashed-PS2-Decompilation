#include "common.h"
struct V_004BCFF0 { f32 x, y; s32 c; f32 u, v; };
struct E_004BCFF0 { char pad[0x44]; V_004BCFF0 v[4]; };
struct S_004BCFF0 { char pad[0x2C8]; f32 x, y; };
extern "C" void func_004BCFF0(S_004BCFF0* s, int idx, f32 x, f32 y) {
    f32 dx = 256.0f * x;
    f32 dy = 256.0f * y;
    int off = idx * 80;
    E_004BCFF0* e = (E_004BCFF0*)(off + (int)s);
    e->v[0].x = s->x + dx;
    e->v[0].y = s->y + dy;
    e->v[0].c = -1;
    e->v[0].u = 0.0f;
    e->v[0].v = 0.0f;
    e->v[1].x = s->x + dx;
    e->v[1].y = 256.0f + (s->y + dy);
    e->v[1].c = -1;
    e->v[1].u = 0.0f;
    e->v[1].v = 1.0f;
    e->v[2].x = 256.0f + (s->x + dx);
    e->v[2].y = s->y + dy;
    e->v[2].c = -1;
    e->v[2].u = 1.0f;
    e->v[2].v = 0.0f;
    e->v[3].x = 256.0f + (s->x + dx);
    e->v[3].y = 256.0f + (s->y + dy);
    e->v[3].c = -1;
    e->v[3].u = 1.0f;
    e->v[3].v = 1.0f;
    for (int i = 0; i < 4; i++) {
        e->v[i].x *= 0.8f;
        e->v[i].y *= 0.93333334f;
    }
}
