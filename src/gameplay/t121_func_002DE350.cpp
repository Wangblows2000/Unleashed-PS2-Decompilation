#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct CO_000DCC90_000D2760 {
    char pad[0xC];
    CO_000DCC90_000D2760(const char* a);
    ~CO_000DCC90_000D2760();
};
class UnkVirt_002DE350 { public: virtual void v0(); virtual void v1(); virtual void v2(char*); };
class boost_detail_sp_counted_base { public:
    long use_count_; long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref() { ++use_count_; }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
    void release() { if (--use_count_ == 0) { dispose(); weak_release(); } }
};
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); };
class CStateMachine_CPlayerSpeedStateGoal_CState : public CC_00163E30 { public: CStateMachine_CPlayerSpeedStateGoal_CState() {} virtual ~CStateMachine_CPlayerSpeedStateGoal_CState(); };
class CPlayerSpeedStateGoal_CStateToStop : public CStateMachine_CPlayerSpeedStateGoal_CState { public: char pad[0x58]; CPlayerSpeedStateGoal_CStateToStop() {} virtual ~CPlayerSpeedStateGoal_CStateToStop(); };
class boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal_CStateToStop : public boost_detail_sp_counted_base { public: CPlayerSpeedStateGoal_CStateToStop* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal_CStateToStop(CPlayerSpeedStateGoal_CStateToStop* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal_CStateToStop();
    virtual void dispose(); };
extern "C" void func_000D15C0(const std_exception&);
extern "C" void func_000E9D30(void*, CPlayerSpeedStateGoal_CStateToStop*, CPlayerSpeedStateGoal_CStateToStop*);
struct SC {
    boost_detail_sp_counted_base* pi_;
    SC(CPlayerSpeedStateGoal_CStateToStop* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedStateGoal_CStateToStop(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_) pi_->add_ref(); }
    ~SC() { if (pi_) pi_->release(); }
};
struct SP {
    CPlayerSpeedStateGoal_CStateToStop* px;
    SC pn;
    SP(CPlayerSpeedStateGoal_CStateToStop* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" {
extern char* D_008717CC;
char* func_00164070();
SP func_00162200(char*, SP, f32);
void func_0016E590(char*, const CO_000DCC90_000D2760&);
void func_00185AB0(char*, f32);
void func_0016E2C0(char*, int);
}
extern "C" void func_002DE350(char* s) {
    char* p = func_00164070();
    ((UnkVirt_002DE350*)(s + 0x70))->v2(s);
    {
        SP sp(new CPlayerSpeedStateGoal_CStateToStop);
        func_00162200(s + 0x70, sp, 0.0f);
    }
    func_0016E590(p, CO_000DCC90_000D2760(D_008717CC));
    func_00185AB0(p, -1.0f);
    func_0016E2C0(p, 1);
}
