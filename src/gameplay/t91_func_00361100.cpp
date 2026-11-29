#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } C_0084A2C0(const C_0084A2C0& o); virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct T { s32 a; };
extern "C" void* D_00872F48;
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" V func_001F93C0(const V& a);
extern "C" f32 func_001F96E0(void* o, const V& v);
extern "C" void* func_001ECFA0(void* p);
extern "C" void func_00201E80(T* t, void* p);
extern "C" s32 func_00201E90(T* t, V* a, V* b, const V& p, const V& q, void* r);
inline s32 isFar(void* o, const V& d, f32 dist) {
    V n = func_001F93C0(d);
    if (func_001F96E0(o, n) >= dist) return 1;
    return 0;
}
extern "C" bool func_00361100(void* o, const V& p, const V& q, void* r, f32 dist) {
    T t;
    V d = func_000ED2F0(q, p);
    if (isFar(o, d, dist)) {
        func_00201E80(&t, func_001ECFA0(D_00872F48));
        V a;
        V b;
        if (func_00201E90(&t, &a, &b, p, q, r)) return false;
        return true;
    }
    return false;
}
