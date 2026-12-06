#include "common.h"
extern "C" char D_007D4FB0[];
extern "C" char D_007D52D0[];
extern "C" char D_007D52D8[];
extern "C" char D_007D5228[], D_007D5238[], D_007D5248[], D_007D5258[];
extern "C" char D_007D5268[], D_007D5270[], D_007D5278[], D_007D5280[], D_007D5288[], D_007D5290[];
extern "C" char D_007D5298[], D_007D52A0[], D_007D52A8[], D_007D52B0[], D_007D52C0[];
extern "C" int D_0087F7C4[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);

extern "C" void func_00217920(char*, char*);
extern "C" void func_00681230(char*, char*);
extern "C" void func_00218A70(char*, char*, char*, int);
struct Bs { Bs(char* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(char* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void CSDLIB_RCPtrAbs_Construct2(const CSDLIB_RCPtr_CSDLIB_CScene& p, int f);
extern "C" void func_003365F0(char* s) {
    char* names[5] = {D_007D5228, D_007D5238, D_007D5248, D_007D5258, 0};
    int i;
    char* n;
    for (i = 0; (n = names[i]) != 0; i++) {
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(s + 0x1D8, n, D_007D4FB0), 0);
        func_00217920(s + 0x1D8, n);
    }
    char buf[0x20];
    if (D_0087F7C4[0] == 0) func_00681230(buf, D_007D4FB0);
    else func_00681230(buf, D_007D52D0);
    CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(s + 0x1D8, D_007D52D8, buf), 0);
    func_00217920(s + 0x1D8, D_007D52D8);
    char* outer[3] = {D_007D5248, D_007D5258, 0};
    char* tab[12] = {D_007D5268, D_007D5270, D_007D5278, D_007D5280, D_007D5288, D_007D5290,
                     D_007D5298, D_007D52A0, D_007D52A8, D_007D52B0, D_007D52C0, 0};
    for (int j = 0; outer[j]; j++) {
        for (int k = 0; tab[k]; k++) {
            func_00218A70(s + 0x1D8, outer[j], tab[k], D_0087F7C4[0]);
        }
    }
}
