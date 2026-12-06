#include "common.h"
struct V3_298CE0 { f32 x, y, z; };
struct Blk_298CE0 { s32 w[0x10]; };
struct E_298CE0 {
    s32 u0, u4;
    char pad8[8];
    Blk_298CE0 blk;
};
struct T_298CE0 {
    char pad0[0x200];
    E_298CE0 e[1];
};
struct O_298CE0 {
    char pad0[0x20];
    T_298CE0* t;
    char pad24[8];
    s32 u2C;
    char pad30[0x1BC - 0x30];
    s32 u1BC;
    char pad1C0[0x1D0 - 0x1C0];
    s32 u1D0, u1D4;
    char pad1D8[8];
    V3_298CE0 a, b, c;
    f32 w;
    char pad208[0x18];
    bool is(s32 id) { return u1BC == id; }
};
extern "C" void func_00298CE0(O_298CE0* o, s32 id, const V3_298CE0& pa, const V3_298CE0& pb, const V3_298CE0& pc, f32 w) {
    s32 m = o->is(id);
    V3_298CE0 a = pa;
    V3_298CE0 b = pb;
    V3_298CE0 c = pc;
    if (m) {
        o->a = a;
        o->b = b;
        o->c = c;
        o->w = w;
        if (o->u2C == 4) {
            T_298CE0* t = o->t;
            E_298CE0* e = &t->e[*(s32*)((char*)t + 0x340)];
            e->u0 = o->u1D0;
            e->u4 = o->u1D4;
            e->blk = *(Blk_298CE0*)&o->a;
        }
    }
}
