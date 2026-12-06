#include "common.h"
extern "C" u8 D_007F4F20[];
extern "C" u8 D_007F4F30[];
extern "C" u8 D_007F4980[];
extern "C" u8 D_007F4F70[];
extern "C" u8 D_007F4F78[];
extern "C" u8 D_007F4F80[];
extern "C" u8 D_007F4F88[];
extern "C" u8 D_007F4F98[];
extern "C" u8 D_007F4FA8[];
extern u8 D_00873598;
extern "C" void func_00217920(void*, void*);
extern "C" void func_00218D20(void*, void*, void*, void*);
extern "C" void* func_00364F90();
extern "C" int func_00367270(void*, int);
extern "C" void* func_0047D8A0();
extern "C" int func_0047DB70(void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* b, void* n) { func_002194A0(this, s, b, n, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* b, void* n) : Bs(s, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E7FD0(char* self) {
    func_00217920(self + 0x430, D_007F4F20);
    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x430, D_007F4F20, D_007F4980);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    if (!func_00367270(func_00364F90(), 0) || D_00873598) {
        switch ((s8)func_0047DB70(func_0047D8A0())) {
        case 0: func_00218D20(self + 0x430, D_007F4F20, D_007F4F30, D_007F4F70); break;
        case 1: func_00218D20(self + 0x430, D_007F4F20, D_007F4F30, D_007F4F78); break;
        case 2: func_00218D20(self + 0x430, D_007F4F20, D_007F4F30, D_007F4F80); break;
        }
    } else {
        switch ((s8)func_0047DB70(func_0047D8A0())) {
        case 0: func_00218D20(self + 0x430, D_007F4F20, D_007F4F30, D_007F4F88); break;
        case 1: func_00218D20(self + 0x430, D_007F4F20, D_007F4F30, D_007F4F98); break;
        case 2: func_00218D20(self + 0x430, D_007F4F20, D_007F4F30, D_007F4FA8); break;
        }
    }
}
