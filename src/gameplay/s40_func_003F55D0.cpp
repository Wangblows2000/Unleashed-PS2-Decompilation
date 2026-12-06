#include "common.h"
extern "C" char D_007F58C8[];
extern "C" char D_007F5818[];
extern "C" void func_00217920(void* d, char* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007F58C8, D_007F5818, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003F55D0(char* self) {
    if (*(int*)(self + 0xA4) == 0) {
        func_00217920(self + 0x70, D_007F58C8);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x70);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
