#include "common.h"
extern "C" int func_00536110(int v);
extern int* D_0076AF30[];
extern int* D_0076A2B0[];
extern "C" int func_00522DF0(unsigned a) {
    int* t;
    if (a & 0x80000000) t = D_0076AF30[(a & 0x3FF00) >> 8];
    else t = D_0076A2B0[a >> 8];
    return func_00536110(t[a & 0x7F]);
}
