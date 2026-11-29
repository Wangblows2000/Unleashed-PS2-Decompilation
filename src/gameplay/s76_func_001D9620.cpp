#include "common.h"
extern "C" int func_00167510(int, void*, void*, int);
extern "C" f32 func_00167660(int);
extern "C" u32 func_001E98B0(int);
extern "C" f32 D_00872F28;
extern "C" u32 D_00872F3C;
extern "C" u32 func_001D9620(char* s) {
    int a; f32 b;
    f32 fl;
    if (func_00167510(*(int*)(s + 0x114), &a, &b, 0x134)) fl = b * func_00167660(a);
    else fl = D_00872F28;
    int c; f32 d;
    u32 m;
    if (func_00167510(*(int*)(s + 0x114), &c, &d, 0x135)) m = (u32)(d * (f32)func_001E98B0(c));
    else m = D_00872F3C;
    return (u32)fl * m;
}
