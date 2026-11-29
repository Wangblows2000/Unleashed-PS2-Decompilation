#include "common.h"
struct G { s32 a; s32 b; u8 c; };
struct O { u8 p[0x1248]; s32 u1248; };
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern G D_0099DEA8[];
extern G D_0099DEC0[];
extern G D_0099DD64[];
static inline void play(G* g, const void* pos) {
    if (g != 0) {
        if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0);
        else func_002C5C30(g->b, 0, 0, 0);
    }
}
extern "C" void func_0098DBB0(O* s, const void* pos, f32 t) {
    switch (s->u1248) {
    case 0: {
        if (t >= 18.0f) {
            G* g = D_0099DEA8;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
            s->u1248++;
        }
    }
    case 1: {
        if (t >= 42.0f) {
            G* g = D_0099DEC0;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
            s->u1248++;
        }
        break;
    }
    case 2: {
        if (t >= 55.0f) {
            G* g = D_0099DD64;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
            s->u1248++;
        }
        break;
    }
    }
}
