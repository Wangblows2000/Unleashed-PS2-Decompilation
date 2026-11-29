#include "common.h"
extern "C" f32 D_00873898;
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" void func_0049FA00(char* self, f32 dt) {
    if (*(u8*)(self + 0x1418)) {
        int a; f32 b;
        *(f32*)(self + 0x141C) += dt;
        f32 lim;
        if (func_00167510(*(int*)(self + 0x14D8), &a, &b, 0x15C)) lim = b * func_00167660(a);
        else lim = D_00873898;
        if (*(f32*)(self + 0x141C) >= lim) {
            *(u8*)(self + 0x1418) = 0;
            *(int*)(self + 0x141C) = 0;
        }
    }
}
