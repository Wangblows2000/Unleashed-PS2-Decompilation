#include "common.h"
struct E { f32 a, b; u8 pad[0xC]; };
struct In { u8 pad[0xC]; f32 v[4][2]; };
struct S {
    u8 pad0[0x40];
    f32 f40;
    u8 pad44[0x7C - 0x44];
    s32 f7C;
    u8 pad80[0x88 - 0x80];
    s32 f88;
    E* f8C;
    void* f90;
    void* f94;
    u8 b98[0xE8 - 0x98];
    u8 bE8[0x138 - 0xE8];
    u8 b138[4];
    s32 f13C;
    s32 f140;
};
extern "C" void func_0028DF20(E* e);
extern "C" void func_0028F580(E* e, f32* b);
extern "C" void func_0028E300(S* s, In* in) {
    if (s->f94) {
        if (s->f13C) {
            func_0028DF20(s->f8C);
        } else {
            s->f8C = 0;
            s->f90 = 0;
            s->f94 = 0;
        }
    }
    s->f8C = (E*)s->b98;
    s->f90 = s->bE8;
    s->f94 = s->b138;
    s->f13C = 0;
    s->f88 = 1;
    E* e = s->f8C;
    e[0].a = in->v[0][0];
    e[0].b = in->v[0][1];
    e[1].a = in->v[1][0];
    e[1].b = in->v[1][1];
    e[2].a = in->v[2][0];
    e[2].b = in->v[2][1];
    e[3].a = in->v[3][0];
    e[3].b = in->v[3][1];
    for (s32 i = 0; i < 4; i++) {
        func_0028F580(&e[i], &e[i].b);
    }
    s->f40 = -100000;
    s->f7C = 0;
    s->f140 = 0;
}
