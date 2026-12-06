#include "common.h"
extern "C" void func_00517E30(void*, const void*);
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const void* p) { func_00517E30(this, p); }
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    virtual ~C_0084A2C0() {} };
struct M64 { char b[64]; };
struct E { const char* name; f32 x, y, z; };
extern "C" E D_0075DF80[];
extern "C" int*** D_00872D68;
extern "C" int func_00260250(void*, const char*);
extern "C" void func_00260890(void*, M64*, int);
extern "C" M64 func_001FA500(void*, const M64&);
extern "C" C_0084A2C0 func_001DA790(const M64&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" f32 Vec3_Normalize(C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" M64 func_001FA410(const C_0084A2C0&);
extern "C" void func_001FA490(M64*, const M64&);
extern "C" void func_00253270(void* self, char* s, M64* out) {
    int** p = *D_00872D68;
    C_0084A2C0 o((char*)(p ? *p : 0) + 0x14C);
    M64 m;
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    int i = 0;
    char* s80 = s + 0x80;
    for (; i < 4; i++) {
        E* e = &D_0075DF80[i];
        func_00260890(s + 0x860, &m, func_00260250(s + 0x860, e->name));
        a.set(e->x, e->y, e->z);
        func_000DB420(&b, func_001DA790(func_001FA500(s80, m), a));
        func_000DB420(&c, func_000ED2F0(o, b));
        Vec3_Normalize(&c);
        func_001FA490(&out[i], func_001FA410(func_000ED300(b, func_0016F6E0(c, 0.39999998f))));
    }
}
