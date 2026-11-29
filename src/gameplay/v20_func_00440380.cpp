#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Quat { f32 v[4]; Quat(const Quat&); };
class UnkVirt_00440380 {
public:
    virtual void v0(); virtual u32 v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11();
    virtual void v12(u32, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*);
};
struct Body { char pad[0x114]; void* p114; };
struct Obj { char pad[0xA4]; f32 fA4; };
extern "C" f32 fabsf(f32);
extern "C" f32 D_008736BC;
extern "C" Body* func_00170A40();
extern "C" s32 func_001856C0(Body*, s32);
extern "C" C_0084A2C0 func_00184270(Body*);
extern "C" f32 func_00184230(Body*);
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" C_0084A2C0 func_0016E680(Body*);
extern "C" void func_001F9A20(f32*, f32);
extern "C" f32 func_0017F480(Body*);
extern "C" void func_001F9920(f32*, f32, f32, f32, f32, f32, f32);
extern "C" void func_001F97F0(f32*, f32, f32, f32);
extern "C" s32 func_001D8930(Body*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" f32 func_001F9300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" double func_00688688(f32);
extern "C" bool func_005395E0(double, double);
extern "C" void func_001859B0(Body*, C_0084A2C0*);
extern "C" Quat func_001F8B20(f32, const C_0084A2C0&);
extern "C" void func_001841B0(Body*, const Quat&, s32);
static inline f32 Get(void* p, s32 id) {
    s32 a; f32 b;
    if (func_00167510(p, &a, &b, id)) return b * func_00167660(a);
    return D_008736BC;
}
static inline f32 mn(f32 a, f32 b) { return (b < a) ? b : a; }
static inline f32 mx(f32 a, f32 b) { return (b > a) ? b : a; }
extern "C" void func_00440380(Obj* s, UnkVirt_00440380* o) {
    f32 ax, ay;
    Body* b = func_00170A40();
    C_0084A2C0 v0, v1, v2;
    o->v12(o->v1() >> 1, &v0, &v1, &v2);
    if (!func_001856C0(b, 0xC)) {
        C_0084A2C0 c = func_00184270(b);
        f32 cur = func_00184230(b);
        f32 lo = Get(b->p114, 0xA3);
        f32 hi = Get(b->p114, 0xA4);
        f32 u = mx(mn((cur - lo) / (hi - Get(b->p114, 0xA3)), 1.0f), 0.0f);
        ax = func_0067B4B8(v2.x, v2.z);
        C_0084A2C0 d = func_0016E680(b);
        ay = func_0067B4B8(d.x, d.z);
        func_001F9A20(&ax, ay);
        func_001F9920(&s->fA4, ay, ax, 0.5235987f, 6.283184f, 12.566368f, func_0017F480(b));
        f32 w = fabsf(s->fA4 * u);
        func_001F97F0(&ay, ax, w, func_0017F480(b));
        if (func_001D8930(b)) {
            if (func_005395E0(func_00688688(func_001F9300(func_001F93C0(v1), C_0084A2C0(0.0f, 1.0f, 0.0f))), 0.99)) {
                func_001859B0(b, &v2);
            } else {
                Quat q = func_001F8B20(ay, C_0084A2C0(0.0f, 1.0f, 0.0f));
            func_001841B0(b, q, 1);
            }
        } else {
            Quat q = func_001F8B20(ay, C_0084A2C0(0.0f, 1.0f, 0.0f));
            func_001841B0(b, q, 1);
        }
    }
}
