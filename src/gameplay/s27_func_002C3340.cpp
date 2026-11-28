#include "common.h"
extern "C" f32 func_002C33B0(f32, f32);
extern "C" int func_002C3340(int a) {
    if (a > 0) a = 0;
    if (a < -0x3C0) a = -0x3C0;
    return (int)func_002C33B0(10.0f, (f32)(a + 0x3C0) / 320.0f);
}
