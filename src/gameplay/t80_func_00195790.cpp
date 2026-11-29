#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
struct CC_00163E30 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CC_00163E30();
    char data[0x58];
    CC_00163E30();
};
struct C_0084B4B0 : CC_00163E30 {
    C_0084B4B0() {}
    virtual ~C_0084B4B0();
};
struct C_0084B990 : C_0084B4B0 {
    C_0084B990() {}
    virtual ~C_0084B990();
};
struct C_00854AE0 : C_0084B990 {
    f32 f5C;
    C_00854AE0() { f5C = -1.0f; }
    virtual ~C_00854AE0();
};
struct C_0084C760 : C_0084A720 {
    C_00854AE0* px_;
    C_0084C760(C_00854AE0* p) : px_(p) {}
    virtual ~C_0084C760();
};
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R195790 { C_00854AE0* px; C_0084A720* pi; };
extern "C" void func_00195790(R195790* t) {
    C_00854AE0* o = new C_00854AE0();
    t->px = o;
    t->pi = 0;
    t->pi = new C_0084C760(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&t->pi, o, o);
}
