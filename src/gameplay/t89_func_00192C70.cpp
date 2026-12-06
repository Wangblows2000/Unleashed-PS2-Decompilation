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
extern "C" void func_001F9760(void*, const void*);
struct C_0084A2C0 {
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
extern C_0084A2C0 D_007C2DD0;
struct C_0084C668 : C_0084A600 {
    int k; int pad14[3];
    C_0084A2C0 v;
    int f30, f34, f38, f3C;
    C_0084C668() : k(6), v(D_007C2DD0) { f30 = 0; f34 = 0; f38 = 1; f3C = 0; }
    virtual ~C_0084C668();
};
struct C_0084C650 : C_0084A720 {
    C_0084C668* px_;
    C_0084C650(C_0084C668* p) : px_(p) {}
    virtual ~C_0084C650();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { C_0084C668* px; C_0084A720* pi; };
extern "C" void func_00192C70(R* t) {
    HeapStack_Push(2);
    C_0084C668* o = new C_0084C668();
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new C_0084C650(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&t->pi, o, o);
}
