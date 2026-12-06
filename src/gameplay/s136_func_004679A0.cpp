#include "common.h"
extern "C" char D_007FC9E0[];
extern "C" char D_007FCA00[];
extern "C" char D_007FCA50[];
extern "C" char D_007FCA30[];
extern "C" char D_007FCA68[];
extern "C" int func_0046DA20(void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class C_00850390 : public Bs { public: C_00850390(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004679A0(char* t) {
    if (!(u8)func_0046DA20(t)) {
        C_00850390 a(t + 0x430, D_007FC9E0, D_007FCA68);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        C_00850390 b(t + 0x430, D_007FCA00, D_007FCA68);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    } else {
        C_00850390 c(t + 0x430, D_007FCA50, D_007FCA68);
        CSDLIB_RCPtrAbs_Construct2(&c, 0);
        C_00850390 d(t + 0x430, D_007FCA30, D_007FCA68);
        CSDLIB_RCPtrAbs_Construct2(&d, 0);
    }
}
