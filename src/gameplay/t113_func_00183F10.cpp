#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct M { f32 m[16]; M(const M& o); };
struct Q { f32 q[4]; };
struct S { u8 pad[0x130]; u8 m130[0x190 - 0x130]; u8 v190[0x10]; u8 v1A0[0x10]; u8 pad1B0[0x464 - 0x1B0]; u8 b464; u8 b465; };
extern f32 D_0087008C;
extern "C" {
V func_00182E90(S* s, const void* p);
f32 func_001F93A0(const V* v);
V func_001F93C0(const V* v);
Q func_0016DF10(S* s);
M func_001FA1B0(const Q* q);
V func_001FA620(const M* m, const V* v);
V func_000DB420(void* d, const V* s);
void Vec3_Normalize(V* v);
V func_00182EA0(S* s, const V* v);
V func_0016F6D0(const V* v, f32 f);
}
extern "C" void func_00183F10(S* self) {
    V a = func_00182E90(self, self->m130);
    V b(0.0f, a.y, 0.0f);
    a.y = 0.0f;
    f32 la = func_001F93A0(&a);
    f32 lb = func_001F93A0(&b);
    V na = func_001F93C0(&a);
    V nb = func_001F93C0(&b);
    if (la < D_0087008C) {
        M inv = func_001FA1B0(&func_0016DF10(self));
        V fwd(0.0f, 0.0f, 1.0f);
        func_000DB420(&na, &func_001FA620(&inv, &fwd));
        func_000DB420(&na, &func_00182E90(self, &na));
        na.y = 0.0f;
        Vec3_Normalize(&na);
    }
    if (lb < D_0087008C) {
        nb.x = 0.0f;
        nb.y = 1.0f;
        nb.z = 0.0f;
    }
    V pa = func_00182EA0(self, &na);
    V pb = func_00182EA0(self, &nb);
    func_000DB420(self->v190, &func_0016F6D0(&pa, la));
    func_000DB420(self->v1A0, &func_0016F6D0(&pb, lb));
    self->b464 = 0;
    self->b465 = 0;
}
