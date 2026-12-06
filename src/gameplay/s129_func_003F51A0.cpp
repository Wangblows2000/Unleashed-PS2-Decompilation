#include "common.h"
extern "C" char D_007F58C8[];
extern "C" char D_007F58E0[];
extern "C" char D_007F5900[];
extern "C" char D_007F5818[];
extern "C" void func_00217920(void* s, void* k);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* k) { func_002194A0(this, s, k, D_007F5818, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* k) : Bs(s, k) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003F51A0(char* self) {
    if (*(int*)(self + 0xA4) == 0) {
        func_00217920(self + 0x70, D_007F58C8);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x70, D_007F58C8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (*(int*)(self + 0xA8) == 0) {
        func_00217920(self + 0x70, D_007F58E0);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x70, D_007F58E0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else {
        func_00217920(self + 0x70, D_007F5900);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x70, D_007F5900);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
