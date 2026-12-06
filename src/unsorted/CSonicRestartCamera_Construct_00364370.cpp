/*
 * __ct__19CSonicRestartCameraFv -- SLUS_218.46, 0x00364370, 80 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x00163E30, 3 vtable store(s) at +0x0, 1 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_00163E30 {
    CC_00163E30();
    virtual ~CC_00163E30();
};
struct CStateMachine_TObjCamera_CState : CC_00163E30 {
    CStateMachine_TObjCamera_CState() {}
    virtual ~CStateMachine_TObjCamera_CState();
};
struct CCameraController : CStateMachine_TObjCamera_CState {
    CCameraController() {}
    virtual ~CCameraController();
};
struct CSonicRestartCamera : CCameraController {
    u8 pad5C[0x58];
    u32 unk5C;
    CSonicRestartCamera();
    virtual ~CSonicRestartCamera();
};
CSonicRestartCamera::CSonicRestartCamera() : unk5C(0) {}
