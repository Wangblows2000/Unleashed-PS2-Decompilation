#include "common.h"
struct C_0086DC28 {
    f32 x; f32 y; f32 z;
    C_0086DC28() {}
    C_0086DC28(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0086DC28() {}
};
struct S {
    u8 p0[0x50];
    s32 w50; s32 w54; s32 w58; s32 w5C;
    f32 f60; f32 f64; f32 f68;
    f32 w6C; f32 w70; f32 w74;
    u8 p78[8];
    C_0086DC28 o80;
};
extern "C" C_0086DC28 func_00985EE0(const C_0086DC28&, const C_0086DC28&);
extern "C" void func_0099C8C0(S* s, s32 a, s32 b, f32 x, f32 y, f32 z, const C_0086DC28* p) {
    s->w50 = 1;
    s->w54 = a;
    s->w58 = b;
    s->w5C = 0;
    s->f60 = x;
    s->f64 = y;
    s->f68 = z;
    s->w6C = 0.0f;
    s->w70 = 0.0f;
    s->w74 = 0.0f;
    if (p) {
        func_00985EE0(s->o80, *p);
    } else {
        func_00985EE0(s->o80, C_0086DC28(0.0f, 0.0f, 0.0f));
    }
}
