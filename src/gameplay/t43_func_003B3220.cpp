#include "common.h"
extern "C" const u8 D_00873474 __attribute__((section(".sdata")));
extern "C" void func_002184A0(void* p, f32 a, f32 b, f32 c);
extern "C" f32 func_0067B168();
extern "C" void func_003B3220(char* self) {
    if (D_00873474) {
        func_002184A0(*(char**)(self + 0x50) + 0x474, 0.0f, 1.0f, 1.0f);
        func_002184A0(*(char**)(self + 0x50) + 0x474, 1.0f, 3.4028234663852886e+38f, func_0067B168());
    }
}
