#include "common.h"
extern "C" f32 D_00872E4C;
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 func_0018B320(char* self) {
    int a; f32 b; f32 r;
    if (func_00167510(*(int*)(self + 0x114), &a, &b, 2)) r = b * func_00167660(a); else r = D_00872E4C;
    int c; f32 d; f32 q;
    if (func_00167510(*(int*)(self + 0x114), &c, &d, 0x20)) q = d * func_00167660(c); else q = D_00872E4C;
    return r / (q * q);
}
