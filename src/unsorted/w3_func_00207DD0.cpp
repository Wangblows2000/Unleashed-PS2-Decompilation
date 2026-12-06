/*
 * __ct__38CPlayerSpeedStateTrickJump_CStateBeginFv -- SLUS_218.46, 0x00207DD0, 68 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 2 vtable store(s) at +0x0, 1 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_00163E30 {
    CC_00163E30();
    virtual ~CC_00163E30();
};
struct CStateMachine_CPlayerSpeedStateTrickJump_CState : CC_00163E30 {
    CStateMachine_CPlayerSpeedStateTrickJump_CState() {}
    virtual ~CStateMachine_CPlayerSpeedStateTrickJump_CState();
};
struct CPlayerSpeedStateTrickJump_CStateBegin : CStateMachine_CPlayerSpeedStateTrickJump_CState {
    u8 pad5C[0x58];
    u32 unk5C;
    CPlayerSpeedStateTrickJump_CStateBegin();
    virtual ~CPlayerSpeedStateTrickJump_CStateBegin();
};
CPlayerSpeedStateTrickJump_CStateBegin::CPlayerSpeedStateTrickJump_CStateBegin() : unk5C(0) {}
