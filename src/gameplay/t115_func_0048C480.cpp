#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 D_007C2DD0;
struct Path { char pad[0x3C4]; C_0084A2C0* pts; u32 n; char pad3CC[8]; f32 len; char pad3D8[0x18]; C_0084A2C0 m3F0; };
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& a, f32 f);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0& a, f32 f);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* d, const C_0084A2C0& s);
extern "C" f32 func_001F93A0(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_0048C480(Path* p, f32 t) {
    if (!p->pts) return D_007C2DD0;
    f32 len = p->len;
    if (t >= len) {
        t = t - len * (f32)(s32)(t / len);
    } else if (t < 0.0f) {
        t = t + len * (f32)((s32)(-t / len) + 1);
    }
    C_0084A2C0 r;
    for (u32 i = 0; i < p->n; i++) {
        u32 j = (i + 1) % p->n;
        f32 d = func_001F93A0(func_000ED2F0(p->pts[j], p->pts[i]));
        if (d > t) {
            func_000DB420(&r, func_000ED300(func_000ED300(func_0016F6F0(func_0016F6D0(func_000ED2F0(p->pts[j], p->pts[i]), t), d), p->pts[i]), p->m3F0));
            break;
        }
        t -= d;
    }
    return r;
}
