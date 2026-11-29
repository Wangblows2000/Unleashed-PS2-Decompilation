#include "common.h"
struct E531720 { s32 a; f32 b; f32 c; };
extern "C" E531720 D_0089ED20[];
extern "C" void func_00531720(s32 i, s32 a, f32 b, f32 c) {
    D_0089ED20[i].a = a;
    D_0089ED20[i].b = b;
    D_0089ED20[i].c = c;
}
