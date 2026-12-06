#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 Vec;
struct E { char pad[0x10]; Vec v; char pad2[0x20]; };
struct Arr { E* p; u32 n; };
extern "C" f32 fabsf(f32);
extern "C" Vec func_000ED300(const Vec& a, const Vec& b);
extern "C" Vec func_000ED2F0(const Vec& a, const Vec& b);
extern "C" Vec func_001DA790(void* m, const Vec& v);
extern "C" Vec func_0016F6D0(const Vec& v, f32 f);
extern "C" Vec func_001FA620(void* m, const Vec& v);
extern "C" Vec func_001DA7A0(const Vec& a, const Vec& b);
extern "C" Vec func_000DB420(Vec& d, const Vec& s);
extern "C" void Vec3_Normalize(Vec* v);
extern "C" void func_001F94F0(Vec* a, const Vec* b);
extern "C" f32 func_0067AFC8(f32 f);
extern "C" s32 func_00226D00(Arr* self, Arr* other, void* m) {
    Vec n;
    u32 i = 0;
    u32 j = 1;
    while (j < self->n) {
        E* pi = &self->p[i];
        E* qi = &other->p[i];
        E* pj = &self->p[j];
        E* qj = &other->p[j];
        Vec a = func_0016F6D0(func_001DA790(m, func_000ED300(pi->v, qi->v)), 0.5f);
        Vec b = func_0016F6D0(func_001DA790(m, func_000ED300(pj->v, qj->v)), 0.5f);
        Vec c = func_000ED2F0(b, a);
        Vec d = func_001FA620(m, func_000ED2F0(pj->v, qj->v));
        func_000DB420(n, func_001DA7A0(d, c));
        Vec3_Normalize(&n);
        if (i == 0) {
            Vec u(pi->v);
            Vec w(qi->v);
            func_001F94F0(&u, &w);
        }
        if (fabsf(n.y) < fabsf(func_0067AFC8(1.0471973419189453f))) {
            i++;
            j++;
        } else {
            if (n.y > 0.0f) return 1;
            return 0;
        }
    }
    return 0;
}
