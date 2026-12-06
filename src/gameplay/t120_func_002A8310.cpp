#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
extern f32 D_00873224;
extern "C" {
u8* func_00164070(void* self);
V func_0016E060(void* e);
f32 func_001F93A0(const V& v);
void func_001F94D0(V& v, f32 f);
V func_00182EA0(void* e, const V& v);
V func_000DB420(V* d, const V& s);
V func_0016E680(void* e);
f32 func_001F9300(const V& a, const V& b);
V func_0016F6E0(f32 f, const V& a);
V func_0016F6D0(const V& a, f32 f);
V func_000ED2F0(const V& a, const V& b);
V func_000ED300(const V& a, const V& b);
s32 func_00167510(u32 a, u32* out, f32* scale, s32 id);
f32 func_00167660(u32 a);
f32 func_00184230(void* e);
s32 func_001856C0(void* e, s32 n);
void Vec3_Normalize(V& v);
V func_00184270(void* e);
f32 func_001646F0(void* self);
void func_0016E840(void* e, const V& v);
}
static inline f32 atleast(f32 v, f32 m) { f32 r = m; if (m > v) return r; return v; }
extern "C" void func_002A8310(void* self) {
    u32 h;
    f32 scale;
    u8* e = func_00164070(self);
    V a = func_0016E060(e);
    V b(-a.x, 0.0f, a.y);
    func_001F94D0(b, func_001F93A0(b));
    func_000DB420(&b, func_00182EA0(e, b));
    V c = func_0016F6E0(func_001F9300(b, func_0016E680(e)), func_0016E680(e));
    V d = func_000ED2F0(b, c);
    f32 lim;
    if (func_00167510(*(u32*)(e + 0x114), &h, &scale, 0x10C)) {
        lim = scale * func_00167660(h);
    } else {
        lim = D_00873224;
    }
    if (func_00184230(e) < lim) {
        func_000DB420(&c, func_0016E680(e));
    } else {
        if (func_001856C0(e, 0x14)) Vec3_Normalize(b);
        func_000DB420(&c, func_0016F6E0(atleast(func_001F9300(c, func_00184270(e)), 0.25f), func_00184270(e)));
    }
    func_000DB420(&b, func_000ED300(c, d));
    func_0016E840(e, func_0016F6D0(b, func_001646F0(self)));
}
