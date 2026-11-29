#include "common.h"
extern "C" int func_00167510(int a, int* b, f32* c, int d);
extern "C" f32 func_00167660(int a);
extern "C" void func_001D93F0(void* a, f32 f);
extern "C" f32 D_00872F28;
extern "C" void func_001D9340(char* self, u32 n) {
    u32 s0 = (*(u32*)(self + 0xE08) < n) ? *(u32*)(self + 0xE08) : n;
    int h;
    f32 g;
    f32 k;
    if (func_00167510(*(int*)(self + 0x114), &h, &g, 0x134)) k = g * func_00167660(h);
    else k = D_00872F28;
    func_001D93F0(self, (f32)s0 * k);
}
