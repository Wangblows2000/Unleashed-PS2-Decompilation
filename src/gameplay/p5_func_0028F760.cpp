#include "common.h"
extern f32 D_008813C0[];
extern f32 D_008813C4[];
extern f32 D_008813D0[];
extern f32 D_008813D4[];
extern "C" void func_0028F760(f32* x, f32* y) {
    f32 a = D_008813D0[0];
    f32 b = D_008813D4[0];
    a *= D_008813C0[0];
    b *= D_008813C4[0];
    *x += a;
    *y += b;
}
