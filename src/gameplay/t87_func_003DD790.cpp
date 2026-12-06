#include "common.h"
extern "C" char D_007F48F0[];
extern "C" char D_007F48A0[];
extern "C" char D_007F4950[];
extern "C" char D_007F4938[];
extern "C" char D_007F4948[];
extern "C" void func_00681230(char*, const char*, ...);
extern "C" int func_002173B0(char*, char*);
extern "C" int func_00217440(char*, char*, char*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003DD790(char* self) {
    const char* tab[2] = { D_007F4938, D_007F4948 };
    char a[0x20];
    char b[0x20];
    for (u32 i = 0; i < 4; i++) {
        func_00681230(a, D_007F48F0, D_007F48A0, i + 1);
        if (func_002173B0(self + 0x4FC, a)) {
            for (u32 j = 0; j < 2; j++) {
                for (u32 k = 0; k < 2; k++) {
                    func_00681230(b, D_007F48F0, tab[k], j + 1);
                    if (func_00217440(self + 0x4FC, a, b)) {
                        func_00681230(b, D_007F4950, j + 1);
                        CSDLIB_RCPtr_CSDLIB_CScene o(self + 0x4FC, a, b);
                        CSDLIB_RCPtrAbs_Construct2(&o, 0);
                    }
                }
            }
        }
    }
}
