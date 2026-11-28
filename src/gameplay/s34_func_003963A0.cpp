#include "common.h"
extern "C" void* func_00164070();
extern "C" s32 func_001856C0(void* a, s32 b);
extern "C" void func_0016E2C0(void* a, s32 b);
extern "C" void func_001856D0(void* a, s32 b);
extern "C" void func_00360DC0(void* a);
extern "C" void func_003963A0(char* t) {
    void* s = func_00164070();
    if (func_001856C0(s, 0x20) == 0) {
        func_0016E2C0(s, 0x25);
        func_001856D0(s, 0x47);
        func_00360DC0(t);
        *(u8*)(t + 0x78) = 0;
    }
}
