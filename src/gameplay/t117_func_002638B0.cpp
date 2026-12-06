#include "common.h"
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~CC_00163E30();
};
class CStateMachine_CPlayerSpeedPosture2DCommon_CState : public CC_00163E30 {
public:
    CStateMachine_CPlayerSpeedPosture2DCommon_CState() {}
};
class CPlayerSpeedPosture2DCommon_CStateNormal : public CStateMachine_CPlayerSpeedPosture2DCommon_CState {
public:
    CPlayerSpeedPosture2DCommon_CStateNormal() {}
    char pad[0x5C];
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
class boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal : public boost_detail_sp_counted_base {
public:
    CPlayerSpeedPosture2DCommon_CStateNormal* px;
    boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal(CPlayerSpeedPosture2DCommon_CStateNormal* p) : px(p) {}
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
    SC(CPlayerSpeedPosture2DCommon_CStateNormal* p) : pi(0) {
        pi = new boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal(p);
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
    CPlayerSpeedPosture2DCommon_CStateNormal* px;
    SC pn;
    SP(CPlayerSpeedPosture2DCommon_CStateNormal* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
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
        SP sp(new CPlayerSpeedPosture2DCommon_CStateNormal);
        func_00163F80(self, sp, 0.0f);
    }
}
