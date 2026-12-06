// Family template (-O0): as w20_o0_lua_getc_u8_set but x = func_@A2@(func_@A1@()) is a pointer-sized value passed to
// func_@A3@(guard.L, x). Returns 1. Real names unknown (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void* L);
extern "C" void* func_@A1@();
extern "C" void* func_@A2@(void* c);
extern "C" void func_@A3@(void* L, void* v);
struct W20LuaGuard_@SELF@ {
    void* v;
    void* L;
    W20LuaGuard_@SELF@(void* l) : v(func_@A0@(l)), L(l) {}
};
extern "C" int func_@SELF@(void* unused, void* L) {
    W20LuaGuard_@SELF@ g(L);
    void* x = func_@A2@(func_@A1@());
    func_@A3@(g.L, x);
    return 1;
}
