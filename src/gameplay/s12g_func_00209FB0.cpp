#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct S { char pad[0x68]; s32 f68; f32 f6C; u8 f70; };
extern "C" void* func_00164070(S* s);
extern "C" void func_00185AB0(void* o, f32 v);
extern "C" V func_0016E680(void* o);
extern "C" V func_0016E610(void* o);
extern "C" V func_0016DE60(void* o);
extern "C" V func_0018F4A0(void* o);
extern "C" V func_0016FF70(const V& a);
extern "C" V func_000DB420(const V& a, const V& b);
extern "C" V func_0016F6D0(const V& a, f32 s);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" V func_001F93C0(const V& a);
extern "C" f32 func_001F93A0(const V& a);
extern "C" f32 func_001F9300(const V& a, const V& b);
extern "C" f32 func_0067AFC8(f32 a);
extern "C" void func_00183320(void* o, const V& a);
extern "C" void func_001859B0(void* o, const V& a);
extern "C" void func_001856D0(void* o, int n);
extern "C" f32 fabsf(f32);
extern "C" void func_00209FB0(S* s) {
    void* o = func_00164070(s);
    func_00185AB0(o, -1.0f);
    V v;
    if (s->f70) {
        func_000DB420(v, func_0016FF70(func_0016E680(o)));
        func_00183320(o, func_0016F6D0(v, s->f6C));
        s->f68 = 2;
        func_001859B0(o, func_0016FF70(v));
    } else {
        V a = func_0016DE60(o);
        V b = func_0018F4A0(o);
        b.y = 0.0f;
        a.y = 0.0f;
        if (func_001F93A0(func_000ED2F0(a, b)) < 0.1f) {
            func_000DB420(v, func_0016FF70(func_0016E680(o)));
            func_00183320(o, func_0016F6D0(v, s->f6C));
            s->f68 = 2;
            func_001859B0(o, func_0016FF70(v));
        } else {
            func_000DB420(v, func_001F93C0(func_000ED2F0(a, b)));
            V c = func_0016E680(o);
            V d = func_0016E610(o);
            v.y = 0.0f;
            d.y = 0.0f;
            c.y = 0.0f;
            func_000DB420(v, func_001F93C0(v));
            f32 x = func_001F9300(func_001F93C0(c), v);
            f32 z = func_001F9300(func_001F93C0(d), v);
            f32 k = func_0067AFC8(0.785398f);
            if (!(fabsf(x) < k)) {
                if (x < 0.0f) s->f68 = 1; else s->f68 = 2;
            } else if (!(fabsf(z) < k)) {
                if (z < 0.0f) s->f68 = 3; else s->f68 = 4;
            } else {
                func_000DB420(v, func_0016FF70(func_0016E680(o)));
                s->f68 = 1;
            }
            func_00183320(o, func_0016F6D0(v, s->f6C));
            func_001859B0(o, func_0016E680(o));
        }
    }
    func_001856D0(o, 5);
    func_001856D0(o, 0x15);
}
