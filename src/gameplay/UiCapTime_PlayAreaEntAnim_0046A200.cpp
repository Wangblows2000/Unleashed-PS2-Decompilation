#include "common.h"
extern "C" char D_007FCCE8[];
extern "C" char D_007FCD88[];
extern "C" char D_007FCBF0[];
extern "C" char D_007FCC00[];
extern "C" char D_007FCBE8[];
extern "C" void* func_00364F90();
extern "C" int func_00367270(void*, int);
extern "C" int func_0046DA20(void*);
extern "C" void func_00681230(char*, char*, ...);
extern "C" void func_002185F0(void*, void*, f32);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void UiCapTime_PlayAreaEntAnim(char* t) {
    if (func_00367270(func_00364F90(), 2)) {
        char buf[0x20];
        if (!(u8)func_0046DA20(t)) {
            func_00681230(buf, D_007FCBF0);
        } else {
            func_00681230(buf, D_007FCC00);
        }
        if (*(int*)(t + 0x58) == 1) {
            CSDLIB_RCPtr_CSDLIB_CScene a(t + 0x24C, buf, D_007FCCE8);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            func_002185F0(t + 0x24C, buf, 1000.0f);
            func_002185F0(t + 0x24C, D_007FCBE8, 1000.0f);
        } else {
            CSDLIB_RCPtr_CSDLIB_CScene b(t + 0x24C, buf, D_007FCD88);
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
            func_002185F0(t + 0x24C, buf, 100.0f);
            func_002185F0(t + 0x24C, D_007FCBE8, 100.0f);
        }
    }
}
/* UiCapTime_PlayAreaEntAnim was func_0046A200 (address 0x0046A200); evidence: analysis/naming/names.csv */
