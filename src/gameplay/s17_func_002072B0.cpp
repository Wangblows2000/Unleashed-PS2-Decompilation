#include "common.h"
extern "C" void func_001F9760(void*, void*);
extern char D_007C2DD0[];
class CVector { public: char pad[0xC]; virtual ~CVector() {} char q[0x20]; CVector(void* s) { func_001F9760(this, s); } };
class CC_00163E30 { public: virtual void v0() {} char pad[0x5C]; CC_00163E30(); };
class CStateMachine_CPlayerContext_CState : public CC_00163E30 { public: virtual void v0() {} CStateMachine_CPlayerContext_CState() {} };
class CPlayerSpeedContext_CStateSpeedBase : public CStateMachine_CPlayerContext_CState { public: virtual void v0() {} s64 z; char pad2[8]; CPlayerSpeedContext_CStateSpeedBase() : z(0) {} };
class CPlayerSpeedStateReactionLand : public CPlayerSpeedContext_CStateSpeedBase {
public:
    CVector m1;
    virtual void v0() {}
    CPlayerSpeedStateReactionLand();
};
CPlayerSpeedStateReactionLand::CPlayerSpeedStateReactionLand() : m1(D_007C2DD0) {}
