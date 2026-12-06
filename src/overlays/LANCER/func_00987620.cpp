#include "common.h"
struct C_0086DC28 {
    f32 x; f32 y; f32 z;
    C_0086DC28() {}
    virtual ~C_0086DC28() {}
};
struct S { f32 a; f32 b; f32 c; f32 d; C_0086DC28 obj; u8 f20; u8 p[3]; f32 f24; f32 f28; f32 f2C; f32 f30; s32 w34; };
extern "C" C_0086DC28 func_00985EE0(const C_0086DC28&, const C_0086DC28&);
extern "C" S* CVector_Construct_LANCER(S* d, const S* s) {
    d->a = s->a;
    d->b = s->b;
    d->c = s->c;
    d->d = s->d;
    func_00985EE0(d->obj, s->obj);
    d->f20 = s->f20;
    d->f24 = s->f24;
    d->f28 = s->f28;
    d->f2C = s->f2C;
    d->f30 = s->f30;
    d->w34 = s->w34;
    return d;
}
