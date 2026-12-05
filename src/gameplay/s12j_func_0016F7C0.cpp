#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0* d, const C_0084A2C0* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct S {
    char pad[0x5C];
    u8 active;
    char pad5D[3];
    V a;   // 0x60
    V b;   // 0x70
    f32 t0, t1; // 0x80
    char pad88[8];
    V c;   // 0x90
    f32 range; // 0xA0
};
extern "C" void* func_00164070(S*);
extern "C" f32 func_001F93A0(const V*);
extern "C" int func_001856C0(void*, int);
extern "C" int func_00182E50(void*);
extern "C" void func_0016FC10(S*);
extern "C" V func_000DB420(V* d, const V* s);
extern "C" V func_001F93C0(const V&);
extern "C" f32 func_001F9300(const V&, const V&);
extern "C" f32 func_0067AFC8(f32);
extern "C" f32* func_0016EF40(void*);
extern "C" V func_001F9510(const V&, const V&, f32);
extern "C" V func_0016F6D0(const V&, f32);
extern "C" int func_0010D330(void*);
extern "C" V D_007C2DD0;
extern "C" char D_0087F7B0[];
extern "C" V func_0016F7C0(S* s, const V& v) {
    void* o = func_00164070(s);
    V res(v);
    f32 len = func_001F93A0(&v);
    if (len < s->range || func_001856C0(o, 0x14) || !func_00182E50(o)) {
        func_0016FC10(s);
    } else if (s->active) {
        func_000DB420(&s->a, &D_007C2DD0);
        func_000DB420(&s->b, &func_001F93C0(v));
        s->t0 = 0.0f;
        s->t1 = 0.0f;
        func_000DB420(&s->c, &D_007C2DD0);
        s->active = 0;
    } else {
        f32 d = func_001F9300(func_001F93C0(s->b), func_001F93C0(v));
        if (!(d < func_0067AFC8(0.21816611f))) {
            s->t0 = s->t0 - *func_0016EF40(o);
            if (!(s->t0 <= 0.0f)) {
                func_000DB420(&s->c, &func_001F9510(s->b, s->a, 1.0f - s->t1 / s->t0));
                func_000DB420(&res, &func_0016F6D0(s->c, len));
            } else {
                func_000DB420(&res, &func_0016F6D0(s->b, len));
            }
        } else {
            if (!(s->t0 <= 0.0f)) func_000DB420(&s->a, &s->c);
            else func_000DB420(&s->a, &s->b);
            func_000DB420(&s->b, &func_001F93C0(v));
            s->t0 = 0.1f;
            s->t1 = 0.1f;
            func_000DB420(&s->c, &func_001F9510(s->b, s->a, 1.0f - s->t1 / s->t0));
            func_000DB420(&res, &s->c);
        }
    }
    if (!(len < s->range)) {
        if (!func_0010D330(D_0087F7B0)) {
            V up(0.0f, 0.0f, 1.0f);
            f32 d = func_001F9300(func_001F93C0(up), func_001F93C0(v));
            if (!(d < func_0067AFC8(0.21816611f))) {
                func_000DB420(&res, &func_0016F6D0(up, len));
            }
        }
    }
    return res;
}
