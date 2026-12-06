/*
 * __ct__23CSonicStateHomingAttackFv -- SLUS_218.46, 0x001BB2C0, 84 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 3 vtable store(s) at +0x0, 2 zeroed member(s).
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
struct CSonicStateHomingAttack : CPlayerSpeedContext_CStateSpeedBase {
    u8 unk68;
    CSonicStateHomingAttack();
    virtual ~CSonicStateHomingAttack();
};
CSonicStateHomingAttack::CSonicStateHomingAttack() : unk68(0) {}
