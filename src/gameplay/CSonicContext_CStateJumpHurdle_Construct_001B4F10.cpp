#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_00176C80(void*, s32);
class CC_00163E30 { public: virtual void v0() {} CC_00163E30(); };
class CStateMachine_CPlayerContext_CState : public CC_00163E30 { public: virtual void v0() {} CStateMachine_CPlayerContext_CState() {} };
class CPlayerSpeedContext_CStateSpeedBase : public CStateMachine_CPlayerContext_CState { public: char pad[0x5C]; long f60; char pad2[8]; virtual void v0() {} CPlayerSpeedContext_CStateSpeedBase() { f60 = 0; } };
class CVector { public: char pad[0xC]; virtual ~CVector() {} CVector() { func_001F94C0(this); } };
class CSonicContext_CStateJumpHurdle : public CPlayerSpeedContext_CStateSpeedBase { public: CVector vec; virtual void v0() {} CSonicContext_CStateJumpHurdle(); };
CSonicContext_CStateJumpHurdle::CSonicContext_CStateJumpHurdle() { func_00176C80(this, 1); }
