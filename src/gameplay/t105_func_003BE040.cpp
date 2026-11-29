#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0* p, const C_0084A2C0* o);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct M { f32 m[16]; };
struct Q { f32 x, y, z, w; };
extern "C" void* func_00170A40(void* o);
extern "C" V func_00190210(void* p);
extern "C" void* func_00184120(void* p);
extern "C" void func_001FA1B0(M* m, void* p);
extern "C" void func_001FA0E0(M* m);
extern "C" V func_001F93C0(const V& v);
extern "C" V func_001FA620(const M& m, const V& v);
extern "C" f32 func_0067AFC8(f32 f);
extern "C" f32 func_001F9300(const V& a, const V& b);
extern "C" V func_0016E610(void* p);
extern "C" V func_001835D0(void* p);
extern "C" Q func_001F8B20(const V& q, f32 f);
extern "C" void func_001F8A30(M* m, const Q& q);
extern "C" V func_000DB420(V& a, const V& b);
extern "C" V func_003BE040(void* o, const V& v, f32 f) {
    void* p = func_00170A40(o);
    V r(v);
    V up = func_00190210(p);
    M m;
    func_001FA1B0(&m, func_00184120(p));
    func_001FA0E0(&m);
    V w = func_001FA620(m, func_001F93C0(v));
    f32 c = func_0067AFC8(f);
    if (func_001F9300(up, w) < c) {
        bool pos = func_001F9300(func_001F93C0(func_0016E610(p)), w) >= 0.0f;
        if (pos) f = -f;
        V q = func_001835D0(p);
        M mb;
        func_001F8A30(&mb, func_001F8B20(q, f));
        func_000DB420(r, func_001FA620(mb, up));
    }
    return r;
}
