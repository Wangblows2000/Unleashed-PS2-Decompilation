#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, s32 m, s32 a, s32 b);
extern void* D_00873234;
extern s8 D_008743B8;
extern u8 D_0098DC90[];
extern u8 D_0098DC80[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_008743B8) {
            func_002AF3C0(D_0098DC90);
            __register_global_object(D_0098DC90, (void*)func_002AF400, D_0098DC80);
            D_008743B8 = 1;
        }
        D_00873234 = D_0098DC90;
    }
    return D_00873234;
}
struct CVector_RAYBIRD {
    f32 x, y, z;
    CVector_RAYBIRD();
    virtual ~CVector_RAYBIRD() {}
};
extern "C" void func_001F94C0(CVector_RAYBIRD*);
inline CVector_RAYBIRD::CVector_RAYBIRD() { func_001F94C0(this); }
struct V3 { f32 x, y, z; V3() {} V3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} };
struct Mat { u8 b[0x40]; };
struct Param {
    s32 d0; f32 d4, d8, dc, e0, e4, e8; s32 pad;
    CVector_RAYBIRD vF0;
    CVector_RAYBIRD v100;
    s32 w110;
};
struct Obj { u8 p[0x10]; u8 u10[0x20]; u8 u30[0x30]; u8 u60[0x100 - 0x60]; };
struct G2 { u8 p[0xD0]; u8 v[0x10]; };
extern "C" G2* D_00872F48;
struct S {
    u8 p0[0x4D0]; u8 u4D0[0x520 - 0x4D0]; u8 u520[0xAC4 - 0x520]; Obj* wAC4; u8 uAC8[0xB10 - 0xAC8]; u8 uB10[0xBB0 - 0xB10];
    u8 uBB0[0x10]; u8 uBC0[0x10]; f32 fBD0; f32 fBD4; f32 fBD8; u8 p7[0xBF0 - 0xBDC]; V3 vBF0; u8 p8[0xC0C - 0xBFC]; s32 wC0C;
};
extern "C" void func_001F7BD0(S*, s32, s32);
extern "C" CVector_RAYBIRD func_00985180(const void*, const void*);
extern "C" Obj* func_00446070(void*, Param*);
extern "C" void* func_000D6BD0(u32);
extern "C" void func_00278BB0(S*, void*);
extern "C" void func_00278B40(S*, void*);
extern "C" CVector_RAYBIRD func_001F93C0(const void*);
extern "C" CVector_RAYBIRD func_001F9D00(const void*);
extern "C" CVector_RAYBIRD func_00985140(const void*);
extern "C" void func_009863C0(Mat*, S*, const void*, const void*);
extern "C" void func_0048D960(void*, Mat*);
extern "C" void func_00490450(void*, Mat*);
extern "C" void* func_001ED970(void*);
extern "C" void func_003CA780(void*, f32);
extern "C" void func_0098AA40(S*, s32);
extern "C" void func_00984ED0(S* s) {
    func_001F7BD0(s, 2, 0x10003E8);
    {
        Param prm;
        prm.d4 = 8.0f;
        prm.d8 = 13.0f;
        prm.dc = 30.0f;
        prm.e0 = 0.2f;
        prm.e4 = 0.9f;
        prm.d0 = 0;
        prm.e8 = 0.2f;
        func_00985180(&prm.vF0, s->u520);
        prm.w110 = 0;
        func_00985180(&prm.v100, D_00872F48->v);
        Obj* p = (Obj*)func_000D6BD0(0x100);
        if (p) p = func_00446070(p, &prm);
        s->wAC4 = p;
        func_00278BB0(s, s->wAC4->u60);
        func_00278B40(s, s->wAC4->u10);
    }
    func_00985180(s->uBB0, s->wAC4->u10);
    func_00985180(s->uBC0, &func_001F93C0(s->wAC4->u30));
    s->fBD0 = 0.0f;
    s->fBD4 = 0.0f;
    s->fBD8 = 5.5f;
    s->vBF0 = V3(s->fBD0, 0.0f, s->fBD8);
    Mat m;
    func_009863C0(&m, s, &func_001F9D00(s->u4D0), &func_00985140(s->uBC0));
    func_0048D960(s->uAC8, &m);
    func_00490450(s->uB10, &m);
    s->wC0C = func_002AF780(mgr(), 0x7B, 0, 0, 0);
    func_003CA780(func_001ED970(D_00872F48), 1.0f);
    func_0098AA40(s, 0);
}
