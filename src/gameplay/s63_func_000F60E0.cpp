#include "common.h"
struct A { s32 id; f32 a, b; s32 c, d, e; f32 f, g, h; };
struct B { s32 id; f32 a, b; f32 x[6]; f32 y[3]; };
struct S { char p[0xDC]; s32 h; char q[0x14C - 0xE0]; f32 f14c, f150, f154, f158, f15c, f160, f164, f168, f16c; s32 f170; char r[0x180 - 0x174]; s32 f180, f184, f188; };
class UnkVirt_000F60E0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void* v10(); };
extern UnkVirt_000F60E0* D_00872CAC;
extern "C" {
void func_0029DF10(s32);
void func_0029D780(s32, A*);
void func_0029D950(s32, B*);
void func_000DF3A0(void*, s32);
void func_0029E010(void*, s32);
void func_000F60E0(S* s) {
    func_0029DF10(s->h);
    A a; a.id = -1; a.b = -1.0f; a.a = -1.0f;
    a.id = s->f170; a.c = s->f180; a.d = s->f184; a.e = s->f188;
    a.f = s->f14c; a.g = s->f150; a.h = s->f154;
    func_0029D780(s->h, &a);
    B b; b.id = -1; b.b = -1.0f; b.a = -1.0f;
    b.y[0] = s->f14c; b.y[1] = s->f150; b.y[2] = s->f154;
    b.x[0] = s->f158; b.x[1] = s->f15c; b.x[2] = s->f160; b.x[3] = s->f164; b.x[4] = s->f168; b.x[5] = s->f16c;
    b.id = s->f170;
    func_0029D950(s->h, &b);
    func_000DF3A0((char*)s + 0x120, s->h);
    func_0029E010(D_00872CAC->v10(), s->h);
}
}
