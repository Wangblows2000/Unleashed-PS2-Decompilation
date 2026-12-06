#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->use++; }
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct G { u8 p[0xD0]; CVector_MORAY vD0; u8 pE0[0x40]; CVector_MORAY v120; };
struct S {
    u8 p0[0x20]; u8 u20[0x4B0]; CVector_MORAY v4D0; u8 p4E0[0xC80 - 0x4E0];
    s32 wC80; u8 pC84[0xC]; CVector_MORAY vC90; CVector_MORAY vCA0; CVector_MORAY vCB0; CVector_MORAY vCC0;
    u8 pCD0[0x10]; f32 fCE0; f32 fCE4;
};
extern "C" G* D_00872F48;
extern "C" u8 D_009A39F0[];
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" CVector_MORAY func_001F9C80(const CVector_MORAY*);
extern "C" CVector_MORAY func_001F9D00(const CVector_MORAY*);
extern "C" CVector_MORAY func_00985B10(const CVector_MORAY*, const CVector_MORAY*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" f32 func_00278F40(S*, f32);
extern "C" SP Message_MsgIsFrozen_MakeSharedPtr_MORAY();
extern "C" s32 func_001ED750(G*, s32, s32);
extern "C" u8 InvokeTargetByIdWithFileLine(void*, void*, s32, s32, SP);
extern "C" void func_00985860(S* s) {
    func_00984220(&s->vC90, &s->vCA0);
    func_00984220(&s->vCA0, &D_00872F48->vD0);
    func_00984220(&s->vCB0, &s->vCC0);
    func_00984220(&s->vCC0, &func_001F9C80(&D_00872F48->v120));
    s->fCE0 = s->fCE4;
    CVector_MORAY a = func_00985B10(&s->vCA0, &func_001F9D00(&s->v4D0));
    s->fCE4 = func_00278F40(s, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(a.x, a.z)));
    s->wC80 = 0;
    u8 r;
    {
        SP t = Message_MsgIsFrozen_MakeSharedPtr_MORAY();
        r = InvokeTargetByIdWithFileLine(s->u20, D_009A39F0, 0x310, func_001ED750(D_00872F48, 0, 0), t);
    }
    if (r) {
        s->wC80 = 1;
    }
}
