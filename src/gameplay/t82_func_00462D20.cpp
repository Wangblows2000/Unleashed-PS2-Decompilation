#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" s32 D_0087F7C4[];
extern "C" void* D_00872F48;
extern "C" char D_007FC3B0[];
extern "C" char D_007FC3C0[];
extern "C" char D_007FC3C8[];
extern "C" int func_0010D330(void*);
extern "C" int func_001ED7D0(void*, int, int);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void*, void*);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S_00462D20 { char pad[4]; u8 f0 : 1; char pad2[0x38 - 5]; char p38[4]; };
extern "C" void func_00462B60(S_00462D20*);
static inline bool chk_00462D20() {
    if (func_0010D330(D_0087F7B0)) {
        if (!func_001ED7D0(D_00872F48, 0, 0)) return false;
        return true;
    }
    if (!D_0087F7C4[0]) return false;
    return true;
}
extern "C" void func_00462D20(S_00462D20* self) {
    int b = chk_00462D20();
    if (!b) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self->p38, D_007FC3B0, D_007FC3C0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene a(self->p38, D_007FC3B0, D_007FC3C8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_00217920(self->p38, D_007FC3B0);
    self->f0 = true;
    func_00462B60(self);
}
