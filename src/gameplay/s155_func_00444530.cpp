#include "common.h"
extern "C" char D_007FA9B0[];
extern "C" char D_007FA9A0[];
extern "C" char D_007FA8C8[];
extern "C" char D_007FAA38[];
extern "C" char D_0087F7B0[];
extern "C" void* D_00872F48;
extern "C" s32 func_0010D330(void* p);
extern "C" s32 func_0010D300(void* p);
extern "C" s32 func_0010D340(void* p);
extern "C" s32 func_001ED7D0(void* p, int a, int b);
extern "C" void func_004443E0(void* a);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* n) { func_002194A0(this, s, n, D_007FA8C8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
static inline void blk(char* self) {
    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FA9B0);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x80C, D_007FA9A0);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
}
extern "C" void func_00444530(char* self) {
    if (func_0010D330(D_0087F7B0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FAA38);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else if (func_0010D300(D_0087F7B0)) {
        if (func_001ED7D0(D_00872F48, 0, 0)) {
            blk(self);
        }
    } else if (func_0010D340(D_0087F7B0)) {
        func_004443E0(self);
    } else if (func_001ED7D0(D_00872F48, 0, 0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FA9B0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x80C, D_007FA9A0);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
}
