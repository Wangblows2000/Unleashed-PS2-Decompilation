#include "common.h"
extern "C" char D_007FCC38[];
extern "C" char D_007FCC48[];
extern "C" char D_007FCC58[];
extern "C" char D_007FCBA8[];
extern "C" void* func_00364F90();
extern "C" int func_00367270(void*, int);
extern "C" void func_002C5C30(int, int, int, int);
extern "C" void func_00217920(void*, void*);
extern "C" int func_0046DA20(void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004688A0(char* t) {
    if (func_00367270(func_00364F90(), 0xA) == 3) {
        func_002C5C30(0x2704A9, 0x10, 1, 0);
        func_00217920(t + 0x24C, D_007FCC38);
        CSDLIB_RCPtr_CSDLIB_CScene a(t + 0x24C, D_007FCC38, D_007FCBA8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (!(u8)func_0046DA20(t)) {
        if (func_00367270(func_00364F90(), 0xA)) {
            func_00217920(t + 0x24C, D_007FCC48);
            CSDLIB_RCPtr_CSDLIB_CScene b(t + 0x24C, D_007FCC48, D_007FCBA8);
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
        }
    } else {
        if (func_00367270(func_00364F90(), 0xA)) {
            func_00217920(t + 0x24C, D_007FCC58);
            CSDLIB_RCPtr_CSDLIB_CScene c(t + 0x24C, D_007FCC58, D_007FCBA8);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
        }
    }
}
