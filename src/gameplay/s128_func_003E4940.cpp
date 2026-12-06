#include "common.h"
extern "C" char D_007F4D80[];
extern "C" char D_007F4D90[];
extern "C" char D_007F4D98[];
extern "C" char D_007F4DA0[];
extern "C" char D_007F4980[];
extern "C" int func_0046DA20();
extern "C" void func_00217920(void* p, void* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class C_00850390 : public Bs { public: C_00850390(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E4940(char* self) {
    if (!(unsigned char)func_0046DA20()) {
        C_00850390 a(self + 0x3EC, D_007F4D80, D_007F4D90);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217920(self + 0x3EC, D_007F4D80);
        C_00850390 b(self + 0x430, D_007F4D80, D_007F4980);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
        func_00217920(self + 0x430, D_007F4D80);
    } else {
        C_00850390 a(self + 0x3EC, D_007F4D80, D_007F4D98);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217920(self + 0x3EC, D_007F4D80);
        C_00850390 b(self + 0x430, D_007F4DA0, D_007F4980);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
        func_00217920(self + 0x430, D_007F4DA0);
    }
}
