#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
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
class CStateMachine_CSonicStateAirBoostLinear_CState : public CC_00163E30 { public: CStateMachine_CSonicStateAirBoostLinear_CState() {} virtual ~CStateMachine_CSonicStateAirBoostLinear_CState(); };
class CSonicStateAirBoostLinear_CStateBegin : public CStateMachine_CSonicStateAirBoostLinear_CState { public: char pad[0x60]; CSonicStateAirBoostLinear_CStateBegin() {} virtual ~CSonicStateAirBoostLinear_CStateBegin(); };
class boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateBegin : public boost_detail_sp_counted_base { public: CSonicStateAirBoostLinear_CStateBegin* px_;
    boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateBegin(CSonicStateAirBoostLinear_CStateBegin* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateBegin();
    virtual void dispose(); };
extern "C" void func_000D15C0(const std_exception&);
extern "C" void func_000E9D30(void*, CSonicStateAirBoostLinear_CStateBegin*, CSonicStateAirBoostLinear_CStateBegin*);
struct SC {
    boost_detail_sp_counted_base* pi_;
    SC(CSonicStateAirBoostLinear_CStateBegin* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateBegin(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_) pi_->add_ref(); }
    ~SC() { if (pi_) pi_->release(); }
};
struct SP {
    CSonicStateAirBoostLinear_CStateBegin* px;
    SC pn;
    SP(CSonicStateAirBoostLinear_CStateBegin* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" {
extern s32 D_008731D0;
char* func_00164070();
void func_001DC480(char*);
CVector func_00183250(char*);
void func_001859B0(char*, CVector*);
void func_001871A0(char*, f32);
void func_001856E0(char*, int);
void func_00188DC0(char*, s32);
SP func_00162200(char*, SP, f32);
}
extern "C" void CSonicStateAirBoostLinear_EnterStateBegin(char* s) {
    char* p = func_00164070();
    func_001DC480(p);
    {
        CVector v = func_00183250(p);
        func_001859B0(p, &v);
    }
    func_001871A0(p, -1.0f);
    func_001856E0(p, 0x15);
    func_00188DC0(p, D_008731D0);
    SP sp(new CSonicStateAirBoostLinear_CStateBegin);
    func_00162200(s + 0x68, sp, 0.0f);
}
/* CSonicStateAirBoostLinear_EnterStateBegin was func_004DB700 (address 0x004DB700); evidence: analysis/naming/names.csv */
