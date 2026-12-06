#include "common.h"
extern "C" char D_007FA9E0[];
extern "C" char D_007FA990[];
extern "C" char D_007FA980[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* p, void* q);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FA990, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00444BD0(char* self) {
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x824, D_007FA9E0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    {
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x824, D_007FA980);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    func_00217920(self + 0x824, D_007FA9E0);
    func_00217920(self + 0x824, D_007FA980);
}
