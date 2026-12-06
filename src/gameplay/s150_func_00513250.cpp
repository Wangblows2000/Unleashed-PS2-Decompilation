#include "common.h"
extern "C" const int D_008160E0[], D_008160F8[], D_00816110[];
extern "C" char D_00816580[];
extern "C" char D_00816730[];
extern "C" int func_00217530(void*, int, void*);
extern "C" void func_002194A0(void* d, void* s, int a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_005133C0(void*, int, int, int);
struct Bs { Bs(void* s, int g) { func_002194A0(this, s, g, D_00816730, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, int g) : Bs(s, g) {} virtual void v0(); char pad[0x4]; };
static inline void chk(char* t, int g) {
    if (func_00217530(t + 0x6B0, g, D_00816580)) {
        CSDLIB_RCPtr_CSDLIB_CScene o(t + 0x6B0, g);
        CSDLIB_RCPtrAbs_Construct2(&o, 0);
    }
}
extern "C" void func_00513250(char* t, int a, int b, int c) {
    chk(t, D_008160E0[0]);
    chk(t, D_008160F8[0]);
    chk(t, D_00816110[0]);
    func_005133C0(t, a, b, c);
}
