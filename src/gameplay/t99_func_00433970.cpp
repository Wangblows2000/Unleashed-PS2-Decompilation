#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
extern "C" void func_004325A0(void*, const void*);
extern "C" void CVector_Construct(void*, const void*);
struct M1 {
    char b[0x10];
    M1(const M1& o) { func_004325A0(this, &o); }
};
struct M2 {
    char b[0x10];
    M2(const M2& o) { CVector_Construct(this, &o); }
};
struct CC_001CF7C0 {
    char pad[0xC];
    CC_001CF7C0();
    virtual ~CC_001CF7C0();
};
struct C_00859278 : CC_001CF7C0 {
    M1 m1;
    M2 m2, m3, m4, m5;
    f32 f;
    char pad64[0xC];
    C_00859278(const M1& a, const M2& b, const M2& c, const M2& d, const M2& e, f32 g)
        : m1(a), m2(b), m3(c), m4(d), m5(e), f(g) {}
    virtual ~C_00859278();
};
struct C_00859260 : C_0084A720 {
    C_00859278* px_;
    C_00859260(C_00859278* p) : px_(p) {}
    virtual ~C_00859260();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { C_00859278* px; C_0084A720* pi; };
extern "C" void func_00433970(R* t, const M1* a, const M2* b, const M2* c, const M2* d, const M2* e, const f32* g) {
    HeapStack_Push(2);
    C_00859278* o = new C_00859278(*a, *b, *c, *d, *e, *g);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new C_00859260(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&t->pi, o, o);
}
