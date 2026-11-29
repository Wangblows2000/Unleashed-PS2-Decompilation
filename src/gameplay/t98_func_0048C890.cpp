#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct M {
    f32 m[16];
    M& operator=(const M& o) { func_001FA490(this, &o); return *this; }
};
extern "C" V D_007C2DD0;
struct S {
    char pad0[0x240]; M m240; char pad280[0x6C]; s32 x2EC; char pad2F0[0x40]; M m330;
    f32 f370; f32 f374; char pad378[0x8C]; f32 f404; f32 f408; f32 f40C; f32 f410; f32 f414; f32 f418;
};
extern "C" void func_001F9D70(M*, const V&);
extern "C" V func_001F9C80(const M&);
extern "C" void func_0048C890(S* s, M* out) {
    if (s->f370 >= s->f374) {
        *out = s->m330;
        s->x2EC = -1;
        return;
    }
    V v = D_007C2DD0;
    {
        f32 mx = s->f404;
        f32 n = (s->f40C += s->f414);
        if (n > mx) {
            s->f40C = mx;
            s->f414 *= -1.0f;
        } else if (n < -mx) {
            s->f40C = -mx;
            s->f414 *= -1.0f;
        }
    }
    {
        f32 mx = s->f408;
        f32 n = (s->f410 += s->f418);
        if (n > mx) {
            s->f410 = mx;
            s->f418 *= -1.0f;
        } else if (n < -mx) {
            s->f410 = -mx;
            s->f418 *= -1.0f;
        }
    }
    v.y = s->f40C;
    v.z = s->f410;
    *out = s->m240;
    func_001F9D70(out, v);
    func_001F9C80(*out);
}
