#include "common.h"
extern "C" char D_007FCAD0[];
extern "C" char D_007FCAF8[];
extern f32 D_00872320;
extern f32 D_00872324;
extern int D_00872328;
extern "C" void* func_00420340();
extern "C" int* func_00420530(void* p);
extern "C" void func_00681230(void* d, char* s, int n);
extern "C" void func_00218D20(void* d, int a, char* s, void* b);
extern "C" void func_00468040(char* self) {
    f32 arr[2];
    arr[0] = D_00872320;
    arr[1] = D_00872324;
    int n = *func_00420530(func_00420340()) - D_00872328;
    if (n < 0) n = 0;
    for (unsigned i = 0; i < 2; i++) {
        char buf[0x28];
        func_00681230(buf, D_007FCAD0, n);
        func_00218D20(self + 0x430, ((int*)arr)[i], D_007FCAF8, buf);
    }
}
