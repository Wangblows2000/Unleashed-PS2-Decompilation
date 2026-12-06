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
    char pad[0x5C];
};
class CStateMachine_CPlayerSpeedPosture2DCommon_CState : public CC_00163E30 {
public:
    CStateMachine_CPlayerSpeedPosture2DCommon_CState() {}
    virtual ~CStateMachine_CPlayerSpeedPosture2DCommon_CState();
};
class CPlayerSpeedPosture2DCommon_CStateNormal : public CStateMachine_CPlayerSpeedPosture2DCommon_CState {
public:
    CPlayerSpeedPosture2DCommon_CStateNormal() {}
    virtual ~CPlayerSpeedPosture2DCommon_CStateNormal();
};
struct boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal : boost_detail_sp_counted_base {
    CPlayerSpeedPosture2DCommon_CStateNormal* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal(CPlayerSpeedPosture2DCommon_CStateNormal* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal();
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CPlayerSpeedPosture2DCommon_CStateNormal* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateNormal(p);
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
    UnkSharedPtr(CPlayerSpeedPosture2DCommon_CStateNormal* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
extern "C" UnkSharedPtr func_00162200(void* p, UnkSharedPtr a, f32 f);
extern "C" void func_00170A40(void*);
extern "C" void func_00260E20(char* self) {
    func_00170A40(self);
    {
        UnkSharedPtr sp(new CPlayerSpeedPosture2DCommon_CStateNormal);
        func_00162200(self + 0x60, sp, 0.0f);
    }
    *(u8*)(self + 0xD0) = 0;
}
