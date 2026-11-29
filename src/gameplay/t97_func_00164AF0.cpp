#include "common.h"
extern "C" {
void* func_000D6BD0(u32 n);
void func_000D6BF0(void* p);
}
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
inline void operator delete(void* p) { func_000D6BF0(p); }
class C_0084A720 {
public:
    s64 use;
    s64 weak;
    C_0084A720() : use(1), weak(1) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct Y;
class C_0084B400 : public C_0084A720 {
public:
    Y* px;
    C_0084B400(Y* p) : px(p) {}
    virtual void dispose();
};
struct SC { C_0084A720* pi; ~SC() { if (pi) pi->release(); } };
struct SP { void* px; SC pn; };
struct Y { char pad[0x10]; SP a; SP b; };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: C_0084A6B0() {} virtual ~C_0084A6B0() {} };
extern "C" {
void func_000D15C0(const C_0084A6A0& e);
SC* func_00164AF0(SC* self, Y* p) {
    self->pi = 0;
    self->pi = new C_0084B400(p);
    if (self->pi == 0) {
        delete p;
        func_000D15C0(C_0084A6B0());
    }
    return self;
}
}
