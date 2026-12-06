#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Q { f32 x, y, z, w; };
struct M { f32 m[16]; };
extern "C" V func_000ED2F0(const V*, const V*);
extern "C" V func_000DB420(V*, const V*);
extern "C" void Vec3_Normalize(V*);
extern "C" V* func_001EF220(void*);
extern "C" V func_001F9310(const V*, const V*);
extern "C" f32 func_001F93B0(const V*);
extern "C" f32 func_001F9300(const V*, const V*);
extern "C" f32 func_0067B488(f32);
extern "C" f32 sqrtf(f32);
extern "C" Q func_001F8B20(const V*, f32);
extern "C" void func_001F8830(Q*, const Q*);
extern "C" void func_001F88E0(Q*);
extern "C" M func_001F8A30(const Q*);
extern "C" V func_001F9C80(const M*);
extern "C" Q func_001F8840(const Q*, const Q*);
extern "C" void func_0029FDC0(void*, Q*);
extern "C" Q D_007C2DC0;
struct S { char pad[0x10]; void* a; char pad2[0x10]; void* out; };
extern "C" void func_004ED670(S* s, V* from, V* to) {
    V p;
    V q;
    {
        V r;
        V t;
        func_000DB420(&p, &func_000ED2F0(to, from));
        Vec3_Normalize(&p);
        func_000DB420(&r, &func_000ED2F0(from, func_001EF220(s->a)));
        Vec3_Normalize(&r);
        func_000DB420(&t, &func_001F9310(&r, &p));
        Vec3_Normalize(&t);
        func_000DB420(&q, &func_001F9310(&p, &t));
        Vec3_Normalize(&q);
    }
    Q n;
    Q m = D_007C2DC0;
    V u(0.0f, 1.0f, 0.0f);
    V w(q);
    V z = func_001F9310(&u, &w);
    f32 l = func_001F93B0(&u);
    l = sqrtf(l * func_001F93B0(&w));
    f32 ang = func_0067B488(func_001F9300(&u, &w) / l);
    n = D_007C2DC0;
    func_001F8830(&n, &func_001F8B20(&z, ang));
    func_001F8830(&m, &n);
    func_001F88E0(&m);
    func_000DB420(&w, &func_001F9C80(&func_001F8A30(&m)));
    l = func_001F93B0(&w);
    l = sqrtf(l * func_001F93B0(&p));
    ang = func_0067B488(func_001F9300(&w, &p) / l);
    V y = func_001F9310(&w, &p);
    if (func_001F9300(&q, &y) < 0.0f) ang = -ang;
    n = D_007C2DC0;
    func_001F8830(&n, &func_001F8B20(&q, ang));
    m = func_001F8840(&n, &m);
    func_001F88E0(&m);
    func_0029FDC0(s->out, &m);
}
