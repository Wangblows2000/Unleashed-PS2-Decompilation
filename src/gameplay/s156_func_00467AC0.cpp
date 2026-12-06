#include "common.h"
extern "C" char D_007FC9D0[];
extern "C" char D_007FC9E0[];
extern "C" char D_007FCA00[];
extern "C" char D_007FCA20[];
extern "C" char D_007FCA30[];
extern "C" char D_007FCA50[];
extern "C" char D_007FCAC0[];
extern "C" int func_0046DA20(void* s);
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class C_00850390 : public Bs { public: C_00850390(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Obj { char pad0[0x3EC]; char s3ec[0x44]; char s430[0xBF0 - 0x430]; int st; };
extern "C" void func_00467AC0(Obj* self) {
    C_00850390 a(self->s3ec, D_007FC9D0, D_007FCAC0);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    C_00850390 b(self->s430, D_007FC9D0, D_007FCAC0);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    C_00850390 c(self->s430, D_007FC9E0, D_007FCAC0);
    CSDLIB_RCPtrAbs_Construct2(&c, 0);
    C_00850390 d(self->s430, D_007FCA00, D_007FCAC0);
    CSDLIB_RCPtrAbs_Construct2(&d, 0);
    C_00850390 e(self->s430, D_007FCA20, D_007FCAC0);
    CSDLIB_RCPtrAbs_Construct2(&e, 0);
    C_00850390 f(self->s430, D_007FCA50, D_007FCAC0);
    CSDLIB_RCPtrAbs_Construct2(&f, 0);
    C_00850390 g(self->s430, D_007FCA30, D_007FCAC0);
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
