#include "common.h"
struct Ob { char p0[8]; s32 n8; char pC[0x24]; f32 f30; f32 f34; f32 f38; char p3C[0x34]; f32 f70; f32 f74; s32 state; };
struct S {
    char p0[0x20]; u32 f20; char p24[0x1C]; Ob** tab; char p44[4]; s32 n48; s32 a4C[4]; s32 n5C; s32 n60;
    s32 a64[4]; s32 n74; u32 n78; char p7C[0xC]; f32 f88;
};
extern "C" void func_0067EB10(void* d, const void* s, int n);
static inline void fade(Ob* o, f32 t, s32 from, s32 to) {
    s8 b = o->state == from && o->f74 != 0.0f;
    o->f74 = b ? 1.0f - o->f74 : 0.0f;
    o->f70 = t > 1.1920929e-07f ? 1.0f / t : 3.40282e+38f;
    o->state = to;
}
extern "C" void func_0025FAE0(S* self, s32 a, s32 b, s32 c, s32 flag) {
    s32 i;
    if (self->n48 >= 0) {
        self->n74 = self->n5C;
        self->n78 = self->f20;
        func_0067EB10(self->a64, self->a4C, 0x10);
        for (i = 0; i < self->n74; i++) {
            Ob* o = self->tab[self->a64[i]];
            fade(o, self->f88, 0, 2);
        }
    }
    self->n48 = a;
    self->f20 = 0;
    self->n5C = 3;
    self->a4C[0] = a;
    if (flag) self->f20 |= 1;
    if (self->n48 >= 0) {
        self->a4C[0] = a;
        self->a4C[1] = b;
        self->a4C[2] = c;
        self->a4C[3] = -1;
        self->n5C = 0;
        for (i = 0; i < 4; i++) if (self->a4C[i] >= 0) self->n5C++;
        for (i = 0; i < self->n5C; i++) {
            Ob* o = self->tab[self->a4C[i]];
            if (i == 0) o->f30 = 1.0f; else o->f30 = 0.0f;
            fade(o, self->f88, 2, 0);
            o->n8 = 0;
            o->f34 = 1.0f;
            o->f38 = 0.0f;
        }
    } else {
        self->n48 = -1;
        self->f20 = 0;
        self->n5C = 1;
        self->a4C[0] = -1;
    }
    self->n60 = 0;
    self->f88 = 0.1f;
}
