#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
struct X64 { f32 v[16]; };
struct P { u8 u0[0x10]; s32 u10; };
struct O {
    u8 p0[0x530]; u8 u530[0x10];
    u8 p1[0xCE4 - 0x540]; s32 uCE4;
    u8 p2[0xD70 - 0xCE8]; CVector_KEEPER uD70;
    u8 p3[0x1048 - 0xD80]; s32 u1048;
    u8 p4[0x11C4 - 0x104C]; s32 u11C4;
    u8 p5[0x1200 - 0x11C8]; u8 u1200[0x10];
    u8 p6[0x1224 - 0x1210]; s32 u1224; s32 p1228; s32 u122C;
    u8 p7[0x124C - 0x1230]; P* u124C;
    u8 p8[0x12F0 - 0x1250]; s32 u12F0;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" void func_002AFBD0(void* mgr, s32);
extern "C" s32 func_00986A00(O*);
extern "C" void func_00986180(O*, s32);
extern "C" f32 func_001F96E0(void*, void*);
extern "C" void func_00984210(O*, s32, s32, s32, f32);
extern "C" void func_00984A90(O*, s32, X64*);
extern "C" void func_001F94D0(CVector_KEEPER*, f32);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_001F9E80(M*, void*);
extern "C" CVector_KEEPER func_001F9D00(const X64&);
extern "C" CVector_KEEPER func_00985F60(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" void func_001F9D70(M*, const CVector_KEEPER&);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F7A8[];
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F7A8);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    return D_00873234;
}
extern "C" void func_00997440(O* s, s32 a) {
    if (s->u1048 == 4) {
        if (func_00986A00(s)) {
            func_002AFBD0(Mgr(), s->u12F0);
        }
        s32 k;
        if (func_001F96E0(s->u1200, &s->uD70) > 0.0f) k = 3;
        else k = 4;
        s->u1048 = -1;
        func_00984210(s, k, 0, 1, 1.0f);
    } else if (s->u1224 == 1) {
        func_00986180(s, 9);
        s->u1224 = 2;
        s->u122C = 0;
        M q(D_007C2DE0);
        X64 r;
        func_00984A90(s, s->u124C->u10, &r);
        CVector_KEEPER v(s->uD70);
        func_001F94D0(&v, 3.5f);
        func_001FA090(&q, 3.0f, 3.0f, 3.0f);
        func_001F9E80(&q, s->u530);
        func_001F9D70(&q, func_00985F60(func_001F9D00(r), v));
        func_002AF780(Mgr(), 0xAE, &q, 0, 1);
        func_00984210(s, 5, 0, 1, 0.2f);
    } else {
        switch (s->u11C4) {
        case 2: case 4: case 1: case 3: case 0:
            if (func_001F96E0(s->u1200, &s->uD70) > 0.0f) {
                if (s->uCE4 != 3) a = 3;
                else a = 1;
            } else if (s->uCE4 != 3) {
                a = 4;
            } else {
                a = 2;
            }
            break;
        }
        func_00984210(s, a, 0, 1, 1.0f);
    }
}
