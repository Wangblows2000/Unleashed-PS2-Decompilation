#include "common.h"
extern "C" void sq_getstring(void*, int, int*);
extern "C" int func_00119AD0(void*);
extern "C" void func_00119270(void*, int, int*);
extern "C" int sqstd_loadfile(void*, int, int);
extern "C" int func_00159300(void* a0) {
    int b;
    int a = 0;
    sq_getstring(a0, 2, &b);
    if (func_00119AD0(a0) >= 3) func_00119270(a0, 3, &a);
    return sqstd_loadfile(a0, b, a) >= 0 ? 1 : -1;
}
