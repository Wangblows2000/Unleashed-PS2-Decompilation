#include "common.h"
extern "C" char D_007FCC68[];
extern "C" char D_007FCC70[];
extern "C" char D_007FCBA8[];
extern "C" char D_007FCCE8[];
extern "C" char D_007FCC78[];
extern "C" char D_007FCC80[];
extern "C" s32 func_0046DA20();
extern "C" s32 func_0046A340(void* a);
extern "C" s32 func_00681230(void* d, void* f, void* s, int c);
extern "C" s32 func_00681890(void* a, void* b);
extern "C" s32 func_002173B0(void* a, void* b);
extern "C" s32 func_00217440(void* a, void* b, void* c);
extern "C" void func_002185F0(void* a, void* b, f32 f);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00469B70(char* self, void* p1, void* p2) {
    char* tab[2] = { D_007FCC78, D_007FCC80 };
    u32 i;
    char* s0 = tab[func_0046DA20() & 0xFF];
    i = 0;
    do {
        char b1[0x20];
        char b2[0x20];
        func_00681230(b1, D_007FCC68, s0, i + 0x41);
        func_00681230(b2, D_007FCC68, D_007FCC70, 0x41 + (s32)i);
        if (func_002173B0(self + 0x24C, b1)) {
            if (func_00217440(self + 0x24C, b1, p1)) {
                { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, b1, p2); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
                if (func_00681890(p1, D_007FCBA8) == 0) {
                    if (*(int*)(self + 0x58) == 0) {
                        if (i == (u32)func_0046A340(self)) {
                            { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, b1, D_007FCCE8); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
                            func_002185F0(self + 0x24C, b1, 1000.0f);
                            func_002185F0(self + 0x24C, b2, 1000.0f);
                        }
                    }
                }
            }
        }
        i++;
    } while (i < 6);
}
