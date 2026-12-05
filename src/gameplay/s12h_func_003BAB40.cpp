#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct S {
    char pad0[0x18]; f32 f18; f32 f1C; f32 f20; f32 f24; f32 f28; char pad2c[4]; V v30; f32 f40; f32 f44;
};
struct A4 {
    f32 v[4];
    A4() { char* p = (char*)this; u32 n = 16; if (p) { do { *p++ = 0; n--; } while (n); } }
};
extern "C" const f32 D_00761AB4[4];
extern "C" const f32 D_00761AC4[4];
extern "C" const f32 D_00761AF0[4];
extern "C" u8 D_00871D10;
extern "C" u8 D_008734A8;
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" f32 func_001F93A0(const V& a);
extern "C" V func_001F93C0(const V& a);
extern "C" V func_0016F6D0(const V& a, f32 k);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" V func_000DB420(V* d, const V& s);
extern "C" void func_003BAB40(S* s, V* a, V* b, V* c, f32* out) {
    f32 dist = func_001F93A0(func_000ED2F0(*a, s->v30));
    f32 o = *out;
    A4 k;
    k.v[0] = dist;
    k.v[1] = D_00761AB4[1] * s->f44;
    k.v[2] = D_00761AB4[2] * s->f44;
    k.v[3] = D_00761AB4[3] * s->f44;
    A4 w;
    w.v[0] = o;
    w.v[1] = D_00761AC4[1];
    w.v[2] = D_00761AC4[2];
    w.v[3] = D_00761AC4[3];
    f32 t[4];
    t[0] = D_00761AF0[0];
    t[1] = D_00761AF0[1];
    t[2] = D_00761AF0[2];
    t[3] = D_00761AF0[3];
    f32 x = s->f18;
    s32 idx = 0;
    for (s32 i = 0; i < 3; i++) {
        if (t[i] <= x && x <= t[i + 1]) idx = i;
    }
    f32 sp;
    if (t[idx + 1] <= x) {
        sp = k.v[idx + 1];
    } else {
        f32 u = x - t[idx];
        sp = (1.0f - u) * k.v[idx] + u * k.v[idx + 1];
    }
    if (dist < sp) sp = dist;
    if (!D_00871D10) sp = dist;
    f32 wv;
    if (t[idx + 1] <= x) {
        wv = w.v[idx + 1];
    } else {
        f32 u = x - t[idx];
        wv = (1.0f - u) * w.v[idx] + u * w.v[idx + 1];
    }
    V np = func_000ED300(s->v30, func_0016F6D0(func_001F93C0(func_000ED2F0(*a, s->v30)), sp));
    if (D_00871D10 == 1) {
        func_000DB420(a, func_000ED300(func_0016F6D0(*a, 1.0f - s->f1C), func_0016F6D0(np, s->f1C)));
    }
    func_000DB420(b, func_000ED300(func_0016F6D0(*b, 1.0f - s->f20), func_0016F6D0(V(0.0f, 1.0f, 0.0f), s->f20)));
    func_000DB420(c, func_000ED300(func_0016F6D0(*c, 1.0f - s->f24), func_0016F6D0(s->v30, s->f24)));
    if (D_008734A8 == 1) {
        *out = *out * (1.0f - s->f28) + wv * s->f28;
    }
}
