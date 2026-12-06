#include "common.h"
extern "C" char D_007F0060[], D_007F0070[], D_007EFED8[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* a, void* b);
struct Bs { Bs(void* s, char* a) { func_002194A0(this, s, a, D_007EFED8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003AC2E0(char* self) {
    char* arr[3] = { D_007F0060, D_007F0070, 0 };
    int i = 0;
    char* q;
    goto test;
body:
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x854, q);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_00217920(self + 0x854, q);
    i++;
test:
    q = arr[i];
    if (q) goto body;
}
