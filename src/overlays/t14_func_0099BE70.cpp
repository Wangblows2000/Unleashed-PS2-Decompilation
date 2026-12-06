#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->use++; }
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct H { s32 v; };
struct E { s32 w0; s32 w4; s32 w8; s32 wC; u8 u10; };
struct A { u8 p[0x10]; E* e; };
struct O { u8 p0[0x20]; u8 u20[0x5B0]; f32 f5D0; s32 u5D4; s32 u5D8; s32 u5DC; };
struct G { u8 p[0xC4]; s32 uC4; };
extern "C" G* D_00872F48;
extern "C" u8 D_0099F090[];
extern "C" void func_002F3740(E*, s32);
extern "C" SP func_009924D0(const f32&, const f32&, const s32&, const CVector_KEEPER&, const f32&);
extern "C" void InvokeTargetByIdWithFileLine(void*, void*, s32, s32, SP);
extern "C" s32 func_0099BE70(O* s, A* a) {
    s32 x = *(volatile s32*)&s->u5DC;
    func_002F3740(a->e, x);
    a->e->w4 = s->u5D8;
    a->e->w8 = s->f5D0;
    a->e->wC = s->u5D4;
    a->e->u10 = 0;
    f32 fa = 0.199999988f;
    f32 fb = 3.0f;
    s32 c = 7;
    f32 fd = 0.5f;
    CVector_KEEPER v(0.0f, 1.0f, 0.0f);
    SP t = func_009924D0(fa, fb, c, v, fd);
    InvokeTargetByIdWithFileLine(s->u20, D_0099F090, 0xD1, D_00872F48->uC4, t);
    return 1;
}
