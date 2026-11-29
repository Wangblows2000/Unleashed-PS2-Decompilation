#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern "C" void func_002AFA80(void* mgr, s32 h, void* m, s32 a, s32 b);
extern "C" s32 func_002AF860(void* mgr, s32 h);
extern "C" void func_002AFC80(void* mgr, s32 h);
extern void* D_00873234;
extern s8 D_008742FC;
extern u8 D_009999D0[];
extern u8 D_009999C0[];
static inline void* Mgr() {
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
struct Q { u8 b[0x40]; };
struct O { u8 u0[0x4D0]; u8 u4D0[0xC4]; void* u594; u8 p1[0xCF0 - 0x598]; s32 uCF0; s32 uCF4; u8 p2[0xF10 - 0xCF8]; u8 uF10[4]; };
extern f32 D_00872AA8;
extern "C" void func_0039CCB0(void*, s32, Q*, void*);
extern "C" void func_001F9EC0(Q*, s32);
extern "C" void func_001F9F50(Q*, s32);
extern "C" void func_00988330(O*, void*, s32, s32);
extern "C" void func_00987A10(O* s, s32 mode) {
    if (mode == 0 && s->uCF4 >= 0) {
        if (!func_002AF860(Mgr(), s->uCF4)) s->uCF4 = -1;
    }
    if (mode != 2) {
        Q q;
        func_0039CCB0(s->u594, s->uCF0, &q, s->u4D0);
        func_001F9EC0(&q, (s32)(182.04443359375f * D_00872AA8));
        func_001F9F50(&q, 0x7FFF);
        if (mode == 0 && s->uCF4 < 0) {
            s->uCF4 = func_002AF780(Mgr(), 0x7B, &q, 0, 0);
            func_00988330(s, s->uF10, 0, 0);
        } else if (mode == 1 && s->uCF4 >= 0) {
            if (func_002AF860(Mgr(), s->uCF4)) func_002AFA80(Mgr(), s->uCF4, &q, 0, 0);
            else s->uCF4 = -1;
        }
    } else {
        if (s->uCF4 >= 0) {
            func_002AFC80(Mgr(), s->uCF4);
            func_00988330(s, s->uF10, 0, 0);
        }
    }
}
