#include "common.h"
struct V { char b[0x10]; };
struct Sub { char b[0x40]; };
struct S {
    void* vp;
    s32 a4, a8, aC, a10, a14, a18; s32 pad1C;
    u8 b20; char p21[3]; s32 a24, a28, a2C, a30;
    u8 b34; char p35[0xB];
    V v40; V v50; Sub s60; Sub sA0;
    u8 bE0; char pE1[0xF];
    s32 aF0, aF4, aF8, aFC, a100, a104, a108;
    f32 f10C, f110;
    s32 a114, a118, a11C, a120;
    f32 f124, f128;
    s32 a12C, a130;
};
extern "C" void func_000DB420(V* r, V* a, V* b);
extern "C" void CVector_Destruct(V* r, s32 f);
extern "C" void func_0029FA10(Sub* a, Sub* b);
extern "C" S* func_0029F8A0(S* d, S* o) {
    V t1;
    V t2;
    d->a4 = o->a4; d->a8 = o->a8; d->aC = o->aC; d->a10 = o->a10; d->a14 = o->a14; d->a18 = o->a18;
    d->b20 = o->b20;
    d->a24 = o->a24; d->a28 = o->a28; d->a2C = o->a2C; d->a30 = o->a30;
    d->b34 = o->b34;
    func_000DB420(&t1, &d->v40, &o->v40);
    CVector_Destruct(&t1, -1);
    func_000DB420(&t2, &d->v50, &o->v50);
    CVector_Destruct(&t2, -1);
    func_0029FA10(&d->s60, &o->s60);
    func_0029FA10(&d->sA0, &o->sA0);
    d->bE0 = o->bE0;
    d->aF0 = o->aF0; d->aF4 = o->aF4; d->aF8 = o->aF8; d->aFC = o->aFC; d->a100 = o->a100; d->a104 = o->a104; d->a108 = o->a108;
    d->f10C = o->f10C; d->f110 = o->f110;
    d->a114 = o->a114; d->a118 = o->a118; d->a11C = o->a11C; d->a120 = o->a120;
    d->f124 = o->f124; d->f128 = o->f128;
    d->a12C = o->a12C; d->a130 = o->a130;
    return d;
}
