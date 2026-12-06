#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_0085CD70[];
extern "C" u8 D_0085CC70[];
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class std_exception { public: virtual ~std_exception() {} };
class std_bad_alloc : public std_exception { public: virtual ~std_bad_alloc() {} };
class UnkVirt_004DCA10 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual ~UnkVirt_004DCA10();
    char pad[0x58];
};
typedef UnkVirt_004DCA10 CSonicStateAirBoostLinear_CStateFinish;
class boost_detail_sp_counted_base {
public:
    s64 use; s64 weak;
    boost_detail_sp_counted_base() : use(1), weak(1) {}
    virtual ~boost_detail_sp_counted_base(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
class boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateFinish : public boost_detail_sp_counted_base {
public:
    CSonicStateAirBoostLinear_CStateFinish* ptr;
    boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateFinish(CSonicStateAirBoostLinear_CStateFinish* p) : ptr(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateFinish() {}
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_000D15C0(const std_exception&);
struct Count {
    boost_detail_sp_counted_base* pi;
    Count(CSonicStateAirBoostLinear_CStateFinish* p) : pi(0) {
        pi = new boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateFinish(p);
        if (pi == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
    Count(const Count& r) : pi(r.pi) { if (pi) pi->use++; }
    ~Count() { if (pi) pi->release(); }
};
extern "C" void func_000E9D30(Count*, CSonicStateAirBoostLinear_CStateFinish*, CSonicStateAirBoostLinear_CStateFinish*);
struct SP {
    CSonicStateAirBoostLinear_CStateFinish* px; Count pn;
    SP(CSonicStateAirBoostLinear_CStateFinish* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    SP(const SP& o) : px(o.px), pn(o.pn) {}
};
struct E { char pad[0x1A4]; f32 f1A4; };
struct O { char pad[0x60]; char m60[0x10]; };
extern "C" {
E* func_00164070(void*);
CVector func_0016DE60(E*);
CVector func_000ED2F0(void*, CVector*);
f32 func_001F93A0(CVector*);
SP func_00163F80(O*, SP, f32);
void func_001856E0(E*, s32);
}
extern "C" void func_004DCA10(O* self) {
    CSonicStateAirBoostLinear_CStateFinish* obj;
    E* e = func_00164070(func_00164070(self));
    bool near;
    {
        CVector p = func_0016DE60(e);
        CVector d = func_000ED2F0(self->m60, &p);
        E* o = func_00164070(self);
        near = func_001F93A0(&d) < o->f1A4;
    }
    if (near) {
        {
        if ((obj = (CSonicStateAirBoostLinear_CStateFinish*)func_000D6BD0(0x5C)) != 0) {
            CStateMachineBase_CStateBase_Construct(obj);
            *(void**)obj = D_0085CD70;
            *(void**)obj = D_0085CC70;
        }
        SP sp(obj);
        func_00163F80(self, sp, 0.0f);
        }
        func_001856E0(e, 0x53);
        func_001856E0(e, 0x14);
    }
}
