#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
void* func_00164070(void*);
void* func_00170A40(void*);
void func_00174CC0(void*, s32, f32);
f32 func_00184230(void*);
f32 func_0017F480(void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); char pad[0x58]; };
class CStateMachine_CPlayerSpeedPosture3DStandard_CState : public CC_00163E30 { public: CStateMachine_CPlayerSpeedPosture3DStandard_CState() {} virtual ~CStateMachine_CPlayerSpeedPosture3DStandard_CState() {} };
class CPlayerSpeedPosture3DStandard_CStateHighSpeed : public CStateMachine_CPlayerSpeedPosture3DStandard_CState { public: CPlayerSpeedPosture3DStandard_CStateHighSpeed() {} virtual ~CPlayerSpeedPosture3DStandard_CStateHighSpeed() {} };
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
class boost_detail_sp_counted_impl_p_CPlayerSpeedPosture3DStandard_CStateHighSpeed : public boost_detail_sp_counted_base { public: CPlayerSpeedPosture3DStandard_CStateHighSpeed* p; boost_detail_sp_counted_impl_p_CPlayerSpeedPosture3DStandard_CStateHighSpeed(CPlayerSpeedPosture3DStandard_CStateHighSpeed* q) { p = q; } virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedPosture3DStandard_CStateHighSpeed() {} virtual void dispose(); };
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
    UnkSharedPtr(CPlayerSpeedPosture3DStandard_CStateHighSpeed* t) {
        px = t;
        pn.pi_ = 0;
        pn.pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedPosture3DStandard_CStateHighSpeed(t);
        if (!pn.pi_) {
            delete t;
            std_bad_alloc e;
        }
        func_000E9D30(&pn, t, t);
    }
};
extern "C" f32 D_00870B04;
extern "C" f32 D_0087024C;
extern "C" f32 D_00870B08;
extern "C" UnkSharedPtr func_00163F80(void* self, UnkSharedPtr p, f32 f);
extern "C" void func_001747D0(char* self) {
    void* b;
    void* a = func_00164070(self);
    b = func_00170A40(a);
    func_00174CC0(a, 0, D_00870B04);
    if (func_00184230(b) < D_0087024C * D_00870B04) goto zero;
    {
        *(f32*)(self + 0x5C) += func_0017F480(b);
        if (*(f32*)(self + 0x5C) > D_00870B08) {
            UnkSharedPtr p(new CPlayerSpeedPosture3DStandard_CStateHighSpeed);
            func_00163F80(self, p, 0.0f);
        }
    }
    return;
zero:
    *(f32*)(self + 0x5C) = 0.0f;
}
