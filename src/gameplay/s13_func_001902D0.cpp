#include "common.h"
extern "C" f32 D_00872E4C;
extern "C" int func_001788D0(int, int);
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" void func_001902D0(char* self) {
    if (func_001788D0(*(int*)(self + 0x37C), 0x44)) {
        int a; f32 b; f32 r;
        if (func_00167510(*(int*)(self + 0x114), &a, &b, 0x1F)) r = b * func_00167660(a); else r = D_00872E4C;
        *(f32*)(self + 0x5F4) = r;
    }
}
