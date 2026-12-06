#include "common.h"
extern "C" char D_007F0080[];
extern "C" char D_007EFEE8[];
extern "C" f32 D_00761560[];
extern "C" int func_00217440(void* a, int b, void* c);
extern "C" void func_002194A0(void* d, void* s, int n, void* a, int k);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, int n) { func_002194A0(this, s, n, D_007EFEE8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, int n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003A05E0(char* self) {
    f32 arr[3];
    arr[0] = D_00761560[0]; arr[1] = D_00761560[1]; arr[2] = D_00761560[2];
    int i;
    int s2;
    for (i = 0; (s2 = ((int*)arr)[i]) != 0; i++) {
        if (func_00217440(*(char**)(self + 0x50) + 0x854, s2, D_007F0080)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(*(char**)(self + 0x50) + 0x854, s2);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
}
