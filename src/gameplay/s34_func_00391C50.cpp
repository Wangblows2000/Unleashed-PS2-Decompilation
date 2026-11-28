#include "common.h"
extern "C" void* func_00164070();
extern "C" s32 func_00182E50(void* a);
extern "C" void func_0016E2C0(void* a, s32 b);
extern "C" s32 func_0016E260(void* a);
extern "C" void func_001856D0(void* a, s32 b);
extern "C" void func_00391A50(void* a);
extern "C" void func_00391C50(char* t) {
    void* s = func_00164070();
    if (*(u8*)(t + 0x68) == 0) {
        if (func_00182E50(s)) {
            *(u8*)(t + 0x68) = 1;
            func_0016E2C0(s, 0xCD);
        }
    }
    if (*(u8*)(t + 0x68)) {
        if (func_0016E260(s)) func_001856D0(s, 0x54);
    }
    func_00391A50(t);
}
