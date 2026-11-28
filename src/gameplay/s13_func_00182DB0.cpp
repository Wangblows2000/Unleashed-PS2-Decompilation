#include "common.h"
extern "C" int func_00167510(int, int*, f32*, int);
extern "C" f32 D_00872E4C;
extern "C" f32 func_00167660(int);
extern "C" void func_001866B0(void*, f32);
extern "C" void func_0018B650(void*, f32);
extern "C" void func_00182DB0(char* self) {
    int a; f32 b; f32 r;
    if (func_00167510(*(int*)(self + 0x114), &a, &b, 4)) r = b * func_00167660(a); else r = D_00872E4C;
    func_001866B0(self, r);
    int c; f32 d; f32 q;
    if (func_00167510(*(int*)(self + 0x114), &c, &d, 0x4C)) q = d * func_00167660(c); else q = D_00872E4C;
    func_0018B650(self, q);
}
