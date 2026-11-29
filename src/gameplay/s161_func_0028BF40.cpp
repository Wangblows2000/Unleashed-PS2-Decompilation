#include "common.h"
extern "C" char D_007CB850[];
extern "C" void func_0027F610(const char* fmt, ...);
extern "C" f32 func_0028BF40(s32 a, s32 b, f32 c) {
    if (a > 10000) {
        func_0027F610(D_007CB850);
        for (;;) {
            asm volatile("nop\n nop\n nop\n nop\n nop");
        }
    }
    return c + (f32)(a + b * 10000);
}
