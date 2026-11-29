#include "common.h"
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~CC_00163E30();
};
class C_00851950 : public CC_00163E30 {
public:
    C_00851950() {}
};
class C_008518E0 : public C_00851950 {
public:
    C_008518E0() {}
    char pad[0x5C];
};
class C_0084A720 {
public:
    s64 use;
    s64 weak;
    C_0084A720() : use(1), weak(1) {}
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() {
        if (--use == 0) {
            dispose();
            weak_release();
        }
    }
};
class C_00851930 : public C_0084A720 {
public:
    C_008518E0* px;
    C_00851930(C_008518E0* p) : px(p) {}
};
class C_0084A6A0 {
public:
    virtual ~C_0084A6A0() {}
};
class C_0084A6B0 : public C_0084A6A0 {
public:
    C_0084A6B0() {}
    virtual ~C_0084A6B0() {}
};
extern "C" void func_000D15C0(C_0084A6B0*);
struct SC {
    C_0084A720* pi;
    SC(C_008518E0* p) : pi(0) {
        pi = new C_00851930(p);
        if (pi == 0) {
            delete p;
            C_0084A6B0 e;
            func_000D15C0(&e);
        }
    }
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref_copy(); }
    ~SC() { if (pi != 0) pi->release(); }
};
extern "C" void func_000E9D30(SC*, void*, void*);
struct SP {
    C_008518E0* px;
    SC pn;
    SP(C_008518E0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct R {
    void* px;
    SC pn;
};
extern "C" R func_00163F80(void*, SP, f32);
extern "C" void* func_00164070();
extern "C" void func_00263F70(void*);
extern "C" void* func_00170A40(void*);
extern "C" s32 func_00182E60(void*);
extern "C" void func_002638B0(void* self) {
    void* x = func_00164070();
    func_00263F70(x);
    if (func_00182E60(func_00170A40(x))) {
        SP sp(new C_008518E0);
        func_00163F80(self, sp, 0.0f);
    }
}
