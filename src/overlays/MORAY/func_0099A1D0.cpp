#include "common.h"
struct Q { u8 b[0x40]; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" void func_001FA490(Q*, void*);
extern "C" void func_001FA090(Q*, f32, f32, f32);
extern "C" s32 func_00680488();
extern "C" void func_0099A920(void*, s32, s32, s32);
extern "C" void func_0099A8C0(void*, f32);
extern void* D_00873234;
extern s8 D_00874350;
extern u8 D_009A6450[];
extern u8 D_009A6860[];
struct O { u8 u0[0xC0]; u8 uC0[0x10]; u8 p[0x1D8 - 0xD0]; f32 u1D8; u8 p2[0x224 - 0x1DC]; u8 u224; };
extern "C" void func_0099A1D0(O* s) {
    Q q;
    func_001FA490(&q, s->uC0);
    f32 f = 3.0f * s->u1D8;
    func_001FA090(&q, f, f, f);
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            __register_global_object(D_009A6450, (void*)func_002AF400, D_009A6860);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    func_002AF780(D_00873234, 0x14D, &q, 0, 1);
    if (func_00680488() % 2 == 0) {
        func_0099A920(s, 0x191FAE, 0, -1);
    } else {
        func_0099A920(s, 0x1A1FAE, 0, -1);
    }
    func_0099A8C0(s, 0.0f);
    s->u224 = 1;
}
