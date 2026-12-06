#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
class CC_00163E30 {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual ~CC_00163E30();
    CC_00163E30();
};
class CStateMachine_CPlayerContext_CState : public CC_00163E30 {
public:
    CStateMachine_CPlayerContext_CState() {}
    virtual ~CStateMachine_CPlayerContext_CState();
};
class IPostureInput : public CStateMachine_CPlayerContext_CState {
public:
    IPostureInput() {}
    virtual ~IPostureInput();
};
class CPlayerSpeedPostureInputOutOfControl : public IPostureInput {
public:
    char pad[0x5C - 4];
    f32 f5C;
    CPlayerSpeedPostureInputOutOfControl() { f5C = -1.0f; }
    virtual ~CPlayerSpeedPostureInputOutOfControl();
};
struct boost_detail_sp_counted_impl_p_CPlayerSpeedPostureInputOutOfControl : boost_detail_sp_counted_base {
    CPlayerSpeedPostureInputOutOfControl* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedPostureInputOutOfControl(CPlayerSpeedPostureInputOutOfControl* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedPostureInputOutOfControl();
};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R { CPlayerSpeedPostureInputOutOfControl* px; boost_detail_sp_counted_base* pi; };
extern "C" void CPlayerSpeedPostureInputOutOfControl_MakeSharedPtr(R* t) {
    CPlayerSpeedPostureInputOutOfControl* o = new CPlayerSpeedPostureInputOutOfControl;
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_CPlayerSpeedPostureInputOutOfControl(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* CPlayerSpeedPostureInputOutOfControl_MakeSharedPtr was func_001955F0 (address 0x001955F0); evidence: analysis/naming/names.csv */
