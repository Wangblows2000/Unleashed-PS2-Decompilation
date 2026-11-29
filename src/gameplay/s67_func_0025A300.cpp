#include "common.h"
extern "C" int func_0025A440();
extern "C" int func_000FDA10(int, int);
extern "C" int func_0025A410(void*, int);
extern "C" void func_0025A810(int, int, int, int, int, int);
extern int D_0087F7D8[];
extern "C" void func_0025A300(char* p, int a1, int a2, int a3, int t0, int t1) {
    int s0 = func_0025A440();
    int s2;
    if (D_0087F7D8[0]) s2 = func_000FDA10(a3, 1);
    else s2 = func_000FDA10(a3, 2);
    if (func_0025A410(p, s2)) {
        func_0025A810(s0, a1, a2, s2, t0, t1);
        if (t1) *(int*)(p + 8) = s0;
    }
}
