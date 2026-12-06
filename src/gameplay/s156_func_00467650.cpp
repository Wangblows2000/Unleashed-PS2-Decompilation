#include "common.h"
extern "C" char D_007FC9D0[];
extern "C" char D_007FC9E0[];
extern "C" char D_007FCA00[];
extern "C" char D_007FCA20[];
extern "C" char D_007FCA30[];
extern "C" char D_007FCA68[];
extern "C" char D_007FCA78[];
extern "C" char D_007FCA88[];
extern "C" char D_007FCA98[];
extern "C" char D_007FCAA8[];
extern "C" char D_007FCAB0[];
extern "C" int func_0046DA20(void* s);
extern "C" void Mainframe_PlayAnimation(void* s, char* a);
extern "C" void func_00467540(void* s, char* a);
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00218A70(void* a, char* b, char* c, int d);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Obj { char pad0[0x2C]; unsigned f0:6; unsigned f:1; char pad1[0x3EC - 0x2D]; char s3ec[0x44]; char s430[8]; };
extern "C" void func_00467650(Obj* self) {
    if (self->f) {
        if (!(u8)func_0046DA20(self)) {
            Mainframe_PlayAnimation(self, D_007FCA68);
            func_00467540(self, D_007FCA68);
        } else {
            CSDLIB_RCPtr_CSDLIB_CScene a(self->s3ec, D_007FC9D0, D_007FCA78);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            func_00217920(self->s430, D_007FC9D0);
            CSDLIB_RCPtr_CSDLIB_CScene b(self->s430, D_007FC9D0, D_007FCA88);
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
            CSDLIB_RCPtr_CSDLIB_CScene c(self->s430, D_007FCA20, D_007FCA88);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
            func_00217920(self->s430, D_007FC9E0);
            func_00217920(self->s430, D_007FCA00);
            CSDLIB_RCPtr_CSDLIB_CScene d(self->s430, D_007FC9E0, D_007FCA68);
            CSDLIB_RCPtrAbs_Construct2(&d, 0);
            CSDLIB_RCPtr_CSDLIB_CScene e(self->s430, D_007FCA00, D_007FCA78);
            CSDLIB_RCPtrAbs_Construct2(&e, 0);
            CSDLIB_RCPtr_CSDLIB_CScene f(self->s430, D_007FCA30, D_007FCA78);
            CSDLIB_RCPtrAbs_Construct2(&f, 0);
        }
        func_00218A70(self->s430, D_007FC9D0, D_007FCA98, 10);
    } else {
        Mainframe_PlayAnimation(self, D_007FCAA8);
        func_00467540(self, D_007FCAB0);
    }
}
