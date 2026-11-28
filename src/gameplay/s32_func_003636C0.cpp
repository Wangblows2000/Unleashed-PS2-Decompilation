#include "common.h"
struct M32 { char pad[0x28]; f32 a0, b0, c0; char padA[4]; f32 a1, b1, c1; char padB[4]; f32 a2, b2, c2; char padC[4]; f32 tx, ty, tz; };
struct V32 { f32 x, y, z; };
extern "C" void func_003636C0(M32* m, V32* o, V32* v) {
    o->x = m->tx + (m->a0 * v->x + m->a1 * v->y + m->a2 * v->z);
    o->y = m->ty + (m->b0 * v->x + m->b1 * v->y + m->b2 * v->z);
    o->z = m->tz + (m->c0 * v->x + m->c1 * v->y + m->c2 * v->z);
}
