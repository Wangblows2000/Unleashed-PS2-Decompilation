#include "common.h"
extern "C" void func_000D6480(int);
extern "C" void func_000D64A0();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A630 { public: s32 a; char pad[8]; C_0084A630() : a(0) {} virtual ~C_0084A630() {} };
class C_0084A600 : public C_0084A630 { public: virtual ~C_0084A600() {} };
class C_00857C78 : public C_0084A600 {
public:
    s32 b, c, d;
    C_00857C78(s32 x, s32 y) : b(x), c(y), d(0) {}
    virtual ~C_00857C78() {}
};
class C_0084A720 { public: s64 use, weak; virtual ~C_0084A720() {} C_0084A720() : use(1), weak(1) {} };
class C_00857C60 : public C_0084A720 { public: C_00857C78* p; C_00857C60(C_00857C78* q) : p(q) {} virtual ~C_00857C60() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
struct SP { C_00857C78* px; C_00857C60* pn; };
extern "C" void func_00402AD0(SP* out, s32* a, s32* b) {
    func_000D6480(2);
    C_00857C78* p = new C_00857C78(*a, *b);
    func_000D64A0();
    out->px = p;
    out->pn = 0;
    out->pn = new C_00857C60(p);
    if (!out->pn) {
        delete p;
        C_0084A6B0 e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
