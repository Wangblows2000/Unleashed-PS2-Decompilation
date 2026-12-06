#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(const CVector& o) { func_001F9760(this, &o); }
    virtual ~CVector() {}
};
typedef CVector V;
struct P {
    u8 a;
    u8 b;
    f32 c;
    V v __attribute__((aligned(16)));
    f32 w0, w1, w2, w3;
};
extern "C" P D_00885580;
class CC_00163E30 {
public:
    virtual void v0();
    CC_00163E30();
    char pad[0x58];
};
class CStateMachine_TObjCamera_CState : public CC_00163E30 {
public:
    CStateMachine_TObjCamera_CState() {}
    virtual void v0();
};
class CCameraController : public CStateMachine_TObjCamera_CState {
public:
    CCameraController() {}
    virtual void v0();
};
class CPlayer2DNormalCameraNew : public CCameraController {
public:
    u8 b5C;
    P m60;
    V v90;
    V vA0;
    char padB0[0x10];
    V vC0;
    V vD0;
    V vE0;
    V vF0;
    V v100;
    V v110;
    s32 f120;
    u8 b124;
    CPlayer2DNormalCameraNew();
    virtual void v0();
};
CPlayer2DNormalCameraNew::CPlayer2DNormalCameraNew() : b5C(0), m60(D_00885580), f120(0), b124(1) {}
