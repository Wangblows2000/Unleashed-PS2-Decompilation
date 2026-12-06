#include "common.h"
class CC_00163E30 { public: virtual void v0() {} CC_00163E30(); };
class CStateMachine_CPlayerContext_CState : public CC_00163E30 { public: virtual void v1() {} };
class CPlayerSpeedContext_CStateSpeedBase : public CStateMachine_CPlayerContext_CState {
public:
  char pad[0x5C]; long x;
  CPlayerSpeedContext_CStateSpeedBase() : x(0) {}
  virtual void v2() {}
};
class CPlayerSpeedContext_CStateBaseOnGround : public CPlayerSpeedContext_CStateSpeedBase {
public:
  int y;
  virtual void v3() {}
  CPlayerSpeedContext_CStateBaseOnGround(int a);
};
CPlayerSpeedContext_CStateBaseOnGround::CPlayerSpeedContext_CStateBaseOnGround(int a) : y(a) {}
