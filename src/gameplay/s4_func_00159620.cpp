#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void func_000D6BF0(void*);
extern "C" int func_000D50D0(void*, int);
extern "C" void* func_00159620(void* a) {
    void* p = func_000D6BD0(0xC);
    if (!p) return 0;
    if (!func_000D50D0(a, 0)) { func_000D6BF0(p); return 0; }
    return p;
}
