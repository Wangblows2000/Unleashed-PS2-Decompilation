#include "common.h"
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~CC_00163E30();
};
class C_008527B0 : public CC_00163E30 {
public:
    C_008527B0() {}
};
class C_00852760 : public C_008527B0 {
public:
    C_00852760() {}
    char pad[0x58];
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
class C_00852790 : public C_0084A720 {
public:
    C_00852760* px;
    C_00852790(C_00852760* p) : px(p) {}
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
    SC(C_00852760* p) : pi(0) {
        pi = new C_00852790(p);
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
    C_00852760* px;
    SC pn;
    SP(C_00852760* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct R {
    void* px;
    SC pn;
};
class UnkVirt_002AAFC0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(void*);
};
extern "C" R func_00162200(UnkVirt_002AAFC0*, SP, f32);
extern "C" void func_001F94C0(void*);
struct S {
    char pad0[0x14];
    f32 m14;
    char pad18[0x1C - 0x18];
    s32 m1C;
    char pad20[0x40 - 0x20];
    char m40[0x10];
    f32 m50;
    s32 m54;
    UnkVirt_002AAFC0 m58;
};
extern "C" void CShakeCameraPlugin_vfunc00(S* self) {
    func_001F94C0(self->m40);
    self->m50 = self->m14;
    self->m54 = self->m1C;
    self->m58.v2(self);
    SP sp(new C_00852760);
    func_00162200(&self->m58, sp, 0.0f);
}
/* CShakeCameraPlugin_vfunc00 was func_002AAFC0 (address 0x002AAFC0); evidence: analysis/naming/names.csv */
