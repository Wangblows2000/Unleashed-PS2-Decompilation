// -O0. Squirrel-glue binding with five arguments: reads one integer and three more values, calls func_0043D130 on the func_0043CDC0 instance and pushes the byte result.
// Names unknown.
#include "common.h"
extern "C" int func_00119AD0(void* L);
extern "C" int sq_throwerror(void* L, void* s);
extern "C" int func_0030A6E0(void* out, void* L, int n);
extern "C" int func_0030A710(void* out, void* L, int n);
extern "C" void* func_0043CDC0();
extern "C" u8 func_0043D130(void* o, int a, int b, int c, int d);
extern "C" void func_00116D20(void* L, int v);
extern "C" char D_007FA1C0[];
struct G {
    int v;
    void* L;
    G(void* l) : v(func_00119AD0(l)), L(l) {}
};
extern "C" int clNPCTalk_SqLoadTalkPack(void* unused, void* L) {
    u8 r;
    int a, b, c, d;
    G g(L);
    int t = g.v;
    if (t != 5) return sq_throwerror(g.L, D_007FA1C0);
    if (!func_0030A6E0(&a, L, 2)) return sq_throwerror(g.L, D_007FA1C0);
    if (!func_0030A710(&b, L, 3)) return sq_throwerror(g.L, D_007FA1C0);
    if (!func_0030A710(&c, L, 4)) return sq_throwerror(g.L, D_007FA1C0);
    if (!func_0030A710(&d, L, 5)) return sq_throwerror(g.L, D_007FA1C0);
    r = func_0043D130(func_0043CDC0(), a, b, c, d);
    func_00116D20(g.L, r);
    return 1;
}
/* clNPCTalk_SqLoadTalkPack was func_0043A020 (address 0x0043A020); evidence: analysis/naming/names.csv */
