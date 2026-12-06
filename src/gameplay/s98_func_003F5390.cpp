#include "common.h"
extern "C" char D_007F58C8[];
extern "C" char D_007F58E0[];
extern "C" char D_007F5900[];
extern "C" char D_007F5918[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* a) { func_002194A0(this, s, a, D_007F5918, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003F5390(char* self) {
    if (*(int*)(self + 0xA4) == 0) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x70, D_007F58C8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (*(int*)(self + 0xA8) == 0) {
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x70, D_007F58E0);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene c(self + 0x70, D_007F5900);
        CSDLIB_RCPtrAbs_Construct2(&c, 0);
    }
}
