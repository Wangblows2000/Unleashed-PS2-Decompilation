#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void func_001F9760(void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct Q4 { f32 x, y, z, w; };
class C_0084A630 { public: s32 a; char pad[8]; C_0084A630() : a(0) {} virtual ~C_0084A630() {} };
class C_0084A640 : public C_0084A630 { public: virtual ~C_0084A640() {} };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} C_0084A2C0(void* s) { func_001F9760(this, s); } };
class C_0084E2F8 : public C_0084A640 {
public:
    s32 b;
    char pad1[0xC];
    C_0084A2C0 m20;
    Q4 q;
    C_0084E2F8(s32 x, void* s1, const Q4& qq) : b(x), m20(s1) { q = qq; }
    virtual ~C_0084E2F8() {}
};
class C_0084A720 { public: s64 use, weak; virtual ~C_0084A720() {} C_0084A720() : use(1), weak(1) {} };
class C_00855E30 : public C_0084A720 { public: C_0084E2F8* p; C_00855E30(C_0084E2F8* q) : p(q) {} virtual ~C_00855E30() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
struct SP { C_0084E2F8* px; C_00855E30* pn; };
extern "C" void func_00392B60(SP* out, s32* a, void* s1, const Q4* q) {
    HeapStack_Push(2);
    C_0084E2F8* p = new C_0084E2F8(*a, s1, *q);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new C_00855E30(p);
    if (!out->pn) {
        delete p;
        C_0084A6B0 e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
