#include "common.h"
extern "C" char D_007F4960[];
extern "C" char D_007F4980[];
extern "C" char D_007F48F0[];
extern "C" char D_007F48B0[];
extern "C" void func_00681230(char* b, const char* f, const char* s, s32 n);
extern "C" s32 func_00217530(void* a, char* b, char* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" s32 func_003E4750(void* s, u32 i);
extern "C" void func_00217920(void* a, char* b);
extern "C" void func_002178B0(void* a, char* b);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
struct S { char pad[0x4FC]; char sub[0x8D8 - 0x4FC]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 3; };
extern "C" void func_003E45E0(S* s) {
    char* tbl[3] = { D_007F4960, D_007F4980, 0 };
    u32 i = 0;
    do {
        char buf[0x28];
        func_00681230(buf, D_007F48F0, D_007F48B0, i + 1);
        for (s32 j = 0; tbl[j]; j++) {
            if (func_00217530(s->sub, buf, tbl[j])) {
                CSDLIB_RCPtr_CSDLIB_CScene l(s->sub, buf, tbl[0], 1);
                CSDLIB_RCPtrAbs_Construct2(&l, 0);
            }
        }
        i++;
    } while (i < 4);
    if (s->b4) return;
    if (s->b2) return;
    i = 0;
    do {
        char buf2[0x20];
        func_00681230(buf2, D_007F48F0, D_007F48B0, i + 1);
        if (func_003E4750(s, i) == 2) func_00217920(s->sub, buf2);
        else func_002178B0(s->sub, buf2);
        i++;
    } while (i < 4);
}
