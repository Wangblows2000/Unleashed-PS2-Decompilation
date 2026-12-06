#include "common.h"
struct CVector_MORAY;
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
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
    u8 p0[0x20]; u8 u20[0xC0 - 0x20]; M uC0; u8 p100[0x1A4 - 0x100]; f32 f1A4; u8 p1A8[0x1CC - 0x1A8];
    u8 u1CC[0x1C]; u8 u1E8[0x1C]; u8 p204[0x21C - 0x204]; void* u21C; u8 p220[0x240 - 0x220]; V u240;
    u8 p250[0x258 - 0x250]; f32 f258; u8 p25C[4]; R r; u8 b290;
};
extern "C" u8 D_009A5F70[];
extern "C" R CVector_Construct49();
extern "C" SP2 Message_MsgGetDamageInfo_MORAY_MakeSharedPtr_MORAY(const R*);
extern "C" SP2 func_00990FE0(const s32*);
extern "C" u8 InvokeTargetByIdWithFileLine(void*, void*, s32, s32, SP);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" s32 func_002C5D30(s32, const V*, s32, s32, f32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A6970[];
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A6970);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
extern "C" s32 func_009A2A90(S* s, s32* p) {
    if (s->b290 == 2) return 0;
    R r = CVector_Construct49();
    InvokeTargetByIdWithFileLine(s->u20, D_009A5F70, 0x118, *p, Message_MsgGetDamageInfo_MORAY_MakeSharedPtr_MORAY(&r));
    if (s->r.h.d == r.h.d) return 0;
    s->r.h = r.h;
    func_00984220(&s->r.v, &r.v);
    s->f258 = s->f258 - (f32)s->r.h.c;
    if (s->f258 <= 0.0f) {
        M m;
        func_001FA490(&m, &s->uC0);
        func_001FA0D0(&m, 0.0f, 0.7f, 0.0f);
        func_001FA090(&m, 2.0f, 2.0f, 2.0f);
        func_002AF780(inst(), 0, &m, 0, 1);
        func_002C5D30(0x231FAE, &V(s->u240), 0, 0, 0.0f);
        func_002C5D30(0x81FAE, &V(s->u240), 0, 0, 0.0f);
        s->u21C = s->u1E8;
        s->b290 = 2;
    } else if (s->f258 / s->f1A4 < 0.5f) {
        s->u21C = s->u1CC;
        s->b290 = 1;
    }
    s32 two = 2;
    InvokeTargetByIdWithFileLine(s->u20, D_009A5F70, 0x136, *p, func_00990FE0(&two));
    if (s->f258 > 0.0f) func_002C5D30(0x221FAE, &V(s->u240), 0, 0, 0.0f);
    return 1;
}
