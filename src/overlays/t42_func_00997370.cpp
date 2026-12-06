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
struct H { s32 a, b, c, d; s8 e0; u8 e1, e2, e3, e4, e5; s8 e6; u8 e7; FG fg; };
struct R { H h; V v; };
struct M { u8 b[64]; };
struct S {
    u8 p0[4]; u16 h4; u8 p6[0x20 - 6]; u8 u20[0xC0 - 0x20]; M uC0; u8 p100[0x210 - 0x100]; s32 u210; u8 p214[0x220 - 0x214];
    R r; u8 b250[4]; u8 b254;
};
extern "C" u8 D_009A4680[];
extern "C" R CVector_Construct49();
extern "C" SP2 Message_MsgGetDamageInfo_MORAY_MakeSharedPtr_MORAY(const R*);
extern "C" SP2 func_00990FE0(const s32*);
extern "C" u8 InvokeTargetByIdWithFileLine(void*, void*, s32, s32, SP);
extern "C" s32 func_0010BB70(void*);
extern "C" void func_00996BB0(S*);
extern "C" void func_009972A0(S*);
extern "C" void func_001FA490(M*, const void*);
extern "C" s32 func_002C5D30(s32, const V*, s32, s32, f32);
extern "C" V func_001F9D00(const void*);
extern "C" void func_002AFC50(void*, s32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A67B8[];
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A67B8);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
extern "C" s32 func_00997370(S* s, s32* p) {
    s32 ret;
    if (!(s->h4 & 1)) {
        R r = CVector_Construct49();
        InvokeTargetByIdWithFileLine(s->u20, D_009A4680, 0x15D, *p, Message_MsgGetDamageInfo_MORAY_MakeSharedPtr_MORAY(&r));
        if (s->r.h.d == r.h.d) return 0;
        s->r.h = r.h;
        func_00984220(&s->r.v, &r.v);
        if (*p == func_0010BB70(s->u20)) {
            func_00996BB0(s);
            goto done;
        }
        M m;
        func_001FA490(&m, &s->uC0);
        func_002AF780(inst(), 0x8E, &m, 0, 1);
        func_002C5D30(0x81FAE, &func_001F9D00(&s->uC0), 0, 0, 0.0f);
        func_002AFC50(inst(), s->u210);
        s->u210 = -1;
        func_009972A0(s);
        s->b254 = 1;
    done:
        s32 one = 1;
        InvokeTargetByIdWithFileLine(s->u20, D_009A4680, 0x176, *p, func_00990FE0(&one));
        ret = 1;
    }
    return ret;
}
