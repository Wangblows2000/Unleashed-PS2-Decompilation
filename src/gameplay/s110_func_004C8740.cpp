#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00898610[];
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
            func_00539F80(D_0087C600, func_002AF400, D_00898610);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" char* func_00164070();
extern "C" void func_004A0540(void*);
extern "C" void func_00185C20(void*);
extern "C" void func_002AFBD0(void*, s32);
extern "C" void func_004C8740(char* self) {
    char* s = func_00164070();
    if (*(u8*)(s + 0x12C0) == 0) func_004A0540(s);
    func_00185C20(s);
    if (*(s32*)(self + 0x78) != -1) {
        func_002AFBD0(getS(), *(s32*)(self + 0x78));
        *(s32*)(self + 0x78) = -1;
    }
}
