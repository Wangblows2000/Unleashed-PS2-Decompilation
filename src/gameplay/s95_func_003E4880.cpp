#include "common.h"
extern "C" char D_007F4D40[];
extern "C" char D_007F4D60[];
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, int b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* nm, int a) { func_002194A0(this, s, nm, a, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* nm, int a) : Bs(s, nm, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E4880(char* self, int arg) {
    func_00217920(self + 0x430, D_007F4D40);
    func_00217920(self + 0x430, D_007F4D60);
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x430, D_007F4D40, arg);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    {
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x430, D_007F4D60, arg);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
}
