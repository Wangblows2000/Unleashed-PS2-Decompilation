#include "common.h"
struct R { u8 u0[0x98]; s32 u98; u8 p[4]; f32 uA0; f32 uA4; f32 uA8; };
struct G {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual R* v10();
};
struct Q { s32 a; s32 b; f32 d; f32 e; f32 c; f32 f[3]; f32 g[3]; s32 h; f32 i; s32 j; };
struct O { u8 u0[0x10]; f32 f10[3]; u8 pad[4]; f32 f20[3]; };
extern G* D_00872CAC;
extern "C" void func_00521F40(void*, Q*);
extern "C" void func_009965D0(O* s, void* a) {
    Q q;
    R* r = D_00872CAC->v10();
    s32 ra = r->u98; f32 rd = r->uA0; f32 re = r->uA4; f32 rc = r->uA8;
    q.f[0] = s->f10[0]; q.f[1] = s->f10[1]; q.f[2] = s->f10[2];
    q.g[0] = s->f20[0]; q.g[1] = s->f20[1]; q.g[2] = s->f20[2];
    q.i = 1.0f;
    q.a = ra;
    q.c = rc;
    q.b = 0x2AAA;
    q.e = re;
    q.d = rd;
    q.h = 0;
    q.j = 0;
    func_00521F40(a, &q);
}
