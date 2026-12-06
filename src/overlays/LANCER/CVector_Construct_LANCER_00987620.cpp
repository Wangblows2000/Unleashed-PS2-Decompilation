#include "common.h"
struct CVector_LANCER {
    f32 x; f32 y; f32 z;
    CVector_LANCER() {}
    virtual ~CVector_LANCER() {}
};
struct S { f32 a; f32 b; f32 c; f32 d; CVector_LANCER obj; u8 f20; u8 p[3]; f32 f24; f32 f28; f32 f2C; f32 f30; s32 w34; };
extern "C" CVector_LANCER func_00985EE0(const CVector_LANCER&, const CVector_LANCER&);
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
