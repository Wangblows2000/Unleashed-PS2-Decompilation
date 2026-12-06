#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000FAF80(void* p);
extern "C" char D_008855C0[];
extern "C" s32 D_0087323C;
extern "C" u8 D_00873238;
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
class CD_000F78D0 { public: virtual ~CD_000F78D0(); };
class CCameraController : public CD_000F78D0 { public: virtual ~CCameraController() {} };
struct Sub60 { char pad[0x10]; CVector v; };
class CPlayer2DNormalCameraNew : public CCameraController {
public:
    char pad4[0x58];
    u8 f5C;
    char pad5D[3];
    Sub60 s60;
    char pad80[0x10];
    CVector v90;
    CVector vA0;
    char padB0[0x10];
    CVector vC0;
    CVector vD0;
    CVector vE0;
    CVector vF0;
    CVector v100;
    CVector v110;
    virtual ~CPlayer2DNormalCameraNew();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CPlayer2DNormalCameraNew::~CPlayer2DNormalCameraNew() {
    if (f5C) {
        if (D_0087323C > 0) {
            if (--D_0087323C == 0) {
                func_000FAF80(D_008855C0);
                D_00873238 = 0;
            }
            f5C = 0;
        }
    }
}
