#include "common.h"
struct Q4 { f32 x, y, z, w; Q4() {} Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} Q4& operator=(const Q4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
extern "C" char* func_00164070();
extern "C" C_0084A2C0 func_001FA590(const void* m, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000ED2F0(const void* a, const void* b);
extern "C" void Vec3_Normalize(C_0084A2C0* v);
extern "C" Q4 func_001F8BE0(const C_0084A2C0& a, const C_0084A2C0* b);
extern "C" void func_001F9E80(void* m, Q4* q);
extern "C" void func_004A68D0() {
    char* s = func_00164070();
    C_0084A2C0 v(0.0f, 0.0f, *(f32*)(s + 0x9FC));
    func_000DB420(v, func_001FA590(s + 0xAB0, v));
    func_000DB420(*(C_0084A2C0*)(s + 0xAA0), func_000ED2F0(&v, s + 0x520));
    Vec3_Normalize((C_0084A2C0*)(s + 0xAA0));
    C_0084A2C0 w;
    C_0084A2C0 b(0.0f, 1.0f, 0.0f);
    C_0084A2C0 u;
    func_000DB420(w, func_000ED2F0(s + 0x520, &v));
    Q4 q;
    q = func_001F8BE0(b, &w);
    func_001F9E80(s + 0xAF0, &q);
}
