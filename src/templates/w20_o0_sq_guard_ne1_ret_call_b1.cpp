// Family template (-O0): Squirrel-glue style binding: guard {func_@A0@(L), L} on the stack; if (guard.v != 1) return
// func_@A1@(guard.L, D_@A3@); func_@A2@(guard.L, 1); return 1. First argument unused. Real names unknown (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int func_@A0@(void* L);
extern "C" int func_@A1@(void* L, void* s);
extern "C" void func_@A2@(void* L, int n);
extern "C" char D_@A3@[];
struct W20LuaGuard_@SELF@ {
    int v;
    void* L;
    W20LuaGuard_@SELF@(void* l) : v(func_@A0@(l)), L(l) {}
};
extern "C" int func_@SELF@(void* unused, void* L) {
    W20LuaGuard_@SELF@ g(L);
    int t = g.v;
    if (t != 1) return func_@A1@(g.L, D_@A3@);
    func_@A2@(g.L, 1);
    return 1;
}
