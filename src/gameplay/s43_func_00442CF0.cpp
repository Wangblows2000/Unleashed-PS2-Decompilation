#include "common.h"
extern "C" int D_0087F7C4[];
extern "C" char D_007FA958[];
extern "C" char D_007FA868[];
extern "C" char D_007FA8C8[];
extern "C" void func_00681230(void*, void*);
extern "C" void func_002194A0(void* d, void* a, void* b, void* c, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* a, void* b) { func_002194A0(this, a, b, D_007FA8C8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* a, void* b) : Bs(a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00442CF0(char* t) {
    char buf[0x28];
    if (D_0087F7C4[0] == 0) func_00681230(buf, D_007FA958);
    else func_00681230(buf, D_007FA868);
    CSDLIB_RCPtr_CSDLIB_CScene a(t + 0x80C, buf);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
}
