#include "common.h"
extern "C" char D_007FBC50[];
extern "C" char D_007FBC48[];
extern "C" char D_007FBBE0[];
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct O { char pad[0xF0]; void* f0; };
extern "C" void MoveUpDownScenes_PlayIdle(char* self) {
    if (!func_00217440((*(O**)(self + 0x108))->f0, D_007FBC50, D_007FBBE0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a((*(O**)(self + 0x108))->f0, D_007FBC50, D_007FBBE0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (!func_00217440((*(O**)(self + 0x108))->f0, D_007FBC48, D_007FBBE0)) {
        CSDLIB_RCPtr_CSDLIB_CScene b((*(O**)(self + 0x108))->f0, D_007FBC48, D_007FBBE0);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    *(int*)(self + 0x44) = 0;
    *(int*)(self + 0x40) = 0;
}
/* MoveUpDownScenes_PlayIdle was func_00459FC0 (address 0x00459FC0); evidence: analysis/naming/names.csv */
