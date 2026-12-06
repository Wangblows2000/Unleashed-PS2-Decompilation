#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Mtx { char b[0x40]; };
extern "C" f32 D_0087146C;
extern "C" void* func_00168CE0(void* s);
extern "C" s32 func_001E2B40(void* t);
extern "C" void func_002A9590(void* s);
extern "C" f32 func_00168CF0(void* s);
extern "C" f32 func_0067B2A0(f32 x);
extern "C" Mtx func_001FA410(const C_0084A2C0& v);
extern "C" void func_0016EA50(void* t, const Mtx* m);
extern "C" s32 CSonicStatePluginWater_vfunc02(void* s) {
    void* t = func_00168CE0(s);
    if (func_001E2B40(t) != 2) return 0;
    func_002A9590(s);
    f32 a = func_0067B2A0(D_0087146C * func_00168CF0(s));
    const Mtx& m = func_001FA410(C_0084A2C0(0.0f, 0.2f * a - 0.2f, 0.0f));
    func_0016EA50(t, &m);
    return 1;
}
/* CSonicStatePluginWater_vfunc02 was func_002A9480 (address 0x002A9480); evidence: analysis/naming/names.csv */
