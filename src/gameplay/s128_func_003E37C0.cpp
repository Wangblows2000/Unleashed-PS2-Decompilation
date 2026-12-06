#include "common.h"
extern "C" char D_007F48F0[];
extern "C" char D_007F48A0[];
extern "C" char D_007F4CA0[];
extern "C" char D_007F4CB0[];
extern "C" void func_00681230(void* d, void* f, ...);
extern "C" int func_003E43A0(void* self, int i);
extern "C" int func_003E43E0(void* self, int i);
extern "C" int func_00420340();
struct Small { int b[0x30/4]; };
extern "C" void func_00420460(Small* out, int a, unsigned char i, unsigned char j);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E37C0(char* self) {
    int k = *(int*)(self + 0x918);
    if (k >= 0) {
        int u = func_003E43A0(self, k);
        char b1[0x20];
        char b2[0x20];
        Small sm;
        func_00420460(&sm, func_00420340(), *(unsigned char*)(self + 0x90C), u);
        func_00681230(b1, D_007F48F0, D_007F48A0, k + 1);
        if (func_003E43E0(self, k) == 2) func_00681230(b2, D_007F4CA0);
        else func_00681230(b2, D_007F4CB0);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, b1, b2);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        *(unsigned char*)(self + 0x928) = 1;
        if (*(unsigned char*)(self + 0x928)) *(int*)(self + 0x924) += 1;
        else *(int*)(self + 0x924) -= 1;
    }
}
