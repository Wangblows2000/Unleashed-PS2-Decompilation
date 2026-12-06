#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct CD_000F78D0 { virtual ~CD_000F78D0(); char pad[0x8C]; };
class CCameraController : public CD_000F78D0 { public: virtual ~CCameraController() {} };
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class CEvil2PosCamera : public CCameraController {
public:
    CVector m0, m1, m2, m3, m4;
    virtual ~CEvil2PosCamera();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CEvil2PosCamera::~CEvil2PosCamera() {}
