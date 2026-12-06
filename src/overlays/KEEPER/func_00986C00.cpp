#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct V4 { f32 x; f32 y; f32 z; f32 w; };
struct Q { u8 b[0x40]; };
struct P { u8 u0[0x10]; s32 u10; };
struct G { s32 a; s32 b; u8 c; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_0039CCB0(void*, s32, Q*, void*);
extern "C" void func_001FA490(Q*, void*);
extern "C" V4 func_001F8AC0(const CVector_KEEPER&, s32);
extern "C" void func_001F9E80(Q*, const V4&);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
extern G D_0099DE90[];
struct O { u8 u0[0x4D0]; u8 u4D0[0x50]; u8 u520[0x10]; u8 p[0x594 - 0x530]; void* u594; u8 p2[0x124C - 0x598]; P* u124C; u8 p3[0x12A8 - 0x1250]; s32 u12A8; s32 u12AC; };
extern "C" void func_00986C00(O* s) {
    Q q;
    s32 id = s->u124C->u10;
    void* mm = s->u594;
    if (!(mm != 0 && func_0039CCB0(mm, id, &q, s->u4D0))) {
        func_001FA490(&q, s->u4D0);
    }
    const V4& rv = func_001F8AC0(CVector_KEEPER(0.0f, 1.0f, 0.0f), -0x3FFF);
    func_001F9E80(&q, rv);
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    s->u12A8 = func_002AF780(D_00873234, 0xA4, &q, 0, 1);
    s->u12AC = 1;
    G* g = D_0099DE90;
    if (g != 0) {
        if (g->c) func_002C5D30(g->a, s->u520, 500.0f, 0, 0);
        else func_002C5C30(g->b, 0, 0, 0);
    }
}
