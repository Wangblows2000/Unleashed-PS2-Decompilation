#include "common.h"
class CC_000D85D0 { public: virtual void v0() {} CC_000D85D0(); };
extern "C" void func_000E57E0(void* p);
extern "C" void CVector_Construct2(void* p);
struct T25B520 { s32 v; };
extern "C" s32 func_000E57D0(T25B520* t, s32 a);
extern "C" void func_000E57C0(void* p, s32 v);
class ModeSonicMotionViewer;
extern "C" ModeSonicMotionViewer* D_008730D8;
class ModeSonicMotionViewer : public CC_000D85D0 {
public:
    s32 f4, f8, fC, f10, f14, f18, f1C, f20;
    char o24[8];
    s32 f2C;
    char o30[0x10];
    char o40[0x10];
    ModeSonicMotionViewer();
    virtual void v1();
};
ModeSonicMotionViewer::ModeSonicMotionViewer() {
    f4 = 0; f8 = 0; fC = 0; f10 = 0; f14 = 0; f18 = 0;
    func_000E57E0(o24);
    f2C = 0;
    CVector_Construct2(o30);
    CVector_Construct2(o40);
    if (!D_008730D8) D_008730D8 = this;
    f20 = 0;
    f1C = 0;
    T25B520 t;
    func_000E57C0(o24, func_000E57D0(&t, 0));
}
