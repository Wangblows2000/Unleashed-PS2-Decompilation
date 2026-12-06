#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->use++; }
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct P { f32 a; f32 b; s32 c; f32 d; CVector_KEEPER v; };
struct G { u8 p[0xC4]; s32 uC4; };
extern "C" G* D_00872F48;
extern "C" u8 D_0099E2F0[];
extern "C" SP func_009924D0(const f32&, const f32&, const s32&, const CVector_KEEPER&, const f32&);
extern "C" void InvokeTargetByIdWithFileLine(void*, void*, s32, s32, SP);
extern "C" void func_00985F70(u8* s, P* p) {
    f32 a = p->a;
    f32 b = p->b;
    s32 c = p->c;
    f32 d = p->d;
    CVector_KEEPER v(p->v);
    SP t = func_009924D0(a, b, c, v, d);
    InvokeTargetByIdWithFileLine(s + 0x20, D_0099E2F0, 0x43E, D_00872F48->uC4, t);
}
