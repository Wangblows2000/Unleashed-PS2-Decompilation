#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_00517E30(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const char* p) { func_00517E30(this, p); }
    virtual ~C_0084A2C0() {}
};
struct M { f32 m[16]; M() {} M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
struct Obj { char p[0x14C]; char f14C[4]; };
struct In { Obj* f0; };
struct Hd { In* f0; };
struct S { char p0[0x80]; M f80; char pC0[0x7A0]; char f860[4]; };
extern Hd* D_00872D68;
extern "C" char D_007C8540[];
extern "C" s32 func_00260250(void*, const char*);
extern "C" void func_00260890(void*, M*, s32);
extern "C" C_0084A2C0 func_001F9D00(const M&);
extern "C" C_0084A2C0 func_001DA790(const M&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void Vec3_Normalize(C_0084A2C0*);
extern "C" M func_001FA3D0(f32, f32, f32);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" M func_001FA410(const C_0084A2C0&);
extern "C" M func_001FA500(const M&, const M&);
static inline Obj* cur() { In* i = D_00872D68->f0; return i ? i->f0 : 0; }
extern "C" void func_00253450(void* unused, S* s, M* out) {
    C_0084A2C0 a(cur()->f14C);
    M m;
    C_0084A2C0 b;
    C_0084A2C0 c;
    func_00260890(s->f860, &m, func_00260250(s->f860, D_007C8540));
    func_000DB420(&b, func_001DA790(s->f80, func_001F9D00(m)));
    func_000DB420(&c, func_000ED2F0(a, b));
    Vec3_Normalize(&c);
    M sc = func_001FA3D0(2.0f, 2.0f, 2.0f);
    *out = func_001FA500(func_001FA410(func_000ED300(b, func_0016F6E0(c, 0.39999998f))), sc);
}
