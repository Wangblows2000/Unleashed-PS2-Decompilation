#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {} };
struct R { char b[0x10]; };
extern "C" CVector func_001F9310(const CVector&, const CVector&);
extern "C" CVector func_0016FF70(const CVector&);
extern "C" CVector func_000DB420(CVector*, const CVector&);
extern "C" void func_0043F920(void*, void*, const CVector&, const CVector&, const CVector&, const CVector&, int);
extern "C" void func_0043F6B0(void* self, char* o, const CVector& v, const CVector& p, const CVector& q, int x) {
    CVector a(v);
    CVector b;
    CVector c;
    CVector d;
    switch (*(int*)(o + 0xB0)) {
    case 2:
        func_000DB420(&b, func_0016FF70(func_001F9310(p, q)));
        func_000DB420(&c, func_0016FF70(p));
        func_000DB420(&d, q);
        break;
    case 1:
        func_000DB420(&b, q);
        func_000DB420(&c, func_001F9310(p, q));
        func_000DB420(&d, p);
        break;
    case 3:
        func_000DB420(&b, q);
        func_000DB420(&c, func_0016FF70(p));
        func_000DB420(&d, func_001F9310(p, q));
        break;
    }
    func_0043F920(self, o, a, b, c, d, x);
}
