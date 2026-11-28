#include "common.h"
extern "C" void* func_00164070(void* a);
extern "C" void func_0018A420(void* a);
extern "C" void func_00208B10(void* a, s32 b);
extern "C" void func_002084B0(u8* a) {
    void* x = func_00164070(a);
    void* y = func_00164070(x);
    func_0018A420(y);
    *(s32*)(a + 0x5C) = 0;
    func_00208B10(a, 0);
}
