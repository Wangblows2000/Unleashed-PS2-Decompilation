#include "common.h"
extern "C" char D_00802D70[];
extern "C" char D_00803020[];
extern "C" char D_00803030[];
extern "C" char D_00803040[];
extern "C" char D_00803050[];
extern "C" void func_00217920(void*, const char*);
extern "C" void func_002194A0(void* d, void* s, const char* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* n) { func_002194A0(this, s, n, D_00802D70, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004B58F0(char* s) {
    const char* names[4] = { D_00803020, D_00803030, D_00803040, D_00803050 };
    for (int i = 0; i < 4; i++) {
        const char* n = names[i];
        func_00217920(s + 0x1CC, n);
        CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x1CC, n);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
