#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
struct Q4 { f32 x; f32 y; f32 z; f32 w; Q4() {} Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} Q4& operator=(const Q4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct X64 { f32 v[16]; };
struct P { u8 u0[0x10]; s32 u10; };
struct M594 { u8 p[0x128]; s32 u128; };
struct G { s32 a; s32 b; u8 c; };
struct O {
    u8 p0[0x4D0]; u8 u4D0[0x50];
    CVector_KEEPER u520; Q4 q530; u8 p1[0x594 - 0x540]; M594* u594;
    u8 p2[0xA44 - 0x598]; s32 uA44;
    u8 p3[0xD70 - 0xA48]; CVector_KEEPER uD70; u8 uD80[0x10];
    u8 p4[0x1190 - 0xD90]; CVector_KEEPER u1190;
    u8 p5[0x11AC - 0x11A0]; s32 u11AC;
    u8 p6[0x1248 - 0x11B0]; s32 u1248; P* u124C;
    u8 p7[0x128C - 0x1250]; s32 u128C;
    u8 p8[0x12D8 - 0x1290]; s32 u12D8; s32 u12DC;
    u8 p9[0x12F4 - 0x12E0]; s32 u12F4;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_002AF860(void* mgr, s32);
extern "C" s32 func_0039CCB0(void*, s32, M*, void*);
extern "C" CVector_KEEPER func_001F9D00(const M&);
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" void Vec3_Normalize(CVector_KEEPER*);
extern "C" CVector_KEEPER func_00985F60(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" void func_001F9D70(M*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_009848E0(O*);
extern "C" CVector_KEEPER func_009849B0(O*);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_001F93C0(const CVector_KEEPER&);
extern "C" Q4 func_001F90B0(void*, const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" Q4 func_001F8840(const Q4&, const Q4&);
extern "C" X64 func_001F8A30(const Q4&);
extern "C" CVector_KEEPER func_001F9C80(const X64&);
extern "C" void func_00279210(O*, s32);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
extern G D_0099DE78[];
extern G D_0099DE84[];
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    return D_00873234;
}
#define PLAY(G0, P) { G* g = G0; if (g != 0) { if (g->c) func_002C5D30(g->a, P, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); } }
extern "C" void func_009874F0(O* s) {
    s->u12F4++;
    s32 h = s->u12D8;
    if (!func_002AF860(Mgr(), h)) {
        M q(D_007C2DE0);
        s32 id = s->u124C->u10;
        void* mm = s->u594;
        if (!(mm != 0 && func_0039CCB0(mm, id, &q, s->u4D0))) {
            func_001FA490(&q, s->u4D0);
        }
        CVector_KEEPER a = func_001F9D00(q);
        CVector_KEEPER b = func_00984C20(a, s->u1190);
        Vec3_Normalize(&b);
        func_001F9D70(&q, func_00985F60(a, b));
        s->u12D8 = func_002AF780(Mgr(), 0xA5, &q, 0, 1);
        s->u12DC = 1;
        PLAY(D_0099DE78, s->uD80)
        s->u12F4 = 0;
        s->u11AC = 3;
        s->uA44 = 1;
    } else if ((f32)s->u12F4 > 42.0f) {
        s32 ok = s->u594->u128 != 0;
        if (ok) {
            CVector_KEEPER c1 = func_009848E0(s);
            CVector_KEEPER c2 = func_009849B0(s);
            func_00984890(&s->u520, c1);
            CVector_KEEPER d = func_00984C20(c2, c1);
            func_00984890(&d, func_001F93C0(d));
            Q4 r = func_001F90B0(&s->uD70, d, CVector_KEEPER(0.0f, 1.0f, 0.0f));
            s->q530 = func_001F8840(s->q530, r);
            func_00984890(&s->uD70, func_001F9C80(func_001F8A30(s->q530)));
            s->uA44 = 0;
            PLAY(D_0099DE84, s->uD80)
            func_00279210(s, 1);
            s->u128C = 1;
        }
    }
}
