#include "common.h"
extern "C" f32 D_00762140[];
extern "C" f32 D_00762144[];
extern "C" f32 D_00762148[];
extern "C" char D_007F4DF0[];
extern "C" void func_00681230(void* d, void* f, int n);
extern "C" int func_00217530(void* a, void* b, int c);
extern "C" void func_002194A0(void* d, void* s, void* a, int b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* nm, int a) { func_002194A0(this, s, nm, a, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* nm, int a) : Bs(s, nm, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E4D70(char* self) {
    f32 arr[3];
    arr[0] = D_00762140[0];
    arr[1] = D_00762144[0];
    arr[2] = D_00762148[0];
    u32 i = 0;
    do {
        char buf[0x20];
        func_00681230(buf, D_007F4DF0, i + 1);
        int j = 0;
        goto test;
    body:
        if (func_00217530(self + 0x474, buf, ((int*)arr)[j])) {
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x474, buf, ((int*)arr)[0]);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        j++;
    test:
        if (((int*)arr)[j] != 0) goto body;
        i++;
    } while (i < 8);
}
