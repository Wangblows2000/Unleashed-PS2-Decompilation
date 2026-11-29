#include "common.h"
struct C { char pad0[0x10]; f32 f10, f14, f18; char pad1C[0x40 - 0x1C]; u32 f40; u32 f44; char pad48[0x80 - 0x48]; f32 f80, f84, f88; };
struct B { u32 f0; u32 f4; char pad8[0x1C - 8]; s32 f1C; char pad20[4]; s32 f24; };
struct A { s32 f0; C* f4; };
extern "C" {
void func_0051A890(s32, s32, f32*);
void func_0051A560(s32, s32, f32*);
void func_0051A7E0(s32, s32, f32*);
void func_0051A4F0(s32, s32, f32*);
void func_0051B010(s32, s32, f32*);
void func_0051C500(s32, s32, f32*);
}
static inline void scl(f32* p, f32 lim) {
    f32 s = (*p < 0.0f) ? 0.0f : lim;
    *p = *p * s;
}
extern "C" void func_00530600(A* self, B* b) {
    C* c = self->f4;
    s32 i1 = b->f1C;
    s32 i0 = b->f24;
    c->f40 |= 0x40000000;
    f32 lim = (c->f44 & 0x10) ? 128.0f : 255.0f;
    u32 t = b->f0 & 0x1C0000;
    if (t == 0x1C0000) {
        f32 v[3];
        switch (b->f4 & 0xE77) {
        case 2: func_0051A890(i0, i1, v); break;
        case 4: func_0051A560(i0, i1, v); break;
        case 1: break;
        case 0x10: break;
        }
        scl(&v[0], lim);
        scl(&v[1], lim);
        scl(&v[2], lim);
        c->f10 = v[0];
        c->f14 = v[1];
        c->f18 = v[2];
        if (self->f0 == 0x800) {
            c->f80 = v[0];
            c->f84 = v[1];
            c->f88 = v[2];
        }
    } else {
        f32* d = 0;
        switch (t) {
        case 0x40000: d = &c->f10; break;
        case 0x80000: d = &c->f14; break;
        case 0x100000: d = &c->f18; break;
        }
        if (d) {
            switch (b->f4 & 0xE77) {
            case 1: break;
            case 2: func_0051A7E0(i0, i1, d); break;
            case 4: func_0051A4F0(i0, i1, d); break;
            case 0x10: func_0051B010(i0, i1, d); break;
            case 0x20: func_0051C500(i0, i1, d); break;
            }
            scl(d, lim);
            if (self->f0 == 0x800) d[0x1C] = *d;
        }
    }
}
