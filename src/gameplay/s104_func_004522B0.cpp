#include "common.h"
extern "C" char D_007FB918[];
extern "C" char D_007FB8B0[];
extern "C" void func_00681230(void* d, char* s, int n);
extern "C" void func_00217920(void* d, void* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void* func_0047D8A0();
extern "C" int func_0047DB00(void* p);
extern "C" void func_00455F30(void* p, void* s, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FB8B0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004522B0(char* self) {
    for (unsigned i = 0; i < 2; i++) {
        char buf[0x20];
        func_00681230(buf, D_007FB918, i + 1);
        func_00217920(self + 0x124, buf);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x124, buf);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    signed char sel = (signed char)func_0047DB00(func_0047D8A0());
    for (unsigned i = 0; i < 2; i++) {
        char buf[0x20];
        func_00681230(buf, D_007FB918, i + 1);
        if (i == sel) func_00455F30(self, buf, 1);
        else func_00455F30(self, buf, 0);
    }
}
