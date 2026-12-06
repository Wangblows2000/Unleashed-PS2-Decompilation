#include "common.h"
extern "C" u8 D_007F4EB0[];
extern "C" u8 D_007F4980[];
extern "C" void* func_00420340();
extern "C" void* func_00420540(void*);
extern "C" u32 func_0041FE80(void*, int, u16);
extern "C" void func_00681230(void*, void*, int);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* b, void* n) { func_002194A0(this, s, b, n, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* b, void* n) : Bs(s, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E5D80(char* self) {
    u8 fl[4] = {0};
    char buf[0x20];
    unsigned i;
    for (i = 0; i < 0x60; i++) {
        if (func_0041FE80(func_00420540(func_00420340()), 0, i) - 1 < 2) { fl[0] = 1; break; }
    }
    for (i = 0; i < 0x30; i++) {
        if (func_0041FE80(func_00420540(func_00420340()), 1, i) - 1 < 2) { fl[1] = 1; break; }
    }
    for (i = 0; i < 0x24; i++) {
        if (func_0041FE80(func_00420540(func_00420340()), 2, i) - 1 < 2) { fl[2] = 1; break; }
    }
    for (i = 0; i < 0x24; i++) {
        if (func_0041FE80(func_00420540(func_00420340()), 3, i) - 1 < 2) { fl[3] = 1; break; }
    }
    for (i = 0; i < 4; i++) {
        if (fl[i]) {
            func_00681230(buf, D_007F4EB0, i + 1);
            func_00217920(self + 0x474, buf);
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x474, buf, D_007F4980);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
}
