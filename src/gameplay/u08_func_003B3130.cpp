#include "common.h"
extern "C" const u8 D_00873474 __attribute__((section(".sdata")));
extern "C" f32 D_00871C9C;
extern "C" s32 D_0087C334[];
extern "C" char D_007F1078[];
extern "C" char D_007EFED8[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* p, void* a);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007F1078, D_007EFED8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
struct P { char pad[0x474]; char o474[0x604]; f32 fA78; };
struct S { char pad[0x50]; P* p; };
extern "C" void func_003B3130(S* s) {
    if (!D_00873474) return;
    s->p->fA78 = D_00871C9C * (f32)D_0087C334[0];
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(s->p->o474);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_00217920(s->p->o474, D_007F1078);
}
