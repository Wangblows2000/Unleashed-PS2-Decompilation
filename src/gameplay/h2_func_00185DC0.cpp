#include "common.h"
extern "C" s32 func_001788D0(void* a, s32 b);
extern "C" void func_00178820(void* a, s32 b);
extern "C" void func_0016E210(void* a, s32 b);
extern "C" void func_00185DC0(u8* a) {
    if (func_001788D0(*(void**)(a + 0x37C), 9) != 0) {
        func_00178820(*(void**)(a + 0x37C), 9);
        *(s32*)(a + 0x5F0) = (s32)0xBF800000u;
        func_0016E210(a, 1);
    }
}
