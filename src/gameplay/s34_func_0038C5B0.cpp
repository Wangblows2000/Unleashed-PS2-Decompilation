#include "common.h"
extern "C" void* func_0042D1F0();
extern "C" void func_0042D200(void* a, s32 b);
extern "C" void* func_00364F90();
extern "C" s32 func_0036CE50(void* a);
extern "C" void func_0042D560(void* a, s32 b);
extern "C" s32 D_0087F7B0[];
extern "C" s32 func_0038C5B0(void* s, s32* t) {
    func_0042D200(func_0042D1F0(), *t != 0);
    if (D_0087F7B0[0] == 0x35) {
        if (func_0036CE50(func_00364F90()) == 1) func_0042D560(func_0042D1F0(), 0x10);
    }
    return 1;
}
