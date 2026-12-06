#include "common.h"
extern "C" char D_007FCBF0[];
extern "C" char D_007FCC00[];
extern "C" char D_007FCC18[];
extern "C" char D_007FCC28[];
extern "C" char D_007FCDD0[];
extern "C" s32 func_0046C830(void* a);
extern "C" void func_0046AF60(void* a);
extern "C" void func_0046B0B0(void* a);
extern "C" void func_0046CA90(void* a);
extern "C" void func_0046BE50(void* a);
extern "C" void func_00445C80(void* a);
extern "C" void* func_00364F90();
extern "C" s32 func_00367270(void* a, int b);
extern "C" s32 func_0046DA20(void* a);
extern "C" s32 func_00681230(void* d, void* f);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S1 { char p0[0x2C]; unsigned char f0:1, f1:1, f2:1, f3:1, f4:1, f5:1, f6:1, f7:1; char p1[0x24C - 0x2D]; char o[0x8D8 - 0x24C]; unsigned char g0:1, g1:1, g2:1, g3:1, g4:1, g5:1, g6:1, g7:1; };
extern "C" void func_0046B1C0(S1* self) {
    if (func_0046C830(self)) return;
    switch (*(u32*)((char*)self + 0x58)) {
    case 0: func_0046AF60(self); break;
    case 2: func_0046B0B0(self); break;
    case 1:
        if (func_00367270(func_00364F90(), 2)) {
            char b[0x20];
            if ((func_0046DA20(self) & 0xFF) == 0) func_00681230(b, D_007FCBF0);
            else func_00681230(b, D_007FCC00);
            self->f3 = 1;
            { CSDLIB_RCPtr_CSDLIB_CScene a((char*)self + 0x24C, b, D_007FCDD0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
            func_00445C80(self);
        }
        break;
    case 3:
        if (func_00367270(func_00364F90(), 9)) {
            char b[0x20];
            if ((func_0046DA20(self) & 0xFF) == 0) func_00681230(b, D_007FCC18);
            else func_00681230(b, D_007FCC28);
            self->f5 = 1;
            self->g1 = 1;
            { CSDLIB_RCPtr_CSDLIB_CScene a((char*)self + 0x24C, b, D_007FCDD0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
            func_00445C80(self);
        }
        break;
    case 4: func_0046CA90(self); break;
    case 5: func_0046BE50(self); break;
    }
}
