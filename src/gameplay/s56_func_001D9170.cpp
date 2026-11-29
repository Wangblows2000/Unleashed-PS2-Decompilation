#include "common.h"
extern "C" void func_001D9450(void* a);
extern "C" int func_00167510(int a, int* b, f32* c, int d);
extern "C" u32 func_001E98B0(int a);
extern "C" void func_001E5760(void* a);
extern "C" u32 D_00872F3C;
extern "C" void func_001D9170(char* self) {
    func_001D9450(self);
    *(int*)(self + 0xE04) = 0;
    int h;
    f32 g;
    u32 v;
    if (func_00167510(*(int*)(self + 0x114), &h, &g, 0x135)) {
        v = (u32)(g * (f32)func_001E98B0(h));
    } else {
        v = D_00872F3C;
    }
    *(u32*)(self + 0xE08) = v;
    func_001E5760(self);
}
