#include "common.h"
struct E {
    char pad0[0x8];
    s32 m8;
    char padC[0x30 - 0xC];
    f32 m30;
    f32 m34;
    f32 m38;
    char pad3C[0x70 - 0x3C];
    f32 rate;
    f32 t;
    s32 state;
};
struct S {
    char pad0[0x20];
    u32 m20;
    char pad24[0x40 - 0x24];
    E** m40;
    char pad44[0x48 - 0x44];
    s32 m48;
    s32 m4C[4];
    s32 m5C;
    s32 m60;
    s32 m64[4];
    s32 m74;
    u32 m78;
    char pad7C[0x88 - 0x7C];
    f32 m88;
};
extern "C" void func_0067EB10(void* d, void* s, int n);
inline void fade(E* e, s32 st, f32 dur) {
    s8 b = e->state == st && e->t != 0.0f;
    e->t = b ? 1.0f - e->t : 0.0f;
    e->rate = dur > 1.1920929e-07f ? 1.0f / dur : 3.40282002e+38f;
}
inline void reset(S* s, s32 id) {
    s->m48 = id;
    s->m20 = 0;
    s->m5C = 1;
    s->m4C[0] = id;
}
extern "C" void func_0025F890(S* s, s32 id, s32 f) {
    if (s->m48 >= 0) {
        s->m74 = s->m5C;
        s->m78 = s->m20;
        func_0067EB10(s->m64, s->m4C, 0x10);
        for (s32 i = 0; i < s->m74; i++) {
            E* e = s->m40[s->m64[i]];
            fade(e, 0, s->m88);
            e->state = 2;
        }
    }
    reset(s, id);
    if (f) s->m20 |= 1;
    if (s->m48 >= 0) {
        E* e = s->m40[s->m48];
        e->m30 = 1.0f;
        fade(e, 2, s->m88);
        e->state = 0;
        e->m8 = 0;
        e->m34 = 1.0f;
        e->m38 = 0.0f;
    } else {
        reset(s, -1);
    }
    s->m60 = 0;
    s->m88 = 0.1f;
}
