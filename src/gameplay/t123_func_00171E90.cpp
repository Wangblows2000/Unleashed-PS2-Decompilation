#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, const void* s);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
struct Pair { CVector a, b; f32 w[4]; };
extern "C" int D_00872FAC;
extern "C" void* func_00164070(void* s);
extern "C" int func_0018FBD0(void* o, CVector* a, CVector* b, CVector* p, CVector* q);
extern "C" void func_0018FCC0(void* o, CVector* a, CVector b);
extern "C" void func_00178640(void* p, int n);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_001F93C0(const CVector& a);
extern "C" CVector func_00189010(void* o);
extern "C" f32 func_001F9300(CVector* a, CVector* b);
extern "C" int func_0018F820(void* o, f32* t, CVector* a, CVector* b, CVector* p);
extern "C" int func_001856C0(void* o, int n);
extern "C" CVector func_0016F6D0(const CVector& v, f32 s);
extern "C" int func_00182E80(void* o, Pair* r, CVector* a, CVector* b, int n);
extern "C" void func_0018A560(void* o);
extern "C" int func_00171E90(void* self, CVector* p, CVector* q) {
    f32 t;
    void* o = func_00164070(self);
    {
        CVector a;
        CVector b;
        if (func_0018FBD0(o, &a, &b, p, q)) {
            func_0018FCC0(o, &a, b);
            func_00178640((char*)o + 0x120, 0xE);
        }
    }
    CVector e = func_001F93C0(func_000ED2F0(*p, *q));
    CVector f = func_00189010(o);
    if (!(func_001F9300(&f, &e) < 0.0f)) {
        CVector g;
        CVector h;
        if (func_0018F820(o, &t, &g, &h, p) && !(t <= 1.0f) && !func_001856C0(o, 0x13)) {
            Pair r;
            CVector m = func_000ED300(g, func_0016F6D0(func_001F93C0(f), 1.5f));
            if (!func_00182E80(o, &r, &g, &m, D_00872FAC)) {
                func_0018A560(o);
                return 1;
            }
        }
    }
    return 0;
}
