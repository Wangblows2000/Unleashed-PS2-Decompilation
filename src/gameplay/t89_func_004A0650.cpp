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
extern "C" void func_001F9760(void*, const void*);
struct C_0084A2C0 {
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct C_00857568 : C_0084A640 {
    int k; int pad14[3];
    C_0084A2C0 v;
    C_00857568(int p, const C_0084A2C0& q) : k(p), v(q) {}
    virtual ~C_00857568();
};
struct C_0085B650 : C_0084A720 {
    C_00857568* px_;
    C_0085B650(C_00857568* p) : px_(p) {}
    virtual ~C_0085B650();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { C_00857568* px; C_0084A720* pi; };
extern "C" void func_004A0650(R* t, const int* a, const C_0084A2C0* b) {
    HeapStack_Push(2);
    C_00857568* o = new C_00857568(*a, *b);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new C_0085B650(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&t->pi, o, o);
}
