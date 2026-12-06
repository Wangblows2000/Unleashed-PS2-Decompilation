#include "common.h"
extern "C" void func_001F9760(void* a, const void* b);
extern "C" void func_001F94C0(void* a);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" void* func_00164070(void* self);
extern "C" V func_0016E060(void* o);
extern "C" V func_0016F7C0(void* self, V v);
extern "C" V func_000DB420(V* a, const V& b);
extern "C" s32 func_001856C0(void* o, s32 f);
extern "C" void func_001856E0(void* o, s32 f);
extern "C" f32 func_001F93B0(V* a);
extern "C" f32 func_001F93A0(V* a);
extern "C" void Vec3_Normalize(V* a);
extern "C" V func_0016E680(void* o);
extern "C" V func_00182EA0(void* o, const V& a);
extern "C" V func_0016F6F0(V* a, f32 s);
extern "C" f32 func_0016F710(void* self, f32 s);
extern "C" V func_0016F6E0(const V& a, f32 s);
extern "C" s32 func_00182E50(void* o);
extern "C" void func_00178640(void* p, s32 n);
extern "C" f32 func_001646F0(void* self);
extern "C" V func_0016F6D0(const V& a, f32 s);
extern "C" void func_0016E840(void* o, const V& a);
extern "C" s32 func_00192450(void* o);
extern "C" V func_001924A0(void* o);
extern "C" V func_001F93C0(const V& a);
extern "C" void func_0016F3B0(char* self) {
    V v = func_0016E060(func_00164070(self));
    V a(-v.x, 0.0f, v.y);
    char* o = (char*)func_00164070(self);
    func_000DB420(&a, func_0016F7C0(self, a));
    if (func_001856C0(o, 0x14)) {
        if (func_001F93B0(&a) < 0.01f) {
            func_000DB420(&a, func_0016E680(o));
        } else {
            Vec3_Normalize(&a);
            func_000DB420(&a, func_00182EA0(o, a));
        }
    } else {
        f32 len = func_001F93A0(&a);
        if (!(len <= *(f32*)(self + 0xA0))) {
            V d = func_0016F6F0(&a, len);
            f32 k = 1.1111112f;
            f32 r = func_0016F710(self, len * k);
            f32 s = (1.0f < r) ? 1.0f : r;
            func_000DB420(&a, func_0016F6E0(d, s));
            func_000DB420(&a, func_00182EA0(o, a));
        } else {
            func_001F94C0(&a);
        }
    }
    if (func_00182E50(o)) {
        if (func_001856C0(o, 0x42)) {
            func_000DB420(&a, func_0016E680(o));
            func_001856E0(o, 0x42);
            func_00178640(o + 0x120, 0x10);
        }
    }
    func_0016E840(o, func_0016F6D0(a, func_001646F0(self)));
    if (func_00192450(o)) {
        func_0016E840(o, func_0016F6D0(func_001F93C0(func_001924A0(o)), 0.2f));
    }
}
