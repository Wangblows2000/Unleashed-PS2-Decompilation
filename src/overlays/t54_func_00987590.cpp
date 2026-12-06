#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_BEETLE() {}
};
struct M { char b[0x40]; };
struct O {
    u8 p0[0x4D0]; u8 u4D0[0x594 - 0x4D0]; void* u594; u8 p1[0xA90 - 0x598]; s32 uA90[3];
    u8 p2[0xB78 - 0xA9C]; s32 uB78[3]; u8 p3[0xB90 - 0xB84]; s32 uB90[3]; u8 p4[0xC78 - 0xB9C]; s32 uC78[3];
};
struct Mg { u8 b[4]; };
extern Mg* D_00873234;
extern s8 D_008742FC;
extern Mg D_009999D0[];
extern u8 D_009999C0[];
extern "C" void func_002AF3C0(Mg*);
extern "C" void func_002AF400(Mg*, s32);
static inline Mg* Mgr() {
    if (!D_00873234) {
        if (!D_008742FC) {
            func_002AF3C0(D_009999D0);
            __register_global_object(D_009999D0, (void*)func_002AF400, D_009999C0);
            D_008742FC = 1;
        }
        D_00873234 = D_009999D0;
    }
    return D_00873234;
}
extern "C" s32 func_002AF780(Mg*, s32, M*, s32, s32);
extern "C" void func_002AFA80(Mg*, s32, M*, s32, s32);
extern "C" void func_002AFC50(Mg*, s32);
extern "C" void func_0039CCB0(void*, s32, M*, void*);
extern "C" void func_001FA0B0(M*, const CVector_BEETLE*);
extern "C" void func_00987590(O* s, s32 mode) {
    if (mode != 2) {
        M m;
        CVector_BEETLE a[3] = { CVector_BEETLE(0.0f, -1.9f, 0.0f), CVector_BEETLE(0.0f, -1.9f, 0.0f), CVector_BEETLE(-0.6f, -1.9f, 0.0f) };
        CVector_BEETLE b[3] = { CVector_BEETLE(0.0f, -1.9f, 0.0f), CVector_BEETLE(0.0f, -1.9f, 0.0f), CVector_BEETLE(0.6f, -1.9f, 0.0f) };
        for (int i = 0; i < 3; i++) {
            func_0039CCB0(s->u594, s->uA90[i], &m, s->u4D0);
            func_001FA0B0(&m, &a[i]);
            if (mode == 0 && s->uB78[i] < 0) {
                s->uB78[i] = func_002AF780(Mgr(), 0x80, &m, 0, 0);
            } else if (mode == 1 && s->uB78[i] >= 0) {
                func_002AFA80(Mgr(), s->uB78[i], &m, 0, 0);
            }
            func_0039CCB0(s->u594, s->uB90[i], &m, s->u4D0);
            func_001FA0B0(&m, &b[i]);
            if (mode == 0 && s->uC78[i] < 0) {
                s->uC78[i] = func_002AF780(Mgr(), 0x80, &m, 0, 0);
            } else if (mode == 1 && s->uC78[i] >= 0) {
                func_002AFA80(Mgr(), s->uC78[i], &m, 0, 0);
            }
        }
    } else {
        for (int i = 0; i < 3; i++) {
            if (s->uB78[i] >= 0) {
                func_002AFC50(Mgr(), s->uB78[i]);
                s->uB78[i] = -1;
            }
            if (s->uC78[i] >= 0) {
                func_002AFC50(Mgr(), s->uC78[i]);
                s->uC78[i] = -1;
            }
        }
    }
}
