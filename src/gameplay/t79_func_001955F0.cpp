#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
class CC_00163E30 {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual ~CC_00163E30();
    CC_00163E30();
};
class C_0084B4B0 : public CC_00163E30 {
public:
    C_0084B4B0() {}
    virtual ~C_0084B4B0();
};
class C_0084B990 : public C_0084B4B0 {
public:
    C_0084B990() {}
    virtual ~C_0084B990();
};
class C_0084B960 : public C_0084B990 {
public:
    char pad[0x5C - 4];
    f32 f5C;
    C_0084B960() { f5C = -1.0f; }
    virtual ~C_0084B960();
};
struct C_0084C780 : C_0084A720 {
    C_0084B960* px_;
    C_0084C780(C_0084B960* p) : px_(p) {}
    virtual ~C_0084C780();
};
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { C_0084B960* px; C_0084A720* pi; };
extern "C" void func_001955F0(R* t) {
    C_0084B960* o = new C_0084B960;
    t->px = o;
    t->pi = 0;
    t->pi = new C_0084C780(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(C_0084A6B0());
    }
    func_000E9D30(&t->pi, o, o);
}
