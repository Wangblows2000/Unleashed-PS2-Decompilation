// Family template: Squirrel-glue setter (names TENTATIVE): n = func_@A0@(L); if (n != 2) return -1; x = 0; if (n >= 2) func_@A1@(L, 2, &x);
// *(int*)(self + @N0@) = x; return 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int func_@A0@(void* L);
extern "C" void func_@A1@(void* L, int i, int* out);
struct W20O_@SELF@ { u8 p[@N0@]; int w; };
extern "C" int func_@SELF@(W20O_@SELF@* o, void* L) {
    int n = func_@A0@(L);
    if (n == 2) {
        int x = 0;
        if (n >= 2) func_@A1@(L, 2, &x);
        o->w = x;
        return 0;
    }
    return -1;
}
