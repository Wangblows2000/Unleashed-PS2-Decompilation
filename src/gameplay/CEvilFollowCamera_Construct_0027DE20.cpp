#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
class CC_00163E30 { public: virtual void v0() {} CC_00163E30(); };
class CStateMachine_TObjCamera_CState : public CC_00163E30 { public: virtual void v0() {} CStateMachine_TObjCamera_CState() {} };
class CCameraController : public CStateMachine_TObjCamera_CState { public: virtual void v0() {} CCameraController() {} };
class CEvilFollowCamera : public CCameraController {
public:
    char pad[0x5C - 4];
    int a, b;
    f32 c;
    int d, e;
    f32 f, g;
    int h;
    f32 i, j;
    int k, l, m;
    CVector v1;
    CVector v2;
    CVector v3;
    CVector v4;
    char gap[0x10];
    CVector v5;
    virtual void v0() {}
    CEvilFollowCamera();
};
CEvilFollowCamera::CEvilFollowCamera() : a(0), b(0), c(30.0f), d(0), e(0), f(5.0f), g(10.0f), h(0), i(5.0f), j(10.0f), k(0), l(0), m(0) {}
