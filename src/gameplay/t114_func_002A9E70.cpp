#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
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
struct std_exception {
    virtual ~std_exception() {}
};
struct std_bad_alloc : std_exception {
};
extern "C" void func_000D15C0(const std_exception& e);
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~CC_00163E30();
    char pad[0x58];
};
class CStateMachine_CBoostCameraPlugin_CState : public CC_00163E30 {
public:
    CStateMachine_CBoostCameraPlugin_CState() {}
    virtual ~CStateMachine_CBoostCameraPlugin_CState();
};
class CBoostCameraPlugin_CStateBoostEnd : public CStateMachine_CBoostCameraPlugin_CState {
public:
    CBoostCameraPlugin_CStateBoostEnd() {}
    virtual ~CBoostCameraPlugin_CStateBoostEnd();
};
struct boost_detail_sp_counted_impl_p_CBoostCameraPlugin_CStateBoostEnd : boost_detail_sp_counted_base {
    CBoostCameraPlugin_CStateBoostEnd* px_;
    boost_detail_sp_counted_impl_p_CBoostCameraPlugin_CStateBoostEnd(CBoostCameraPlugin_CStateBoostEnd* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CBoostCameraPlugin_CStateBoostEnd();
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CBoostCameraPlugin_CStateBoostEnd* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CBoostCameraPlugin_CStateBoostEnd(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(CBoostCameraPlugin_CStateBoostEnd* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
extern "C" UnkSharedPtr func_00162200(void* p, UnkSharedPtr a, f32 f);
extern "C" void func_002A9E70(char* self) {
    UnkSharedPtr sp(new CBoostCameraPlugin_CStateBoostEnd);
    func_00162200(self + 0x3C, sp, 0.0f);
}
