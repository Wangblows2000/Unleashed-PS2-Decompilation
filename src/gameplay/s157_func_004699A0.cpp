#include "common.h"
extern "C" char D_007FCD50[];
extern "C" char D_007FCD60[];
extern "C" char D_007FCD70[];
extern "C" char D_007FCD80[];
extern "C" char D_007FCCA0[];
extern "C" char D_007FCCB0[];
extern "C" char D_007FCD40[];
extern "C" char D_007FCD20[];
extern "C" char D_007FCD00[];
extern "C" u8 D_00872348;
extern "C" s32 func_0046DA20();
extern "C" s32 func_00217530(void* a, void* b, void* c);
extern "C" void func_00467AC0(void* a);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004699A0(char* self) {
    if ((func_0046DA20() & 0xFF) == 1) {
        if (func_00217530(self + 0x430, D_007FCD50, D_007FCD60)) {
            func_00467AC0(self);
            if (D_00872348) {
                func_00217920(self + 0x430, D_007FCD70);
                { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x430, D_007FCD70, D_007FCD80); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
                { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x430, D_007FCD50, D_007FCD80); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
            }
        }
    }
    if (*(int*)(self + 0x58) == 5) {
        char* tab[4] = { D_007FCD40, D_007FCD20, D_007FCD00, 0 };
        int i = 0;
        goto test;
        body:
        if (func_00217530(self + 0x24C, D_007FCCA0, tab[i])) {
            { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, D_007FCCA0, tab[0]); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
            { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, D_007FCCB0, tab[0]); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
        }
        i++;
        test:
        if (tab[i]) goto body;
    }
}
