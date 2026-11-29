#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct S { char p0[4]; f32 f4; char p8[8]; V v10; V v20; V v30; f32 f40; };
extern "C" int func_00680488();
extern "C" V func_001FA620(void* p, const V& v);
extern "C" V func_000DB420(V* d, const V& s);
extern "C" V func_001F9D00(void* p);
extern "C" V func_001F9CF0(void* p);
extern "C" V func_0016F6D0(const V& v, f32 s);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" V func_001F93C0(const V& a);
extern "C" f32 func_001F93A0(V* a);
extern "C" void func_003257B0(S* self, void* p) {
    V r;
    V q;
    r.x = 0.1f * (f32)(func_00680488() % 12 - 6);
    r.y = 0.1f * (f32)(func_00680488() % 12 - 6);
    r.z = 0.1f * (f32)(func_00680488() % 12 - 6);
    func_000DB420(&r, func_001FA620(p, r));
    func_000DB420(&q, func_000ED300(func_000ED300(func_001F9D00(p), func_0016F6D0(func_001F9CF0(p), self->f4)), r));
    func_000DB420(&self->v10, func_001F9D00(p));
    func_000DB420(&self->v20, self->v10);
    func_000DB420(&self->v30, func_0016F6D0(func_001F93C0(func_000ED2F0(q, self->v10)), 0.05f * (f32)(func_00680488() % 5 + 1)));
    if (func_001F93A0(&self->v30) <= 0.0f) {
        func_000DB420(&self->v30, func_0016F6D0(func_001F9CF0(p), 0.1f));
    }
    self->f40 = 0.001f;
}
