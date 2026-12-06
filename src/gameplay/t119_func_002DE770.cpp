#include "common.h"
extern "C" void* func_000D6BD0(u32);
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct std_exception {
    virtual ~std_exception() {}
};
struct std_bad_alloc : std_exception {
};
extern "C" void func_000D15C0(const std_exception& e);
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CC_00163E30();
};
class CStateMachine_CPlayerSpeedStateGoal_CState : public CC_00163E30 {
public:
    CStateMachine_CPlayerSpeedStateGoal_CState() {}
    virtual ~CStateMachine_CPlayerSpeedStateGoal_CState();
};
class CPlayerSpeedStateGoal_CStateStandWaiting : public CStateMachine_CPlayerSpeedStateGoal_CState {
public:
    char pad[0x5C - 4];
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    CPlayerSpeedStateGoal_CStateStandWaiting() {}
    virtual ~CPlayerSpeedStateGoal_CStateStandWaiting();
};
struct boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal_CStateStandWaiting : boost_detail_sp_counted_base {
    CPlayerSpeedStateGoal_CStateStandWaiting* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal_CStateStandWaiting(CPlayerSpeedStateGoal_CStateStandWaiting* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal_CStateStandWaiting();
};
extern "C" void func_000E9D30(void* pn, CPlayerSpeedStateGoal_CStateStandWaiting* p, CPlayerSpeedStateGoal_CStateStandWaiting* q);
struct SC {
    boost_detail_sp_counted_base* pi_;
    SC(CPlayerSpeedStateGoal_CStateStandWaiting* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal_CStateStandWaiting(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    CPlayerSpeedStateGoal_CStateStandWaiting* px;
    SC pn;
    SP(CPlayerSpeedStateGoal_CStateStandWaiting* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    SP(const SP& r) : px(r.px), pn(r.pn) {}
};
extern "C" {
void* func_00164070(void* p);
f32 func_00184230(void* p);
f32 func_00164080(void* p);
SP func_00163F80(void* self, SP p, f32 f);
}
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_008534F0[];
extern "C" u8 D_00853450[];
extern "C" void func_002DE770(void* self) {
    if (func_00184230(func_00164070(func_00164070(self))) < 0.1f || func_00164080(self) > 2.0f) {
        u8* r;
        if ((r = (u8*)func_000D6BD0(0x5C)) != 0) {
            CStateMachineBase_CStateBase_Construct(r);
            *(void**)r = D_008534F0;
            *(void**)r = D_00853450;
        }
        SP sp((CPlayerSpeedStateGoal_CStateStandWaiting*)r);
        func_00163F80(self, sp, 0.0f);
    }
}
