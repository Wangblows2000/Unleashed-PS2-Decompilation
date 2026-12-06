#include "common.h"
class CC_00163E30 { public: virtual void v0() {} char pad[0x58]; CC_00163E30(); };
extern "C" void func_001F94C0(void*);
class CVector { public: char pad[0xC]; virtual void v0() {} CVector() { func_001F94C0(this); } };
class CStateMachine_TObjCamera_CState : public CC_00163E30 { public: virtual void v0() {} };
class CCameraController : public CStateMachine_TObjCamera_CState { public: virtual void v0() {} };
class CSonicOffsetCamera : public CCameraController {
public:
    int a, b, c; f32 d, e; int f; f32 g; int h, i, j, k, l; int pad8c;
    CVector m0, m1, m2;
    virtual void v0() {}
    CSonicOffsetCamera();
};
CSonicOffsetCamera::CSonicOffsetCamera() : a(0), b(0), c(0), d(5.0f), e(-5.0f), f(0), g(1.0f), h(0), i(0), j(0), k(0), l(0) {}
