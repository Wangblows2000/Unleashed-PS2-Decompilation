#include "common.h"
extern "C" int D_0087C4F0[4];
extern "C" int D_0087C4F4[4];
extern "C" int D_0087C4F8[4];
extern "C" int D_0087C4FC[4];
extern "C" int D_0087C500[4];
extern "C" int D_0087C504[4];
extern "C" int D_0087C508[4];
extern "C" int D_0087C50C[4];
extern "C" int D_0087C510[4];
extern "C" int D_0087C514[4];
extern "C" int D_0087C518[4];
extern "C" int D_0087C51C[4];
extern "C" int D_0087C520[4];
extern "C" int func_000E4220(int* a) {
    D_0087C4F0[0] = a[0];
    D_0087C4F4[0] = a[1];
    D_0087C4F8[0] = a[2];
    D_0087C4FC[0] = a[3];
    D_0087C500[0] = a[4];
    D_0087C504[0] = a[5];
    D_0087C508[0] = a[6];
    D_0087C50C[0] = a[7];
    D_0087C510[0] = a[8];
    D_0087C514[0] = a[9];
    D_0087C518[0] = a[10];
    D_0087C51C[0] = a[11];
    D_0087C520[0] = a[12];
    if (!*(volatile int*)&a[6]) D_0087C508[0] = a[0];
    if (!*(volatile int*)&a[7]) D_0087C50C[0] = D_0087C4F4[0];
    int (*fn)() = (int (*)())D_0087C500[0];
    if (fn) return fn();
    return 1;
}
