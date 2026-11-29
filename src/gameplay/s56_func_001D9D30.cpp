#include "common.h"
extern "C" int func_00167510(int a, int* b, f32* c, int d);
extern "C" f32 func_00167660(int a);
extern "C" f32 D_00872F28;
extern "C" void func_001D9D30(char* self, f32 f) {
    if (*(u8*)(self + 0xE0C)) {
        int h;
        f32 g;
        f32 k;
        if (func_00167510(*(int*)(self + 0x114), &h, &g, 0x134)) k = g * func_00167660(h);
        else k = D_00872F28;
        f32 m = (f32)*(u32*)(self + 0xE08) * k;
        f32 v = *(f32*)(self + 0xE14) - f;
        f32 r = (m < v) ? m : v;
        *(f32*)(self + 0xE14) = (0.0f > r) ? 0.0f : r;
    }
}
