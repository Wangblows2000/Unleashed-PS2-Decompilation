#include "common.h"
extern "C" void func_00284480(void*, int, int);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, int);
struct Bs { Bs(int s) { func_00284480(this, s, 0); } };
class C_008503A0 : public Bs { public: C_008503A0(int s) : Bs(s) {} virtual void v0(); char pad[4]; };
extern "C" void func_00216F00(int* p) {
    if (*p != 0) { C_008503A0 a(*p); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
}
