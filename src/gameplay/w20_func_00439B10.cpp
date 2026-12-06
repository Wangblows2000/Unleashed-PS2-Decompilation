#include "common.h"
// -O0. Squirrel-glue binding (TENTATIVE names): guard{func_00119AD0(L), L}; on v != 1 report error with string
// D_007FA130; otherwise push boolean func_0036CE50(func_00364F90()) != 0. The result local is declared first
// (register order) and the boolean is written as a ternary (branch polarity).
extern "C" int func_00119AD0(void* L);
extern "C" int sq_throwerror(void* L, void* s);
extern "C" void func_00116CB0(void* L, int n);
extern "C" void* func_00364F90();
extern "C" int func_0036CE50(void* p);
extern "C" char D_007FA130[];
struct W20LuaGuard_00439B10 {
    int v;
    void* L;
    W20LuaGuard_00439B10(void* l) : v(func_00119AD0(l)), L(l) {}
};
extern "C" int func_00439B10(void* unused, void* L) {
    int c;
    W20LuaGuard_00439B10 g(L);
    int t = g.v;
    if (t != 1) return sq_throwerror(g.L, D_007FA130);
    c = func_0036CE50(func_00364F90()) == 0 ? 0 : 1;
    func_00116CB0(g.L, c);
    return 1;
}
