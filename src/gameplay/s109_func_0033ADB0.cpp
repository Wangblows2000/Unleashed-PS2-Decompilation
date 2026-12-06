#include "common.h"
extern "C" char D_00850390[], D_007D51B0[], D_007D5360[], D_007D51D0[], D_007D4FB8[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00332790(void*, void*, u32);
extern "C" void func_000D2760(void*, s32);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0033ADB0(char* self) {
    if (*(s32*)(self + 0x58)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1BC, D_007D51B0, D_007D5360);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x1BC, D_007D51D0, D_007D4FB8);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
        u32 i = 0;
        goto test;
    body:
        {
            struct Q { char pad[8]; char c[8]; char t[16]; } q;
            func_00332790(q.t, self, i);
            func_002194A0(q.c, self + 0x1BC, (*(s32*)q.t & 1) ? *(char**)(q.t + 8) : q.t + 1, D_007D4FB8, 1);
            *(void**)q.c = D_00850390;
            CSDLIB_RCPtrAbs_Construct2(q.c, 0);
            func_000D2760(q.t, -1);
        }
        i++;
    test:
        if (i < *(u32*)(self + 0x5C)) goto body;
    }
}
