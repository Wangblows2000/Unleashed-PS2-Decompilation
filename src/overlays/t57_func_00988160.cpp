#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern "C" void func_002AFA80(void* mgr, s32 h, void* m, s32 a, s32 b);
extern "C" void func_002AFC50(void* mgr, s32 h);
extern void* D_00873234;
extern s8 D_008743CC;
extern u8 D_0099FD80[];
extern u8 D_0099FD68[];
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008743CC) {
            func_002AF3C0(D_0099FD80);
            __register_global_object(D_0099FD80, (void*)func_002AF400, D_0099FD68);
            D_008743CC = 1;
        }
        D_00873234 = D_0099FD80;
    }
    return D_00873234;
}
struct CVector_LANCER { f32 x, y, z; CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_LANCER() {} };
struct M { u8 b[0x40]; };
struct S {
    u8 p0[0x4D0]; u8 u4D0[0x594 - 0x4D0]; void* p594; u8 p598[0xD10 - 0x598];
    s32 aD10[0x40]; s32 aE10[0x3A]; s32 aEF8[3];
};
extern "C" void func_0039CCB0(void*, s32, M*, void*);
extern "C" void func_001FA0B0(M*, const CVector_LANCER*);
extern "C" void func_00988160(S* s, s32 mode) {
    if (mode != 2) {
        M m;
        CVector_LANCER a[3] = { CVector_LANCER(0.0f, -1.9f, 0.0f), CVector_LANCER(0.0f, -1.9f, 0.0f), CVector_LANCER(-0.6f, -1.9f, 0.0f) };
        CVector_LANCER b[3] = { CVector_LANCER(0.0f, -1.9f, 0.0f), CVector_LANCER(0.0f, -1.9f, 0.0f), CVector_LANCER(0.6f, -1.9f, 0.0f) };
        for (s32 i = 0; i < 3; i++) {
            func_0039CCB0(s->p594, s->aD10[i], &m, s->u4D0);
            func_001FA0B0(&m, &a[i]);
            if (mode == 0 && s->aD10[i + 0x3A] < 0) {
                s->aD10[i + 0x3A] = func_002AF780(Mgr(), 0xE7, &m, 0, 0);
            } else if (mode == 1 && s->aD10[i + 0x3A] >= 0) {
                func_002AFA80(Mgr(), s->aD10[i + 0x3A], &m, 0, 0);
            }
            func_0039CCB0(s->p594, s->aE10[i], &m, s->u4D0);
            func_001FA0B0(&m, &b[i]);
            if (mode == 0 && s->aEF8[i] < 0) {
                s->aEF8[i] = func_002AF780(Mgr(), 0xE7, &m, 0, 0);
            } else if (mode == 1 && s->aEF8[i] >= 0) {
                func_002AFA80(Mgr(), s->aEF8[i], &m, 0, 0);
            }
        }
    } else {
        for (s32 i = 0; i < 3; i++) {
            if (s->aD10[i + 0x3A] >= 0) {
                func_002AFC50(Mgr(), s->aD10[i + 0x3A]);
                s->aD10[i + 0x3A] = -1;
            }
            if (s->aEF8[i] >= 0) {
                func_002AFC50(Mgr(), s->aEF8[i]);
                s->aEF8[i] = -1;
            }
        }
    }
}
