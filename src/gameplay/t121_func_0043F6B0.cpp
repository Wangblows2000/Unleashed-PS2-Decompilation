#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {} };
struct R { char b[0x10]; };
extern "C" C_0084A2C0 func_001F9310(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" void func_0043F920(void*, void*, const C_0084A2C0&, const C_0084A2C0&, const C_0084A2C0&, const C_0084A2C0&, int);
extern "C" void func_0043F6B0(void* self, char* o, const C_0084A2C0& v, const C_0084A2C0& p, const C_0084A2C0& q, int x) {
    C_0084A2C0 a(v);
    C_0084A2C0 b;
    C_0084A2C0 c;
    C_0084A2C0 d;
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
