#include "common.h"
extern "C" char D_007FCC68[];
extern "C" char D_007FCC78[];
extern "C" char D_007FCC80[];
extern "C" char D_007FCBA8[];
extern "C" void* func_00364F90();
extern "C" int func_00367270(void* p, int i);
extern "C" int func_0046DA20(void* p);
extern "C" void func_00681230(void* d, char* s, char* t, int n);
extern "C" void func_00217920(void* d, void* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FCBA8, 1); } };
class C_00850390 : public Bs { public: C_00850390(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00468B40(char* self) {
    for (unsigned i = 0; i < 6; i++) {
        if (func_00367270(func_00364F90(), i + 3)) {
            char buf[0x28];
            if (!(u8)func_0046DA20(self)) func_00681230(buf, D_007FCC68, D_007FCC78, i + 0x41);
            else func_00681230(buf, D_007FCC68, D_007FCC80, i + 0x41);
            func_00217920(self + 0x24C, buf);
            C_00850390 a(self + 0x24C, buf);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
}
