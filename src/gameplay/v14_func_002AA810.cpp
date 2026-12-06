#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
class boost_detail_sp_counted_base {
public:
    s64 use; s64 weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
    virtual ~boost_detail_sp_counted_base();
    virtual void dispose();
    virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
inline void* operator new(unsigned int, void* p) { return p; }
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CC_00163E30();
    static void* operator new(unsigned int, void* p) { return p; }
    static void operator delete(void* p);
};
class CStateMachine_CBoostCameraPlugin_CState : public CC_00163E30 { public: CStateMachine_CBoostCameraPlugin_CState() {} virtual void v0(); };
class CBoostCameraPlugin_CStateNoBoost : public CStateMachine_CBoostCameraPlugin_CState { public: CBoostCameraPlugin_CStateNoBoost() {} virtual void v0(); char pad[0x58]; };
typedef CBoostCameraPlugin_CStateNoBoost D;
class boost_detail_sp_counted_impl_p_CBoostCameraPlugin_CStateNoBoost : public boost_detail_sp_counted_base { public: D* p; boost_detail_sp_counted_impl_p_CBoostCameraPlugin_CStateNoBoost(D* q) : p(q) {} virtual void dispose(); };
class std_exception { public: std_exception() {} virtual ~std_exception() {} virtual const char* what() const; };
class std_bad_alloc : public std_exception { public: std_bad_alloc() {} virtual ~std_bad_alloc() {} virtual const char* what() const; };
extern "C" void CStateMachineBase_CStateBase_Construct(void* p);
extern "C" u8 D_00852660[];
extern "C" u8 D_00852520[];
extern "C" void func_000D15C0(const std_exception& e);
struct SC {
    boost_detail_sp_counted_base* pi;
    SC(D* p) : pi(0) {
        pi = new boost_detail_sp_counted_impl_p_CBoostCameraPlugin_CStateNoBoost(p);
        if (pi == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->use++; }
    ~SC() { if (pi != 0) pi->release(); }
};
extern "C" void func_000E9D30(SC* pn, D* a, D* b);
struct SP {
    D* px; SC pn;
    SP(D* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct O { char pad[0x30]; f32 f30; f32 f34; };
extern s32 D_008709F4;
extern f32 D_00871488;
extern f32 D_0087148C;
extern f32 D_00871490;
extern f32 D_00871494;
extern "C" O* func_00164070(void* self);
extern "C" void func_00168CE0(O* o);
extern "C" f32 func_001640A0(void* self);
extern "C" f32 func_00164080(void* self);
extern "C" void func_001F9920(void* p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern "C" void func_002AA130(O* o, f32 t);
extern "C" SP func_00163F80(void* self, SP sp, f32 f);
extern "C" void func_002AA810(void* self) {
    O* o = func_00164070(self);
    func_00168CE0(o);
    f32 lim = 9.587378e-05f * (f32)D_008709F4;
    func_001F9920(&o->f34, o->f30, lim, 0.017453289f * D_00871488, 0.017453289f * D_0087148C,
                  0.017453289f * D_00871490, func_001640A0(self));
    o->f30 = o->f30 + o->f34 * func_001640A0(self);
    if (0.0f < o->f34) {
        if (lim < o->f30) o->f30 = lim;
    } else {
        if (o->f30 < lim) o->f30 = lim;
    }
    f32 r = 1.0f - func_00164080(self) / D_00871494;
    f32 t = (0.0f > r) ? 0.0f : r;
    func_002AA130(o, t);
    if (func_00164080(self) <= D_00871494) return;
    D* p;
    if ((p = (D*)func_000D6BD0(0x5C)) != 0) {
        CStateMachineBase_CStateBase_Construct(p);
        *(void**)p = D_00852660;
        *(void**)p = D_00852520;
    }
    SP sp(p);
    func_00163F80(self, sp, 0.0f);
}
