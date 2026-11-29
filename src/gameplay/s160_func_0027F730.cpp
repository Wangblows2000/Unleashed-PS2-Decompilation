#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
extern "C" void func_0027FD70(void* p, int* a, int* b);
extern void* D_00873148;
struct It { int a, b; };
extern "C" void func_0027F730() {
    It it;
    void* p;
    if ((p = func_000D6BD0(0x10)) != 0) func_0027FD70(p, &it.b, &it.a);
    D_00873148 = p;
}
