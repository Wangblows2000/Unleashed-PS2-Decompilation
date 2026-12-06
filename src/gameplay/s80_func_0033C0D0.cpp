#include "common.h"
extern "C" char D_007D4FB0[];
extern "C" char D_007D51B0[];
extern "C" char D_007D51C0[];
extern "C" char D_007D51D0[];
extern "C" char D_007D51E0[];
extern "C" void* D_00872F48;
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217600(void* a, void* b, f32 f);
extern "C" int func_001ED7D0(void* a, int b, int c);
struct Tmp { char b[0x20]; };
extern "C" void func_00681230(Tmp* out, void* s);
struct Bs { Bs(void* s, void* n, void* d) { func_002194A0(this, s, n, d, 5); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* n, void* d) : Bs(s, n, d) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0033C0D0(char* self) {
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1BC, D_007D51B0, D_007D51C0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_00217600(self + 0x1BC, D_007D51B0, 0.0f);
    Tmp t;
    if (!func_001ED7D0(D_00872F48, 0, 0)) func_00681230(&t, D_007D51D0);
    else func_00681230(&t, D_007D51E0);
    {
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x1BC, &t, D_007D4FB0);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    func_00217600(self + 0x1BC, &t, 0.0f);
}
