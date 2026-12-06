/*
 * __ct__25CSonicStateSpinJumpGroundFv -- SLUS_218.46, 0x003C41C0, 88 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 3 vtable store(s) at +0x0, 3 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_00163E30 {
    CC_00163E30();
    virtual ~CC_00163E30();
};
struct CStateMachine_CPlayerContext_CState : CC_00163E30 {
    CStateMachine_CPlayerContext_CState() {}
    virtual ~CStateMachine_CPlayerContext_CState();
};
struct CPlayerSpeedContext_CStateSpeedBase : CStateMachine_CPlayerContext_CState {
    u8 pad60[0x5C];
    s64 unk60;
    CPlayerSpeedContext_CStateSpeedBase() : unk60(0) {}
    virtual ~CPlayerSpeedContext_CStateSpeedBase();
};
struct CSonicStateSpinJumpGround : CPlayerSpeedContext_CStateSpeedBase {
    u32 unk68;
    u8 unk6C;
    CSonicStateSpinJumpGround();
    virtual ~CSonicStateSpinJumpGround();
};
CSonicStateSpinJumpGround::CSonicStateSpinJumpGround() : unk68(0), unk6C(0) {}
