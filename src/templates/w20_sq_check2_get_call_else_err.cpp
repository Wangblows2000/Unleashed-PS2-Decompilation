// Family template: Squirrel-glue method binding (names TENTATIVE): if (func_@A0@(L) != @N0@) return func_@A1@(L, D_@A2@);
// if (!func_@A3@(&tmp, L, @N0@)) return func_@A1@(L, D_@A2@); func_@A4@(self, tmp); return 0.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int func_@A0@(void* L);
extern "C" int func_@A1@(void* L, void* s);
extern "C" int func_@A3@(void* out, void* L, int n);
extern "C" void func_@A4@(void* self, int v);
extern "C" u8 D_@A2@[];
extern "C" int func_@SELF@(void* self, void* L) {
    if (func_@A0@(L) != @N0@) return func_@A1@(L, D_@A2@);
    int tmp;
    if (!func_@A3@(&tmp, L, @N0@)) return func_@A1@(L, D_@A2@);
    func_@A4@(self, tmp);
    return 0;
}
