#include "common.h"
class C_0084A2C0;
typedef C_0084A2C0 V;
extern "C" void func_001F9760(V*, const V*);
extern "C" void func_001F94C0(V*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {} };
struct F3 { f32 x, y, z; };
struct Out { f32 f0; f32 f4; F3 a; F3 e; F3 c; };
extern "C" V func_000ED2F0(const V&, const V&);
extern "C" f32 Vec3_Normalize(V&);
extern "C" f32 func_001F9300(const V&, const V&);
extern "C" V func_001DA7A0(const V&, const V&);
extern "C" V func_000DB420(V&, const V&);
extern "C" V func_0016F6E0(f32, const V&);
extern "C" void func_001F92F0(V&, const V&);
extern "C" f32 func_001F93A0(const V&);
extern "C" V func_001F9310(const V&, const V&);
extern "C" f32 fabsf(f32);
extern "C" void func_00226180(Out* out, const V* pa, const V* pb, int unused, f32 f, f32* acc, int flag, V* c, V* d) {
    V A(*pa);
    V B(*pb);
    V C = func_000ED2F0(B, A);
    f32 len = Vec3_Normalize(C);
    V D;
    if (fabsf(func_001F9300(C, *d)) < 0.98f) {
        func_000DB420(D, func_001DA7A0(C, *d));
        func_001F92F0(D, func_0016F6E0(func_001F9300(V(0.0f, 1.0f, 0.0f), D), V(0.0f, 1.0f, 0.0f)));
        Vec3_Normalize(D);
    } else {
        bool s = fabsf(func_001F9300(C, V(0.0f, 1.0f, 0.0f))) < 0.98f;
        if (s) func_000DB420(D, func_001DA7A0(C, V(0.0f, 1.0f, 0.0f)));
        else func_000DB420(D, func_001DA7A0(C, V(1.0f, 0.0f, 0.0f)));
    }
    V E = func_001DA7A0(D, C);
    Vec3_Normalize(E);
    func_000DB420(*d, E);
    if (flag) {
        A.y = 0.0f;
        func_000DB420(C, func_000ED2F0(B, A));
        C.y = 0.0f;
        if (func_001F93A0(C) < 0.01f) {
            func_000DB420(C, *c);
            len = 0.0f;
        } else {
            len = Vec3_Normalize(C);
            func_000DB420(*c, C);
        }
        if (fabsf(func_001F9300(C, E)) < 0.98f) {
            func_000DB420(D, func_001DA7A0(C, E));
            func_001F92F0(D, func_0016F6E0(func_001F9300(V(0.0f, 1.0f, 0.0f), D), V(0.0f, 1.0f, 0.0f)));
            Vec3_Normalize(D);
            func_000DB420(E, func_001F9310(D, C));
            Vec3_Normalize(E);
        } else {
            func_000DB420(E, func_001DA7A0(C, D));
            Vec3_Normalize(E);
        }
    }
    out->f0 = *acc;
    out->f4 = f;
    out->a.x = A.x; out->a.y = A.y; out->a.z = A.z;
    out->c.x = C.x; out->c.y = C.y; out->c.z = C.z;
    out->e.x = E.x; out->e.y = E.y; out->e.z = E.z;
    *acc += len;
}
