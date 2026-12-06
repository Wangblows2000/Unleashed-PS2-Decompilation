#include "common.h"
extern "C" char D_007F0E50[], D_007F0E90[];
extern "C" char D_007EFED8[];
extern "C" char D_007F0E40[], D_007F0EC8[], D_007F0EA0[], D_007F0ED8[];
extern "C" u8 D_00873480;
extern "C" float D_00873484;
extern "C" float D_00871C74;
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_00217F80(void*, void*, void*, float, float);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003B0140(char* self) {
    int k = 0;
    char* arr1[3] = { D_007F0E40, D_007F0E50, 0 };
    int i = 0;
    goto test;
body:
    if (!func_00217440(self + 0x2C0, arr1[i], 0)) { k = i; goto done; }
    i++;
test:
    if (arr1[i]) goto body;
done:
    char* arr2[3] = { D_007F0EA0, D_007F0E90, 0 };
    char* s = arr2[k];
    if (func_00217440(self + 0x2C0, s, 0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x2C0, s, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217920(self + 0x2C0, s);
        if (D_00873480 && k == 0) {
            func_00217F80(self + 0x2C0, D_007F0E40, D_007F0EC8, D_00873484, D_00871C74);
            func_00217F80(self + 0x2C0, D_007F0EA0, D_007F0ED8, D_00873484, D_00871C74);
        }
    }
}
