// Family template (-O0): Squirrel-glue style binding: a guard object {func_@A0@(L), L} lives on the stack (its address is
// taken, so it stays in memory); x = func_@A2@(func_@A1@()) (u8 result widened to u32); func_@A3@(guard.L, (u8)x);
// returns 1. First argument unused. Real names unknown (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* L);
extern "C" void* func_@A1@();
extern "C" u8 func_@A2@(void* c);
extern "C" void func_@A3@(void* L, u8 v);
struct W20LuaGuard_@SELF@ {
    void* v;
    void* L;
    W20LuaGuard_@SELF@(void* l) : v(func_@A0@(l)), L(l) {}
};
extern "C" int func_@SELF@(void* unused, void* L) {
    W20LuaGuard_@SELF@ g(L);
    u32 x = func_@A2@(func_@A1@());
    func_@A3@(g.L, x);
    return 1;
}
