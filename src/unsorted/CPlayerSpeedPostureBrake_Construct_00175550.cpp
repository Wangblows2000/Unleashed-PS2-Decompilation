/*
 * __ct__24CPlayerSpeedPostureBrakeFv -- SLUS_218.46, 0x00175550, 96 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 4 vtable store(s) at +0x0, 2 zeroed member(s).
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
struct CPlayerSpeedPostureBrake : CPlayerSpeedPostureBridge {
    u8 pad64[0x4];
    u32 unk64;
    CPlayerSpeedPostureBrake();
    virtual ~CPlayerSpeedPostureBrake();
};
CPlayerSpeedPostureBrake::CPlayerSpeedPostureBrake() : unk64(0) {}
