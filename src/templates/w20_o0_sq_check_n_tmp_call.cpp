// Family template (-O0): Squirrel-glue argument check (TENTATIVE names): guard{func_@A0@(L), L}; v != @N0@ -> return
// func_@A1@(L, D_@A2@); then func_@A3@(&tmp, L, @N0@) failing -> same error; returns 0 on success.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int func_@A0@(void* L);
extern "C" int func_@A1@(void* L, void* s);
extern "C" int func_@A3@(void* out, void* L, int n);
extern "C" char D_@A2@[];
struct W20LuaGuard_@SELF@ {
    int v;
    void* L;
    W20LuaGuard_@SELF@(void* l) : v(func_@A0@(l)), L(l) {}
};
extern "C" int func_@SELF@(void* unused, void* L) {
    int tmp[1];
    W20LuaGuard_@SELF@ g(L);
    int t = g.v;
    if (t != @N0@) return func_@A1@(g.L, D_@A2@);
    if (!func_@A3@(tmp, L, @N0@)) return func_@A1@(g.L, D_@A2@);
    return 0;
}
