#include "common.h"
extern "C" int func_00119170(void*, int, int*);
extern "C" int func_0011AB80(void*, void*);
extern "C" void func_00680470(int);
extern "C" char D_007ACC08[];
extern "C" int func_00159A10(void* a) {
    int v;
    if (!func_00119170(a, 2, &v)) return func_0011AB80(a, D_007ACC08);
    func_00680470(v);
    return 0;
}
