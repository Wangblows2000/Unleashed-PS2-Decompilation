#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0*, const C_0084A2C0*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() {
        if (--use == 0) {
            dispose();
            weak_release();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref_copy(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SPD {
    void* px;
    SC pn;
};
struct SPB {
    void* px;
    SC pn;
    SPB(const SPD& r) : px(r.px), pn(r.pn) {}
};
extern "C" C_0084A2C0 D_007C2DD0;
extern "C" char D_0082FCC0[];
struct X { char c; };
struct O { char pad0[0xB4]; s32 mB4; };
extern "C" X* func_00164070(O*);
extern "C" SPD func_00694C60(const C_0084A2C0&);
extern "C" void func_0016E8B0(X*, char*, s32, s32, SPB);
extern "C" C_0084A2C0 func_0016DE60(X*);
extern "C" f32 func_001F94F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_00188FA0(X*);
extern "C" C_0084A2C0 func_0016F6E0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_00694780(O* o, f32 t) {
    X* x = func_00164070(o);
    C_0084A2C0 target(D_007C2DD0);
    func_0016E8B0(x, D_0082FCC0, 0xCC, o->mB4, func_00694C60(target));
    f32 d = func_001F94F0(target, func_0016DE60(x)) / t;
    C_0084A2C0 r = func_0016F6F0(
        func_000ED2F0(func_000ED2F0(target, func_0016DE60(x)),
                      func_0016F6D0(func_0016F6D0(func_0016F6E0(func_00188FA0(x), 0.5f), d), d)),
        d);
    return r;
}
