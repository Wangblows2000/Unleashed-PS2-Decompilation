#include "common.h"
struct V3_29 { f32 x, y, z; };
struct B12 { s32 w[3]; };
struct O29 { f32 f0; s32 w4; };
struct St29 {
    s32 a;
    s32 b;
    f32 x, y, z;
    V3_29 v1;
    s32 c;
    V3_29 v2;
};
struct T29D780 {
    char pad0[0x98];
    St29 cur;
    St29 prev;
    char padF8[0x100 - 0xF8];
    char o100[4];
};
struct Src29 {
    s32 w0;
    f32 f4;
    f32 f8;
    s32 iC[3];
    f32 f18, f1C, f20;
};
extern "C" O29* D_00872CC8;
extern "C" s8 D_00872CCC;
extern "C" O29 D_00872CD0;
extern "C" char D_00881430[];
extern "C" void func_000E3AF0(void*);
extern "C" void func_000E3860(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_00521160(void*, s32, f32, f32, f32);
extern "C" void func_00521B10(void*, s32);
extern "C" void func_005290F0(f32, f32);
extern "C" void func_005220B0(void*, void*);
extern "C" void func_005202E0(void*);
extern "C" void func_0029DA80(void*);
static inline void cp(V3_29& d, const V3_29& o) {
    f32 z, y, x;
    x = o.x; y = o.y; z = o.z;
    d.x = x; d.y = y; d.z = z;
}
static inline O29* inst() {
    if (!D_00872CC8) {
        if (!D_00872CCC) {
            func_000E3AF0(&D_00872CD0);
            func_00539F80(&D_00872CD0, (void*)func_000E3860, D_00881430);
            D_00872CCC = 1;
        }
        D_00872CC8 = &D_00872CD0;
    }
    return D_00872CC8;
}
extern "C" void func_0029D780(T29D780* s, Src29* src) {
    char t[0x40];
    if (src->w0 != -1) s->cur.b = src->w0;
    if (src->f8 != -1.0f) s->prev.z = src->f8;
    if (src->f4 != -1.0f) s->prev.y = src->f4;
    s->cur.x = inst()->f0;
    f32 z = s->prev.z;
    f32 y = s->prev.y;
    s->cur.y = y;
    s->cur.z = z;
    s->prev.y = s->cur.y;
    s->prev.z = s->cur.z;
    func_00521160(t, s->cur.b, s->cur.x, s->cur.y, s->cur.z);
    func_00521B10(t, 0);
    func_005290F0(s->cur.y, s->cur.z);
    s->cur.v1.x = src->f18;
    s->cur.v1.y = src->f1C;
    s->cur.v1.z = src->f20;
    ((s32*)&s->cur.v2)[0] = src->iC[0];
    ((s32*)&s->cur.v2)[1] = src->iC[1];
    ((s32*)&s->cur.v2)[2] = src->iC[2];
    func_005220B0(s->o100, &s->cur);
    func_005202E0(s->o100);
    func_0029DA80(s);
    s->prev.a = s->cur.a;
    s->prev.b = s->cur.b;
    s->prev.x = s->cur.x;
    s->prev.y = s->cur.y;
    s->prev.z = s->cur.z;
    *(B12*)&s->prev.v1 = *(B12*)&s->cur.v1;
    s->prev.c = s->cur.c;
    *(B12*)&s->prev.v2 = *(B12*)&s->cur.v2;
}
