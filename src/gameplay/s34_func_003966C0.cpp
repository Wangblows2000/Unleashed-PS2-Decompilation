#include "common.h"
extern "C" void* func_00164070();
extern "C" s32 func_001856C0(void* a, s32 b);
extern "C" void func_001856E0(void* a, s32 b);
extern "C" void func_00360F00(void* a);
extern "C" void func_003966C0(char* t) {
    void* s = func_00164070();
    if (func_001856C0(s, 0x20) == 0) {
        func_001856E0(s, 1);
        func_001856E0(s, 2);
        func_001856E0(s, 0x47);
        func_00360F00(t);
    }
}
