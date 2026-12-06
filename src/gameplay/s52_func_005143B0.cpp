#include "common.h"
extern "C" char D_008166F8[];
extern "C" char D_00816580[];
extern "C" s32 func_00217440(void* a, void* b, void* c);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_00816580, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_005143B0(void* t, void* a) {
    if (func_00217440(t, a, D_008166F8) != 0) {
        func_00217920(t, a);
        CSDLIB_RCPtr_CSDLIB_CScene l(t, a);
        CSDLIB_RCPtrAbs_Construct2(&l, 0);
    }
}
