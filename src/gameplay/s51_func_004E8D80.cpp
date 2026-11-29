#include "common.h"
extern int D_00814480[];
extern "C" void func_002C5E40(int, int, int, int, int);
extern "C" void func_002C5C30(int, int, int, int);
extern "C" void func_004E8D80(int a, int i, int n) {
    if (n > 0) func_002C5E40(D_00814480[i], n, 0, 0, -1);
    else func_002C5C30(D_00814480[i], 0, 0, 0);
}
