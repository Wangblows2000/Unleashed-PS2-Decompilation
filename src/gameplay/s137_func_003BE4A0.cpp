#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const void* s) { func_001F9760(this, s); } C_0084A2C0() {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
extern "C" {
void* func_00170A40(void*);
f32 func_00184230(void*);
f32 func_001866C0(void*);
f32 func_001F93A0(void*);
f32 func_001F93B0(void*);
V func_001F93C0(void*);
V func_00190210(void*);
V func_0016F6D0(V*, f32);
V func_000DB420(V*, V*);
V func_00173860(void*, f32, f32);
V func_00184270(void*);
V func_00183720(void*);
f32 func_00182EB0(void*);
}
extern "C" char D_007C2DD0[];
extern f32 D_008700B0, D_00870240;
extern "C" V func_003BE4A0(void* a1, int s2, V* s1, f32 f22, f32 f21, f32 f20) {
    void* s0 = func_00170A40(a1);
    V v130(D_007C2DD0);
    bool b = (f22 - func_00184230(s0)) >= 0.0f;
    if (s2 && b) {
        f20 = f21 * func_001866C0(s0);
        if (func_001F93A0(s1) > D_008700B0) {
            V v120 = func_001F93C0(s1);
            V v110 = func_0016F6D0(&v120, f20);
            V v100 = func_000DB420(&v130, &v110);
        } else {
            V vf0 = func_00190210(s0);
            V ve0 = func_0016F6D0(&vf0, f20);
            V vd0 = func_000DB420(&v130, &ve0);
        }
    } else {
        { V vc0 = func_00173860(a1, 0.0f, f20);
        V vb0 = func_000DB420(&v130, &vc0); }
        if (func_001F93B0(&v130) < D_00870240) {
            V va0 = func_00184270(s0);
            V v90 = func_00183720(s0);
            f32 f = func_00182EB0(s0);
            V v80 = func_0016F6D0(&va0, f * func_001F93B0(&v90));
            V v70 = func_000DB420(&v130, &v80);
        }
    }
    return V(&v130);
}
