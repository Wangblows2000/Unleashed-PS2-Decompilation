/*
 * __ct__31CPlayerSpeedPostureShoesSlidingFv -- SLUS_218.46, 0x002E0540, 92 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 4 vtable store(s) at +0x0, 1 zeroed member(s).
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
struct IPosture : CStateMachine_CPlayerContext_CState {
    IPosture() {}
    virtual ~IPosture();
};
struct CPlayerSpeedPostureBridge : IPosture {
    u8 pad5C[0x58];
    u32 unk5C;
    CPlayerSpeedPostureBridge() : unk5C(0) {}
    virtual ~CPlayerSpeedPostureBridge();
};
struct CPlayerSpeedPostureShoesSliding : CPlayerSpeedPostureBridge {
    CPlayerSpeedPostureShoesSliding();
    virtual ~CPlayerSpeedPostureShoesSliding();
};
CPlayerSpeedPostureShoesSliding::CPlayerSpeedPostureShoesSliding() {}
