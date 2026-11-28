#include "common.h"
extern void* D_00872CE8;
extern "C" void* func_000EFF00(void*);
extern "C" void* func_000EFFB0(void*);
extern "C" void* func_000F0060(void*);
extern "C" void func_000FDA10(void*, int);
extern "C" void func_001F7C90(int k, int a) {
    void* r;
    if (k == 0) r = func_000EFF00(D_00872CE8);
    else if (k == 1) r = func_000EFFB0(D_00872CE8);
    else if (k == 2) r = func_000F0060(D_00872CE8);
    else for (;;) {}
    func_000FDA10(r, a);
}
