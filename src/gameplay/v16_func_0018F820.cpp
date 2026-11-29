#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Hit { V p; V n; u8 extra[0x10]; };
struct S { u8 p0[0x478]; void* u478; };
extern "C" {
extern s32 D_00872FB0;
V func_00189010(S*);
V func_0016FF70(const V&);
V func_0016F6D0(const V&, f32);
V func_000ED300(const V&, const V&);
V func_000DB420(V*, const V&);
s32 func_00201EA0(void*, Hit*, const V&, const V&, s32);
s32 func_0018FB60(S*, Hit*);
f32 func_001F9300(const V*, const V*);
}
extern "C" s32 func_0018F820(S* s, f32* out, V* oa, V* ob, const V& pos) {
    V dir = func_00189010(s);
    Hit h;
    V c = func_000ED300(pos, func_0016F6D0(func_0016FF70(dir), 0.6f));
    V d = func_000ED300(pos, func_0016F6D0(dir, 15.0f));
    if (func_00201EA0(s->u478, &h, c, d, D_00872FB0) && func_0018FB60(s, &h)) {
        func_000DB420(oa, h.n);
        f32 t = -func_001F9300(&dir, &pos);
        *out = -func_001F9300(&dir, &h.n) - t;
        func_000DB420(ob, h.p);
        return 1;
    }
    func_000DB420(&c, func_000ED300(pos, func_0016F6D0(func_0016FF70(dir), 0.4f)));
    func_000DB420(&d, func_000ED300(pos, func_0016F6D0(func_0016FF70(dir), 10.0f)));
    if (func_00201EA0(s->u478, &h, c, d, D_00872FB0) && func_0018FB60(s, &h)) {
        func_000DB420(oa, h.n);
        f32 t = -func_001F9300(&dir, &pos);
        *out = -func_001F9300(&dir, &h.n) - t;
        func_000DB420(ob, func_0016FF70(h.p));
        return 1;
    }
    *out = 0.0f;
    return 0;
}
