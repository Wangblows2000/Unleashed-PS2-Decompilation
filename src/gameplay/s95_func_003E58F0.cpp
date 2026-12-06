#include "common.h"
extern "C" f32 D_00762168[];
extern "C" f32 D_0076216C[];
extern "C" f32 D_00762170[];
extern "C" char D_007F4BC0[];
extern "C" void func_002178B0(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* nm, void* a) { func_002194A0(this, s, nm, a, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* nm, void* a) : Bs(s, nm, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E58F0(char* self) {
    f32 arr[3];
    arr[0] = D_00762168[0];
    arr[1] = D_0076216C[0];
    arr[2] = D_00762170[0];
    int i = 0;
    int s;
    goto test;
body:
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4B8, (void*)s, D_007F4BC0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_002178B0(self + 0x4B8, (void*)s);
    i++;
test:
    s = ((int*)arr)[i];
    if (s != 0) goto body;
}
