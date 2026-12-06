#include "common.h"
extern "C" char D_007F0960[];
extern "C" char D_007F0970[];
extern "C" char D_007EFED8[];
extern "C" char D_007EFED0[];
struct G { char pad[0x38]; int v; };
extern "C" G* D_00872F48;
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003AAA20(char* self) {
    int x = D_00872F48->v ^ 1; int c = x < 1u;
    if (c) {
        func_00217920(self + 0x7DC, D_007F0960);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x7DC, D_007F0960, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else {
        func_00217920(self + 0x7DC, D_007F0970);
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x7DC, D_007F0970, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
}
