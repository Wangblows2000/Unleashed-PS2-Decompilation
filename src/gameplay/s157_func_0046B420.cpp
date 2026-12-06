#include "common.h"
extern "C" char D_007FCC90[];
extern "C" char D_007FCBC0[];
extern "C" char D_007FCBA0[];
extern "C" char D_007FCBB0[];
extern "C" char D_007FCC88[];
extern "C" char D_007FCCA0[];
extern "C" char D_007FCCB0[];
extern "C" u8 D_008737BC;
extern "C" void func_0046B630(void* a);
extern "C" void func_00467650(void* a);
extern "C" s32 func_0046DA20(void* a);
extern "C" s32 func_00681230(void* d, void* f, void* s);
extern "C" s32 func_00217440(void* a, void* b, void* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0046B420(char* self) {
    func_0046B630(self);
    if (func_00217440(self + 0x24C, D_007FCC90, D_007FCBC0) == 0) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, D_007FCC90, D_007FCBC0); CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (D_008737BC) {
        char b1[0x20];
        if ((func_0046DA20(self) & 0xFF) == 0) func_00681230(b1, D_007FCBA0, D_007FCBC0);
        else func_00681230(b1, D_007FCBB0, D_007FCBC0);
        { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, D_007FCC88, b1); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    }
    char b2[0x20];
    if ((func_0046DA20(self) & 0xFF) == 0) func_00681230(b2, D_007FCBA0, D_007FCBC0);
    else func_00681230(b2, D_007FCBB0, D_007FCBC0);
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, D_007FCCA0, b2); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    char b3[0x20];
    if ((func_0046DA20(self) & 0xFF) == 0) func_00681230(b3, D_007FCBA0, D_007FCBC0);
    else func_00681230(b3, D_007FCBB0, D_007FCBC0);
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, D_007FCCB0, b3); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    func_00467650(self);
}
