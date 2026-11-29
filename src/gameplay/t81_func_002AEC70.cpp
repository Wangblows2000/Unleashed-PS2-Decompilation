#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct M { u8 b[0x40]; M(const M&); };
struct O { u8 p0[0x60]; V pos; M mtx; };
extern "C" M func_001F8A30(const M& m);
extern "C" V func_001F9C80(const M& m);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" V func_001F93C0(V v);
extern "C" M func_001FA2C0(s32 a);
extern "C" V func_001DA790(const M& m, const V& v);
extern "C" f32 func_001F96E0(const V& a, const V& b);
extern "C" bool func_002AEC70(O* o, const V& p, f32 t) {
    V fwd = func_001F9C80(func_001F8A30(o->mtx));
    V dir = func_001F93C0(V(func_000ED2F0(p, o->pos)));
    M r = func_001FA2C0((s32)(182.04445f * (t / 2.0f)));
    V v = func_001DA790(r, fwd);
    return func_001F96E0(fwd, dir) >= func_001F96E0(fwd, v);
}
