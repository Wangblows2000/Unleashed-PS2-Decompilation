#include "common.h"
extern "C" void* func_00364F90(void);
extern "C" s32 func_00367270(void* a, s32 b);
extern "C" void func_00367100(void* a, s32 b, s32 c);
extern "C" void func_00681230(char* out, const char* a, const char* b, s32 c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* a, s32 b);
extern "C" void func_0046B9C0(void* self);
extern "C" char D_007FCC68[];
extern "C" char D_007FCC70[];
extern "C" char D_007FCBC0[];
struct Bs { Bs(void* s, void* n) { func_002194A0(this, s, n, D_007FCBC0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0046BD50(char* self) {
    char buf[0x28];
    s32 i = 0;
    do {
        s32 j = i + 3;
        if (func_00367270(func_00364F90(), j) == 2) {
            func_00367100(func_00364F90(), j, 3);
        }
        if (func_00367270(func_00364F90(), j) == 3) {
            func_00681230(buf, D_007FCC68, D_007FCC70, i + 0x41);
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x24C, buf);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        i++;
    } while ((u32)i < 6);
    func_0046B9C0(self);
}
