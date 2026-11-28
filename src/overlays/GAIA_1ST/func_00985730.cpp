#include "common.h"
struct T8 { s32 a; s32 b; };
struct Q { u8 b[0x40]; };
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" void func_00985830(void*, s32, s32);
extern "C" void func_001FA490(Q*, void*);
extern "C" void func_009859C0(void*, s32, Q*);
extern void* D_00873234;
extern s8 D_0087449C;
extern u8 D_0098FA50[];
extern u8 D_0098FA38[];
extern T8 D_0098E010[];
extern u8 D_007C2DE0[];
struct O { u8 u0[0xF80]; s32 aF80[4]; };
extern "C" void func_00985730(O* s, s32 idx, s32 flag) {
    func_00985830(s, idx, flag);
    Q q;
    func_001FA490(&q, D_007C2DE0);
    func_009859C0(s, idx, &q);
    if (!D_00873234) {
        if (!D_0087449C) {
            func_002AF3C0(D_0098FA50);
            __register_global_object(D_0098FA50, (void*)func_002AF400, D_0098FA38);
            D_0087449C = 1;
        }
        D_00873234 = D_0098FA50;
    }
    s->aF80[idx] = func_002AF780(D_00873234, D_0098E010[idx].a, &q, 0, flag);
    if ((u8)flag == 1) s->aF80[idx] = -1;
}
