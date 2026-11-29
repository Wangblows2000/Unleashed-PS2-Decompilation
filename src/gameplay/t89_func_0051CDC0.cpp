#include "common.h"
struct Key { u32 fl; s32 f4, f8; f32 fC, f10, f14; s32 f18, f1C, f20; f32 f24, f28, f2C; char pad[0x60]; };
struct Anim { char pad[0x30]; Key* keys; };
struct Out { f32 x, y, z, w; f32 q[4]; f32 s[3]; };
extern "C" void func_00517B50(f32*, s32, s32, s32);
extern "C" void func_00517C80(f32*, s32, s32, s32);
extern "C" void func_00517A20(f32*, s32, s32, s32);
extern "C" void func_0051CDC0(Out* o, Anim* a, s32 i) {
    u32 fl = a->keys[i].fl;
    o->x = a->keys[i].fC;
    o->y = a->keys[i].f10;
    o->z = a->keys[i].f14;
    if (fl & 2) {
        o->q[0] = 0.0f;
        o->q[1] = 0.0f;
        o->q[2] = 0.0f;
        o->q[3] = 1.0f;
    } else {
        s32 p1 = a->keys[i].f18;
        s32 p2, p3;
        if (fl & 0x1C000) { p2 = 0; p3 = 0; }
        else { p2 = a->keys[i].f1C; p3 = a->keys[i].f20; }
        switch (fl & 0xF00) {
        case 0x100: func_00517B50(o->q, p1, p2, p3); break;
        case 0x400: func_00517C80(o->q, p1, p2, p3); break;
        default: func_00517A20(o->q, p1, p2, p3); break;
        }
    }
    o->s[0] = a->keys[i].f24;
    o->s[1] = a->keys[i].f28;
    o->s[2] = a->keys[i].f2C;
}
