#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_001F94C0(void*);
struct CC_CStateMachineBase { virtual void v0(); u8 pad[0x54]; CC_CStateMachineBase(); };
struct CStateMachine_CPlayerSpeedStateGoal : CC_CStateMachineBase { CStateMachine_CPlayerSpeedStateGoal() {} virtual ~CStateMachine_CPlayerSpeedStateGoal(); };
struct UnkSub { CStateMachine_CPlayerSpeedStateGoal m; UnkSub() {} };
struct UnkObjBase {
    virtual void unk_v0(); virtual void unk_v1(); virtual void unk_v2(); virtual ~UnkObjBase();
};
struct CC_00163E30 : UnkObjBase { u8 unk[0x60 - 4]; CC_00163E30(); };
struct CStateMachine_CPlayerContext_CState : CC_00163E30 { CStateMachine_CPlayerContext_CState() {} virtual ~CStateMachine_CPlayerContext_CState(); };
struct CPlayerSpeedContext_CStateSpeedBase : CStateMachine_CPlayerContext_CState { long unk60; CPlayerSpeedContext_CStateSpeedBase() : unk60(0) {} virtual ~CPlayerSpeedContext_CStateSpeedBase(); };
struct CPlayerSpeedStateGoal : CPlayerSpeedContext_CStateSpeedBase {
    s32 a, b;
    UnkSub m;
    CPlayerSpeedStateGoal() : a(0), b(0) {}
    virtual ~CPlayerSpeedStateGoal();
};
struct boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal : boost_detail_sp_counted_base {
    CPlayerSpeedStateGoal* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal(CPlayerSpeedStateGoal* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal();
};
extern "C" void func_000E9D30(void* pn, CPlayerSpeedStateGoal* p, CPlayerSpeedStateGoal* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CPlayerSpeedStateGoal* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal(p);
        if (pi_ == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
};
struct UnkSharedPtr {
    CPlayerSpeedStateGoal* px;
    UnkSharedCount pn;
    UnkSharedPtr(CPlayerSpeedStateGoal* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr CPlayerSpeedStateGoal_MakeSharedPtr() { return UnkSharedPtr(new CPlayerSpeedStateGoal()); }
/* CPlayerSpeedStateGoal_MakeSharedPtr was func_001A94F0 (address 0x001A94F0); evidence: analysis/naming/names.csv */
