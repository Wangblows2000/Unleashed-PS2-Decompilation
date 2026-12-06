#include "common.h"
extern "C" char D_007F4E30[];
extern "C" char D_007F4F00[];
extern "C" char D_007F4E80[];
extern "C" char D_007F4E48[];
extern "C" char D_007F4F10[];
extern "C" char D_007F4E18[];
extern "C" char D_007F4E90[];
extern "C" int func_00217530(void* s, void* a, const char* b);
extern "C" void func_002194A0(void* d, void* s, void* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* b) { func_002194A0(this, s, D_007F4E30, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* b) : Bs(s, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E6E90(char* self) {
    const char* a[4] = { D_007F4F00, D_007F4E80, D_007F4E48, 0 };
    const char* b[4] = { D_007F4F10, D_007F4E18, D_007F4E90, 0 };
    int i;
    for (i = 0; a[i]; i++) {
        if (func_00217530(self + 0x474, D_007F4E30, a[i])) {
            CSDLIB_RCPtr_CSDLIB_CScene o(self + 0x474, a[0]);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        }
    }
    for (i = 0; b[i]; i++) {
        if (func_00217530(self + 0x474, D_007F4E30, b[i])) {
            CSDLIB_RCPtr_CSDLIB_CScene o(self + 0x474, b[0]);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        }
    }
}
