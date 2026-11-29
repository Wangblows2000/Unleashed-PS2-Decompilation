#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_00898170[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            __register_global_object(D_0087C600, (void*)func_002AF400, D_00898170);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_0048A3F0(u8* self) {
    if (*(s32*)(self + 0x438) >= 0) {
        func_002AFBD0(mgr(), *(s32*)(self + 0x438));
        *(s32*)(self + 0x438) = -1;
    }
    if (*(s32*)(self + 0x43C) >= 0) {
        func_002AFBD0(mgr(), *(s32*)(self + 0x43C));
        *(s32*)(self + 0x43C) = -1;
    }
}
