#include "common.h"
extern "C" void func_000D6BF0(void*);
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
class CD_000F4F80 { public: virtual ~CD_000F4F80(); char pad[0x10]; };
class CStateMachine_CPlayerSpeedStateTrickJump : public CD_000F4F80 { public: virtual ~CStateMachine_CPlayerSpeedStateTrickJump() {} };
class CD_0017D1C0 { public: char pad[0x18]; ~CD_0017D1C0(); };
class CD_00169AF0 { public: virtual ~CD_00169AF0(); char pad[0x64]; };
class CPlayerSpeedContext_CStateSpeedBase : public CD_00169AF0 { public: virtual ~CPlayerSpeedContext_CStateSpeedBase() {} };
class UnkMid : public CD_0017D1C0 { public: ~UnkMid() {} };
class UnkM68 : public UnkMid { public: ~UnkM68() {} };
class CPlayerSpeedStateTrickJump : public CPlayerSpeedContext_CStateSpeedBase {
public:
    UnkM68 m68;
    CVector m80, m90, ma0, mb0;
    char padc0[4];
    CStateMachine_CPlayerSpeedStateTrickJump mc4;
    virtual ~CPlayerSpeedStateTrickJump() {}
    static void operator delete(void* p) { func_000D6BF0(p); }
};
extern "C" void s75_use(CPlayerSpeedStateTrickJump* p) { delete p; }
