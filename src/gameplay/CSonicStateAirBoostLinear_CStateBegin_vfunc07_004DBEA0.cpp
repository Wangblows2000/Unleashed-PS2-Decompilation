#include "common.h"
extern "C" char* func_00164070(void*);
extern "C" f32 func_00164080(void*);
extern "C" void* func_0018A420(void*);
extern "C" f32* func_0016EF40(void*);
extern "C" void func_0027D160(void*, f32);
extern "C" int func_0027D280(void*);
extern "C" void func_0027D140(void*);
extern "C" void func_0018A3D0(void*, f32, f32);
extern "C" void func_001F94C0(void*);
extern "C" s32 D_0087398C;
extern "C" s32 D_008727A4;
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_000D15C0(const std_exception& e);
struct UnkObjBase {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual ~UnkObjBase();
};
struct CC_00163E30 : UnkObjBase {
    u8 unk[0x60 - 4];
    CC_00163E30();
};
struct CStateMachine_CSonicStateAirBoostLinear_CState : CC_00163E30 {
    CStateMachine_CSonicStateAirBoostLinear_CState() {}
    virtual ~CStateMachine_CSonicStateAirBoostLinear_CState();
};
struct CVector {
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct CSonicStateAirBoostLinear_CStateABoost : CStateMachine_CSonicStateAirBoostLinear_CState {
    CVector m;
    CSonicStateAirBoostLinear_CStateABoost() {}
    virtual ~CSonicStateAirBoostLinear_CStateABoost();
};
struct boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateABoost : boost_detail_sp_counted_base {
    CSonicStateAirBoostLinear_CStateABoost* px_;
    boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateABoost(CSonicStateAirBoostLinear_CStateABoost* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateABoost();
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, CSonicStateAirBoostLinear_CStateABoost* p, CSonicStateAirBoostLinear_CStateABoost* q);
struct SC {
    boost_detail_sp_counted_base* pi_;
    SC() {}
    SC(CSonicStateAirBoostLinear_CStateABoost* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CSonicStateAirBoostLinear_CStateABoost(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
    SC(const SC& o) : pi_(o.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
    SP(CSonicStateAirBoostLinear_CStateABoost* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" void func_000D2760(void*, int);
struct X { char b[8]; ~X() { func_000D2760(this, -1); } };
struct TE { int v; int w; };
struct TR { TE e[5]; };
struct TB { char pad[0xE4]; TR r[1]; };
extern "C" void func_000DCC90(X*, s32);
extern "C" SP func_00163F10(void*, f32, X*);
extern "C" SP func_00163F80(void*, f32, SP);
extern "C" void func_001832D0(void*, CVector*);
struct CMessage {
    int a, b, c;
    CMessage() : a(0) {}
    virtual ~CMessage() {}
};
struct Message_MsgIsPlayerInput : CMessage {
    int v, e;
    Message_MsgIsPlayerInput(int x) : v(x), e(0) {}
    virtual ~Message_MsgIsPlayerInput() {}
};
extern "C" void CSonicStateAirBoostLinear_CStateBegin_vfunc07(char* self) {
    void* s1;
    char* s0 = func_00164070(func_00164070(self));
    TB* t = (TB*)func_00164070(self);
    Message_MsgIsPlayerInput L(t->r[D_0087398C].e[*(int*)(self + 0x60)].v);
    s1 = func_0018A420(s0);
    char* p = func_00164070(self);
    func_0027D160(s1, *func_0016EF40(s0) / *(f32*)(p + 0x198));
    if (func_0027D280(s1)) *(int*)(self + 0x5C) = 1;
    p = func_00164070(self);
    if (func_00164080(self) > *(f32*)(p + 0x19C)) {
        func_0027D140(s1);
        D_0087398C++;
        if (*(int*)(self + 0x5C) == 0) {
            func_0018A3D0(s0, 1.0f, -1.0f);
            {
                CVector v(0.0f, 0.0f, 0.0f);
                func_001832D0(s0, &v);
            }
            X tmp;
            func_000DCC90(&tmp, D_008727A4);
            SP r = func_00163F10(func_00164070(self), 0.0f, &tmp);
        } else {
            SP sp(new CSonicStateAirBoostLinear_CStateABoost());
            func_00163F80(self, 0.0f, sp);
        }
    }
}
/* CSonicStateAirBoostLinear_CStateBegin_vfunc07 was func_004DBEA0 (address 0x004DBEA0); evidence: analysis/naming/names.csv */
