#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern "C" void func_002AFA80(void* mgr, s32 h, void* m, s32 a, s32 b);
extern "C" void func_002AFBD0(void* mgr, s32 h);
extern void* D_00873234;
extern s8 D_008742FC;
extern u8 D_009999D0[];
extern u8 D_00999CF0[];
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008742FC) {
            func_002AF3C0(D_009999D0);
            __register_global_object(D_009999D0, (void*)func_002AF400, D_00999CF0);
            D_008742FC = 1;
        }
        D_00873234 = D_009999D0;
    }
    return D_00873234;
}
struct Q { u8 b[0x40]; };
struct O { u8 u0[0xE8]; void* uE8; u8 p0[0x4D0 - 0xEC]; Q u4D0; u8 p1[0x638 - 0x510]; s32 uCF8; s32 uCFC; };
extern "C" void func_000DBC90(void*, s32, Q*, Q*);
extern "C" void func_001FA090(Q*, f32, f32, f32);
extern "C" void func_00994F90(O* s, s32 mode) {
    if (mode != 2) {
        Q q;
        func_000DBC90(s->uE8, s->uCF8, &q, &s->u4D0);
        func_001FA090(&q, 1.5f, 1.5f, 1.5f);
        if (mode == 0 && s->uCFC == -1) {
            s->uCFC = func_002AF780(Mgr(), 0x65, &q, 0, 0);
        } else if (mode == 1 && s->uCFC != -1) {
            func_002AFA80(Mgr(), s->uCFC, &q, 0, 0);
        }
    } else {
        if (s->uCFC != -1) {
            func_002AFBD0(Mgr(), s->uCFC);
            s->uCFC = -1;
        }
    }
}
