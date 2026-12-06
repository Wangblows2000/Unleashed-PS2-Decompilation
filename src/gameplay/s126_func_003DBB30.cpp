#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
struct C_0084A630 {
    int a; char pad[8];
    C_0084A630() : a(0) {}
    virtual ~C_0084A630();
};
struct C_0084A640 : C_0084A630 {
    C_0084A640() {}
    virtual ~C_0084A640();
};
struct C_00856818 : C_0084A640 {
    f32 x;
    C_00856818(f32 p) { x = p; }
    virtual ~C_00856818();
};
struct C_00856800 : C_0084A720 {
    C_00856818* px_;
    C_00856800(C_00856818* p) : px_(p) {}
    virtual ~C_00856800();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { C_00856818* px; C_0084A720* pi; };
extern "C" void func_003DBB30(R* t, f32* a) {
    HeapStack_Push(2);
    C_00856818* o = new C_00856818(*a);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new C_00856800(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&t->pi, o, o);
}
