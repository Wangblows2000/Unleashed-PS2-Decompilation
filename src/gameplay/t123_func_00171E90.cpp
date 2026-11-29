#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Pair { C_0084A2C0 a, b; f32 w[4]; };
extern "C" int D_00872FAC;
extern "C" void* func_00164070(void* s);
extern "C" int func_0018FBD0(void* o, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* p, C_0084A2C0* q);
extern "C" void func_0018FCC0(void* o, C_0084A2C0* a, C_0084A2C0 b);
extern "C" void func_00178640(void* p, int n);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& a);
extern "C" C_0084A2C0 func_00189010(void* o);
extern "C" f32 func_001F9300(C_0084A2C0* a, C_0084A2C0* b);
extern "C" int func_0018F820(void* o, f32* t, C_0084A2C0* a, C_0084A2C0* b, C_0084A2C0* p);
extern "C" int func_001856C0(void* o, int n);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 s);
extern "C" int func_00182E80(void* o, Pair* r, C_0084A2C0* a, C_0084A2C0* b, int n);
extern "C" void func_0018A560(void* o);
extern "C" int func_00171E90(void* self, C_0084A2C0* p, C_0084A2C0* q) {
    f32 t;
    void* o = func_00164070(self);
    {
        C_0084A2C0 a;
        C_0084A2C0 b;
        if (func_0018FBD0(o, &a, &b, p, q)) {
            func_0018FCC0(o, &a, b);
            func_00178640((char*)o + 0x120, 0xE);
        }
    }
    C_0084A2C0 e = func_001F93C0(func_000ED2F0(*p, *q));
    C_0084A2C0 f = func_00189010(o);
    if (!(func_001F9300(&f, &e) < 0.0f)) {
        C_0084A2C0 g;
        C_0084A2C0 h;
        if (func_0018F820(o, &t, &g, &h, p) && !(t <= 1.0f) && !func_001856C0(o, 0x13)) {
            Pair r;
            C_0084A2C0 m = func_000ED300(g, func_0016F6D0(func_001F93C0(f), 1.5f));
            if (!func_00182E80(o, &r, &g, &m, D_00872FAC)) {
                func_0018A560(o);
                return 1;
            }
        }
    }
    return 0;
}
