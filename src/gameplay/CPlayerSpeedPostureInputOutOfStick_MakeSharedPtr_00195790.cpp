#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
struct CC_00163E30 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CC_00163E30();
    char data[0x58];
    CC_00163E30();
};
struct CStateMachine_CPlayerContext_CState : CC_00163E30 {
    CStateMachine_CPlayerContext_CState() {}
    virtual ~CStateMachine_CPlayerContext_CState();
};
struct IPostureInput : CStateMachine_CPlayerContext_CState {
    IPostureInput() {}
    virtual ~IPostureInput();
};
struct CPlayerSpeedPostureInputOutOfStick : IPostureInput {
    f32 f5C;
    CPlayerSpeedPostureInputOutOfStick() { f5C = -1.0f; }
    virtual ~CPlayerSpeedPostureInputOutOfStick();
};
struct boost_detail_sp_counted_impl_p_CPlayerSpeedPostureInputOutOfStick : boost_detail_sp_counted_base {
    CPlayerSpeedPostureInputOutOfStick* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedPostureInputOutOfStick(CPlayerSpeedPostureInputOutOfStick* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedPostureInputOutOfStick();
};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct R195790 { CPlayerSpeedPostureInputOutOfStick* px; boost_detail_sp_counted_base* pi; };
extern "C" void CPlayerSpeedPostureInputOutOfStick_MakeSharedPtr(R195790* t) {
    CPlayerSpeedPostureInputOutOfStick* o = new CPlayerSpeedPostureInputOutOfStick();
    t->px = o;
    t->pi = 0;
    t->pi = new boost_detail_sp_counted_impl_p_CPlayerSpeedPostureInputOutOfStick(o);
    if (t->pi == 0) {
        delete o;
        func_000D15C0(std_bad_alloc());
    }
    func_000E9D30(&t->pi, o, o);
}
/* CPlayerSpeedPostureInputOutOfStick_MakeSharedPtr was func_00195790 (address 0x00195790); evidence: analysis/naming/names.csv */
