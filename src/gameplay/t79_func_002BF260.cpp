#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct M { char b[0x40]; };
struct V { f32 x, y, z; };
struct S {
    char pad0[0x130];
    V a;
    char pad1[0x150 - 0x13C];
    V pos;
    char pad2[0x160 - 0x15C];
    V vel;
    f32 f16C;
    f32 hi;
    f32 lo;
    s32 i178;
    s32 i17C;
};
extern "C" M func_001F8A30(void* p);
extern "C" C_0084A2C0 func_002BEEC0(S* s, const M& m, s32 t);
extern "C" C_0084A2C0 func_000DB420(void* p, const C_0084A2C0& v);
extern "C" V* func_002BF260(S* s, s32 n, f32 a, f32 b) {
    s->pos.y += a;
    s->i178 = s->i17C + (s32)(n * b);
    func_000DB420(&s->vel, func_002BEEC0(s, func_001F8A30((char*)s + 0x140), s->i178));
    f32 v = 0.39999998f + s->lo;
    if (s->pos.y < v) {
        s->pos.y = v;
    } else {
        v = -1.1999999f + s->hi;
        if (s->pos.y > v) s->pos.y = v;
    }
    V* p = &s->pos;
    s->pos.x = s->a.x + 0.39999998f * s->vel.x;
    s->pos.z = s->a.z + 0.39999998f * s->vel.z;
    return p;
}
