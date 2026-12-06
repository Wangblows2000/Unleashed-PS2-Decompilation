// Family template: boost::shared_ptr<T>(new T) returned by value (hidden pointer), T (size 0x78, at least 0x68) = out-of-line base
// constructor CC_00163E30 (size 0x60), then inline constructors of three intermediate classes (vtables 0084B4B0, 0084BD20, 00854DF0) and the
// final class CSonicStateBobsleighSpring; CPlayerSpeedContext_CStateSpeedBase zeroes the 64-bit value at +0x60. Heap-allocated shared_count (impl vtable 0084D170; fixed base
// vtables 0x0084A720, 0x0084A6A0, 0x0084A6B0) and failure path (virtual delete p, throw_exception 0x000D15C0) as in
// boost_shared_ptr_new. Names and fields UNKNOWN.
// SYMBOL: CSonicStateBobsleighSpring_MakeSharedPtr
#include "common.h"
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct std_exception {
    virtual ~std_exception() {}
};
struct std_bad_alloc : std_exception {
};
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
struct CStateMachine_CPlayerContext_CState : CC_00163E30 {
    CStateMachine_CPlayerContext_CState() {}
    virtual ~CStateMachine_CPlayerContext_CState();
};
struct CPlayerSpeedContext_CStateSpeedBase : CStateMachine_CPlayerContext_CState {
    long unk60;
    CPlayerSpeedContext_CStateSpeedBase() : unk60(0) {}
    virtual ~CPlayerSpeedContext_CStateSpeedBase();
};
struct CPlayerSpeedContext_CStateJumpSpringBase : CPlayerSpeedContext_CStateSpeedBase {
    u8 unkp[0x74 - 0x68];
    int unk74;
    CPlayerSpeedContext_CStateJumpSpringBase() : unk74(0) {}
    virtual ~CPlayerSpeedContext_CStateJumpSpringBase();
};
struct CSonicStateBobsleighSpring : CPlayerSpeedContext_CStateJumpSpringBase {
#if 0x78 - 0x78 > 0
    u8 unkt[0x78 - 0x78];
#endif
    CSonicStateBobsleighSpring() {}
    virtual ~CSonicStateBobsleighSpring();
};
struct boost_detail_sp_counted_impl_p_CSonicStateBobsleighSpring : boost_detail_sp_counted_base {
    CSonicStateBobsleighSpring* px_;
    boost_detail_sp_counted_impl_p_CSonicStateBobsleighSpring(CSonicStateBobsleighSpring* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CSonicStateBobsleighSpring();
};
extern "C" void func_000E9D30(void* pn, CSonicStateBobsleighSpring* p, CSonicStateBobsleighSpring* q);
struct UnkSharedCount {
    boost_detail_sp_counted_base* pi_;
    UnkSharedCount(CSonicStateBobsleighSpring* p) : pi_(0) {
        pi_ = new boost_detail_sp_counted_impl_p_CSonicStateBobsleighSpring(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
    }
};
struct UnkSharedPtr {
    CSonicStateBobsleighSpring* px;
    UnkSharedCount pn;
    UnkSharedPtr(CSonicStateBobsleighSpring* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" UnkSharedPtr CSonicStateBobsleighSpring_MakeSharedPtr() {
    return UnkSharedPtr(new CSonicStateBobsleighSpring());
}
/* CSonicStateBobsleighSpring_MakeSharedPtr was func_001AD9C0 (address 0x001AD9C0); evidence: analysis/naming/names.csv */
