#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void func_001F94C0(void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A630 { public: s32 a; char pad[8]; C_0084A630() : a(0) {} virtual ~C_0084A630() {} };
class C_0084A640 : public C_0084A630 { public: virtual ~C_0084A640() {} };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} C_0084A2C0() { func_001F94C0(this); } };
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, void*);
class C_00855B08 : public C_0084A640 {
public:
    C_0084A2C0 m10;
    C_00855B08(void* s) { func_000DB420(&m10, s); }
    virtual ~C_00855B08() {}
};
class C_0084A720 { public: s64 use, weak; virtual ~C_0084A720() {} C_0084A720() : use(1), weak(1) {} };
class C_00855AF0 : public C_0084A720 { public: C_00855B08* p; C_00855AF0(C_00855B08* q) : p(q) {} virtual ~C_00855AF0() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
struct SP { C_00855B08* px; C_00855AF0* pn; };
extern "C" void func_00390410(SP* out, void* s) {
    HeapStack_Push(2);
    C_00855B08* p = new C_00855B08(s);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new C_00855AF0(p);
    if (!out->pn) {
        delete p;
        C_0084A6B0 e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
