#include "common.h"
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D15C0(void*);
extern "C" void func_000E9D30(void*, void*, void*);
extern "C" void CVector_Construct(void*, void*);
extern "C" void func_000F98C0(void*, void*);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct MA { char b[0x10]; MA(void* s) { CVector_Construct(this, s); } };
struct MB { char b[0x10]; MB(void* s) { func_000F98C0(this, s); } };
class CC_001CF7C0 { public: char pad[0xC]; virtual ~CC_001CF7C0(); CC_001CF7C0(); };
class C_0084EC38 : public CC_001CF7C0 {
public:
    s32 a;
    s32 b;
    char pad1[8];
    MA m20, m30, m40;
    MB m50;
    C_0084EC38(s32 x, s32 y, void* p, void* q, void* r) : a(x), b(y), m20(p), m30(q), m40(p), m50(r) {}
    virtual ~C_0084EC38() {}
};
class C_0084A720 { public: s64 use, weak; virtual ~C_0084A720() {} C_0084A720() : use(1), weak(1) {} };
class C_0084EC20 : public C_0084A720 { public: C_0084EC38* p; C_0084EC20(C_0084EC38* q) : p(q) {} virtual ~C_0084EC20() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
struct SP { C_0084EC38* px; C_0084EC20* pn; };
extern "C" void func_001CF560(SP* out, s32* a, s32* b, void* p, void* q, void* r) {
    HeapStack_Push(2);
    C_0084EC38* o = new C_0084EC38(*a, *b, p, q, r);
    HeapStack_Pop();
    out->px = o;
    out->pn = 0;
    out->pn = new C_0084EC20(o);
    if (!out->pn) {
        delete o;
        C_0084A6B0 e;
        func_000D15C0(&e);
    }
    func_000E9D30(&out->pn, o, o);
}
