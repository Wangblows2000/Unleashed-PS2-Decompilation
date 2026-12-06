#include "common.h"
extern "C" char D_007F4BA0[];
extern "C" char D_007F4BB0[];
extern "C" char D_007F4960[];
extern "C" char D_007F4980[];
extern "C" char D_007F4A50[];
extern "C" char D_007F4A60[];
extern "C" char D_007F4BF0[];
extern "C" s32 func_00217440(void* p, const char* a, const char* b);
extern "C" s32 func_00217530(void* p, const char* a, const char* b);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* a, const char* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
static inline bool has(char* self) {
    const char* names[] = { D_007F4BA0, D_007F4BB0, 0 };
    for (int i = 0; names[i]; i++) {
        if (func_00217440(self + 0x4B8, names[i], D_007F4BF0)) return true;
    }
    return false;
}
extern "C" void func_003E6A40(char* self) {
    const char* A[] = { D_007F4BA0, D_007F4BB0, 0 };
    const char* B[] = { D_007F4960, D_007F4980, 0 };
    const char* C[] = { D_007F4A50, D_007F4A60, 0 };
    if (has(self)) return;
    for (int k = 0; A[k]; k++) {
        for (int m = 0; B[m]; m++) {
            if (func_00217530(self + 0x4B8, A[k], B[m])) {
                {
                    CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x4B8, A[0], B[0], 1);
                    CSDLIB_RCPtrAbs_Construct2(&t, 0);
                }
                {
                    CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x4B8, A[1], B[0], 1);
                    CSDLIB_RCPtrAbs_Construct2(&t, 0);
                }
            }
        }
        for (int m = 0; C[m]; m++) {
            if (func_00217530(self + 0x4B8, A[k], C[m])) {
                CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x4B8, A[k], C[0], 1);
                CSDLIB_RCPtrAbs_Construct2(&t, 0);
            }
        }
    }
}
