#include "common.h"
extern "C" char D_007FA9E0[];
extern "C" char D_007FA980[];
extern "C" char D_007FA990[];
extern "C" char D_007FA9B0[];
extern "C" char D_007FA9F0[];
extern "C" char D_007FA8C8[];
extern "C" char D_007FA878[];
extern "C" char D_007FAB80[];
extern "C" char D_0087F7B0[];
extern "C" void* D_00872F48;
extern "C" s32 func_00445200(void* p);
extern "C" s32 func_0010D330(void* p);
extern "C" s32 func_0010D300(void* p);
extern "C" s32 func_0010D340(void* p);
extern "C" s32 func_001ED7D0(void* p, int a, int b);
extern "C" void func_004434B0(void* a);
extern "C" void func_00443990(void* a);
extern "C" void func_004435C0(void* a);
extern "C" void func_004432B0(void* a);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_00218A70(void* a, void* b, void* c, int d);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* n, void* m) { func_002194A0(this, s, n, m, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* n, void* m) : Bs(s, n, m) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00444960(char* self) {
    if (func_00445200(self)) {
        if (func_0010D330(D_0087F7B0)) {
            func_004434B0(self);
        } else if (func_0010D300(D_0087F7B0)) {
            func_00443990(self);
        } else if (func_0010D340(D_0087F7B0)) {
            func_004435C0(self);
        } else if (!func_001ED7D0(D_00872F48, 0, 0)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FA9E0, D_007FA990);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x80C, D_007FA980, D_007FA990);
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
            func_00217920(self + 0x80C, D_007FA9E0);
            func_00217920(self + 0x80C, D_007FA980);
            CSDLIB_RCPtr_CSDLIB_CScene c(self + 0x824, D_007FA9B0, D_007FA8C8);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
            CSDLIB_RCPtr_CSDLIB_CScene d(self + 0x824, D_007FA9F0, D_007FA8C8);
            CSDLIB_RCPtrAbs_Construct2(&d, 0);
        } else {
            func_004432B0(self);
        }
        func_00218A70(self + 0x80C, D_007FA878, D_007FAB80, 0);
    }
}
