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
struct C_0084A600 : C_0084A630 {
    C_0084A600() {}
    virtual ~C_0084A600();
};
struct C_00853178 : C_0084A600 {
    int a1, a2, a3, a4, a5;
    C_00853178(int p, int q, int r, int s, int t) : a1(p), a2(q), a3(r), a4(s), a5(t) {}
    virtual ~C_00853178();
};
struct C_00853160 : C_0084A720 {
    C_00853178* px_;
    C_00853160(C_00853178* p) : px_(p) {}
    virtual ~C_00853160();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { C_00853178* px; C_0084A720* pi; };
extern "C" void func_002D9450(R* t, int a, int b, int c, int d, int e) {
    HeapStack_Push(2);
    C_00853178* o = new C_00853178(a, b, c, d, e);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new C_00853160(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&t->pi, o, o);
}
