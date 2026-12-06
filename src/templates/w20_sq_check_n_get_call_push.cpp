// Family template: Squirrel-glue method binding (names TENTATIVE): if (func_@A0@(L) == @N0@) { if (func_@A1@(&tmp, L, @N0@))
// { func_@A3@(L, func_@A2@(self, tmp)); return 1; } } return -1.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int func_@A0@(void* L);
extern "C" int func_@A1@(void* out, void* L, int n);
extern "C" int func_@A2@(void* o, int v);
extern "C" int func_@A3@(void* L, int v);
extern "C" int func_@SELF@(void* self, void* L) {
    if (func_@A0@(L) == @N0@) {
        int tmp;
        if (func_@A1@(&tmp, L, @N0@)) {
            func_@A3@(L, func_@A2@(self, tmp));
            return 1;
        }
    }
    return -1;
}
