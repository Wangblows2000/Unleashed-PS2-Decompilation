#include "common.h"
extern "C" char D_007EFAF0[];
extern "C" char D_007EFBC0[];
extern "C" char D_007EFB88[];
extern "C" char D_007EFB20[];
extern "C" char D_007EFBD0[];
extern "C" char D_007EFB40[];
extern "C" char D_007EFBE0[];
extern "C" char D_007EFB68[];
extern "C" char D_007EFB60[];
extern "C" void* D_00871BC4;
extern "C" void func_00681230(void* d, void* s, int a, ...);
extern "C" void func_00218D20(void* a, void* b, void* c, void* d);
extern "C" void func_0039DC80(void* a);
extern "C" void func_0039D710(void* a);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct BsA { BsA(void* s) { func_002194A0(this, s, D_007EFB68, D_007EFB60, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public BsA { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : BsA(s) {} virtual void v0(); char pad[0x4]; };
struct T16 { char b[32]; };
extern "C" void func_0039DFE0(char* self) {
    T16 t0, t1, t2;
    func_00681230(&t0, D_00871BC4, 0, 0, 0);
    func_00218D20(self + 0x83C, D_007EFAF0, D_007EFBC0, &t0);
    func_00681230(&t1, D_007EFB88, 0);
    func_00218D20(self + 0x83C, D_007EFB20, D_007EFBD0, &t1);
    func_00681230(&t2, D_007EFB88, 0);
    func_00218D20(self + 0x83C, D_007EFB40, D_007EFBE0, &t2);
    func_0039DC80(self);
    func_0039D710(self);
    func_00217920(self + 0x7DC, D_007EFB68);
    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x7DC);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
}
