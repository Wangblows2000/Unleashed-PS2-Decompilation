#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A630 { public: s32 a; char pad[8]; C_0084A630() : a(0) {} virtual ~C_0084A630() {} };
class C_0084A600 : public C_0084A630 { public: virtual ~C_0084A600() {} };
class C_00852998 : public C_0084A600 {
public:
    f32 f; void* p; void* q; void* r;
    C_00852998(f32 a, void* b, void* c, void* d) : f(a), p(b), q(c), r(d) {}
    virtual ~C_00852998() {}
};
class C_0084A720 { public: s64 use, weak; virtual ~C_0084A720() {} C_0084A720() : use(1), weak(1) {} };
class C_00852980 : public C_0084A720 { public: C_00852998* p; C_00852980(C_00852998* q) : p(q) {} virtual ~C_00852980() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
struct SP { C_00852998* px; C_00852980* pn; };
extern "C" void func_002B2760(SP* out, f32* pf, void* b, void* c, void* d) {
    HeapStack_Push(2);
    C_00852998* p = new C_00852998(*pf, b, c, d);
    HeapStack_Pop();
    out->px = p;
    out->pn = 0;
    out->pn = new C_00852980(p);
    if (!out->pn) {
        delete p;
        C_0084A6B0 e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, p, p);
}
