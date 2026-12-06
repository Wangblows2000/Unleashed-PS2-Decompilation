#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct Q { u8 b[0x40]; };
struct P { u8 u0[0x10]; s32 u10; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" void func_00984210(void*, s32, s32, s32, f32);
extern "C" void func_00984A90(void*, s32, Q*);
extern "C" void func_00986180(void*, s32);
extern "C" CVector_KEEPER func_001F9D00(const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984C20(void*, const CVector_KEEPER&);
extern "C" void Vec3_Normalize(CVector_KEEPER*);
extern "C" CVector_KEEPER func_00985F60(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" void func_001F9D70(Q*, const CVector_KEEPER&);
extern "C" void func_00986150(void*, s32, s32, s32);
extern "C" void func_00984E50(void*, s32, const CVector_KEEPER&, s32);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F7A8[];
struct O { u8 u0[0x124C]; P* u124C; u8 p[0x1260 - 0x1250]; u8 u1260[0x10]; };
extern "C" void func_0099A2A0(O* s) {
    Q q;
    func_00984210(s, 0x21, 0, 1, 0.2f);
    func_00984A90(s, s->u124C->u10, &q);
    func_00986180(s, 9);
    CVector_KEEPER t40 = func_001F9D00(*(CVector_KEEPER*)&q);
    CVector_KEEPER t30 = func_00984C20(s->u1260, t40);
    Vec3_Normalize(&t30);
    func_001F9D70(&q, func_00985F60(t40, t30));
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F7A8);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    s32 h = func_002AF780(D_00873234, 0x9F, &q, 0, 1);
    func_00986150(s, 6, h, 1);
    func_00984E50(s, 0x11, t40, 0);
}
