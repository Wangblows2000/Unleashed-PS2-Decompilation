#include "common.h"
struct S44T { char pad[0x124]; char sub[0x10]; };
extern "C" u8 D_007FB968[];
extern "C" u8 D_007FB8B8[];
extern "C" void func_00681230(void*, void*, s32);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00452890(S44T* self) {
    u32 i = 0;
    do {
        char tmp[0x28];
        func_00681230(tmp, D_007FB968, i + 1);
        CSDLIB_RCPtr_CSDLIB_CScene a(self->sub, tmp, D_007FB8B8, 1);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        i++;
    } while (i < 3);
}
