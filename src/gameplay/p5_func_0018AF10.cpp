#include "common.h"
extern "C" f32 D_00872E4C;
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" void func_00183F10(char*);
extern "C" f32 func_001F93A0(char*);
extern "C" f32 func_0018AF10(char* self) {
    if (*(u8*)(self + 0x464)) func_00183F10(self);
    f32 lo;
    f32 cur = func_001F93A0(self + 0x190);
    int a1; f32 b1; f32 r1;
    if (func_00167510(*(int*)(self + 0x114), &a1, &b1, 0x45)) r1 = b1 * func_00167660(a1); else r1 = D_00872E4C;
    int a2; f32 b2; f32 r2;
    if (func_00167510(*(int*)(self + 0x114), &a2, &b2, 0x46)) r2 = b2 * func_00167660(a2); else r2 = D_00872E4C;
    lo = r1 - r2;
    int a3; f32 b3; f32 r3;
    if (func_00167510(*(int*)(self + 0x114), &a3, &b3, 0x45)) r3 = b3 * func_00167660(a3); else r3 = D_00872E4C;
    int a4; f32 b4; f32 r4;
    if (func_00167510(*(int*)(self + 0x114), &a4, &b4, 0x46)) r4 = b4 * func_00167660(a4); else r4 = D_00872E4C;
    f32 v = (cur - lo) / (r3 + r4 - lo);
    f32 x = (1.0f < v) ? 1.0f : v;
    return (0.0f > x) ? 0.0f : x;
}
