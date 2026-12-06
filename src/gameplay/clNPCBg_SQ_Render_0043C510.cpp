#include "common.h"
// -O0. Squirrel-glue binding (TENTATIVE): guard{func_00119AD0(L), L}; needs 2 args; arg 2 fetched through
// sq_getinstanceup_Wrapper6/func_00224C90, converted by func_002E2A80 and passed to func_0043B1C0(self, ...).
extern "C" int func_00119AD0(void* L);
extern "C" int sq_throwerror(void* L, void* s);
extern "C" int sq_getinstanceup_Wrapper6(void* L, int n);
extern "C" void* func_00224C90(void* L, int n);
extern "C" void* func_002E2A80(void* o);
extern "C" void func_0043B1C0(void* self, void* v);
extern "C" char D_007FA280[];
struct T85G_0043C510 {
    int v;
    void* L;
    T85G_0043C510(void* l) : v(func_00119AD0(l)), L(l) {}
};
struct Z {};
inline void set(void*& o, void* p, Z) { void* q = p; o = q; }
inline bool get(void* L, void*& o, Z) {
    if (sq_getinstanceup_Wrapper6(L, 2)) {
        set(o, func_00224C90(L, 2), Z());
        return true;
    }
    return false;
}
extern "C" int clNPCBg_SQ_Render(void* self, void* L) {
    void* o;
    T85G_0043C510 g(L);
    int t = g.v;
    if (t != 2) return sq_throwerror(g.L, D_007FA280);
    if (!get(L, o, Z())) return sq_throwerror(g.L, D_007FA280);
    func_0043B1C0(self, func_002E2A80(o));
    return 0;
}
/* clNPCBg_SQ_Render was func_0043C510 (address 0x0043C510); evidence: analysis/naming/names.csv */
