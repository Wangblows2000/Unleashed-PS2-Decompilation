#include "common.h"
extern "C" char D_008029D0[];
extern "C" void func_002194A0(void* d, void* s, void* a, int b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, int a, int b) { func_002194A0(this, s, D_008029D0, a, b); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, int a, int b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct E { s8 a; s8 b; };
extern "C" void func_004AB300(char* self, char* p, int a, int b) {
    if ((*(E**)(self + 0x2B0))[*(int*)(p + 0x18)].b == -2) return;
    if (*(int*)(p + 0x1C) < 0) {
        CSDLIB_RCPtr_CSDLIB_CScene o(p, a, b);
        CSDLIB_RCPtrAbs_Construct2(&o, 0);
    }
}
