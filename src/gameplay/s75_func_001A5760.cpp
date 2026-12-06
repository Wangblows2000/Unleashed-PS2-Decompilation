#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception { virtual ~std_exception() {} };
struct std_bad_alloc : std_exception {};
extern "C" void func_000D15C0(const std_exception& e);
extern "C" void func_001F94C0(void*);
struct CVector { f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
struct UnkSub { u8 a[0x30]; CVector v; u8 b[0x10]; UnkSub() {} };
struct UnkObjBase {
    virtual void unk_v0(); virtual void unk_v1(); virtual void unk_v2(); virtual ~UnkObjBase();
};
struct CC_00163E30 : UnkObjBase { u8 unk[0x60 - 4]; CC_00163E30(); };
struct CStateMachine_CPlayerContext_CState : CC_00163E30 { CStateMachine_CPlayerContext_CState() {} virtual ~CStateMachine_CPlayerContext_CState(); };
struct CPlayerSpeedContext_CStateSpeedBase : CStateMachine_CPlayerContext_CState { long unk60; CPlayerSpeedContext_CStateSpeedBase() : unk60(0) {} virtual ~CPlayerSpeedContext_CStateSpeedBase(); };
struct CSonicStateSelectJump : CPlayerSpeedContext_CStateSpeedBase {
    u8 unkp[0x70 - 0x68];
    UnkSub s;
    CSonicStateSelectJump() {}
    virtual ~CSonicStateSelectJump();
};
struct boost_detail_sp_counted_impl_p_CSonicStateSelectJump : boost_detail_sp_counted_base {
    CSonicStateSelectJump* px_;
    boost_detail_sp_counted_impl_p_CSonicStateSelectJump(CSonicStateSelectJump* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CSonicStateSelectJump();
};
extern "C" void func_000E9D30(void* pn, CSonicStateSelectJump* p, CSonicStateSelectJump* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CSonicStateSelectJump* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CSonicStateSelectJump(p);
        if (pi_ == 0) { delete p; func_000D15C0(std_bad_alloc()); }
    }
};
struct UnkSharedPtr {
    CSonicStateSelectJump* px;
    UnkSharedCount pn;
    UnkSharedPtr(CSonicStateSelectJump* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr CSonicStateSelectJump_MakeSharedPtr() { return UnkSharedPtr(new CSonicStateSelectJump()); }
/* CSonicStateSelectJump_MakeSharedPtr was func_001A5760 (address 0x001A5760); evidence: analysis/naming/names.csv */
