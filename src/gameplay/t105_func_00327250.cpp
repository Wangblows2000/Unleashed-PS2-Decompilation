#include "common.h"
struct O {
    u8 idx;
    s32 on() const { return idx != 0; }
    void func_00325660(f32 t);
    void func_00325670(f32 t);
    void func_00325710(f32 t);
};
typedef void (O::*PM)(f32);
struct E { O o; char p0[0x1F]; char v[0x20]; f32 s; char p1[0xC]; };
struct S { char p0[0x1A0]; s32 n; char p1[0x210 - 0x1A4]; E e[64]; };
struct M { char b[0x40]; };
struct G { char p0[0x210C0]; M m[2][0x200]; s16 cnt[2]; };
extern "C" G* D_0087333C;
extern "C" void func_001FA0A0(M* m);
extern "C" void func_001FA0B0(M* m, void* v);
extern "C" void func_001FA090(M* m, f32 x, f32 y, f32 z);
extern "C" void func_00327250(S* s, f32 t) {
    s32 i;
    for (i = 0; i < 0x40; i++) {
        PM tab[3] = { &O::func_00325660, &O::func_00325670, &O::func_00325710 };
        char* p = (char*)s + i * 0x50;
        O* o = (O*)(p + 0x210);
        (o->*tab[o->idx])(t);
        s32 b = o->on();
        if (b) {
            s32 n = s->n;
            f32 sc = *(f32*)(p + 0x250);
            G* g = D_0087333C;
            char* v = p + 0x230;
            if (g->cnt[n] < 0x200) {
                s16* c = &g->cnt[n];
                M* m = &g->m[n][*c];
                func_001FA0A0(m);
                func_001FA0B0(m, v);
                func_001FA090(m, sc, sc, sc);
                (*c)++;
            }
        }
    }
}
