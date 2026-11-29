#include "common.h"
extern "C" int func_001856C0(void*, int);
extern "C" void func_001F94C0(void*);
extern "C" int func_00167510(int, void*, void*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 D_00872F28;
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_001F93C0(C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(f32, const C_0084A2C0&);
extern "C" void func_001832D0(void*, C_0084A2C0&);
class Obj { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual f32 v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(f32, int, C_0084A2C0&, C_0084A2C0&, C_0084A2C0&); };
class B { public: virtual void v0(); char p0[0x114 - 4]; int h; char p1[0xDC8 - 0x118]; Obj* o; };
static inline f32 G(B* s, int id) {
    int a; f32 b;
    if (func_00167510(s->h, &a, &b, id)) return b * func_00167660(a);
    return D_00872F28;
}
extern "C" void func_001E3B50(B* s) {
    if (func_001856C0(s, 0x2A) || func_001856C0(s, 0x2B)) {
        if (s->o) {
            f32 f = s->o->v8();
            C_0084A2C0 a;
            C_0084A2C0 b;
            C_0084A2C0 c;
            s->o->v13(f, 0, a, b, c);
            f = G(s, 0x12F);
            C_0084A2C0 e = func_0016F6D0(f, func_001F93C0(c));
            func_001832D0(s, e);
        }
    }
}
