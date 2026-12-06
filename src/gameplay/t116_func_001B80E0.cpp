#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_00517E30(void*, const char*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A630 { public: s32 a; char pad[8]; C_0084A630() : a(0) {} virtual ~C_0084A630() {} };
class C_0084A640 : public C_0084A630 { public: virtual ~C_0084A640() {} };
class C_0084A2C0 {
public:
    char pad[0xC];
    virtual ~C_0084A2C0() {}
    C_0084A2C0(const C_0084A2C0& s) { func_001F9760(this, &s); }
    C_0084A2C0(const char* s) { func_00517E30(this, s); }
};
class C_0084E0C8 : public C_0084A640 {
public:
    C_0084A2C0 m10, m20;
    f32 f0, f1;
    u8 b0, b1, b2;
    s32 c;
    C_0084E0C8(const C_0084A2C0& s1, const C_0084A2C0& s2, f32 a, f32 b, u8 x, u8 y, u8 z) : m10(s1), m20(s2), f0(a), f1(b), b0(x), b1(y), b2(z), c(0) {}
    virtual ~C_0084E0C8() {}
};
class C_0084A720 { public: s64 use, weak; virtual ~C_0084A720() {} C_0084A720() : use(1), weak(1) {} };
class C_0084E0B0 : public C_0084A720 { public: C_0084E0C8* p; C_0084E0B0(C_0084E0C8* q) : p(q) {} virtual ~C_0084E0B0() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
struct SP { C_0084E0C8* px; C_0084E0B0* pn; };
extern "C" void func_001B80E0(SP* out, const char* s1, const char* s2, f32* pa, f32* pb, u8* x, u8* y, u8* z) {
    HeapStack_Push(2);
    C_0084E0C8* p = new C_0084E0C8(s1, s2, *pa, *pb, *x, *y, *z);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new C_0084E0B0(p);
    if (!out->pn) {
        delete p;
        C_0084A6B0 e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
