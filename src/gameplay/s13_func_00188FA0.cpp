#include "common.h"
extern "C" f32 D_00872E4C;
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" void func_0016F6E0(void*, void*, f32);
extern "C" void func_00188FA0(void* self, char* o) {
    int a; f32 b; f32 r;
    if (func_00167510(*(int*)(o + 0x114), &a, &b, 2)) r = b * func_00167660(a); else r = D_00872E4C;
    func_0016F6E0(self, o + 0x3A0, r);
}
