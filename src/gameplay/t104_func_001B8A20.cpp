#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct Q { f32 x, y, z, w; Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct M { f32 m[16]; };
extern "C" f32 fabsf(f32);
extern "C" void* func_00164070(void* s);
extern "C" V func_001835D0(void* o);
extern "C" V func_001F93C0(const V& v);
extern "C" f32 func_001F9300(const V& a, const V& b);
extern "C" V func_00190210(void* o);
extern "C" V func_000DB420(V* d, const V& v);
extern "C" V func_0016F6D0(const V& v, f32 s);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" Q func_001F8BE0(const V& a, const V& b);
extern "C" M func_001FA1B0(const Q& q);
extern "C" V func_001FA620(const M& m, const V& v);
extern "C" V func_0016E610(void* o);
extern "C" f32 func_001B8A20(void* self, s32 flag, const V& a, const V& c, const V& up) {
    void* o = func_00164070(self);
    f32 sign = flag ? 1.0f : -1.0f;
    V n = func_001F93C0(func_001835D0(o));
    if (fabsf(func_001F9300(up, n)) > 0.98f) func_000DB420(&n, func_00190210(o));
    V p1 = func_000ED2F0(a, func_0016F6D0(up, func_001F9300(up, a)));
    V p2 = func_000ED2F0(n, func_0016F6D0(up, func_001F9300(up, n)));
    Q q = func_001F8BE0(p1, p2);
    V p4 = func_001FA620(func_001FA1B0(q), c);
    V t = func_0016E610(o);
    return sign * func_001F9300(p4, t);
}
