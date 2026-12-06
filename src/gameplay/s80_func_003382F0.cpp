#include "common.h"
extern "C" char D_007D4FB0[];
extern "C" char D_007D5218[];
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_00331570(void* a);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007D5218, D_007D4FB0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003382F0(char* self) {
    if (*(u32*)(self + 0x5C) >= 3) {
        {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1BC);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        func_00217920(self + 0x1BC, D_007D5218);
        func_002C5C30(0x1A03A9, 0x10, 1, 0);
        int* p = (int*)(self + 0x80);
        if (*p >= 0) *p = *p + 1;
    } else {
        func_00331570(self);
    }
}
