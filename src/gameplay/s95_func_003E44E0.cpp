#include "common.h"
extern "C" char D_007F48F0[];
extern "C" char D_007F48B0[];
extern "C" char D_007F48C0[];
extern "C" char D_007F4960[];
extern "C" void func_00681230(void* d, void* f, void* a, int n);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_003E4750(void* self, int i);
extern "C" void func_002178B0(void* a, void* b);
struct Bs { Bs(void* s, void* nm, void* a) { func_002194A0(this, s, nm, a, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* nm, void* a) : Bs(s, nm, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E44E0(char* self) {
    s32 i = 0;
    do {
        char buf[0x20];
        func_00681230(buf, D_007F48F0, D_007F48B0, i + 1);
        {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, buf, D_007F4960);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        if (func_003E4750(self, i) != 2) {
            func_002178B0(self + 0x4FC, buf);
        }
        func_00681230(buf, D_007F48F0, D_007F48C0, i + 1);
        {
            CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x4FC, buf, D_007F4960);
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
        }
        i++;
    } while ((u32)i < 4);
}
