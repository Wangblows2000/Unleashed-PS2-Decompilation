#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void* func_000D6BD0(u32);
class C_0084A720 {
public:
    s64 use;
    s64 weak;
    C_0084A720() : use(1), weak(1) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC {
    C_0084A720* pi;
    ~SC() { if (pi != 0) pi->release(); }
};
struct X { void* px; SC c; };
struct B {
    s32 f0;
    SC c4;
};
struct Y : B {
    X x8;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class C_00850D70 : public C_0084A720 {
public:
    Y* px;
    C_00850D70(Y* p) : px(p) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6B0&);
extern "C" SC* func_00237A00(SC* t, Y* p) {
    t->pi = 0;
    t->pi = new C_00850D70(p);
    if (t->pi == 0) {
        delete p;
        func_000D15C0(C_0084A6B0());
    }
    return t;
}
