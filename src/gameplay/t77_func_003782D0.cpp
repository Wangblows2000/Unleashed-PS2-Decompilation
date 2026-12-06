#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" void Vec3_Normalize(C_0084A2C0*);
extern "C" C_0084A2C0 func_001F9310(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_003782D0(void* self, const C_0084A2C0& p, const C_0084A2C0& q) {
    C_0084A2C0 a = func_001F93C0(p);
    C_0084A2C0 b = func_001F93C0(q);
    b.y = 0.0f;
    a.y = 0.0f;
    Vec3_Normalize(&a);
    Vec3_Normalize(&b);
    C_0084A2C0 c = func_001F93C0(func_001F9310(a, b));
    func_000DB420(&c, func_001F93C0(func_001F9310(c, a)));
    return c;
}
