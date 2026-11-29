#include "common.h"
extern "C" f32 fabsf(f32);
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
struct M64 { f32 m[16]; M64(); M64(const M64&); };
struct Q { f32 x, y, z, w; Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
class UnkVirt_004406F0 { public:
    virtual void v0(); virtual u32 v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual void v12(u32, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*);
};
extern "C" void* func_00170A40(void*);
extern "C" C_0084A2C0 func_00184270(void*);
extern "C" f32 func_0067AFC8(f32);
extern "C" f32 func_001F9300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" M64 func_001FA0F0(void*);
extern "C" C_0084A2C0 func_00183720(void*);
extern "C" C_0084A2C0 func_001FA620(const void*, const C_0084A2C0&);
extern "C" const Q& func_001841A0(void*);
extern "C" C_0084A2C0 func_001835D0(void*);
extern "C" Q func_001F90B0(const C_0084A2C0&, const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F8830(Q*, const Q&);
extern "C" void func_00183320(void*, C_0084A2C0*);
extern "C" void func_001841B0(void*, Q*, int);
extern "C" void func_004406F0(char* self, UnkVirt_004406F0* src, void* mt) {
    void* o = func_00170A40(self);
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    src->v12(src->v1() >> 1, &a, &b, &c);
    bool r = func_001F9300(func_00184270(o), c) > fabsf(func_0067AFC8(0.52359867f));
    if (r) {
        M64 m = func_001FA0F0(mt);
        C_0084A2C0 p = func_00183720(o);
        C_0084A2C0 p1 = func_001FA620(self + 0x60, p);
        C_0084A2C0 p2 = func_001FA620(&m, p1);
        Q q = func_001841A0(o);
        func_001F8830(&q, func_001F90B0(p, p2, func_001835D0(o)));
        func_00183320(o, &p2);
        func_001841B0(o, &q, 1);
    }
}
