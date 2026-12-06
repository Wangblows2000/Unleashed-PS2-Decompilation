#include "common.h"
extern "C" char D_007FCBC0[];
extern "C" char D_007FCBE8[];
extern "C" char D_007FCBF0[];
extern "C" char D_007FCC00[];
extern "C" char D_007FCC38[];
extern "C" char D_007FCC48[];
extern "C" char D_007FCC58[];
extern "C" char D_007FCC10[];
extern "C" char D_007FCC18[];
extern "C" char D_007FCC28[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_0046BD50(char* self);
extern "C" u8 func_0046DA20(char* self);
extern "C" void* func_00364F90();
extern "C" int func_00367270(void* p, int n);
struct Bs { Bs(void* s, char* a) { func_002194A0(this, s, a, D_007FCBC0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0046B630(char* self) {
    func_0046BD50(self);
    int b = func_0046DA20(self);
    if (func_00367270(func_00364F90(), 2) == 3) {
        CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCBE8);
        CSDLIB_RCPtrAbs_Construct2(&t, 0);
    }
    if (!(u8)b) {
        if (func_00367270(func_00364F90(), 2)) {
            CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCBF0);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    } else {
        if (func_00367270(func_00364F90(), 2)) {
            CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCC00);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    }
    if (func_00367270(func_00364F90(), 10) == 3) {
        CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCC38);
        CSDLIB_RCPtrAbs_Construct2(&t, 0);
    }
    b = func_0046DA20(self);
    if (!(u8)b) {
        if (func_00367270(func_00364F90(), 10)) {
            CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCC48);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    } else {
        if (func_00367270(func_00364F90(), 10)) {
            CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCC58);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    }
    if (func_00367270(func_00364F90(), 9) == 3) {
        CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCC10);
        CSDLIB_RCPtrAbs_Construct2(&t, 0);
    }
    b = func_0046DA20(self);
    if (!(u8)b) {
        if (func_00367270(func_00364F90(), 9)) {
            CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCC18);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    } else {
        if (func_00367270(func_00364F90(), 9)) {
            CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x24C, D_007FCC28);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    }
}
