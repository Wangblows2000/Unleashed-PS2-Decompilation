#include "common.h"
struct Src { f32 v[4]; f32 m[4][10]; int n[4][10]; f32 p[4][10]; f32 q[4][10]; int r[4]; };
struct Dst {
    char pad[0x370]; int a370; char pad1[4];
    f32 v[4]; f32 m[4][10]; int n[4][10]; f32 p[4][10]; f32 q[4][10]; int r[4];
};
extern "C" void func_00106000(int unused, Dst* d, Src* s) {
    d->a370 = 1;
    for (int i = 0; i < 4; i++) {
        d->v[i] = s->v[i];
        for (int j = 0; j < 10; j++) {
            d->m[i][j] = s->m[i][j];
            d->n[i][j] = s->n[i][j];
            d->p[i][j] = s->p[i][j];
            d->q[i][j] = s->q[i][j];
        }
        d->r[i] = s->r[i];
    }
}
