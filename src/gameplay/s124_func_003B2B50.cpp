#include "common.h"
extern "C" char D_007F0A98[], D_007F0AA8[], D_007F0AB8[];
extern "C" char D_007EFED8[], D_007EFEE8[];
extern "C" u8 D_00871C98;
extern "C" void* D_0087307C;
extern "C" void func_00217600(void*, void*, float);
extern "C" void func_002167F0(void*, float);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003B2B50(char* self) {
    char* arr[3] = { D_007F0A98, D_007F0AA8, 0 };
    int i = 0;
    char* s;
    goto test;
body:
    if (i == *(int*)(self + 0xA2C)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x628, s, D_007F0AB8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else if (D_00871C98) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x628, s, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217600(self + 0x628, s, 0.0f);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x628, s, D_007EFEE8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    i++;
test:
    s = arr[i];
    if (s) goto body;
    func_002167F0(D_0087307C, 24.5f);
}
