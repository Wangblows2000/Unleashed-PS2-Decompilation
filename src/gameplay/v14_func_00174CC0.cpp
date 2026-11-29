#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" {
void* func_00170A40(void*);
void func_001699C0(void*, V*);
void func_00173A10(void*, f32);
f32 func_00174FF0(void*, s32);
V func_00183720(void*);
V func_0016E610(void*);
V func_0016E680(void*);
V func_00184270(void*);
f32 func_001F9300(const V&, const V&);
f32 func_0017F480(void*);
V func_0016F6D0(f32, const V&);
V func_0016F6E0(f32, const V&);
V func_00187430(void*, const V&);
V func_000DB420(const V&, const V&);
void func_001834F0(void*, f32, const V&);
f32 func_00184230(void*);
f32 func_001746C0(void*, f32);
void func_00170A50(void*, f32, f32, f32, f32, V*, s32);
s32 func_001856C0(void*, s32);
V func_001734B0(void*, V*, s32, f32, f32, f32);
f32 func_001866C0(void*);
}
extern f32 D_00870B44;
extern f32 D_008700EC;
extern f32 D_00870B2C;
extern "C" V D_007C2DD0;
static inline f32 mx0(f32 e) { return (0.0f > e) ? 0.0f : e; }
extern "C" void func_00174CC0(void* self, s32 k, f32 f) {
    void* s0 = func_00170A40(self);
    V c130;
    func_001699C0(self, &c130);
    func_00173A10(self, D_00870B44);
    f32 lim = func_00174FF0(self, k == 1);
    f32 d = func_001F9300(func_00183720(s0), func_0016E610(s0));
    if (d > 0.0f) {
        f32 q = d / func_0017F480(s0);
        d = -((q < lim) ? q : lim);
    } else {
        d = -d / func_0017F480(s0);
        d = (d < lim) ? d : lim;
    }
    {
        V c120 = func_0016F6D0(d, func_0016E610(s0));
        func_000DB420(c120, func_00187430(s0, c120));
        func_001834F0(s0, func_0017F480(s0), c120);
    }
    f32 g = func_001746C0(self, func_00184230(s0));
    f32 h = mx0(func_001F9300(func_00184270(s0), func_0016E680(s0)));
    func_00170A50(self, g, D_008700EC * D_00870B2C, g * h, func_0017F480(s0), &c130, 1);
    V c110 = D_007C2DD0;
    if (func_001856C0(s0, 0x14) == 0) {
        func_000DB420(c110, func_001734B0(self, &c130, k == 1 ? 1 : 0, f, 1.0f, 1.0f));
    } else {
        func_000DB420(c110, func_0016F6E0(func_001866C0(s0), func_0016E680(s0)));
    }
    func_001834F0(s0, func_0017F480(s0), c110);
}
