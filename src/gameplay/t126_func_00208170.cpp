#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
};
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); };
class CStateMachine_CPlayerSpeedStateTrickJump_CState : public CC_00163E30 { public: CStateMachine_CPlayerSpeedStateTrickJump_CState() {} virtual ~CStateMachine_CPlayerSpeedStateTrickJump_CState(); };
class CPlayerSpeedStateTrickJump_CStateQTE : public CStateMachine_CPlayerSpeedStateTrickJump_CState { public: char pad[0x5C]; CPlayerSpeedStateTrickJump_CStateQTE() {} virtual ~CPlayerSpeedStateTrickJump_CStateQTE(); };
struct boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateQTE : boost_detail_sp_counted_base {
    CPlayerSpeedStateTrickJump_CStateQTE* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateQTE(CPlayerSpeedStateTrickJump_CStateQTE* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateQTE();
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct SC {
    boost_detail_sp_counted_base* pi_;
    SC(CPlayerSpeedStateTrickJump_CStateQTE* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedStateTrickJump_CStateQTE(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    CPlayerSpeedStateTrickJump_CStateQTE* px;
    SC pn;
    SP(CPlayerSpeedStateTrickJump_CStateQTE* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" void* func_00164070(void* p);
extern "C" f32 func_00164080(void* p);
extern "C" void func_0018A3D0(f32 a, f32 b, void* p);
extern "C" SP func_00163F80(void* s, SP sp, f32 f);
extern "C" void func_00208170(void* self) {
    void* x = func_00164070(func_00164070(self));
    f32 r = (0.25f - func_00164080(self)) / 0.25f;
    f32 a = (1.0f < r) ? 1.0f : r;
    f32 b = (0.0f > a) ? 0.0f : a;
    func_0018A3D0(b + 0.075f * (1.0f - b), -1.0f, x);
    if (func_00164080(self) > 0.25f) {
        SP sp(new CPlayerSpeedStateTrickJump_CStateQTE());
        func_00163F80(self, sp, 0.0f);
    }
}
