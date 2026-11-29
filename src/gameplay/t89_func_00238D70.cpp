#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
    void func_001F92E0(const C_0084A2C0& b);
};
struct Obj { char pad[8]; void* f8; };
extern C_0084A2C0 D_007C2DD0;
extern "C" void func_00229910(void*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*);
extern "C" void func_00238F00(Obj*, C_0084A2C0*);
extern "C" void func_00238F60(Obj*, C_0084A2C0*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
C_0084A2C0 func_00238D70(Obj* o, f32* w) {
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c;
    func_00229910(o->f8, &c, &a, &b);
    func_00238F00(o, &a);
    func_00238F00(o, &b);
    func_00238F60(o, &c);
    C_0084A2C0 r(D_007C2DD0);
    r.func_001F92E0(func_0016F6D0(b, w[0]));
    r.func_001F92E0(func_0016F6D0(a, w[1]));
    return r;
}
