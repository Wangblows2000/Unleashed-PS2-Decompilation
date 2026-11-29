#include "common.h"
extern "C" char* func_00164070();
extern "C" int func_00680488();
extern "C" void func_0037F060(char*, int, int, int, f32);
extern "C" void func_0037E600(char*, int);
extern f32 D_00870468;
extern "C" void func_00384D70(char* a) {
    char* o = func_00164070();
    int n = func_00680488();
    f32 q = 4.656613e-10f * (float)(int)n;
    *(f32*)(a + 0x60) = 1.0f + 3.0f * q;
    *(int*)(a + 0x5C) = 0;
    if (*(int*)(o + 0xA34) == 0) func_0037F060(o, 10, 1, 0, D_00870468);
    else func_0037F060(o, 3, 1, 0, D_00870468);
    func_0037E600(o, 1);
}
