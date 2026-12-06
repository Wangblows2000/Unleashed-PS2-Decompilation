#include "common.h"
class CVector;
extern "C" void func_001F9760(CVector*, const CVector*);
class CVector {
public:
    f32 x, y, z;
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() {
        if (--use == 0) {
            dispose();
            weak_release();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref_copy(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SPD {
    void* px;
    SC pn;
};
struct SPB {
    void* px;
    SC pn;
    SPB(const SPD& r) : px(r.px), pn(r.pn) {}
};
extern "C" CVector D_007C2DD0;
extern "C" char D_0082FCC0[];
struct X { char c; };
struct O { char pad0[0xB4]; s32 mB4; };
extern "C" X* func_00164070(O*);
extern "C" SPD Message_MsgSonicReactionAttackPosition_MakeSharedPtr(const CVector&);
extern "C" void func_0016E8B0(X*, char*, s32, s32, SPB);
extern "C" CVector func_0016DE60(X*);
extern "C" f32 func_001F94F0(const CVector&, const CVector&);
extern "C" CVector func_000ED2F0(const CVector&, const CVector&);
extern "C" CVector func_00188FA0(X*);
extern "C" CVector func_0016F6E0(const CVector&, f32);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" CVector func_0016F6F0(const CVector&, f32);
extern "C" CVector CPlayerSpeedStateReactionAttack_CalcVelocityToTarget(O* o, f32 t) {
    X* x = func_00164070(o);
    CVector target(D_007C2DD0);
    func_0016E8B0(x, D_0082FCC0, 0xCC, o->mB4, Message_MsgSonicReactionAttackPosition_MakeSharedPtr(target));
    f32 d = func_001F94F0(target, func_0016DE60(x)) / t;
    CVector r = func_0016F6F0(
        func_000ED2F0(func_000ED2F0(target, func_0016DE60(x)),
                      func_0016F6D0(func_0016F6D0(func_0016F6E0(func_00188FA0(x), 0.5f), d), d)),
        d);
    return r;
}
/* CPlayerSpeedStateReactionAttack_CalcVelocityToTarget was func_00694780 (address 0x00694780); evidence: analysis/naming/names.csv */
