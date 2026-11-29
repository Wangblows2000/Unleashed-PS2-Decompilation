#include "common.h"
extern "C" void* func_00688688(f32 x);
extern "C" void* func_0067A730(void* p);
extern "C" f32 func_00689188(void* p);
extern "C" void func_003CFDD0(char* s) {
    f32 m = func_00689188(func_0067A730(func_00688688(*(f32*)(s + 0x1A4))));
    *(f32*)(s + 0x1E8) += *(f32*)(s + 0x1EC);
    f32 v = *(f32*)(s + 0x1E8);
    if (!(v <= m)) {
        *(f32*)(s + 0x1E8) = m;
        s[0x1E4] = 0;
    }
}
