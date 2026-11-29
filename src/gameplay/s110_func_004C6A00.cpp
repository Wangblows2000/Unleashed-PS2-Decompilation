#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_008985D0[];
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
            func_00539F80(D_0087C600, func_002AF400, D_008985D0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void* func_00364F90();
extern "C" s32 func_00367F00(void*, s32);
extern "C" void func_004C6A00(char* self) {
    if (func_00367F00(func_00364F90(), *(s32*)(self + 0x19C)) & 0xFF) {
        if (*(s32*)(self + 0x1A0) == -1) {
            *(s32*)(self + 0x1A0) = func_002AF780(getS(), 0x12E, self + 0xC0, 0, 0);
        }
    }
}
