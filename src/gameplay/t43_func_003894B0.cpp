#include "common.h"
struct E { s32 id; f32 a, b, c, d; f32 e, f; s32 g, h; };
struct S { f32 x, y, z; char pad[4]; E e[3]; s32 n7C; };
extern "C" void func_003894B0(S* s) {
    s->n7C = 0;
    s->x = 0.2f; s->y = 0.2f; s->z = 0.2f;
    for (s32 i = 0; i < 3; i++) {
        E* e = &s->e[i];
        e->id = i;
        e->a = 0.3f; e->b = 0.3f; e->c = 0.3f; e->d = 0.3f;
        e->e = 1.0f; e->f = 1.0f;
        e->g = 0; e->h = 0;
    }
}
