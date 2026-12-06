#include "common.h"
extern "C" int func_002173B0(void*, void*);
extern "C" int func_00217440(void*, void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" u8 D_007F4960[];
extern "C" u8 D_007F4980[];
extern "C" u8 D_007F4A50[];
extern "C" u8 D_007F4A60[];
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007F4960, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[4]; };
extern "C" void func_003DE040(char* t, void* a) {
    if (func_002173B0(t + 0x4FC, a)) {
        if (func_00217440(t + 0x4FC, a, D_007F4980)) {
            CSDLIB_RCPtr_CSDLIB_CScene o(t + 0x4FC, a);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        } else if (func_00217440(t + 0x4FC, a, D_007F4960)) {
            CSDLIB_RCPtr_CSDLIB_CScene o(t + 0x4FC, a);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        } else if (func_00217440(t + 0x4FC, a, D_007F4A60)) {
            CSDLIB_RCPtr_CSDLIB_CScene o(t + 0x4FC, a);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        } else if (func_00217440(t + 0x4FC, a, D_007F4A50)) {
            CSDLIB_RCPtr_CSDLIB_CScene o(t + 0x4FC, a);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        }
    }
}
