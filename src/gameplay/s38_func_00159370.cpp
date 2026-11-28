#include "common.h"
extern "C" void func_001192E0(void* a, s32 b, void* c);
extern "C" void* func_00159620(void* a, void* b);
extern "C" s32 func_0011AB80(void* a, void* b);
extern "C" s32 func_0011B370(void* a, void* fn, void* c);
extern "C" void func_001597A0(void* a);
extern "C" void func_00159110();
extern "C" char D_007ACB88[];
extern "C" char D_007ACB70[];
extern "C" s32 func_00159370(void* a) {
    void* x;
    s32 r;
    func_001192E0(a, 2, &x);
    void* s = func_00159620(x, D_007ACB88);
    if (s == 0) {
        r = func_0011AB80(a, D_007ACB70);
    } else if (func_0011B370(a, (void*)func_00159110, s) >= 0) {
        func_001597A0(s);
        r = 0;
    } else {
        func_001597A0(s);
        r = -1;
    }
    if (r >= 0) return 1;
    return -1;
}
