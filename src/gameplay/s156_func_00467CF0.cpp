#include "common.h"
extern "C" char D_007FC9D0[];
extern "C" char D_007FC9E0[];
extern "C" char D_007FCA00[];
extern "C" char D_007FCA20[];
extern "C" char D_007FCA30[];
extern "C" char D_007FCA50[];
extern "C" char D_007FCAC8[];
extern "C" int func_0046DA20(void* s);
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Obj { char pad0[0x3EC]; char s3ec[0x44]; char s430[0xBF0 - 0x430]; int st; };
extern "C" void func_00467CF0(Obj* self) {
    CSDLIB_RCPtr_CSDLIB_CScene a(self->s3ec, D_007FC9D0, D_007FCAC8);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    CSDLIB_RCPtr_CSDLIB_CScene b(self->s430, D_007FC9D0, D_007FCAC8);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    CSDLIB_RCPtr_CSDLIB_CScene c(self->s430, D_007FC9E0, D_007FCAC8);
    CSDLIB_RCPtrAbs_Construct2(&c, 0);
    CSDLIB_RCPtr_CSDLIB_CScene d(self->s430, D_007FCA00, D_007FCAC8);
    CSDLIB_RCPtrAbs_Construct2(&d, 0);
    CSDLIB_RCPtr_CSDLIB_CScene e(self->s430, D_007FCA20, D_007FCAC8);
    CSDLIB_RCPtrAbs_Construct2(&e, 0);
    CSDLIB_RCPtr_CSDLIB_CScene f(self->s430, D_007FCA50, D_007FCAC8);
    CSDLIB_RCPtrAbs_Construct2(&f, 0);
    CSDLIB_RCPtr_CSDLIB_CScene g(self->s430, D_007FCA30, D_007FCAC8);
    CSDLIB_RCPtrAbs_Construct2(&g, 0);
    if (!(u8)func_0046DA20(self)) {
        func_00217920(self->s430, D_007FC9D0);
        if (self->st == 2) {
            func_00217920(self->s430, D_007FC9E0);
            func_00217920(self->s430, D_007FCA00);
        }
    } else {
        func_00217920(self->s430, D_007FCA20);
        if (self->st == 2) func_00217920(self->s430, D_007FCA30);
    }
}
