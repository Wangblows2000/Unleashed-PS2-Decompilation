#include "common.h"
extern "C" char D_007FCBC8[];
extern "C" char D_007FCBE8[];
extern "C" char D_007FCBF0[];
extern "C" char D_007FCC00[];
extern "C" char D_007FCBA8[];
extern "C" void func_00468400(void* s, int n, char* str);
extern "C" int func_00364F90();
extern "C" int func_00367270(int a, int b);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_002194A0(void* d, void* s, char* a, char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_0046DA20(void* s);
struct Bs { Bs(void* s, char* a) { func_002194A0(this, s, a, D_007FCBA8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00468560(char* self) {
    func_00468400(self, 2, D_007FCBC8);
    if (func_00367270(func_00364F90(), 2) == 3) {
        func_002C5C30(0x2704A9, 0x10, 1, 0);
        func_00217920(self + 0x24C, D_007FCBE8);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, D_007FCBE8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (!(u8)func_0046DA20(self)) {
        if (func_00367270(func_00364F90(), 2)) {
            func_00217920(self + 0x24C, D_007FCBF0);
            CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x24C, D_007FCBF0);
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
        }
    } else {
        if (func_00367270(func_00364F90(), 2)) {
            func_00217920(self + 0x24C, D_007FCC00);
            CSDLIB_RCPtr_CSDLIB_CScene c(self + 0x24C, D_007FCC00);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
        }
    }
}
