#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" s32 D_0087F7C4[];
extern "C" void* D_00872F48;
extern "C" char D_007FC3B0[];
extern "C" char D_007FC3D0[];
extern "C" char D_007FC3E0[];
extern "C" s32 func_0010D330(void* p);
extern "C" s32 func_001ED7D0(void* p, s32 a, s32 b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S { char pad0[4]; u8 f0 : 1; u8 f1 : 7; char pad1[0x38 - 5]; char m38[4]; };
static inline bool cond() {
    if (func_0010D330(D_0087F7B0)) {
        if (!func_001ED7D0(D_00872F48, 0, 0)) return false;
        return true;
    }
    if (!D_0087F7C4[0]) return false;
    return true;
}
extern "C" void func_00462E40(S* s) {
    s32 c = cond();
    if (!c) {
        CSDLIB_RCPtr_CSDLIB_CScene a(s->m38, D_007FC3B0, D_007FC3D0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene b(s->m38, D_007FC3B0, D_007FC3E0);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    s->f0 = 0;
}
