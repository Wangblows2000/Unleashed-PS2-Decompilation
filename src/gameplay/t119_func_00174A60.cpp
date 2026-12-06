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
class CStateMachine_CPlayerSpeedPosture3DStandard_CState : public CC_00163E30 {
public:
    CStateMachine_CPlayerSpeedPosture3DStandard_CState() {}
    virtual ~CStateMachine_CPlayerSpeedPosture3DStandard_CState();
};
class CPlayerSpeedPosture3DStandard_CStateLowSpeed : public CStateMachine_CPlayerSpeedPosture3DStandard_CState {
public:
    char pad[0x60 - 4];
    static void* operator new(u32 n) { return func_000D6BD0(n); }
    CPlayerSpeedPosture3DStandard_CStateLowSpeed() {}
    virtual ~CPlayerSpeedPosture3DStandard_CStateLowSpeed();
};
struct boost_detail_sp_counted_impl_p_CPlayerSpeedPosture3DStandard_CStateLowSpeed : boost_detail_sp_counted_base {
    CPlayerSpeedPosture3DStandard_CStateLowSpeed* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedPosture3DStandard_CStateLowSpeed(CPlayerSpeedPosture3DStandard_CStateLowSpeed* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedPosture3DStandard_CStateLowSpeed();
};
extern "C" void func_000E9D30(void* pn, CPlayerSpeedPosture3DStandard_CStateLowSpeed* p, CPlayerSpeedPosture3DStandard_CStateLowSpeed* q);
struct SC {
    boost_detail_sp_counted_base* pi_;
    SC(CPlayerSpeedPosture3DStandard_CStateLowSpeed* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedPosture3DStandard_CStateLowSpeed(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    CPlayerSpeedPosture3DStandard_CStateLowSpeed* px;
    SC pn;
    SP(CPlayerSpeedPosture3DStandard_CStateLowSpeed* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    SP(const SP& r) : px(r.px), pn(r.pn) {}
};
extern "C" {
extern f32 D_00870B04;
void* func_00164070(void* p);
f32 func_00184230(void* p);
void* func_00170A40(void* p);
f32 func_00184210(void* p);
void func_00174CC0(void* p, f32 f, s32 n);
SP func_00163F80(void* self, SP p, f32 f);
}
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_0084BB70[];
extern "C" u8 D_0084BB00[];
extern "C" void func_00174A60(void* self) {
    void* q;
    void* p = func_00164070(self);
    q = func_00170A40(p);
    func_00174CC0(p, func_00184210(q), 1);
    if (func_00184230(q) < D_00870B04) {
        u8* r;
        if ((r = (u8*)func_000D6BD0(0x60)) != 0) {
            CStateMachineBase_CStateBase_Construct(r);
            *(void**)r = D_0084BB70;
            *(void**)r = D_0084BB00;
        }
        SP sp((CPlayerSpeedPosture3DStandard_CStateLowSpeed*)r);
        func_00163F80(self, sp, 0.0f);
    }
}
