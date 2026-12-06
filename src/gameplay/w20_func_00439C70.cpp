#include "common.h"
// -O0. Squirrel-glue binding (TENTATIVE names): guard{func_00119AD0(L), L}; on v != 1 report error with string
// D_007FA190; otherwise func_00116CB0(L, func_00324B20(4) != 0).
extern "C" int func_00119AD0(void* L);
extern "C" int sq_throwerror(void* L, void* s);
extern "C" void func_00116CB0(void* L, int n);
extern "C" int func_00324B20(int n);
extern "C" char D_007FA190[];
struct W20LuaGuard_00439C70 {
    int v;
    void* L;
    W20LuaGuard_00439C70(void* l) : v(func_00119AD0(l)), L(l) {}
};
extern "C" int func_00439C70(void* unused, void* L) {
    W20LuaGuard_00439C70 g(L);
    int t = g.v;
    if (t != 1) return sq_throwerror(g.L, D_007FA190);
    if (func_00324B20(4)) { func_00116CB0(g.L, 1); return 1; }
    func_00116CB0(g.L, 0);
    return 1;
}
