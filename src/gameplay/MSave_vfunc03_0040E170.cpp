// call, v3(float), counter++, call
// Names unknown.
#include "common.h"
struct Qa { u8 pad[0x1C]; };
struct Q : Qa { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f); };
struct R { u8 pad[0x24]; int cnt; };
extern "C" Q* func_000E5920();
extern "C" R* func_000E65B0(void* p);
extern "C" void func_0040E1D0(void* o);
extern "C" void func_0040E250(void* o);
extern f32 D_008709A8;
extern u32 D_00872C0C;
extern "C" void MSave_vfunc03(void* o) {
    func_0040E1D0(o);
    func_000E5920()->v3(D_008709A8);
    func_000E65B0(&D_00872C0C)->cnt++;
    func_0040E250(o);
}
/* MSave_vfunc03 was func_0040E170 (address 0x0040E170); evidence: analysis/naming/names.csv */
