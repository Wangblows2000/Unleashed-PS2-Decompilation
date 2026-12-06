#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
f32 func_00164080();
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); char pad[0x58]; };
class CStateMachine_CPlayerSpeedStateTrickJump_CState : public CC_00163E30 { public: CStateMachine_CPlayerSpeedStateTrickJump_CState() {} virtual ~CStateMachine_CPlayerSpeedStateTrickJump_CState() {} };
class CPlayerSpeedStateTrickJump_CStateBeginSlow : public CStateMachine_CPlayerSpeedStateTrickJump_CState { public: CPlayerSpeedStateTrickJump_CStateBeginSlow() {} virtual ~CPlayerSpeedStateTrickJump_CStateBeginSlow() {} };
class boost_detail_sp_counted_base {
public:
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() { use_count_ = 1; weak_count_ = 1; }
    virtual ~boost_detail_sp_counted_base() {}
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
class boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateBeginSlow : public boost_detail_sp_counted_base { public: CPlayerSpeedStateTrickJump_CStateBeginSlow* p; boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateBeginSlow(CPlayerSpeedStateTrickJump_CStateBeginSlow* q) { p = q; } virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateBeginSlow() {} virtual void dispose(); };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() { func_000D15C0(this); } };
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    UnkSharedCount() {}
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(CPlayerSpeedStateTrickJump_CStateBeginSlow* t) {
        px = t;
        pn.pi_ = 0;
        pn.pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateBeginSlow(t);
        if (!pn.pi_) {
            delete t;
            std_bad_alloc e;
        }
        func_000E9D30(&pn, t, t);
    }
};
extern "C" UnkSharedPtr func_00163F80(void* self, UnkSharedPtr p, f32 f);
extern "C" void func_00207ED0(char* self) {
    if (func_00164080() > *(f32*)(self + 0x5C)) {
        UnkSharedPtr p(new CPlayerSpeedStateTrickJump_CStateBeginSlow);
        func_00163F80(self, p, 0.0f);
    }
}
