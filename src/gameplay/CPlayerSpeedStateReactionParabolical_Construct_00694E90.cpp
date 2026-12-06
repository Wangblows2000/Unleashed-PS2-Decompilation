#include "common.h"
struct CC_001F94C0 { f32 x, y, z; CC_001F94C0(); };
class CVector { public: CC_001F94C0 m; virtual ~CVector() {} CVector() {} };
class CC_00163E30 { public: virtual void v0() {} CC_00163E30(); };
class CStateMachine_CPlayerContext_CState : public CC_00163E30 { public: char pad8[0x58]; virtual void v0() {} virtual void v1() {} CStateMachine_CPlayerContext_CState() {} };
class CPlayerSpeedContext_CStateSpeedBase : public CStateMachine_CPlayerContext_CState { public: long m60; virtual void v0() {} virtual void v1() {} virtual void v2() {} CPlayerSpeedContext_CStateSpeedBase() { m60 = 0; } };
class CPlayerSpeedStateReactionParabolical : public CPlayerSpeedContext_CStateSpeedBase {
public:
    char pad68[8];
    CVector a; char p80[0x10]; CVector b; char pA0[0x10]; CVector c, d, e;
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    CPlayerSpeedStateReactionParabolical();
};
CPlayerSpeedStateReactionParabolical::CPlayerSpeedStateReactionParabolical() {}
