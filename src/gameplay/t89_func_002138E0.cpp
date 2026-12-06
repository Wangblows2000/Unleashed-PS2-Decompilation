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
struct C_00850208 : C_0084A600 {
    int x; int y; int z;
    C_00850208(int p, int q, int r) { x = p; y = q; z = r; }
    virtual ~C_00850208();
};
struct C_008501F0 : C_0084A720 {
    C_00850208* px_;
    C_008501F0(C_00850208* p) : px_(p) {}
    virtual ~C_008501F0();
};
extern "C" void HeapStack_Push(int);
extern "C" void HeapStack_Pop();
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { C_00850208* px; C_0084A720* pi; };
extern "C" void func_002138E0(R* t, int a, const int* b, const int* c) {
    HeapStack_Push(2);
    C_00850208* o = new C_00850208(a, *b, *c);
    HeapStack_Pop();
    t->px = o;
    t->pi = 0;
    t->pi = new C_008501F0(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&t->pi, o, o);
}
