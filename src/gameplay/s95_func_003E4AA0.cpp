#include "common.h"
extern "C" char D_007F4D60[];
extern "C" char D_007F4DB0[];
extern "C" char D_007F4DC0[];
extern "C" char D_007F4DD8[];
extern "C" s32 func_0046DA20();
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* nm, void* a) { func_002194A0(this, s, nm, a, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* nm, void* a) : Bs(s, nm, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E4AA0(char* self) {
    if (!(func_0046DA20() & 0xFF)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x430, D_007F4D60, D_007F4DB0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217920(self + 0x430, D_007F4D60);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x430, D_007F4DC0, D_007F4DD8);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
        func_00217920(self + 0x430, D_007F4DC0);
    }
}
