#include "common.h"
extern "C" void* func_00164070();
extern "C" void func_0016E2C0(void* p, s32 a);
extern "C" void func_00177270(char* self) {
    void* p = func_00164070();
    if (*(u8*)(self + 0x72)) func_0016E2C0(p, 0x1A);
    else if (*(u8*)(self + 0x71)) func_0016E2C0(p, 0x14);
    else func_0016E2C0(p, 0x10);
}
