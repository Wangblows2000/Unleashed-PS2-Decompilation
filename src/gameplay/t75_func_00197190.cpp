#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class B0_00197190 { public: virtual void v0(); };
class C_0085A770 : public B0_00197190 {
public:
    char pad4[0x1C];
    C_0084A2C0 m20;
    char pad30[0x10];
    C_0084A2C0 m40;
    ~C_0085A770() {}
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class C_0084A720 {
public:
    long use_count;
    long weak_count;
    C_0084A720() : use_count(1), weak_count(1) {}
    virtual ~C_0084A720() {}
    virtual void dispose() = 0;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
class C_0084C7C0 : public C_0084A720 {
public:
    C_0085A770* px;
    C_0084C7C0(C_0085A770* p) : px(p) {}
    virtual void dispose();
};
class C_0084A6A0 { public: C_0084A6A0() {} virtual ~C_0084A6A0() {} virtual const char* what() const; };
class C_0084A6B0 : public C_0084A6A0 { public: C_0084A6B0() {} virtual const char* what() const; };
extern "C" void func_000D15C0(const C_0084A6A0& e);
struct SC { C_0084A720* pi; };
extern "C" SC* func_00197190(SC* self, C_0085A770* p) {
    self->pi = 0;
    self->pi = new C_0084C7C0(p);
    if (self->pi == 0) {
        delete p;
        func_000D15C0(C_0084A6B0());
    }
    return self;
}
