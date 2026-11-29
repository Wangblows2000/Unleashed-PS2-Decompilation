#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 C;
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& o) : pi(o.pi) { if (pi) pi->use++; }
    ~SC() { if (pi) pi->release(); }
    SC& operator=(const SC& r) {
        CB* t = r.pi;
        if (t != pi) {
            if (t) t->use++;
            if (pi) pi->release();
            pi = t;
        }
        return *this;
    }
};
struct SP {
    void* px;
    SC pn;
    SP& operator=(const SP& r) { px = r.px; pn = r.pn; return *this; }
};
struct R {
    s32 f0;
    s32 f4;
    char p8[8];
    s32 f10;
    f32 f14, f18;
    char p1C[4];
    C c20;
    char p30[0x28];
};
struct S {
    char p0[0x5C];
    s32 f5C;
    f32 f60, f64;
    SP f68;
    u8 b70;
    char p71[3];
    f32 f74;
    char p78[8];
    C f80;
    f32 f90;
};
struct G { char p0[0xD0]; C vD0; };
extern "C" {
void* func_00164070(S* s);
R func_00266320(void* x);
C func_000DB420(C* d, const C& s);
SP func_001EDAF0(G* g, s32 n);
f32 func_00238B10(void* p, C* v, f32 f);
C func_003F2720(void* p, f32 f);
void func_00238560(void* p, C* v, f32 f);
C func_000ED2F0(const C& a, const C& b);
f32 func_0067B4B8(f32 a, f32 b);
extern G* D_00872F48;
static inline f32 ang(void* p, f32 f) {
    C a;
    func_00238560(p, &a, f);
    C b;
    func_00238560(p, &b, 10.0f + f);
    C d = func_000ED2F0(b, a);
    return 0.0054931640625f * (f32)(s32)(10430.381f * func_0067B4B8(d.x, d.z));
}
void func_003F2A10(S* s) {
    R r = func_00266320(func_00164070(s));
    if (r.f4 == 0xE) {
        s->f5C = r.f10;
        s->f60 = r.f14;
        s->f64 = r.f18;
    } else {
        s->f5C = -1;
        s->f60 = 25.0f;
        s->f64 = 5.0f;
    }
    C v;
    func_000DB420(&v, D_00872F48->vD0);
    if (s->f5C >= 0) {
        s->f68 = func_001EDAF0(D_00872F48, s->f5C);
    }
    if (s->f68.px) s->b70 = 1;
    else s->b70 = 0;
    s->f74 = 0.0f;
    func_000DB420(&s->f80, C(0.0f, 0.0f, 0.0f));
    s->f90 = 0.0f;
    if (s->b70 == 1) {
        s->f74 = func_00238B10(s->f68.px, &v, 1.0f);
        func_000DB420(&s->f80, func_003F2720(s->f68.px, s->f74));
        void* p = s->f68.px;
        f32 f = s->f74;
        s->f90 = ang(p, f);
    }
}
}
