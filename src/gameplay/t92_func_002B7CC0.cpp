#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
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
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
class C_00850D30 : public C_0084A720 {
public:
    void* px;
    C_00850D30(void* p) : px(p) {}
    virtual void dispose();
    virtual void destroy();
};
struct SCount {
    C_0084A720* pi;
    ~SCount() { if (pi) pi->release(); }
};
struct SPtr { void* px; SCount pn; };
struct M10 { char pad[0x10]; C_0084A2C0 v; };
struct T {
    u32 f0;
    SPtr sp;
    char padC[4];
    M10 m10;
    char pad30[0x70 - 0x30];
    C_0084A2C0 m70;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6A0* e);
extern "C" SCount* func_002B7CC0(SCount* self, T* p) {
    self->pi = 0;
    self->pi = new C_00850D30(p);
    if (self->pi == 0) {
        delete p;
        C_0084A6B0 e;
        func_000D15C0(&e);
    }
    return self;
}
