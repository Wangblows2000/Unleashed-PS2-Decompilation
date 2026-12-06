#include "common.h"
extern "C" char D_00802EB8[];
extern "C" char D_00802EA0[];
extern "C" char D_00802EC8[];
extern "C" char D_00802FE8[];
extern "C" char D_00802FF0[];
extern "C" char D_00802D70[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_00217440(void* p, void* a, void* b);
extern "C" int func_00217530(void* p, void* a, void* b);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_00802EC8, 3); } };
class C_00850390 : public Bs { public: C_00850390(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004B44B0(char* self) {
    s16 v = *(s16*)(self + 0x670);
    if (v < 0 && v != *(s16*)(self + 0x672)) {
        if (!func_00217440(self + 0x240, D_00802EB8, D_00802FE8)) {
            C_00850390 a(self + 0x240, D_00802EB8);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        if (!func_00217440(self + 0x240, D_00802EA0, D_00802FE8)) {
            C_00850390 a(self + 0x240, D_00802EA0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    } else {
        if (func_00217530(self + 0x240, D_00802EB8, D_00802D70)) {
            C_00850390 a(self + 0x240, D_00802EB8);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            if (!func_00217440(self + 0x240, D_00802EA0, D_00802FF0)) {
                C_00850390 b(self + 0x240, D_00802EA0);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
        }
        if (func_00217530(self + 0x240, D_00802EA0, D_00802D70)) {
            C_00850390 a(self + 0x240, D_00802EA0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            if (!func_00217440(self + 0x240, D_00802EB8, D_00802FF0)) {
                C_00850390 b(self + 0x240, D_00802EB8);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
        }
    }
}
