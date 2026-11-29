#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_008985A0[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" s32 func_002AF780(void*, int, void*, int, int);
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_008985A0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" s16 D_0080386E[];
extern "C" void* D_00872F48;
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" void* func_001ED970(void*);
extern "C" void func_003AF550(void*);
extern "C" void func_001F8130(void*, int);
extern "C" void func_004C5F60(char* self, f32 dt) {
    f32 t = *(f32*)(self + 0x264) - dt;
    *(f32*)(self + 0x264) = t;
    if (t <= 0.0f) {
        char obj[0x40];
        func_001FA490(obj, self + 0xC0);
        func_001FA090(obj, 3.0f, 3.0f, 3.0f);
        s32 s = D_0080386E[0];
        func_002AF780(getS(), s, obj, 0, 1);
        func_003AF550(func_001ED970(D_00872F48));
        func_001F8130(*(void**)(self + 0x1A8), 0);
        *(u8*)(self + 0x260) = 0;
        *(u8*)(self + 0x261) = 0;
    }
}
