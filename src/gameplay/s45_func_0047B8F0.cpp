#include "common.h"
extern "C" char D_007FE088[];
extern "C" char D_007FE098[];
extern "C" char D_007FDE68[];
extern "C" void func_002172B0(void* p);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* n) { func_002194A0(this, s, n, D_007FDE68, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* n) : Bs(s, n) {} virtual void v0(); char pad[4]; };
extern "C" void func_0047B8F0(char* self) {
    func_002172B0(self + 0x5EC);
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x5EC, D_007FE088);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    {
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x5EC, D_007FE098);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    self[0x604] = 1;
}
