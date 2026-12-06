#include "common.h"
struct CVector_MORAY;
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY& operator=(const CVector_MORAY& o) { func_00984220(this, &o); return *this; }
    virtual ~CVector_MORAY() {}
};
typedef CVector_MORAY V;
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->use++; }
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP2 { void* px; SC pn; };
struct SP { void* px; SC pn; SP(const SP2& o) : px(o.px), pn(o.pn) {} };
struct FG { f32 f, g; };
struct R { s32 a, b, c, d; s8 e0; u8 e1, e2, e3, e4, e5; s8 e6; u8 e7; FG fg; V v; };
struct S {
    u8 p0[0x20]; u8 u20[0x1E0 - 0x20]; f32 f1E0; u8 p1E4[0x1F0 - 0x1E4];
    R r;
    u8 b220[4]; u8 b224;
};
extern "C" void* D_00872F48;
extern "C" u8 D_009A4C30[];
extern "C" R CVector_Construct49();
extern "C" SP2 Message_MsgGetDamageInfo_MORAY_MakeSharedPtr_MORAY(const R*);
extern "C" SP2 func_00990FE0(const s32*);
extern "C" u8 InvokeTargetByIdWithFileLine(void*, void*, s32, s32, SP);
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" void func_0099A1D0(S*);
extern "C" s32 func_0099AA10(S* s, s32* p) {
    s32 ret;
    if (s->b224 != 1) {
        R r = CVector_Construct49();
        InvokeTargetByIdWithFileLine(s->u20, D_009A4C30, 0x126, *p, Message_MsgGetDamageInfo_MORAY_MakeSharedPtr_MORAY(&r));
        if (s->r.d == r.d) return 0;
        s->r = r;
        s->f1E0 -= (f32)s->r.c;
        if (*p != func_001ED750(D_00872F48, 0, 0)) s->f1E0 = 0.0f;
        if (s->f1E0 <= 0.0f) func_0099A1D0(s);
        s32 one = 1;
        InvokeTargetByIdWithFileLine(s->u20, D_009A4C30, 0x13C, *p, func_00990FE0(&one));
        ret = 1;
    }
    return ret;
}
