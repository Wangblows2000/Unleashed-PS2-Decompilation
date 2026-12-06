#include "common.h"
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~CC_00163E30();
};
class CStateMachine_CShakeCameraPlugin_CState : public CC_00163E30 {
public:
    CStateMachine_CShakeCameraPlugin_CState() {}
};
class CShakeCameraPlugin_CStateShakeFirst : public CStateMachine_CShakeCameraPlugin_CState {
public:
    CShakeCameraPlugin_CStateShakeFirst() {}
    char pad[0x58];
};
class boost_detail_sp_counted_base {
public:
    s64 use;
    s64 weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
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
class boost_detail_sp_counted_impl_p_CShakeCameraPlugin_CStateShakeFirst : public boost_detail_sp_counted_base {
public:
    CShakeCameraPlugin_CStateShakeFirst* px;
    boost_detail_sp_counted_impl_p_CShakeCameraPlugin_CStateShakeFirst(CShakeCameraPlugin_CStateShakeFirst* p) : px(p) {}
};
class std_exception {
public:
    virtual ~std_exception() {}
};
class std_bad_alloc : public std_exception {
public:
    std_bad_alloc() {}
    virtual ~std_bad_alloc() {}
};
extern "C" void func_000D15C0(std_bad_alloc*);
struct SC {
    boost_detail_sp_counted_base* pi;
    SC(CShakeCameraPlugin_CStateShakeFirst* p) : pi(0) {
        pi = new boost_detail_sp_counted_impl_p_CShakeCameraPlugin_CStateShakeFirst(p);
        if (pi == 0) {
            delete p;
            std_bad_alloc e;
            func_000D15C0(&e);
        }
    }
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref_copy(); }
    ~SC() { if (pi != 0) pi->release(); }
};
extern "C" void func_000E9D30(SC*, void*, void*);
struct SP {
    CShakeCameraPlugin_CStateShakeFirst* px;
    SC pn;
    SP(CShakeCameraPlugin_CStateShakeFirst* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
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
    SP sp(new CShakeCameraPlugin_CStateShakeFirst);
    func_00162200(&self->m58, sp, 0.0f);
}
/* CShakeCameraPlugin_vfunc00 was func_002AAFC0 (address 0x002AAFC0); evidence: analysis/naming/names.csv */
