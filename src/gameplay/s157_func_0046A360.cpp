#include "common.h"
extern "C" char D_007FCC68[];
extern "C" char D_007FCC70[];
extern "C" char D_007FCC78[];
extern "C" char D_007FCC80[];
extern "C" char D_007FCCE8[];
extern "C" char D_007FCD88[];
extern "C" s32 func_0046DA20(void* a);
extern "C" s32 func_00681230(void* d, void* f, void* s, int c);
extern "C" s32 func_00217440(void* a, void* b, void* c);
extern "C" void func_002185F0(void* a, void* b, f32 f);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0046A360(char* self) {
    u32 k;
    u32 i;
    s32 sel;
    sel = *(s32*)(self + 0x54);
    if (sel < 0) sel = -1;
    k = func_0046DA20(self) & 0xFF;
    i = 0;
    do {
        char b2[0x20];
        char b1[0x20];
        func_00681230(b1, D_007FCC68, D_007FCC70, i + 0x41);
        if (k == 0) func_00681230(b2, D_007FCC68, D_007FCC78, 0x41 + (s32)i);
        else func_00681230(b2, D_007FCC68, D_007FCC80, (s32)i + 0x41 - 0);
        if (*(int*)(self + 0x58) == 0) {
            if (i == (u32)sel) {
                if (func_00217440(self + 0x24C, b2, D_007FCCE8) == 0) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, b2, D_007FCCE8); CSDLIB_RCPtrAbs_Construct2(&a, 0);
                }
                func_002185F0(self + 0x24C, b2, 1000.0f);
                func_002185F0(self + 0x24C, b1, 1000.0f);
            } else {
                if (func_00217440(self + 0x24C, b2, D_007FCD88) == 0) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, b2, D_007FCD88); CSDLIB_RCPtrAbs_Construct2(&a, 0);
                }
                func_002185F0(self + 0x24C, b2, 100.0f);
                func_002185F0(self + 0x24C, b1, 100.0f);
            }
        } else {
            if (func_00217440(self + 0x24C, b2, D_007FCD88) == 0) {
                CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, b2, D_007FCD88); CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            func_002185F0(self + 0x24C, b2, 100.0f);
            func_002185F0(self + 0x24C, b1, 100.0f);
        }
        i++;
    } while (i < 6);
}
