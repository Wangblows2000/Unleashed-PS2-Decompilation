#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER() { func_001F94C0(this); }
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct Q4 { f32 x; f32 y; f32 z; f32 w; Q4() {} Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} Q4& operator=(const Q4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct X64 { f32 v[16]; };
struct W { u8 p[0x110]; Q4 q110; };
struct O {
    u8 p0[0x520]; CVector_KEEPER u520;
    u8 p1[0x9A0 - 0x530]; Q4 q9A0; s32 u9B0; s32 p9B4; f32 f9B8;
    u8 p2[0xD64 - 0x9BC]; f32 fD64; f32 fD68;
    u8 p3[0x1190 - 0xD6C]; CVector_KEEPER u1190;
};
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_001F93C0(const CVector_KEEPER&);
extern "C" X64 func_001F8A30(const Q4&);
extern "C" CVector_KEEPER func_001F9C80(const X64&);
extern "C" Q4 func_001F8E60(const CVector_KEEPER&, const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" Q4 func_001F8840(const Q4&, const Q4&);
extern "C" Q4 func_001F8890(const Q4&);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" f32 func_00278F40(O*, f32);
extern "C" f32 func_00278FB0(O*, f32);
extern "C" void func_00984210(O*, s32, s32, s32, f32);
extern W* D_00872F48;
extern "C" Q4 D_007C2DC0;
extern "C" void func_00994DE0(O* s) {
    s->u9B0 = 2;
    CVector_KEEPER a;
    CVector_KEEPER b;
    Q4 q = D_00872F48->q110;
    func_00984890(&b, func_001F9C80(func_001F8A30(q)));
    b.y = 0.0f;
    func_00984890(&b, func_001F93C0(b));
    func_00984890(&a, func_00984C20(s->u520, s->u1190));
    a.y = 0.0f;
    func_00984890(&a, func_001F93C0(a));
    s->q9A0 = D_007C2DC0;
    Q4 r = func_001F8E60(b, a, CVector_KEEPER(0.0f, 1.0f, 0.0f));
    s->q9A0 = func_001F8840(r, q);
    s->q9A0 = func_001F8890(s->q9A0);
    f32 t0 = func_00278F40(s, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(b.z, b.x)));
    f32 t1 = func_00278F40(s, 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B4B8(a.z, a.x)));
    f32 d = func_00278FB0(s, t1 - t0);
    if (d > 0.0f) {
        s->f9B8 = 1.0f;
        func_00984210(s, 0x23, 1, 1, 0.2f);
    } else if (d < 0.0f) {
        s->f9B8 = -1.0f;
        func_00984210(s, 0x22, 1, 1, 0.2f);
    } else {
        s->fD64 = 4.0f;
        s->fD68 = 0.1f;
        func_00984210(s, 0x1D, 1, 1, 0.2f);
        s->u9B0 = 3;
    }
}
