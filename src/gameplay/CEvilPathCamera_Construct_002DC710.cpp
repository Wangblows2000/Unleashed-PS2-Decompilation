#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
class CC_00163E30 { public: virtual void v0(); CC_00163E30(); char pad[0x5C - 4]; };
class CStateMachine_TObjCamera_CState : public CC_00163E30 { public: virtual void v0(); CStateMachine_TObjCamera_CState() {} };
class CCameraController : public CStateMachine_TObjCamera_CState { public: virtual void v0(); CCameraController() {} };
class CEvilPathCamera : public CCameraController {
public:
    s32 i5C; f32 f60; s32 i64; s32 i68; f32 f6C; f32 f70; s32 i74; f32 f78; f32 f7C;
    s32 i80; s32 i84; s32 i88; s32 i8C; s32 i90; char p94[0xA0 - 0x94];
    CVector va, vb, vc, vd, ve, vf;
    virtual void v0();
    CEvilPathCamera();
};
CEvilPathCamera::CEvilPathCamera()
    : i5C(-1), f60(30.0f), i64(0), i68(0), f6C(5.0f), f70(10.0f), i74(0), f78(5.0f), f7C(10.0f),
      i80(0), i84(0), i88(0), i8C(0), i90(0) {}
