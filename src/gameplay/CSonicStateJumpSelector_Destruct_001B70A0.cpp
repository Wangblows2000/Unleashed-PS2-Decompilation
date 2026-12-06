#include "common.h"
extern "C" void func_00169AF0(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000FAF80(void* p);
extern "C" s32 D_00872EDC;
extern "C" u8 D_00872ED8;
extern "C" u8 D_00880230[];
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct M70 { char pad[0x20]; CVector a; char pad2[0x10]; CVector b; };
class CPlayerSpeedContext_CStateSpeedBase {
public:
    virtual ~CPlayerSpeedContext_CStateSpeedBase() { func_00169AF0(this, 0); }
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class CSonicStateJumpSelector : public CPlayerSpeedContext_CStateSpeedBase {
public:
    char pad4[0x68 - 0x4];
    u8 b68;
    char pad69[0x70 - 0x69];
    M70 m70;
    virtual ~CSonicStateJumpSelector();
};
CSonicStateJumpSelector::~CSonicStateJumpSelector() {
    if (b68 && D_00872EDC > 0) {
        if (--D_00872EDC == 0) {
            func_000FAF80(D_00880230);
            D_00872ED8 = 0;
        }
        b68 = 0;
    }
}
