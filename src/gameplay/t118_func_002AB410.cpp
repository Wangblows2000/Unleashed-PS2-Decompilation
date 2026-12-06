#include "common.h"
void* operator new(unsigned int n);
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: std_bad_alloc() {} virtual ~std_bad_alloc() {} };
extern "C" void func_000D15C0(const std_exception& e);
class boost_detail_sp_counted_base {
public:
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
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); char pad[0x58]; CC_00163E30(); };
class CStateMachine_CShakeCameraPlugin_CState : public CC_00163E30 { public: CStateMachine_CShakeCameraPlugin_CState() {} virtual void v0(); };
class CShakeCameraPlugin_CStateShakeSecond : public CStateMachine_CShakeCameraPlugin_CState { public: CShakeCameraPlugin_CStateShakeSecond() {} virtual void v0(); };
class boost_detail_sp_counted_impl_p_CShakeCameraPlugin_CStateShakeSecond : public boost_detail_sp_counted_base {
public:
    CShakeCameraPlugin_CStateShakeSecond* px_;
    boost_detail_sp_counted_impl_p_CShakeCameraPlugin_CStateShakeSecond(CShakeCameraPlugin_CStateShakeSecond* p) : px_(p) {}
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, CShakeCameraPlugin_CStateShakeSecond* a, CShakeCameraPlugin_CStateShakeSecond* b);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CShakeCameraPlugin_CStateShakeSecond* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CShakeCameraPlugin_CStateShakeSecond(p);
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
    UnkSharedPtr(CShakeCameraPlugin_CStateShakeSecond* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    ~UnkSharedPtr() {}
};
struct E { char pad[0x18]; f32 f18; s32 i1C; };
extern "C" {
E* func_00164070(void* p);
f32 func_00164080(void* p);
UnkSharedPtr func_00163F80(void* self, UnkSharedPtr sp, f32 f);
}
extern "C" void func_002AB410(void* self) {
    E* e = func_00164070(self);
    if (func_00164080(self) <= e->f18 / (2.0f * (f32)e->i1C)) return;
    UnkSharedPtr p(new CShakeCameraPlugin_CStateShakeSecond);
    func_00163F80(self, p, 0.0f);
}
