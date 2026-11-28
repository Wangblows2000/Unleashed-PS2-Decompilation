#include "common.h"
extern "C" void func_001192E0(void*, int, int*);
extern "C" int func_00119AD0(void*);
extern "C" void func_00119270(void*, int, int*);
extern "C" int func_00159120(void*, int, int);
extern "C" int func_00159300(void* a0) {
    int b;
    int a = 0;
    func_001192E0(a0, 2, &b);
    if (func_00119AD0(a0) >= 3) func_00119270(a0, 3, &a);
    return func_00159120(a0, b, a) >= 0 ? 1 : -1;
}
