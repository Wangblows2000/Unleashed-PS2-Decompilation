#include "common.h"
struct Src { f32 v[4]; f32 m[10][4]; f32 n[10][4]; f32 p[10]; int i; f32 f; };
struct Dst {
    char pad[0xA50]; int a50; char pad1[0xC];
    f32 v[4]; f32 m[10][4]; f32 n[10][4]; f32 p[10]; int i; f32 f;
};
extern "C" void func_00105ED0(int unused, Dst* d, Src* s) {
    d->a50 = 1;
    for (int i = 0; i < 4; i++) d->v[i] = s->v[i];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 4; j++) {
            d->m[i][j] = s->m[i][j];
            d->n[i][j] = s->n[i][j];
            d->p[i] = s->p[i];
        }
    }
    d->i = s->i;
    d->f = s->f;
}
