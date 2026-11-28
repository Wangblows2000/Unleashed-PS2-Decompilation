#include "common.h"
extern "C" void* func_00164070();
extern "C" s32 func_001856C0(void* p, s32 a);
extern "C" void func_001856E0(void* p, s32 a);
extern "C" void func_00360F00(void* p);
extern "C" void func_00175FB0(void* self) {
    void* p = func_00164070();
    if (func_001856C0(p, 0x20) == 0) {
        func_001856E0(p, 1);
        func_001856E0(p, 2);
        func_001856E0(p, 4);
        func_001856E0(p, 0x47);
        func_00360F00(self);
    }
}
