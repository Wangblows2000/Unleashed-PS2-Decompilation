#include "common.h"
extern "C" f32 D_0087C870[3000];
extern "C" int func_00680488();
extern "C" void func_00107AD0() {
    u32 i;
    for (i = 0; i < 3000; i++) {
        D_0087C870[i] = 30.0f * (f32)i / (f32)3000;
    }
    for (i = 0; i < 3000; i++) {
        u32 r = func_00680488() & 0x7FFF;
        f32* pi = &D_0087C870[i];
        f32* pj = &D_0087C870[r % 3000];
        f32 t = *pi;
        *pi = *pj;
        *pj = t;
    }
}
