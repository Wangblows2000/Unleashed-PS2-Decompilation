#include "common.h"
extern "C" char D_007F07C8[], D_007EFED0[];
extern "C" int func_00217440(int h, void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(int s) { func_002194A0(this, (void*)s, D_007F07C8, D_007EFED0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(int s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
struct P { char pad[0x86C]; int h; };
struct S { char pad[0x50]; P* p; };
extern "C" void func_003AF550(S* s) {
    if (!func_00217440(s->p->h, D_007F07C8, D_007EFED0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(s->p->h);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
