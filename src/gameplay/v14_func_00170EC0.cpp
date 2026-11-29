#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct H { V p; V n; s32 id; };
struct O { char pad[0x114]; s32 f114; };
extern "C" {
O* func_00164070(void*);
void func_0016E550(O*);
s32 func_00167510(s32, s32*, f32*, s32);
f32 func_00167660(s32);
f32 func_00184230(O*);
V func_0016F6D0(f32, const V&);
V func_000ED300(const V&, const V&);
V func_0016E680(O*);
bool func_00182E80(O*, H*, const V&, const V&, s32);
s32 func_0018F6B0(O*, s32);
f32 func_0067AFC8(f32);
V func_001F93C0(const V&);
f32 func_001F9300(const V&, const V&);
s32 func_00186660(O*);
V func_000DB420(const V&, const V&);
void func_001F92E0(V*, const V&);
f32 fabsf(f32);
}
extern f32 D_00872E1C;
extern s32 D_00872FAC;
static inline f32 P(O* o, s32 id) {
    s32 a;
    f32 b;
    if (func_00167510(o->f114, &a, &b, id)) return b * func_00167660(a);
    return D_00872E1C;
}
extern "C" bool func_00170EC0(void* self, V* p4, const V* p3, const V* p2, const V* p1) {
    O* o = func_00164070(self);
    func_0016E550(o);
    f32 t = P(o, 0x1B);
    if (func_00184230(o) > t) {
        V c160 = func_000ED300(*p4, func_0016F6D0(0.1f, *p1));
        H h;
        if (func_00182E80(o, &h, c160, func_000ED300(c160, func_0016E680(o)), D_00872FAC)) {
            if (func_0018F6B0(o, h.id)) {
                V c120 = func_000ED300(*p4, func_0016F6D0(P(o, 0x1A), *p1));
                f32 lim = func_0067AFC8(P(o, 1));
                f32 c = fabsf(func_001F9300(func_001F93C0(func_0016E680(o)), func_001F93C0(h.p)));
            if (c > lim) {
                    if (!func_00182E80(o, &h, c120, func_000ED300(c120, func_0016E680(o)), D_00872FAC)) {
                        if (func_00186660(o)) {
                            func_000DB420(*p3, *p2);
                            func_001F92E0(p4, func_0016F6D0(P(o, 0x1A), *p1));
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}
