#include "common.h"
extern "C" u8 D_00874C40[];
extern "C" u8* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" void func_000E1670(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000E16E0();
extern "C" u8 D_0089C070[];
struct R { int a, b; unsigned f; };
extern "C" R* func_000E19A0(void*);
extern "C" void func_00445F00(void*);
extern "C" int func_00513B90(void* obj, s8* p, unsigned m1, unsigned m2, int mn, int mx, int wrap) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_0089C070);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    unsigned f = func_000E19A0(D_00872CC0)->f;
    int c = *p;
    if (f & 1) return 1;
    if (f & 2) return 2;
    if (f & m1) {
        if (mn < (s8)c) *p = c - 1;
        else if (wrap) *p = mx;
    } else if (f & m2) {
        if ((s8)c < mx) *p = c + 1;
        else if (wrap) *p = mn;
    }
    if (*p != (s8)c) func_00445F00(obj);
    return 0;
}
