#include "common.h"
struct E24 { f32 a, b; char pad[16]; };
struct S { char p0[0x18]; E24* tab; int p3; int z; int r; int p1; int idx; char p2[0x40]; f32 f70, f74, f78; int i7c; };
extern "C" void func_00490520(S*, int);
extern "C" void func_004903A0(S* s, int a1, int a2, int a3, f32 f) {
    if (s->tab) {
        s->z = 0;
        s->f70 = s->tab[s->idx].b / 2.0f;
        s->f74 = f;
        s->f78 = s->tab[s->idx].a;
        if (s->f74 > 0.0f) func_00490520(s, s->i7c);
    }
}
