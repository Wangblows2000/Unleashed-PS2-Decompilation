#include "common.h"
extern "C" int D_0087F7C4[];
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_00897AE0[];
extern "C" char D_007FABC0[];
extern "C" char D_007FABD0[];
extern "C" char D_007FA978[];
extern "C" char D_007FA8C8[];
extern "C" int func_00216E60(void* o);
extern "C" void func_00218440(void* o, float f);
extern "C" int func_003ADD20(void* t);
extern "C" void func_00681230(void* o, void* s);
extern "C" void func_000E1670(char*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" int* func_000E19A0(char*);
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003A5E60(int a, int b);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FA8C8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00445270(char* t, float f) {
    if (func_00216E60(t + 0x80C)) func_00218440(t + 0x80C, f);
    if (func_00216E60(t + 0x824)) func_00218440(t + 0x824, f);
    if (func_003ADD20(t)) {
        char b[0x28];
        if (D_0087F7C4[0] == 0) func_00681230(b, D_007FABC0);
        else func_00681230(b, D_007FABD0);
        if (D_00872CC0 == 0) {
            if (D_00872C34 == 0) {
                func_000E1670(D_00874C40);
                func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897AE0);
                D_00872C34 = 1;
            }
            D_00872CC0 = D_00874C40;
        }
        int x = func_000E19A0(D_00872CC0)[2];
        if ((x & 1) || (x & 4)) {
            if (func_00217440(t + 0x2C0, b, D_007FA978)) {
                {
                    CSDLIB_RCPtr_CSDLIB_CScene c(t + 0x2C0, b);
                    CSDLIB_RCPtrAbs_Construct2(&c, 0);
                }
                func_003A5E60(*(int*)t, 0);
            }
        }
    }
}
