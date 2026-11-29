#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 id);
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
struct S { u8 p0[0xC08]; s32 wC08; s32 wC0C; u8 p1[0xC60 - 0xC10]; s32 wC60[3]; };
extern "C" void func_00986E60(S* s) {
    if (s->wC0C >= 0) {
        func_002AFBD0(mgr(), s->wC0C);
        s->wC0C = -1;
    }
    if (s->wC08 >= 0) {
        func_002AFBD0(mgr(), s->wC08);
        s->wC08 = -1;
    }
    for (s32 i = 0; i < 3; i++) {
        s32* p = &s->wC60[i];
        if (*p >= 0) {
            func_002AFBD0(mgr(), *p);
            *p = -1;
        }
    }
}
