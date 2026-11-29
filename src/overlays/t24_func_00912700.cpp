#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_008621F8() {}
};
struct Q912700 { f32 x, y, z, w; Q912700(const Q912700& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct M912700 { f32 m[16]; };
struct O912700 {
    u8 pad0[0x530];
    Q912700 unk530;
};
extern "C" f32 fabsf(f32);
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" M912700 func_001F8A30(void* a);
extern "C" C_008621F8 func_001F9C80(const M912700& m);
extern "C" Q912700 func_001F8AC0(const C_008621F8& axis, s32 ang);
extern "C" void func_001F8830(Q912700* a, const Q912700& b);
extern "C" void func_001F88E0(Q912700* a);
extern "C" void func_00278B80(O912700* self, Q912700* q);
inline s32 Yaw(const C_008621F8& v) { return (s32)(10430.378f * func_0067B4B8(-v.z, v.x)); }
extern "C" s32 func_00912700(O912700* self, C_008621F8 t, f32 speed) {
    s32 tgt = Yaw(t);
    C_008621F8 f = func_001F9C80(func_001F8A30(&self->unk530));
    s32 cur = Yaw(f);
    s32 lim = (s32)(182.04445f * speed);
    s32 d = (u16)(tgt - cur);
    if (d > 0x8000) {
        d -= 0x8000;
        d -= 0x8000;
        if (d < -lim) d = -lim;
    } else {
        if (d > lim) d = lim;
    }
    if (fabsf((f32)d) <= 36.0f) return 1;
    Q912700 q = self->unk530;
    func_001F8830(&q, func_001F8AC0(C_008621F8(0.0f, 1.0f, 0.0f), d));
    func_001F88E0(&q);
    func_00278B80(self, &q);
    return 0;
}
