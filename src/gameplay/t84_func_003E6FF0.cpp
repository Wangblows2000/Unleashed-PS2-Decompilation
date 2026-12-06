#include "common.h"
extern "C" char D_007F4960[];
extern "C" char D_007F4980[];
extern "C" char D_007F4EB0[];
extern "C" char D_007F4A60[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00681230(char* buf, const char* fmt, ...);
extern "C" s32 func_00217530(void* m, char* buf, const char* k);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S { u8 p0[0x474]; u8 m474[0x8FC - 0x474]; u32 f8FC; };
extern "C" void func_003E6FF0(S* s) {
    const char* tab[3] = { D_007F4960, D_007F4980, 0 };
    char buf[0x20];
    for (u32 i = 0; i < 4; i++) {
        func_00681230(buf, D_007F4EB0, i + 1);
        for (u32 j = 0; tab[j]; j++) {
            if (func_00217530(s->m474, buf, tab[j])) {
                if (i == s->f8FC) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(s->m474, buf, D_007F4A60);
                    CSDLIB_RCPtrAbs_Construct2(&a, 0);
                } else {
                    CSDLIB_RCPtr_CSDLIB_CScene a(s->m474, buf, (void*)tab[0]);
                    CSDLIB_RCPtrAbs_Construct2(&a, 0);
                }
            }
        }
    }
}
