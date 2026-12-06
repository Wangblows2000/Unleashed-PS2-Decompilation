#include "common.h"
extern "C" {
extern char* D_00872F48;
extern u8 D_0087F7B0[];
extern char D_007EFF08[], D_007EFF18[], D_007F04A8[], D_007F04C0[], D_007F04D0[], D_007F04E0[], D_007EFEE8[], D_007F04F0[];
s32 func_0010D330(void* p);
s32 func_00217440(void* a, void* b, void* c);
s32 func_002173B0(void* a, void* b);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_003A7680(void* self);
f32 func_003B4AD0(void* self);
void func_004456F0(void* self);
void func_003B4810(void* self);
}
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Self { char p0[0x854]; char m854[4]; char p1[0x86C - 0x858]; void* m86C; char p2[0xAE4 - 0x870]; u32 mAE4; };
inline bool Busy(Self* self) {
    if (func_0010D330(D_0087F7B0)) {
        if (func_00217440(self->m854, D_007EFF08, D_007EFF18) || func_00217440(self->m854, D_007EFF08, D_007F04A8)) return true;
    } else {
        if (func_00217440(self->m86C, D_007EFF08, D_007EFF18) || func_00217440(self->m86C, D_007EFF08, D_007F04A8)) return true;
    }
    return false;
}
extern "C" void func_003A4920(Self* self, u32 n) {
    if (*(s32*)(D_00872F48 + 0x34)) return;
    if (Busy(self)) return;
    if (n != self->mAE4) {
        if (self->mAE4 < n) {
            CSDLIB_RCPtr_CSDLIB_CScene a(self->m86C, D_007F04C0, D_007F04D0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            func_003A7680(self);
            if (func_003B4AD0(self) < 1.0f) func_004456F0(self);
        } else {
            CSDLIB_RCPtr_CSDLIB_CScene b(self->m86C, D_007F04C0, D_007F04E0);
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
            func_003B4810(self);
        }
    }
    if (func_002173B0(self->m86C, D_007F04C0) && func_00217440(self->m86C, D_007F04C0, D_007F04D0)) {
        CSDLIB_RCPtr_CSDLIB_CScene c(self->m86C, D_007F04C0, D_007EFEE8);
        CSDLIB_RCPtrAbs_Construct2(&c, 0);
        func_003A7680(self);
    }
    if (func_002173B0(self->m86C, D_007F04C0) && self->mAE4 == 0) {
        CSDLIB_RCPtr_CSDLIB_CScene d(self->m86C, D_007F04C0, D_007F04F0);
        CSDLIB_RCPtrAbs_Construct2(&d, 0);
    }
}
