#include "common.h"
extern "C" char D_007F0720[];
extern "C" char D_007EFED0[];
extern "C" char* D_00872F48;
extern "C" int func_001ED7D0(void* a, int b, int c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007F0720, D_007EFED0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
struct P { char pad[0x870]; void* v; };
struct S { char pad[0x50]; P* p; };
extern "C" void func_003A6E00(S* self) {
    if (func_001ED7D0(D_00872F48, 0, 0) != 1) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self->p->v);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
