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
struct H { s32 v; };
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" s32 func_001ECFA0(s32);
extern "C" void func_00201E80(H*, s32);
extern "C" s32 func_00201E90(H*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, s32);
extern "C" C_0084A2C0 func_000DB420(void*, C_0084A2C0*);
extern s32 D_00872F48;
extern s32 D_00872FAC;
struct Obj { char pad[0xAE0]; char fAE0[0x10]; };
extern "C" s32 func_0037EAF0(Obj* o, const C_0084A2C0* in) {
    H h;
    C_0084A2C0 a;
    C_0084A2C0 b;
    C_0084A2C0 c(*in);
    c.y += 0.5f;
    C_0084A2C0 d = func_000ED300(c, C_0084A2C0(0.0f, -5.0f, 0.0f));
    func_00201E80(&h, func_001ECFA0(D_00872F48));
    if (func_00201E90(&h, &a, &b, &c, &d, D_00872FAC)) {
        func_000DB420(o->fAE0, &a);
    } else {
        return 0;
    }
    return 1;
}
