#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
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
extern "C" void func_001F94C0(void*);
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" {
void func_000D15C0(const std_exception& e);
void* func_000D6BD0(unsigned int);
void func_000E9D30(void* pn, void* p, void* q);
}
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_00851950[];
extern "C" u8 D_00851890[];
struct CC_00163E30 { virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); char pad[0x58]; CC_00163E30(); };
struct CStateMachine_CPlayerSpeedPosture2DCommon_CState : CC_00163E30 { CStateMachine_CPlayerSpeedPosture2DCommon_CState() {} virtual ~CStateMachine_CPlayerSpeedPosture2DCommon_CState(); };
struct CPlayerSpeedPosture2DCommon_CStateToBottomPath : CStateMachine_CPlayerSpeedPosture2DCommon_CState {
    CPlayerSpeedPosture2DCommon_CStateToBottomPath() {}
    virtual ~CPlayerSpeedPosture2DCommon_CStateToBottomPath();
    static void* operator new(unsigned int, void* p) { return p; }
};
struct boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateToBottomPath : boost_detail_sp_counted_base {
    CPlayerSpeedPosture2DCommon_CStateToBottomPath* px_;
    boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateToBottomPath(CPlayerSpeedPosture2DCommon_CStateToBottomPath* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateToBottomPath();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct SC {
    boost_detail_sp_counted_base* pi_;
    SC() {}
    SC(const SC& r) : pi_(r.pi_) { if (pi_) pi_->use_count_++; }
    ~SC() { if (pi_) pi_->release(); }
};
struct SP { void* px; SC pn; };
struct SPD {
    CPlayerSpeedPosture2DCommon_CStateToBottomPath* px;
    SC pn;
    SPD(CPlayerSpeedPosture2DCommon_CStateToBottomPath* p) : px(p) {
        pn.pi_ = 0;
        pn.pi_ = new boost_detail_sp_counted_impl_p_CPlayerSpeedPosture2DCommon_CStateToBottomPath(p);
        if (pn.pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
        func_000E9D30(&pn, p, p);
    }
};
extern "C" {
int func_00164070();
void func_00263F70(int);
int func_00170A40(int);
SP func_001847F0(int);
SP func_00184820(int);
CVector func_00263330(int);
CVector func_00263370(int);
f32 func_0017F480(int);
CVector func_0016F6D0(const CVector&, f32);
CVector func_000ED300(const CVector&, const CVector&);
CVector func_000ED2F0(const CVector&, const CVector&);
void func_00238480(void*, CVector*);
CVector func_002633B0(int);
int func_00182E60(int);
f32 func_001F9300(const CVector&, const CVector&);
SP func_00163F80(void*, f32, SPD);
}

static inline void Spawn(void* a) {
    CPlayerSpeedPosture2DCommon_CStateToBottomPath* p;
    if ((p = (CPlayerSpeedPosture2DCommon_CStateToBottomPath*)func_000D6BD0(0x5C)) != 0) {
        CStateMachineBase_CStateBase_Construct(p);
        *(void**)p = D_00851950;
        *(void**)p = D_00851890;
    }
    SPD sp(p);
    func_00163F80(a, 0.0f, sp);
}

extern "C" void CPlayerSpeedPosture2DCommon_CStateNormal_vfunc05(void* a) {
    int s = func_00164070();
    func_00263F70(s);
    void* q = func_001847F0(func_00170A40(s)).px;
    func_00184820(func_00170A40(s));
    CVector b = func_000ED300(func_00263330(s), func_0016F6D0(func_00263370(s), func_0017F480(func_00170A40(s))));
    CVector c;
    func_00238480(q, &c);
    CVector d = func_002633B0(s);
    if (!func_00182E60(func_00170A40(s))) {
        bool far = func_001F9300(d, func_000ED2F0(c, b)) > 1.0f;
        if (far) Spawn(a);
    }
}
/* CPlayerSpeedPosture2DCommon_CStateNormal_vfunc05 was func_00263400 (address 0x00263400); evidence: analysis/naming/names.csv */
